/*
 * Copyright (C) 2003-2009 Keisuke Nishida
 * Copyright (C) 2007-2009 Roger While
 * Copyright (C) 2021-2022 TOKYO SYSTEM HOUSE Co., Ltd.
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

#include "config.h"

#include <ctype.h>
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cobj.h"
#include "tree.h"

#define max_names 5

/* Number of source lines displayed before and after the offending line */
#define CARET_CONTEXT_LINES 2
/* Line numbers are printed in a field of at least this width */
#define CARET_LINENO_WIDTH 5

static char *errnamebuff = NULL;
static char *errmsgbuff = NULL;

const struct cb_diag_def cb_diag_table[CB_DIAG_MAX] = {
    {0, NULL, CB_DIAG_RESULT, CB_DIAG_LEVEL_ERROR, NULL, NULL},
#undef CB_DIAGDEF
#define CB_DIAGRETIRED(code, tag, name)
#define CB_DIAGDEF(code, tag, name, kind, level, wflag, desc)                  \
  {code, name, kind, level, wflag, desc},
#include "diagnostic.def"
#undef CB_DIAGDEF
#undef CB_DIAGRETIRED
};

/* The diagnostic being printed, for the structured output.  A related line
   (such as "previously defined here") belongs to the diagnostic before it
   and has no ID of its own. */
static enum cb_diag_id current_diag_id = CB_DIAG_NONE;
static int current_diag_related = 0;

/* Source file the context is currently read from, the line the stream is
   positioned at, and the buffer one source line is read into.  The file is
   kept open so that a run of diagnostics does not read the source from the
   beginning over and over again. */
static FILE *caret_fd = NULL;
static char caret_file[COB_NORMAL_BUFF] = "";
static int caret_file_line = 0;
static char *caret_line = NULL;
static size_t caret_line_size = 0;

/* Width of the field the line numbers of a source context are printed in */
static int line_number_width(int line) {
  int width = 1;

  while (line >= 10) {
    line /= 10;
    width++;
  }
  return width > CARET_LINENO_WIDTH ? width : CARET_LINENO_WIDTH;
}

/*
 * Read the next line of the source file into caret_line, dropping the
 * trailing whitespace so that no diagnostic ends in a blank.  The buffer
 * grows as needed, so a line is never cut.  Returns 0 at the end of the file.
 */
static int read_source_line(void) {
  size_t len = 0;
  int c;

  if (!caret_line) {
    caret_line_size = COB_MINI_BUFF;
    caret_line = cobc_malloc(caret_line_size);
  }
  while ((c = fgetc(caret_fd)) != EOF && c != '\n') {
    if (len + 1 >= caret_line_size) {
      caret_line_size *= 2;
      caret_line = cobc_realloc(caret_line, caret_line_size);
    }
    caret_line[len++] = (char)c;
  }
  if (c == EOF && len == 0) {
    return 0;
  }
  while (len > 0 &&
         (caret_line[len - 1] == ' ' || caret_line[len - 1] == '\t' ||
          caret_line[len - 1] == '\r')) {
    len--;
  }
  caret_line[len] = 0;
  return 1;
}

/*
 * Display the source lines surrounding the location of a diagnostic,
 * marking the offending line with '>'.  Only used when
 * cb_diagnostics_show_caret is set.
 *
 * The source file is read directly, so the text shown is the original one,
 * before COPY ... REPLACING and friends have been applied.  There is no caret
 * for the offending column since only the line number is tracked.
 */
