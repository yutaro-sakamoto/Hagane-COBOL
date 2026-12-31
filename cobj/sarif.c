/*
 * Copyright (C) 2026 Luis Fidel Castellanos Diaz
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3, or (at your option)
 * any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this software; see the file COPYING.  If not, write to
 * the Free Software Foundation, 51 Franklin Street, Fifth Floor
 * Boston, MA 02110-1301 USA
 */

/*
 * SARIF 2.1.0 output of the diagnostics (issue #131).
 *
 * The diagnostics are collected in memory while cobj runs and the whole
 * document is written once, by cb_sarif_finish ().  Collection starts with
 * cb_sarif_start (), after the command line has been processed, so that
 * errors of the command line stay text only.
 */

#include "config.h"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef HAVE_SYS_TYPES_H
#include <sys/types.h>
#endif
#include <sys/stat.h>
#ifdef HAVE_UNISTD_H
#include <unistd.h>
#endif
#ifndef _WIN32
#include <sys/wait.h>
#endif
#if !defined(_WIN32) && defined(HAVE_ICONV)
#include <iconv.h>
#include <langinfo.h>
#endif
#ifdef _WIN32
#include <io.h>
#include <windows.h> /* MoveFileExW */
#endif

#include "cobj.h"

#define SARIF_SCHEMA "https://json.schemastore.org/sarif-2.1.0.json"
#define SARIF_TOOL_URI "https://github.com/yutaro-sakamoto/Hagane-COBOL"

/* -fdiagnostics-format=sarif */
int cb_diagnostics_format_sarif = 0;
/* -fdiagnostics-sarif-file=PATH */
char *cb_diagnostics_sarif_file = NULL;

struct sarif_related {
  struct sarif_related *next;
  char *file;
  int line;
  char *text;
};

struct sarif_item {
  struct sarif_item *next;
  enum cb_diag_id id;
  int is_error;
  int is_note; /* level "note" (is_error is 0) */
  int os_text; /* text in the OS or locale encoding, not in that of the
                  COBOL source (see utf8_text) */
  char *file;  /* NULL: no location */
  int line;
  char *text;
  char *logical_name; /* paragraph or section, or NULL */
  char *logical_fqn;  /* PROGRAM.SECTION.PARAGRAPH */
  struct sarif_related *related;
  struct sarif_related **related_tail;
};

static int sarif_started = 0;
static int sarif_finished = 0;
static int sarif_lost = 0; /* an item could not be allocated */
static int unexpected_exit = 0;

/*
 * With -fdiagnostics-format=sarif, stderr must hold the document and
 * nothing else.  From cb_sarif_start () on, file descriptor 2 points to a
 * temporary capture file, which the commands run by cobj (javac, jar)
 * inherit; the output of -v goes there too.  The document is written at
 * the end to the original stderr, saved in saved_stderr.  The captured
 * output is kept in the document: what a command wrote is attached to
 * that command, the rest is reported as notes.
 */
static int saved_stderr = -1;
static int capture_fd = -1;
static long capture_done = 0; /* captured bytes already reported */

static struct sarif_item *results = NULL;
static struct sarif_item **results_tail = &results;
static struct sarif_item *notifications = NULL;
static struct sarif_item **notifications_tail = &notifications;
/* the item the next related line belongs to */
static struct sarif_item *last_item = NULL;

/* Memory is taken with malloc () and not with cobc_malloc (), whose
   failure would report a diagnostic again.  A failure drops the item and
   is reported once in the document. */
static char *sarif_strdup(const char *s) {
  char *p;

  if (!s) {
    return NULL;
  }
  p = malloc(strlen(s) + 1);
  if (!p) {
    sarif_lost = 1;
    return NULL;
  }
  strcpy(p, s);
  return p;
}

static char *sarif_append(char *s, const char *add) {
  size_t len = s ? strlen(s) : 0;
  char *p;

  p = realloc(s, len + strlen(add) + 1);
  if (!p) {
    sarif_lost = 1;
    return s;
  }
  strcpy(p + len, add);
  return p;
}

static int sarif_is_notification(enum cb_diag_id id) {
  return id != CB_DIAG_NONE && cb_diag_table[id].kind != CB_DIAG_RESULT;
}

/* the temporary file of the SARIF file while it is written, or NULL */
static char *sarif_temp_name = NULL;

/* errno of the failure to create the capture file, or 0 */
static int capture_errno = 0;

/* A temporary file, removed when it is closed or cobj ends; writes always
   go to its end.  On POSIX it is in the directory of cobj's own temporary
   files (TMPDIR, which cobj sets when it is not set); on Windows, in the
   directory given by GetTempPathA (). */
static int open_capture(void) {
#ifdef _WIN32
  char dir[MAX_PATH];
  char name[MAX_PATH];
  int fd, err;

  if (!GetTempPathA(sizeof(dir), dir) ||
      !GetTempFileNameA(dir, "cob", 0, name)) {
    errno = EACCES;
    return -1;
  }
  fd = _open(name,
             _O_RDWR | _O_CREAT | _O_TRUNC | _O_BINARY | _O_APPEND |
                 _O_TEMPORARY,
             _S_IREAD | _S_IWRITE);
  if (fd < 0) {
    /* GetTempFileNameA () has created the file */
    err = errno;
    DeleteFileA(name);
    errno = err;
  }
  return fd;
#else
  const char *dir = getenv("TMPDIR");
  char *name;
  int fd, flags, err;

  if (!dir || !*dir) {
    dir = "/tmp";
  }
  name = malloc(strlen(dir) + sizeof("/cobjXXXXXX"));
  if (!name) {
    errno = ENOMEM;
    return -1;
  }
  sprintf(name, "%s/cobjXXXXXX", dir);
  fd = mkstemp(name);
  if (fd >= 0) {
    unlink(name); /* the file stays until fd is closed */
  }
  free(name);
  if (fd < 0) {
    return -1;
  }
  flags = fcntl(fd, F_GETFL);
  if (flags == -1 || fcntl(fd, F_SETFL, flags | O_APPEND) == -1) {
    err = errno;
    close(fd);
    errno = err;
    return -1;
  }
  return fd;
#endif
}