static void print_source_context(const int line) {
  const int line_start =
      line > CARET_CONTEXT_LINES ? line - CARET_CONTEXT_LINES : 1;
  const int line_end = line + CARET_CONTEXT_LINES;
  const int width = line_number_width(line_end);

  if (caret_file_line > line_start) {
    rewind(caret_fd);
    caret_file_line = 1;
  }

  while (caret_file_line <= line_end) {
    const int line_pos = caret_file_line;

    if (!read_source_line()) {
      /* no more source to display */
      break;
    }
    caret_file_line++;
    if (line_pos < line_start) {
      continue;
    }

    if (cb_diagnostics_show_line_numbers) {
      fprintf(stderr, "%*d %c", width, line_pos, line == line_pos ? '>' : '|');
    } else {
      fprintf(stderr, " %c", line == line_pos ? '>' : ' ');
    }
    /* an empty source line must not leave trailing whitespace behind */
    if (caret_line[0]) {
      fprintf(stderr, " %s", caret_line);
    }
    fputc('\n', stderr);
  }
}

/*
 * Print the source context of the diagnostic just written for file:line.
 * Consecutive diagnostics pointing at the same location share a single
 * context display.
 */
static void print_error_source_context(const char *file, const int line) {
  static char last_caret_file[COB_NORMAL_BUFF] = "";
  static int last_caret_line = 0;

  if (!cb_diagnostics_show_caret || !file || line <= 0) {
    return;
  }
  if (last_caret_line == line && !strcmp(last_caret_file, file)) {
    return;
  }

  if (!caret_fd || strcmp(caret_file, file)) {
    if (caret_fd) {
      fclose(caret_fd);
    }
    caret_fd = fopen(file, "r");
    if (!caret_fd) {
      caret_file[0] = 0;
      return;
    }
    snprintf(caret_file, sizeof(caret_file), "%s", file);
    caret_file_line = 1;
  }

  snprintf(last_caret_file, sizeof(last_caret_file), "%s", file);
  last_caret_line = line;
  print_source_context(line);
}

/*
 * Text in a diagnostic message that does not come from the COBOL source,
 * such as a path or a strerror () message, is in the encoding of the OS
 * or the locale.  cb_os_text () marks such an argument, so that the SARIF
 * output converts it as such; the marks are never written.  The result is
 * valid until cb_os_text () has been called CB_OS_TEXT_BUFFERS more times.
 */
#define CB_OS_TEXT_BUFFERS 4

const char *cb_os_text(const char *str) {
  static char buff[CB_OS_TEXT_BUFFERS][COB_SMALL_BUFF];
  static int next = 0;
  const int err = errno; /* an argument next to it may use errno */
  char *p = buff[next];

  next = (next + 1) % CB_OS_TEXT_BUFFERS;
  snprintf(p, COB_SMALL_BUFF, "%c%s%c", CB_OS_TEXT_BEGIN, str ? str : "",
           CB_OS_TEXT_END);
  errno = err;
  return p;
}

/* Copy of STR without the marks of cb_os_text () */
static void strip_os_text_marks(char *dst, const char *src, size_t size) {
  size_t n = 0;

  for (; *src && n + 1 < size; src++) {
    if (*src != CB_OS_TEXT_BEGIN && *src != CB_OS_TEXT_END) {
      dst[n++] = *src;
    }
  }
  dst[n] = 0;
}

/*
 * Paragraph (or section) the diagnostic is in, for the SARIF output:
 * name, and PROGRAM.SECTION.PARAGRAPH.  Returns 0 when neither is known.
 */
static int logical_location(char *name, size_t name_size, char *fqn,
                            size_t fqn_size) {
  char program[COB_MINI_BUFF] = "";
  char section[COB_MINI_BUFF] = "";
  char paragraph[COB_MINI_BUFF] = "";

  if (current_paragraph && strstr((const char *)(current_paragraph->name),
                                  "_SECTION__DEFAULT_PARAGRAPH") == NULL) {
    cb_get_jisword_buff((const char *)current_paragraph->name, paragraph,
                        sizeof(paragraph));
  }
  /* the parser names the section it opens itself "MAIN" (statements
     without a paragraph) or "MAIN SECTION" (paragraphs without a section);
     neither is written by the user */
  if (current_section &&
      strcmp((const char *)(current_section->name), "MAIN") &&
      strcmp((const char *)(current_section->name), "MAIN SECTION")) {
    cb_get_jisword_buff((const char *)current_section->name, section,
                        sizeof(section));
  }
  if (!paragraph[0] && !section[0]) {
    return 0;
  }
  /* the PROGRAM-ID as written in the source, not program_id, which is
     encoded for use as a Java class name */
  if (current_program && current_program->written_program_id) {
    cb_get_jisword_buff(current_program->written_program_id, program,
                        sizeof(program));
  }
  snprintf(name, name_size, "%s", paragraph[0] ? paragraph : section);
  snprintf(fqn, fqn_size, "%s%s%s%s%s", program, section[0] ? "." : "", section,
           paragraph[0] ? "." : "", paragraph);
  return 1;
}