/* The null device, for output that cannot be captured */
static int open_null(void) {
#ifdef _WIN32
  return _open("NUL", _O_RDWR | _O_BINARY);
#else
  return open("/dev/null", O_RDWR);
#endif
}

/* Point stderr to the capture file.  If it cannot be created, stderr
   points to the null device, so that the output of other programs cannot
   break the document, and the failure is reported in the document. */
static void start_capture(void) {
  fflush(stderr);
  capture_fd = open_capture();
  if (capture_fd < 0) {
    capture_errno = errno ? errno : EIO;
    capture_fd = open_null();
    if (capture_fd < 0) {
      return;
    }
  }
  saved_stderr = dup(2);
  if (saved_stderr < 0 || dup2(capture_fd, 2) < 0) {
    if (saved_stderr >= 0) {
      close(saved_stderr);
    }
    close(capture_fd);
    saved_stderr = -1;
    capture_fd = -1;
  }
}

/* Point stderr back to the original one */
static void stop_capture(void) {
  if (capture_fd < 0) {
    return;
  }
  fflush(stderr);
  dup2(saved_stderr, 2);
  close(saved_stderr);
  close(capture_fd);
  saved_stderr = -1;
  capture_fd = -1;
}

/* What was captured after the first DONE bytes, or NULL if nothing was;
   DONE is set to the end of the captured output */
static char *read_capture(long *done) {
  long size, n = 0;
  char *text;
  int got;

  fflush(stderr);
  size = (long)lseek(capture_fd, 0, SEEK_END);
  if (size <= *done) {
    return NULL;
  }
  text = malloc((size_t)(size - *done) + 1);
  if (!text) {
    sarif_lost = 1;
    *done = size;
    return NULL;
  }
  if (lseek(capture_fd, *done, SEEK_SET) >= 0) {
    while (n < size - *done &&
           (got = (int)read(capture_fd, text + n,
                            (unsigned int)(size - *done - n))) > 0) {
      n += got;
    }
  }
  text[n] = 0;
  /* the commands write at the current position of the shared file */
  lseek(capture_fd, 0, SEEK_END);
  *done = size;
  return text;
}

static void add_note(enum cb_diag_id id, const char *text) {
  cb_sarif_add(id, 0, NULL, 0, text, NULL, NULL);
  if (last_item && last_item->id == id) {
    last_item->is_note = 1;
  }
}

/* Captured output that belongs to no command (such as that of -v) */
static void report_captured(void) {
  char *text;

  if (capture_fd < 0) {
    return;
  }
  text = read_capture(&capture_done);
  if (text) {
    if (*text) {
      add_note(CB_DIAG_CAPTURED_OUTPUT, text);
    }
    free(text);
  }
}

void cb_sarif_start(void) {
  if (cb_diagnostics_format_sarif || cb_diagnostics_sarif_file) {
    sarif_started = 1;
  }
  if (cb_diagnostics_format_sarif) {
    start_capture();
    if (capture_errno) {
      cb_diag_print(CB_DIAG_OUTPUT_NOT_CAPTURED,
                    _("cobj: cannot capture the output of other programs "
                      "on stderr: %s\n"),
                    strerror(capture_errno));
    }
  }
}

/* Before cobj runs a command */
void cb_sarif_command_begin(void) {
  if (cb_sarif_collecting()) {
    report_captured();
  }
}

/* The exit status of a command run with system () */
static int command_exit_status(int status) {
#ifdef _WIN32
  return status;
#else
  if (status != -1 && WIFEXITED(status)) {
    return WEXITSTATUS(status);
  }
  return status;
#endif
}

/*
 * After cobj has run CMD.  A failure that cobj acts upon is a failure of
 * the run: javac has its own ID, other commands share one.  The output of
 * the command is attached to the message.  Output of a command that did
 * not fail, or whose failure cobj ignores, is a note.
 */
void cb_sarif_command_end(const char *cmd, int is_javac, int status,
                          int checked) {
  char head[COB_SMALL_BUFF];
  char *output = NULL;
  char *text;

  if (!cb_sarif_collecting()) {
    return;
  }
  if (capture_fd >= 0) {
    output = read_capture(&capture_done);
  }
  if (status != 0) {
    if (is_javac) {
      snprintf(head, sizeof(head), "javac failed with exit status %d",
               command_exit_status(status));
    } else {
      snprintf(head, sizeof(head), "Command failed with exit status %d: %s",
               command_exit_status(status), cmd);
    }
    text = sarif_strdup(head);
    if (text && output && *output) {
      text = sarif_append(text, "\n");
      text = sarif_append(text, output);
    }
    if (text) {
      if (checked) {
        cb_sarif_add(is_javac ? CB_DIAG_JAVAC_FAILED
                              : CB_DIAG_EXTERNAL_COMMAND_FAILED,
                     1, NULL, 0, text, NULL, NULL);
      } else {
        add_note(CB_DIAG_CAPTURED_OUTPUT, text);
      }
      free(text);
    }
  } else if (output && *output) {
    add_note(CB_DIAG_CAPTURED_OUTPUT, output);
  }
  free(output);
}

int cb_sarif_collecting(void) { return sarif_started && !sarif_finished; }

int cb_sarif_text_suppressed(void) {
  return cb_sarif_collecting() && cb_diagnostics_format_sarif;
}

void cb_sarif_add(enum cb_diag_id id, int is_error, const char *file, int line,
                  const char *text, const char *logical_name,
                  const char *logical_fqn) {
  struct sarif_item *item;

  if (!cb_sarif_collecting()) {
    return;
  }
  item = malloc(sizeof(struct sarif_item));
  if (!item) {
    sarif_lost = 1;
    last_item = NULL;
    return;
  }
  memset(item, 0, sizeof(struct sarif_item));
  item->id = id;
  item->is_error = is_error;
  item->file = sarif_strdup(file);
  item->line = line;
  item->text = sarif_strdup(text ? text : "");
  item->logical_name = sarif_strdup(logical_name);
  item->logical_fqn = sarif_strdup(logical_fqn);
  item->related_tail = &item->related;
  /* results are about the COBOL source; notifications about the run */
  item->os_text = sarif_is_notification(id);
  if (sarif_is_notification(id)) {
    *notifications_tail = item;
    notifications_tail = &item->next;
  } else {
    *results_tail = item;
    results_tail = &item->next;
  }
  last_item = item;
}

void cb_sarif_add_related(const char *file, int line, const char *text) {
  struct sarif_related *rel;

  if (!cb_sarif_collecting() || !last_item) {
    return;
  }
  rel = malloc(sizeof(struct sarif_related));
  if (!rel) {
    sarif_lost = 1;
    return;
  }
  memset(rel, 0, sizeof(struct sarif_related));
  rel->file = sarif_strdup(file);
  rel->line = line;
  rel->text = sarif_strdup(text ? text : "");
  *last_item->related_tail = rel;
  last_item->related_tail = &rel->next;
}

/* Text written without a source position (cb_diag_print and the like)
   is kept as written; a related part is appended to the message of the
   diagnostic before it. */
void cb_sarif_add_plain(enum cb_diag_id id, int related, int is_error,
                        const char *text) {
  if (!cb_sarif_collecting()) {
    return;
  }
  if (related) {
    if (last_item) {
      last_item->text = sarif_append(last_item->text, text);
    }
    return;
  }
  cb_sarif_add(id, is_error, NULL, 0, text, NULL, NULL);
}

/*
 * JSON writer.  Keys are written in a fixed order and the output is the
 * same for the same diagnostics.
 */

static FILE *jout;
static int jdepth;
static int jfirst[16];

static void jindent(void) {
  int i;

  for (i = 0; i < jdepth; i++) {
    fputs("  ", jout);
  }
}

static void jnext(void) {
  if (!jfirst[jdepth]) {
    fputc(',', jout);
  }
  jfirst[jdepth] = 0;
  if (jdepth > 0) {
    fputc('\n', jout);
  }
  jindent();
}

/*
 * Conversion to UTF-8, by origin of the text (issue #131):
 *   - text from the COBOL source (names, literals) is CP932 in the
 *     Shift_JIS build and UTF-8 in the UTF-8 build;
 *   - paths, strerror () messages and the output of other programs are in
 *     the encoding of the locale (POSIX) or the ANSI code page (Windows).
 * A diagnostic message is converted part by part: the parts marked with
 * cb_os_text () are OS text, the rest has the origin of the diagnostic.
 * Bytes that cannot be converted become U+FFFD; if a converter is not
 * available, the bytes are kept, and jstring () replaces invalid UTF-8.
 */
enum text_origin { ORIGIN_SOURCE, ORIGIN_OS };

/* Append LEN bytes of S, converted from ORIGIN, to *OUT (size *SIZE) */
#ifdef _WIN32
static unsigned int origin_codepage(enum text_origin origin) {
#ifdef I18N_UTF8
  return origin == ORIGIN_SOURCE ? CP_UTF8 : GetACP();
#else
  return origin == ORIGIN_SOURCE ? 932 : GetACP();
#endif
}
#elif defined(HAVE_ICONV)
static iconv_t origin_iconv(enum text_origin origin) {
  static iconv_t cd[2] = {(iconv_t)-2, (iconv_t)-2};
  const char *from;

  if (cd[origin] == (iconv_t)-2) {
#ifdef I18N_UTF8
    from = origin == ORIGIN_SOURCE ? "UTF-8" : nl_langinfo(CODESET);
#else
    from = origin == ORIGIN_SOURCE ? "CP932" : nl_langinfo(CODESET);
#endif
    /* In the C locale the codeset is ASCII, which says nothing about
       bytes above 0x7F: they are taken as UTF-8, as is usual for paths */
    if (!from || !*from || !strcmp(from, "UTF-8") || !strcmp(from, "utf8") ||
        !strcmp(from, "ANSI_X3.4-1968") || !strcmp(from, "US-ASCII") ||
        !strcmp(from, "646")) {
      cd[origin] = (iconv_t)-1; /* already UTF-8 */
    } else {
      cd[origin] = iconv_open("UTF-8", from);
    }
  }
  return cd[origin];
}
#endif