static void print_error(enum cb_diag_id id, int related, int is_error,
                        char *file, int line, const char *prefix,
                        const char *fmt, va_list ap) {
  const int text = !cb_sarif_text_suppressed();
  int flag_too_many_names = 0;
  static struct cb_label *last_section = NULL;
  static struct cb_label *last_paragraph = NULL;
  int cnt = 0;
  const char *pfmt, *pstr;
  void *param;
  void *allname[max_names];
  void *p_bfree[max_names];

  file = file ? file : cb_source_file;
  line = line ? line : cb_source_line;

  if (!related) {
    current_diag_id = id;
  }
  current_diag_related = related;

  /* print the paragraph or section name */
  if (current_section != last_section || current_paragraph != last_paragraph) {
    char msgword[COB_MINI_BUFF];
    if (current_paragraph && strstr((const char *)(current_paragraph->name),
                                    "_SECTION__DEFAULT_PARAGRAPH") == NULL) {
      cb_get_jisword_buff((const char *)current_paragraph->name, msgword,
                          sizeof(msgword));
      if (text) {
        fprintf(stderr, _("%s: In paragraph '%s':\n"), file, msgword);
      }
    } else if (current_section &&
               strcmp((const char *)(current_section->name), "MAIN")) {
      cb_get_jisword_buff((const char *)current_section->name, msgword,
                          sizeof(msgword));
      if (text) {
        fprintf(stderr, _("%s: In section '%s':\n"), file, msgword);
      }
    }
    last_section = current_section;
    last_paragraph = current_paragraph;
  }

  /* print error */
  if (text) {
    fprintf(stderr, "%s:%d: %s", file, line, prefix);
  }
  if (!errmsgbuff) {
    errmsgbuff = cobc_malloc(COB_NORMAL_BUFF);
  }

  /* decode arguments */
  memset(p_bfree, 0, sizeof(p_bfree));
  pfmt = fmt;
  while ((pstr = strchr(pfmt, '%')) != NULL) {
    while (isalnum(*(pstr += 1)) != 0) {
      if (isalpha(*pstr) != 0) {
        param = va_arg(ap, void *);
        switch (*pstr) {
        case 's':
          allname[cnt] = p_bfree[cnt] = cb_get_jisword(param);
          cnt++;
          break;
        case 'c':
        case 'd':
        default:
          allname[cnt] = param;
          cnt++;
          break;
        }
      }
    }
    if (cnt > max_names) {
      flag_too_many_names = 1;
      break;
    }
    pfmt = pstr;
  }

  if (flag_too_many_names) {
    snprintf(errmsgbuff, COB_NORMAL_BUFF, "%s",
             _("Internal error: Too many params in message. output "
               "suppressed."));
    if (text) {
      fputs(_("Internal error: Too many params in message. output "
              "suppressed.\n"),
            stderr);
    }
  } else {
    /* error output */
    switch (cnt) {
    case 0:
      snprintf(errmsgbuff, COB_NORMAL_BUFF, fmt);
      break;
    case 1:
      snprintf(errmsgbuff, COB_NORMAL_BUFF, fmt, allname[0]);
      break;
    case 2:
      snprintf(errmsgbuff, COB_NORMAL_BUFF, fmt, allname[0], allname[1]);
      break;
    case 3:
      snprintf(errmsgbuff, COB_NORMAL_BUFF, fmt, allname[0], allname[1],
               allname[2]);
      break;
    case 4:
      snprintf(errmsgbuff, COB_NORMAL_BUFF, fmt, allname[0], allname[1],
               allname[2], allname[3]);
      break;
    case 5:
    default:
      /* upper limit of cnt should be checked above. */
      snprintf(errmsgbuff, COB_NORMAL_BUFF, fmt, allname[0], allname[1],
               allname[2], allname[3], allname[4]);
      break;
    }
    if (text) {
      char plain[COB_NORMAL_BUFF];

      strip_os_text_marks(plain, errmsgbuff, sizeof(plain));
      fprintf(stderr, "%s\n", plain);
    }
  }
  for (cnt = 0; cnt < max_names; cnt++) {
    if (p_bfree[cnt]) {
      free(p_bfree[cnt]);
    }
  }

  if (cb_sarif_collecting()) {
    if (related) {
      cb_sarif_add_related(file, line, errmsgbuff);
    } else {
      char name[COB_MINI_BUFF];
      char fqn[COB_SMALL_BUFF];
      const int known = logical_location(name, sizeof(name), fqn, sizeof(fqn));

      cb_sarif_add(id, is_error, file, line, errmsgbuff, known ? name : NULL,
                   known ? fqn : NULL);
    }
  }

  if (text) {
    print_error_source_context(file, line);
  }
}