static char *append_converted(char *out, const char *s, size_t len,
                              enum text_origin origin) {
  char *part = NULL;
  size_t olen = out ? strlen(out) : 0;
  char *p;

#ifdef _WIN32
  {
    unsigned int cp = origin_codepage(origin);
    int nw, nu;
    wchar_t *w;

    if (cp != CP_UTF8 && len > 0) {
      nw = MultiByteToWideChar(cp, 0, s, (int)len, NULL, 0);
      w = nw > 0 ? malloc(sizeof(wchar_t) * (size_t)nw) : NULL;
      if (w && MultiByteToWideChar(cp, 0, s, (int)len, w, nw) == nw) {
        nu = WideCharToMultiByte(CP_UTF8, 0, w, nw, NULL, 0, NULL, NULL);
        part = nu > 0 ? malloc((size_t)nu + 1) : NULL;
        if (part) {
          WideCharToMultiByte(CP_UTF8, 0, w, nw, part, nu, NULL, NULL);
          part[nu] = 0;
        }
      }
      free(w);
    }
  }
#elif defined(HAVE_ICONV)
  {
    iconv_t cd = origin_iconv(origin);
    ICONV_CONST char *in;
    char *o;
    size_t inleft, outleft, cap;

    if (cd != (iconv_t)-1 && len > 0) {
      cap = len * 4 + 4;
      part = malloc(cap);
      if (part) {
        iconv(cd, NULL, NULL, NULL, NULL);
        in = (ICONV_CONST char *)s;
        inleft = len;
        o = part;
        outleft = cap - 1;
        while (inleft > 0) {
          if (iconv(cd, &in, &inleft, &o, &outleft) != (size_t)-1) {
            break;
          }
          if (errno == E2BIG || outleft < 3) {
            break; /* cannot happen: 4 bytes for each byte */
          }
          /* invalid or incomplete sequence: U+FFFD for one byte */
          memcpy(o, "\xEF\xBF\xBD", 3);
          o += 3;
          outleft -= 3;
          in++;
          inleft--;
          iconv(cd, NULL, NULL, NULL, NULL);
        }
        *o = 0;
      }
    }
  }
#else
  (void)origin;
#endif
  if (!part) {
    /* no conversion: the bytes as they are */
    part = malloc(len + 1);
    if (!part) {
      sarif_lost = 1;
      return out;
    }
    memcpy(part, s, len);
    part[len] = 0;
  }
  p = realloc(out, olen + strlen(part) + 1);
  if (!p) {
    sarif_lost = 1;
    free(part);
    return out;
  }
  strcpy(p + olen, part);
  free(part);
  return p;
}

/* UTF-8 text of S, whose parts outside cb_os_text () marks have the
   origin OS_DEFAULT ? ORIGIN_OS : ORIGIN_SOURCE.  The caller frees it. */
static char *utf8_text(const char *s, int os_default) {
  enum text_origin base = os_default ? ORIGIN_OS : ORIGIN_SOURCE;
  enum text_origin origin = base;
  const char *start = s;
  char *out = NULL;

  if (!s) {
    return NULL;
  }
  for (;; s++) {
    if (*s == 0 || *s == CB_OS_TEXT_BEGIN || *s == CB_OS_TEXT_END) {
      out = append_converted(out, start, (size_t)(s - start), origin);
      if (*s == 0) {
        break;
      }
      origin = *s == CB_OS_TEXT_BEGIN ? ORIGIN_OS : base;
      start = s + 1;
    }
  }
  return out;
}

/*
 * Length of the UTF-8 sequence at p (first byte 0x80 or above): n > 0 for
 * a complete and valid sequence of n bytes; -n for an invalid one whose
 * longest valid start is n bytes long (at least 1).
 */
static int utf8_length(const unsigned char *p) {
  int len, i;
  unsigned char lo = 0x80, hi = 0xBF;

  if (p[0] >= 0xC2 && p[0] <= 0xDF) {
    len = 2;
  } else if (p[0] >= 0xE0 && p[0] <= 0xEF) {
    len = 3;
    if (p[0] == 0xE0) {
      lo = 0xA0;
    } else if (p[0] == 0xED) {
      hi = 0x9F;
    }
  } else if (p[0] >= 0xF0 && p[0] <= 0xF4) {
    len = 4;
    if (p[0] == 0xF0) {
      lo = 0x90;
    } else if (p[0] == 0xF4) {
      hi = 0x8F;
    }
  } else {
    return -1;
  }
  for (i = 1; i < len; i++) {
    if (p[i] < lo || p[i] > hi) {
      return -i;
    }
    lo = 0x80;
    hi = 0xBF;
  }
  return len;
}

/* Write a JSON string.  Text that is not valid UTF-8 is written as
   U+FFFD, so the document is always valid UTF-8. */
static void jstring(const char *s) {
  const unsigned char *p = (const unsigned char *)(s ? s : "");
  int n;

  fputc('"', jout);
  while (*p) {
    if (*p < 0x80) {
      switch (*p) {
      case '"':
        fputs("\\\"", jout);
        break;
      case '\\':
        fputs("\\\\", jout);
        break;
      case '\n':
        fputs("\\n", jout);
        break;
      case '\r':
        fputs("\\r", jout);
        break;
      case '\t':
        fputs("\\t", jout);
        break;
      case '\b':
        fputs("\\b", jout);
        break;
      case '\f':
        fputs("\\f", jout);
        break;
      default:
        if (*p < 0x20) {
          fprintf(jout, "\\u%04x", *p);
        } else {
          fputc(*p, jout);
        }
        break;
      }
      p++;
      continue;
    }
    /* multibyte sequence: copy it when it is complete and valid;
       otherwise write one U+FFFD for its longest valid start (the
       "maximal subpart" practice of the Unicode Standard) */
    n = utf8_length(p);
    if (n > 0) {
      fwrite(p, 1, (size_t)n, jout);
      p += n;
    } else {
      fputs("\xEF\xBF\xBD", jout);
      p += -n;
    }
  }
  fputc('"', jout);
}