char *check_filler_name(char *name) {
  if (!memcmp(name, "WORK$", 5)) {
    name = (char *)"FILLER";
  }
  return name;
}

/* Print a warning or an error at file:line (NULL and 0 for the current
   position of the scanner) and count it. */
static void print_diagnostic(enum cb_diag_id id, int related, char *file,
                             int line, int is_error, const char *fmt,
                             va_list ap) {
  print_error(id, related, is_error, file, line,
              is_error ? "Error: " : "Warning: ", fmt, ap);
  if (is_error) {
    errorcount++;
  } else {
    warningcount++;
  }
}

void cb_warning(const char *fmt, ...) {
  va_list ap;

  va_start(ap, fmt);
  print_diagnostic(CB_DIAG_NONE, 0, NULL, 0, 0, fmt, ap);
  va_end(ap);
}

void cb_error(const char *fmt, ...) {
  va_list ap;

  va_start(ap, fmt);
  print_diagnostic(CB_DIAG_NONE, 0, NULL, 0, 1, fmt, ap);
  va_end(ap);
}

void cb_warning_x(cb_tree x, const char *fmt, ...) {
  va_list ap;

  va_start(ap, fmt);
  print_diagnostic(CB_DIAG_NONE, 0, (char *)(x->source_file), x->source_line, 0,
                   fmt, ap);
  va_end(ap);
}

void cb_error_x(cb_tree x, const char *fmt, ...) {
  va_list ap;

  va_start(ap, fmt);
  print_diagnostic(CB_DIAG_NONE, 0, (char *)(x->source_file), x->source_line, 1,
                   fmt, ap);
  va_end(ap);
}

void cb_warning_id(enum cb_diag_id id, const char *fmt, ...) {
  va_list ap;

  va_start(ap, fmt);
  print_diagnostic(id, 0, NULL, 0, 0, fmt, ap);
  va_end(ap);
}

void cb_error_id(enum cb_diag_id id, const char *fmt, ...) {
  va_list ap;

  va_start(ap, fmt);
  print_diagnostic(id, 0, NULL, 0, 1, fmt, ap);
  va_end(ap);
}

void cb_warning_x_id(enum cb_diag_id id, cb_tree x, const char *fmt, ...) {
  va_list ap;

  va_start(ap, fmt);
  print_diagnostic(id, 0, (char *)(x->source_file), x->source_line, 0, fmt, ap);
  va_end(ap);
}

void cb_error_x_id(enum cb_diag_id id, cb_tree x, const char *fmt, ...) {
  va_list ap;

  va_start(ap, fmt);
  print_diagnostic(id, 0, (char *)(x->source_file), x->source_line, 1, fmt, ap);
  va_end(ap);
}

/* A line that completes the diagnostic printed just before it */
void cb_warning_related(const char *fmt, ...) {
  va_list ap;

  va_start(ap, fmt);
  print_diagnostic(CB_DIAG_NONE, 1, NULL, 0, 0, fmt, ap);
  va_end(ap);
}

void cb_error_related(const char *fmt, ...) {
  va_list ap;

  va_start(ap, fmt);
  print_diagnostic(CB_DIAG_NONE, 1, NULL, 0, 1, fmt, ap);
  va_end(ap);
}

void cb_warning_x_related(cb_tree x, const char *fmt, ...) {
  va_list ap;

  va_start(ap, fmt);
  print_diagnostic(CB_DIAG_NONE, 1, (char *)(x->source_file), x->source_line, 0,
                   fmt, ap);
  va_end(ap);
}

void cb_error_x_related(cb_tree x, const char *fmt, ...) {
  va_list ap;

  va_start(ap, fmt);
  print_diagnostic(CB_DIAG_NONE, 1, (char *)(x->source_file), x->source_line, 1,
                   fmt, ap);
  va_end(ap);
}

/*
 * Messages written without the "file:line: Error:" form: command-line and
 * configuration errors, internal errors and resource failures.  The text
 * is written to stderr exactly as given, and nothing is counted.  After
 * cb_sarif_start (), the SARIF output gets the same text.
 */
static void print_plain_text(enum cb_diag_id id, int related, int is_error,
                             const char *str) {
  if (!cb_sarif_text_suppressed()) {
    fputs(str, stderr);
  }
  cb_sarif_add_plain(id, related, is_error, str);
}

static void print_plain(enum cb_diag_id id, int related, int is_error,
                        const char *fmt, va_list ap) {
  char buff[COB_MEDIUM_BUFF];
  char *str = buff;
  va_list ap2;
  int len;

  if (!related) {
    current_diag_id = id;
  }
  current_diag_related = related;
  if (!cb_sarif_collecting()) {
    vfprintf(stderr, fmt, ap);
    return;
  }
  va_copy(ap2, ap);
  len = vsnprintf(buff, sizeof(buff), fmt, ap);
  if (len >= (int)sizeof(buff)) {
    str = malloc((size_t)len + 1);
    if (str) {
      vsnprintf(str, (size_t)len + 1, fmt, ap2);
    } else {
      str = buff;
    }
  }
  va_end(ap2);
  print_plain_text(id, related, is_error, str);
  if (str != buff) {
    free(str);
  }
}

static int default_is_error(enum cb_diag_id id) {
  return cb_diag_table[id].level == CB_DIAG_LEVEL_ERROR;
}

void cb_diag_print(enum cb_diag_id id, const char *fmt, ...) {
  va_list ap;

  va_start(ap, fmt);
  print_plain(id, 0, default_is_error(id), fmt, ap);
  va_end(ap);
}

/* For a condition whose ID is an error by default, reported as a warning */
void cb_diag_print_warning(enum cb_diag_id id, const char *fmt, ...) {
  va_list ap;

  va_start(ap, fmt);
  print_plain(id, 0, 0, fmt, ap);
  va_end(ap);
}

void cb_diag_print_related(const char *fmt, ...) {
  va_list ap;

  va_start(ap, fmt);
  print_plain(CB_DIAG_NONE, 1, 0, fmt, ap);
  va_end(ap);
}

void cb_diag_puts(enum cb_diag_id id, const char *str) {
  current_diag_id = id;
  current_diag_related = 0;
  if (!cb_sarif_collecting()) {
    fputs(str, stderr);
    return;
  }
  print_plain_text(id, 0, default_is_error(id), str);
}