static void jkey(const char *key) {
  jnext();
  if (key) {
    jstring(key);
    fputs(": ", jout);
  }
}

static void jopen(const char *key, int c) {
  jkey(key);
  fputc(c, jout);
  jdepth++;
  jfirst[jdepth] = 1;
}

static void jclose(int c) {
  int empty = jfirst[jdepth];

  jdepth--;
  if (!empty) {
    fputc('\n', jout);
    jindent();
  }
  fputc(c, jout);
}

static void jkey_string(const char *key, const char *value) {
  jkey(key);
  jstring(value);
}

static void jkey_int(const char *key, int value) {
  jkey(key);
  fprintf(jout, "%d", value);
}

static void jkey_bool(const char *key, int value) {
  jkey(key);
  fputs(value ? "true" : "false", jout);
}

/* A message object.  The line breaks at the end of text written without
   a source position are not part of the message. */
static void jkey_text(const char *key, const char *text) {
  size_t len = strlen(text);
  char *trimmed;

  while (len > 0 && (text[len - 1] == '\n' || text[len - 1] == '\r')) {
    len--;
  }
  trimmed = malloc(len + 1);
  jopen(key, '{');
  if (trimmed) {
    memcpy(trimmed, text, len);
    trimmed[len] = 0;
    jkey_string("text", trimmed);
    free(trimmed);
  } else {
    sarif_lost = 1;
    jkey_string("text", text);
  }
  jclose('}');
}

/* The "message" of a diagnostic, converted to UTF-8 */
static void jkey_message(const char *text, int os_text) {
  char *utf8 = utf8_text(text, os_text);

  jkey_text("message", utf8 ? utf8 : text);
  free(utf8);
}

/* A string from the COBOL source, converted to UTF-8 */
static void jkey_source_string(const char *key, const char *value) {
  char *utf8 = utf8_text(value, 0);

  jkey_string(key, utf8 ? utf8 : value);
  free(utf8);
}

/*
 * URI reference of a file name (RFC 3986).  Unreserved characters and
 * the "/" separator are written as they are; everything else is
 * percent-encoded, so a ":" in a relative name is not read as a scheme.
 * On Windows, "\" is a separator and an absolute name "C:\..." becomes
 * "file:///C:/...".
 */
static void juri(const char *file) {
  static const char hex[] = "0123456789ABCDEF";
  const unsigned char *p;
  char *buf, *q;
#ifdef _WIN32
  /* on Windows the bytes are in the ANSI code page: percent-encode their
     UTF-8 form; on POSIX the bytes of the path are encoded as they are */
  char *utf8 = utf8_text(file, 1);

  if (utf8) {
    file = utf8;
  }
#endif
  p = (const unsigned char *)file;

  buf = malloc(strlen(file) * 3 + 16);
  if (!buf) {
    sarif_lost = 1;
    jstring("");
#ifdef _WIN32
    free(utf8);
#endif
    return;
  }
  q = buf;
#ifdef _WIN32
  if (((p[0] >= 'A' && p[0] <= 'Z') || (p[0] >= 'a' && p[0] <= 'z')) &&
      p[1] == ':' && (p[2] == '\\' || p[2] == '/')) {
    strcpy(q, "file:///");
    q += strlen(q);
    *q++ = (char)p[0];
    *q++ = ':';
    p += 2;
  }
#endif
  for (; *p; p++) {
    if ((*p >= 'A' && *p <= 'Z') || (*p >= 'a' && *p <= 'z') ||
        (*p >= '0' && *p <= '9') || *p == '-' || *p == '.' || *p == '_' ||
        *p == '~' || *p == '/') {
      *q++ = (char)*p;
#ifdef _WIN32
    } else if (*p == '\\') {
      *q++ = '/';
#endif
    } else {
      *q++ = '%';
      *q++ = hex[*p >> 4];
      *q++ = hex[*p & 0x0F];
    }
  }
  *q = 0;
  jstring(buf);
  free(buf);
#ifdef _WIN32
  free(utf8);
#endif
}

static void jphysical(const char *file, int line) {
  jopen("physicalLocation", '{');
  jopen("artifactLocation", '{');
  jkey("uri");
  juri(file);
  jclose('}');
  if (line > 0) {
    jopen("region", '{');
    jkey_int("startLine", line);
    jclose('}');
  }
  jclose('}');
}

static void jlocations(const struct sarif_item *item) {
  if (!item->file) {
    return;
  }
  jopen("locations", '[');
  jopen(NULL, '{');
  jphysical(item->file, item->line);
  if (item->logical_fqn) {
    jopen("logicalLocations", '[');
    jopen(NULL, '{');
    jkey_source_string("name", item->logical_name);
    jkey_source_string("fullyQualifiedName", item->logical_fqn);
    jkey_string("kind", "function");
    jclose('}');
    jclose(']');
  }
  jclose('}');
  jclose(']');
}