/* perror () with an ID; the text is the one perror () writes */
static void print_perror(enum cb_diag_id id, int related, const char *str) {
  const int err = errno;
  char buff[COB_MEDIUM_BUFF];

  if (!cb_sarif_collecting()) {
    perror(str);
    return;
  }
  if (str && *str) {
    snprintf(buff, sizeof(buff), "%s: %s\n", str, strerror(err));
  } else {
    snprintf(buff, sizeof(buff), "%s\n", strerror(err));
  }
  print_plain_text(id, related, related ? 0 : default_is_error(id), buff);
}

void cb_diag_perror(enum cb_diag_id id, const char *str) {
  current_diag_id = id;
  current_diag_related = 0;
  print_perror(id, 0, str);
}

void cb_diag_perror_related(const char *str) {
  current_diag_related = 1;
  print_perror(CB_DIAG_NONE, 1, str);
}

/* flex exits with this status after a fatal error (YY_EXIT_FAILURE) */
#define SCANNER_EXIT_FAILURE 2

void cb_scanner_fatal_error(const char *msg) {
  cb_diag_print(CB_DIAG_INTERNAL_COMPILER_ERROR, "%s\n", msg);
  cb_sarif_finish(SCANNER_EXIT_FAILURE);
  exit(SCANNER_EXIT_FAILURE);
}

int cb_verify(const enum cb_support tag, const char *feature) {
  switch (tag) {
  case CB_OK:
    return 1;
  case CB_WARNING:
    return 1;
  case CB_ARCHAIC:
    if (cb_warn_archaic) {
      cb_warning_id(CB_DIAG_ARCHAIC_FEATURE, _("%s is archaic in %s"), feature,
                    cb_config_name);
    }
    return 1;
  case CB_OBSOLETE:
    if (cb_warn_obsolete) {
      cb_warning_id(CB_DIAG_OBSOLETE_FEATURE, _("%s is obsolete in %s"),
                    feature, cb_config_name);
    }
    return 1;
  case CB_SKIP:
    return 0;
  case CB_IGNORE:
    cb_warning_id(CB_DIAG_IGNORED_FEATURE, _("%s ignored"), feature);
    return 0;
  case CB_ERROR:
    return 0;
  case CB_UNCONFORMABLE:
    cb_error_id(CB_DIAG_UNCONFORMABLE_FEATURE, _("%s does not conform to %s"),
                feature, cb_config_name);
    return 0;
  }
  return 0;
}

void redefinition_error(cb_tree x) {
  struct cb_word *w;

  w = CB_REFERENCE(x)->word;
  cb_error_x_id(CB_DIAG_REDEFINITION, x, _("Redefinition of '%s'"), w->name);
  cb_error_x_related(CB_VALUE(w->items), _("'%s' previously defined here"),
                     w->name);
}

void redefinition_warning(cb_tree x, cb_tree y) {
  struct cb_word *w;

  w = CB_REFERENCE(x)->word;
  cb_warning_x_id(CB_DIAG_DATA_REDEFINITION, x, _("Redefinition of '%s'"),
                  w->name);
  if (y) {
    cb_warning_x_related(y, _("'%s' previously defined here"), w->name);
  } else {
    cb_warning_x_related(CB_VALUE(w->items), _("'%s' previously defined here"),
                         w->name);
  }
}

#define jisword_cat(w, buf, len)                                               \
  {                                                                            \
    size_t n = strnlen((buf), (len));                                          \
    cb_get_jisword_buff((w), &((buf)[n]), (len) + 1 - n);                      \
  }

#define jisword_quote(w, buf, len)                                             \
  {                                                                            \
    strncpy((buf), "'", (len));                                                \
    cb_get_jisword_buff((w), &((buf)[1]), (len));                              \
    strncat((buf), "'", (len));                                                \
  }

void undefined_error(cb_tree x) {
  struct cb_reference *r;
  cb_tree c;

  if (!errnamebuff) {
    errnamebuff = cobc_malloc(COB_NORMAL_BUFF);
  }
  r = CB_REFERENCE(x);
  jisword_quote(CB_NAME(x), errnamebuff, COB_NORMAL_MAX);
  for (c = r->chain; c; c = CB_REFERENCE(c)->chain) {
    strncat(errnamebuff, " in '", COB_NORMAL_MAX);
    jisword_cat(CB_NAME(c), errnamebuff, COB_NORMAL_MAX);
    strncat(errnamebuff, "'", COB_NORMAL_MAX);
  }
  cb_error_x_id(CB_DIAG_UNDEFINED_NAME, x, _("%s undefined"), errnamebuff);
}

void ambiguous_error(cb_tree x) {
  struct cb_word *w;
  struct cb_field *p;

  w = CB_REFERENCE(x)->word;
  if (w->error == 0) {
    cb_tree l;
    if (!errnamebuff) {
      errnamebuff = cobc_malloc(COB_NORMAL_BUFF);
    }
    /* display error on the first time */
    jisword_quote(CB_NAME(x), errnamebuff, COB_NORMAL_MAX);
    for (l = CB_REFERENCE(x)->chain; l; l = CB_REFERENCE(l)->chain) {
      strncat(errnamebuff, " in '", COB_NORMAL_MAX);
      jisword_cat(CB_NAME(l), errnamebuff, COB_NORMAL_MAX);
      strncat(errnamebuff, "'", COB_NORMAL_MAX);
    }
    cb_error_x_id(CB_DIAG_AMBIGUOUS_NAME, x,
                  _("%s ambiguous; need qualification"), errnamebuff);
    w->error = 1;

    /* display all fields with the same name */
    struct cb_label *l2;
    for (l = w->items; l; l = CB_CHAIN(l)) {
      cb_tree y = CB_VALUE(l);
      jisword_quote(w->name, errnamebuff, COB_NORMAL_MAX);
      switch (CB_TREE_TAG(y)) {
      case CB_TAG_FIELD:
        for (p = CB_FIELD(y)->parent; p; p = p->parent) {
          strncat(errnamebuff, " in '", COB_NORMAL_MAX);
          jisword_cat(check_filler_name((char *)p->name), errnamebuff,
                      COB_NORMAL_MAX);
          strncat(errnamebuff, "'", COB_NORMAL_MAX);
        }
        break;
      case CB_TAG_LABEL:
        l2 = CB_LABEL(y);
        if (l2->section) {
          strncat(errnamebuff, " in '", COB_NORMAL_MAX);
          jisword_cat((const char *)(l2->section->name), errnamebuff,
                      COB_NORMAL_MAX);
          strncat(errnamebuff, "'", COB_NORMAL_MAX);
        }
        break;
      default:
        break;
      }
      strcat(errnamebuff, _(" defined here"));
      cb_error_x_related(y, errnamebuff);
    }
  }
}

void group_error(cb_tree x, const char *clause) {
  cb_error_x_id(CB_DIAG_GROUP_ITEM_CLAUSE, x,
                _("Group item '%s' cannot have %s clause"),
                check_filler_name(cb_name(x)), clause);
}

void level_redundant_error(cb_tree x, const char *clause) {
  cb_error_x_id(CB_DIAG_LEVEL_CLAUSE_NOT_ALLOWED, x,
                _("Level %02d item '%s' cannot have %s clause"),
                cb_field(x)->level, check_filler_name(cb_name(x)), clause);
}

void level_require_error(cb_tree x, const char *clause) {
  cb_error_x_id(CB_DIAG_LEVEL_CLAUSE_REQUIRED, x,
                _("Level %02d item '%s' requires %s clause"),
                cb_field(x)->level, check_filler_name(cb_name(x)), clause);
}

void level_except_error(cb_tree x, const char *clause) {
  cb_error_x_id(CB_DIAG_LEVEL_CLAUSE_ONLY, x,
                _("Level %02d item '%s' cannot have other than %s clause"),
                cb_field(x)->level, check_filler_name(cb_name(x)), clause);
}