static const char *jlevel(int is_error) {
  return is_error ? "error" : "warning";
}

static const char *jlevel_of(const struct sarif_item *item) {
  return item->is_note ? "note" : jlevel(item->is_error);
}

static const char *jlevel_default(enum cb_diag_level level) {
  switch (level) {
  case CB_DIAG_LEVEL_ERROR:
    return "error";
  case CB_DIAG_LEVEL_NOTE:
    return "note";
  default:
    return "warning";
  }
}

/* IDs used by the items of a list, in ascending order; returns the count */
static int used_ids(const struct sarif_item *list, int *used) {
  const struct sarif_item *item;
  int i, n = 0;

  for (i = 0; i < CB_DIAG_MAX; i++) {
    used[i] = -1;
  }
  for (item = list; item; item = item->next) {
    if (item->id != CB_DIAG_NONE) {
      used[item->id] = 0;
    }
  }
  /* the table is in ascending order of code */
  for (i = 0; i < CB_DIAG_MAX; i++) {
    if (used[i] == 0) {
      used[i] = n++;
    }
  }
  return n;
}

static void jdescriptors(const char *key, const int *used, int n) {
  int i;
  char buf[16];

  if (n == 0) {
    return;
  }
  jopen(key, '[');
  for (i = 0; i < CB_DIAG_MAX; i++) {
    if (used[i] < 0) {
      continue;
    }
    jopen(NULL, '{');
    snprintf(buf, sizeof(buf), "HGC%04d", cb_diag_table[i].code);
    jkey_string("id", buf);
    jkey_string("name", cb_diag_table[i].name);
    jkey_text("shortDescription", _(cb_diag_table[i].description));
    jopen("defaultConfiguration", '{');
    jkey_string("level", jlevel_default(cb_diag_table[i].level));
    jclose('}');
    if (cb_diag_table[i].wflag) {
      snprintf(buf, sizeof(buf), "-W%s", cb_diag_table[i].wflag);
      jopen("properties", '{');
      jkey_string("warningOption", buf);
      jclose('}');
    }
    jclose('}');
  }
  jclose(']');
}

static void jrule_ref(const char *id_key, const char *index_key,
                      enum cb_diag_id id, const int *used) {
  char buf[16];

  if (id == CB_DIAG_NONE) {
    return;
  }
  snprintf(buf, sizeof(buf), "HGC%04d", cb_diag_table[id].code);
  jkey_string(id_key, buf);
  jkey_int(index_key, used[id]);
}

static void write_document(FILE *out, int status, int status_known) {
  static int rule_index[CB_DIAG_MAX];
  static int notif_index[CB_DIAG_MAX];
  const struct sarif_item *item;
  const struct sarif_related *rel;
  int nrules, nnotifs, n, successful = !sarif_lost && !unexpected_exit;

  /* An error-level notification means that the run failed (SARIF 2.1.0,
     3.20.21).  Compilation errors are results and do not count. */
  for (item = notifications; item; item = item->next) {
    if (item->is_error && !item->is_note) {
      successful = 0;
    }
  }
  nrules = used_ids(results, rule_index);
  nnotifs = used_ids(notifications, notif_index);

  jout = out;
  jdepth = 0;
  jfirst[0] = 1;
  jopen(NULL, '{');
  jkey_string("$schema", SARIF_SCHEMA);
  jkey_string("version", "2.1.0");
  jopen("runs", '[');
  jopen(NULL, '{');

  jopen("tool", '{');
  jopen("driver", '{');
  jkey_string("name", "cobj");
  jkey_string("fullName", "Hagane COBOL compiler");
  jkey_string("version", PACKAGE_VERSION);
  jkey_string("informationUri", SARIF_TOOL_URI);
  jdescriptors("rules", rule_index, nrules);
  jdescriptors("notifications", notif_index, nnotifs);
  jclose('}');
  jclose('}');

  jopen("invocations", '[');
  jopen(NULL, '{');
  jkey_bool("executionSuccessful", successful);
  if (status_known) {
    jkey_int("exitCode", status);
  }
  if (notifications || sarif_lost) {
    jopen("toolExecutionNotifications", '[');
    for (item = notifications; item; item = item->next) {
      jopen(NULL, '{');
      jkey_string("level", jlevel_of(item));
      jkey_message(item->text, item->os_text);
      jlocations(item);
      if (item->id != CB_DIAG_NONE) {
        jopen("descriptor", '{');
        jrule_ref("id", "index", item->id, notif_index);
        jclose('}');
      }
      jclose('}');
    }
    if (sarif_lost) {
      jopen(NULL, '{');
      jkey_string("level", "error");
      jkey_text("message", "Diagnostics were lost because memory could not "
                           "be allocated for the SARIF output");
      jclose('}');
    }
    jclose(']');
  }
  jclose('}');
  jclose(']');

  jopen("results", '[');
  for (item = results; item; item = item->next) {
    jopen(NULL, '{');
    jrule_ref("ruleId", "ruleIndex", item->id, rule_index);
    jkey_string("level", jlevel_of(item));
    jkey_message(item->text, item->os_text);
    jlocations(item);
    if (item->related) {
      jopen("relatedLocations", '[');
      for (n = 1, rel = item->related; rel; rel = rel->next, n++) {
        jopen(NULL, '{');
        jkey_int("id", n);
        jkey_message(rel->text, item->os_text);
        if (rel->file) {
          jphysical(rel->file, rel->line);
        }
        jclose('}');
      }
      jclose(']');
    }
    jclose('}');
  }
  jclose(']');

  jclose('}');
  jclose(']');
  jclose('}');
  fputc('\n', out);
  fflush(out);
}

/* Forget the temporary file; remove it first if REMOVE.  The name is
   cleared before it is freed, for cb_sarif_abandon (). */
static void drop_temp_name(int remove) {
  char *p = sarif_temp_name;

  if (p && remove) {
#ifdef _WIN32
    DeleteFileA(p);
#else
    unlink(p);
#endif
  }
  sarif_temp_name = NULL;
  free(p);
}

/* Write the document to FP and close it */
static int write_and_close(FILE *fp, int status, int status_known,
                           const char **reason) {
  int failed, err;

  write_document(fp, status, status_known);
  failed = ferror(fp);
  err = errno;
  if (fclose(fp) != 0 && !failed) {
    failed = 1;
    err = errno;
  }
  if (failed) {
    *reason = strerror(err ? err : EIO);
    return -1;
  }
  return 0;
}

/* Write the document to NAME directly, for a destination that is not a
   regular file, such as a FIFO or a device */
static int write_file_directly(const char *name, int status, int status_known,
                               const char **reason) {
  FILE *fp = fopen(name, "wb");

  if (!fp) {
    *reason = strerror(errno);
    return -1;
  }
  return write_and_close(fp, status, status_known, reason);
}

/*
 * Publish the document as the file NAME, a regular file or a new one:
 * write it to a new temporary file
 * in the same directory, then rename that file to NAME (rename () on
 * POSIX, MoveFileExW () with MOVEFILE_REPLACE_EXISTING on Windows).  The
 * publication is atomic where the file system makes the rename atomic; it
 * says nothing about durability.  On failure, NAME is left unchanged, the
 * temporary file is removed, and the reason is returned in REASON.
 * OLD is the status of the existing regular file NAME, whose permissions
 * the new file keeps, or NULL.
 */
static int publish_by_rename(const char *name, const struct stat *old,
                             int status, int status_known,
                             const char **reason) {
  size_t len = strlen(name);
  FILE *fp;
  int fd, err, failed;
#ifndef _WIN32
  mode_t mask;
#endif

  sarif_temp_name = malloc(len + 8);
  if (!sarif_temp_name) {
    *reason = strerror(ENOMEM);
    return -1;
  }
  memcpy(sarif_temp_name, name, len);
  strcpy(sarif_temp_name + len, ".XXXXXX");
#ifdef _WIN32
  (void)old;
  err = _mktemp_s(sarif_temp_name, len + 8);
  if (err != 0) {
    errno = err;
    fd = -1;
  } else {
    fd = _open(sarif_temp_name, _O_CREAT | _O_EXCL | _O_WRONLY | _O_BINARY,
               _S_IREAD | _S_IWRITE);
  }
#else
  fd = mkstemp(sarif_temp_name);
  if (fd >= 0) {
    /* mkstemp () creates the file for the owner only; give it the
       owner, group and permissions of the file it replaces, as far as
       cobj may (only root can give it another owner, and a user only a
       group the user belongs to), or the permissions a new file gets */
    if (old) {
      if (fchown(fd, old->st_uid, old->st_gid) != 0 &&
          fchown(fd, (uid_t)-1, old->st_gid) != 0) {
        /* the file keeps the owner and group of cobj */
      }
      fchmod(fd, old->st_mode & 0777);
    } else {
      mask = umask(0);
      umask(mask);
      fchmod(fd, 0666 & ~mask);
    }
  }
#endif
  if (fd < 0) {
    *reason = strerror(errno);
    drop_temp_name(0);
    return -1;
  }
  fp = fdopen(fd, "wb");
  if (!fp) {
    err = errno;
    close(fd);
    goto fail;
  }
  write_document(fp, status, status_known);
  failed = ferror(fp);
  err = errno;
  if (fclose(fp) != 0 && !failed) {
    failed = 1;
    err = errno;
  }
  if (failed) {
    err = err ? err : EIO;
    goto fail;
  }
#ifdef _WIN32
  {
    wchar_t *wfrom = NULL, *wto = NULL;
    int nfrom, nto, ok = 0;
    DWORD error = 0;

    nfrom = MultiByteToWideChar(CP_ACP, 0, sarif_temp_name, -1, NULL, 0);
    nto = MultiByteToWideChar(CP_ACP, 0, name, -1, NULL, 0);
    if (nfrom > 0 && nto > 0) {
      wfrom = malloc(sizeof(wchar_t) * (size_t)nfrom);
      wto = malloc(sizeof(wchar_t) * (size_t)nto);
    }
    if (wfrom && wto &&
        MultiByteToWideChar(CP_ACP, 0, sarif_temp_name, -1, wfrom, nfrom) &&
        MultiByteToWideChar(CP_ACP, 0, name, -1, wto, nto)) {
      if (MoveFileExW(wfrom, wto, MOVEFILE_REPLACE_EXISTING)) {
        ok = 1;
      } else {
        error = GetLastError(); /* before anything else can change it */
      }
    }
    free(wfrom);
    free(wto);
    if (!ok) {
      static char buff[64];

      if (error) {
        snprintf(buff, sizeof(buff), "MoveFileExW failed (error %lu)",
                 (unsigned long)error);
      } else {
        snprintf(buff, sizeof(buff), "the file name cannot be converted");
      }
      drop_temp_name(1);
      *reason = buff;
      return -1;
    }
  }
#else
  if (rename(sarif_temp_name, name) != 0) {
    err = errno;
    goto fail;
  }
#endif
  drop_temp_name(0);
  return 0;

fail:
  drop_temp_name(1);
  *reason = strerror(err);
  return -1;
}

#ifndef _WIN32
/* Whether FD is open on the file whose status is ST */
static int is_same_file(int fd, const struct stat *st) {
  struct stat fst;

  return fd >= 0 && fstat(fd, &fst) == 0 && fst.st_dev == st->st_dev &&
         fst.st_ino == st->st_ino;
}

/* The standard output or the original standard error of cobj, if the file
   whose status is ST is one of them, or -1 */
static int standard_stream_fd(const struct stat *st) {
  if (is_same_file(1, st)) {
    return 1;
  }
  if (capture_fd < 0) {
    return is_same_file(2, st) ? 2 : -1;
  }
  /* /dev/stderr points to the capture file while stderr is captured */
  if (is_same_file(saved_stderr, st) ||
      (!capture_errno && is_same_file(capture_fd, st))) {
    return saved_stderr;
  }
  return -1;
}

/* Write the document to the open file FD, such as the standard output: it
   is not opened again, which would truncate a file the shell appends to */
static int write_fd_directly(int fd, int status, int status_known,
                             const char **reason) {
  int copy;
  FILE *fp;

  fflush(stdout);
  fflush(stderr);
  copy = dup(fd);
  if (copy < 0) {
    *reason = strerror(errno);
    return -1;
  }
  fp = fdopen(copy, "wb");
  if (!fp) {
    *reason = strerror(errno);
    close(copy);
    return -1;
  }
  return write_and_close(fp, status, status_known, reason);
}
#endif

/*
 * Publish the document as the file NAME.
 *   - The standard output or the standard error of cobj, such as
 *     /dev/stdout, is written through the open file descriptor, so that
 *     the file it is redirected to is neither replaced nor truncated.
 *   - Another destination that exists and is not a regular file (a FIFO, a
 *     device) is written directly: it cannot be replaced.
 *   - A symbolic link is followed, so that the file it points to is
 *     replaced, not the link.  A link that cannot be resolved, such as one
 *     that points to nothing, is replaced itself.
 *   - An existing regular file that cobj may not write to is not
 *     replaced, as a shell redirection would fail: renaming needs only
 *     the permission to write to the directory.  Unlike a redirection,
 *     the publication fails when the directory is not writable.
 *   - Otherwise see publish_by_rename ().  The new file gets the owner,
 *     group and permissions of the file it replaces as far as possible,
 *     but not its other hard links, ACLs or extended attributes.
 * The first two cases cannot leave an existing destination unchanged on a
 * failure, and a FIFO with no reader blocks, as with a shell redirection.
 */
static int publish_file(const char *name, int status, int status_known,
                        const char **reason) {
#ifdef _WIN32
  return publish_by_rename(name, NULL, status, status_known, reason);
#else
  struct stat st, lst;
  char *real = NULL;
  int ret, fd;

  if (stat(name, &st) != 0) {
    return publish_by_rename(name, NULL, status, status_known, reason);
  }
  fd = standard_stream_fd(&st);
  if (fd >= 0) {
    return write_fd_directly(fd, status, status_known, reason);
  }
  if (!S_ISREG(st.st_mode)) {
    return write_file_directly(name, status, status_known, reason);
  }
  if (access(name, W_OK) != 0) {
    *reason = strerror(errno);
    return -1;
  }
  if (lstat(name, &lst) == 0 && S_ISLNK(lst.st_mode)) {
    real = realpath(name, NULL);
  }
  ret =
      publish_by_rename(real ? real : name, &st, status, status_known, reason);
  free(real);
  return ret;
#endif
}

/* Write the document.  Runs at most once; later calls do nothing. */
static void sarif_finish(int status, int status_known) {
  const char *reason = NULL;

  if (!sarif_started || sarif_finished) {
    return;
  }
  /* Output captured so far is part of the document, in the file too */
  report_captured();
  /* The file is published first, so that a failure can be reported in
     the document on stderr */
  if (cb_diagnostics_sarif_file &&
      publish_file(cb_diagnostics_sarif_file, status, status_known, &reason) !=
          0) {
    /* reported as text, or in the document on stderr; the exit status of
       the compilation is kept */
    cb_diag_print(CB_DIAG_SARIF_FILE_NOT_WRITTEN,
                  _("cobj: cannot write SARIF file '%s': %s\n"),
                  cb_diagnostics_sarif_file, reason);
  }
  report_captured();
  stop_capture();
  sarif_finished = 1;
  if (cb_diagnostics_format_sarif) {
    write_document(stderr, status, status_known);
  }
}

void cb_sarif_finish(int status) { sarif_finish(status, 1); }

/*
 * Registered with atexit ().  cobj itself calls cb_sarif_finish () before
 * it exits; this runs only when something else ends the process, such as
 * the fatal error of a flex scanner.  The exit status is not known there,
 * so exitCode is left out and the run is not successful.
 */
void cb_sarif_finish_at_exit(void) {
  unexpected_exit = 1;
  sarif_finish(0, 0);
}

/* A signal stops cobj: no document is written, and a temporary file that
   is being written is removed (unlink () is async-signal-safe). */
void cb_sarif_abandon(void) {
  sarif_finished = 1;
  if (sarif_temp_name) {
    unlink(sarif_temp_name);
  }
}
