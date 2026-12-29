/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 27 "parser.y"

#include "config.h"

#include <stdlib.h>
#include <string.h>

#include "cobj.h"
#include "tree.h"

#define yyerror(...)		cb_error_id (CB_DIAG_SYNTAX_ERROR, __VA_ARGS__)
#define YYDEBUG			1
#define YYERROR_VERBOSE		1

#define PENDING(x)		cb_warning_id (CB_DIAG_UNSUPPORTED_FEATURE, _("'%s' not implemented"), x)

#define emit_statement(x) \
  current_program->exec_list = cb_cons (x, current_program->exec_list)

#define push_expr(type, node) \
  current_expr = cb_build_list (cb_int (type), node, current_expr)

#define TERM_NONE		0
#define TERM_ACCEPT		1
#define TERM_ADD		2
#define TERM_CALL		3
#define TERM_COMPUTE		4
#define TERM_DELETE		5
#define TERM_DISPLAY		6
#define TERM_DIVIDE		7
#define TERM_EVALUATE		8
#define TERM_IF			9
#define TERM_MULTIPLY		10
#define TERM_PERFORM		11
#define TERM_READ		12
#define TERM_RECEIVE		13
#define TERM_RETURN		14
#define TERM_REWRITE		15
#define TERM_SEARCH		16
#define TERM_START		17
#define TERM_STRING		18
#define TERM_SUBTRACT		19
#define TERM_UNSTRING		20
#define TERM_WRITE		21
#define TERM_MAX		22

/* Global variables */

struct cb_program		*current_program = NULL;
struct cb_statement		*current_statement = NULL;
struct cb_label			*current_section = NULL;
struct cb_label			*current_paragraph = NULL;
size_t				functions_are_all = 0;
int				non_const_word = 0;

/* Local variables */

static struct cb_statement	*main_statement;

static cb_tree			current_expr;
static struct cb_field		*current_field;
static struct cb_field		*description_field;
static struct cb_file		*current_file;
static struct cb_key_component	*key_component_list;
static enum cb_storage		current_storage;

static size_t			check_unreached = 0;
static int			call_mode;
static int			size_mode;

static cb_tree			perform_stack = NULL;
static cb_tree			qualifier = NULL;

static cb_tree			fgc;
static cb_tree			bgc;
static cb_tree			scroll;
static cb_tree			save_tree_1;
static cb_tree			save_tree_2;
static cb_tree			dummy_tree;
static size_t			in_declaratives = 0;
static size_t			current_linage = 0;
static size_t			prog_end = 0;
static size_t			use_global_ind = 0;
static size_t			samearea = 1;
static size_t			organized_seen = 0;
static size_t			inspect_keyword = 0;
static int			next_label_id = 0;
static int			esql_sqlca_injected = 0;
static int			eval_level = 0;
static int			eval_inc = 0;
static int			eval_inc2 = 0;
static int			depth = 0;
static int			dispattrs = 0;
static struct cb_file		*linage_file;
static cb_tree			next_label_list = NULL;
static char			*stack_progid[32];
static int			term_array[TERM_MAX];
static int			eval_check[64][64];

/* Static functions */

static void
BEGIN_STATEMENT (const char *name, const size_t term)
{
	if (cb_warn_unreachable && check_unreached) {
		cb_warning_id (CB_DIAG_UNREACHABLE_STATEMENT, _("Unreachable statement '%s'"), (char *)name);
	}
	current_statement = cb_build_statement ((char *)name);
	CB_TREE (current_statement)->source_file = (unsigned char *)cb_source_file;
	CB_TREE (current_statement)->source_line = cb_source_line;
	emit_statement (CB_TREE (current_statement));
	if (term) {
		term_array[term]++;
	}
	main_statement = current_statement;
}

static void
BEGIN_IMPLICIT_STATEMENT (cb_tree node)
{
	current_statement = cb_build_statement (NULL);
	CB_TREE (current_statement)->source_file = CB_TREE (node)->source_file;
	CB_TREE (current_statement)->source_line = CB_TREE (node)->source_line;
	main_statement->body = cb_list_add (main_statement->body,
					    CB_TREE (current_statement));
}

static void
emit_entry (const char *name, const int encode, cb_tree using_list)
{
	cb_tree		l;
	cb_tree		label;
	cb_tree		x;
	struct cb_field	*f;
	int		parmnum;
	char		buff[256];

	sprintf (buff, "E$%s", name);
	label = cb_build_label (cb_build_reference (buff), NULL);
	if (encode) {
		CB_LABEL (label)->name = (unsigned char *)(cb_encode_program_id (name));
		CB_LABEL (label)->orig_name = (unsigned char *)name;
	} else {
		CB_LABEL (label)->name = (unsigned char *)name;
		CB_LABEL (label)->orig_name = (unsigned char *)current_program->orig_source_name;
	}
	CB_LABEL (label)->need_begin = 1;
	CB_LABEL (label)->is_entry = 1;
	emit_statement (label);

	parmnum = 1;
	for (l = using_list; l; l = CB_CHAIN (l)) {
		x = CB_VALUE (l);
		if (x != cb_error_node && cb_ref (x) != cb_error_node) {
			f = CB_FIELD (cb_ref (x));
			if (f->level != 01 && f->level != 77) {
				cb_error_x_id (CB_DIAG_INVALID_USING_PARAMETER, x, _("'%s' not level 01 or 77"), cb_name (x));
			}
			if (!current_program->flag_chained) {
				if (f->storage != CB_STORAGE_LINKAGE) {
					cb_error_x_id (CB_DIAG_INVALID_USING_PARAMETER, x, _("'%s' is not in LINKAGE SECTION"), cb_name (x));
				}
				if (f->flag_item_based || f->flag_external) {
					cb_error_x_id (CB_DIAG_INVALID_USING_PARAMETER, x, _("'%s' can not be BASED/EXTERNAL"), cb_name (x));
				}
				f->flag_is_pdiv_parm = 1;
			} else {
				if (f->storage != CB_STORAGE_WORKING) {
					cb_error_x_id (CB_DIAG_INVALID_USING_PARAMETER, x, _("'%s' is not in WORKING-STORAGE SECTION"), cb_name (x));
				}
				f->flag_chained = 1;
				f->param_num = parmnum;
				parmnum++;
			}
			if (f->redefines) {
				cb_error_x_id (CB_DIAG_INVALID_USING_PARAMETER, x, _("'%s' REDEFINES field not allowed here"), cb_name (x));
			}
		}
	}

	/* Check dangling LINKAGE items */
	if (cb_warn_linkage) {
		for (f = current_program->linkage_storage; f; f = f->sister) {
			for (l = using_list; l; l = CB_CHAIN (l)) {
				x = CB_VALUE (l);
				if (x != cb_error_node && cb_ref (x) != cb_error_node) {
					if (f == CB_FIELD (cb_ref (x))) {
						break;
					}
				}
			}
			if (!l && !f->redefines) {
				cb_warning_id (CB_DIAG_LINKAGE_NOT_PARAMETER, _("LINKAGE item '%s' is not a PROCEDURE USING parameter"), f->name);
			}
		}
	}

	for (l = current_program->entry_list; l; l = CB_CHAIN (l)) {
		if (strcmp ((const char *)name, (const char *)(CB_LABEL(CB_PURPOSE(l))->name)) == 0) {
			cb_error_x_id (CB_DIAG_INVALID_ENTRY, CB_TREE (current_statement), _("ENTRY '%s' duplicated"), name);
		}
	}

	current_program->entry_list = cb_list_append (current_program->entry_list,
							cb_build_pair (label, using_list));
}

static void
terminator_warning (const size_t termid)
{
	check_unreached = 0;
	if (cb_warn_terminator && term_array[termid]) {
		cb_warning_x_id (CB_DIAG_IMPLICIT_SCOPE_TERMINATION, CB_TREE (current_statement),
			_("%s statement not terminated by END-%s"),
			current_statement->name, current_statement->name);
	}
	if (term_array[termid]) {
		term_array[termid]--;
	}
}

static void
terminator_error (void)
{
	check_unreached = 0;
	cb_error_x_id (CB_DIAG_STATEMENT_NOT_TERMINATED, CB_TREE (current_statement),
			_("%s statement not terminated by END-%s"),
			current_statement->name, current_statement->name);
}

static void
terminator_clear (const size_t termid)
{
	check_unreached = 0;
	if (term_array[termid]) {
		term_array[termid]--;
	}
}

static int
literal_value (cb_tree x)
{
	if (x == cb_space) {
		return ' ';
	} else if (x == cb_zero) {
		return '0';
	} else if (x == cb_quote) {
		return '"';
	} else if (x == cb_null) {
		return 0;
	} else if (CB_TREE_CLASS (x) == CB_CLASS_NUMERIC) {
		return cb_get_int (x);
	} else {
		return CB_LITERAL (x)->data[0];
	}
}

static void
setup_use_file (struct cb_file *fileptr)
{
	struct cb_file	*newptr;

	if (fileptr->organization == COB_ORG_SORT) {
		cb_error_id (CB_DIAG_INVALID_FOR_FILE_TYPE, _("USE statement invalid for SORT file"));
	}
	if (fileptr->global) {
		newptr = cobc_malloc (sizeof(struct cb_file));
		*newptr = *fileptr;
		newptr->handler = current_section;
		newptr->handler_prog = current_program;
		if (!use_global_ind) {
			current_program->local_file_list =
				cb_list_add (current_program->local_file_list,
					     CB_TREE (newptr));
		} else {
			current_program->global_file_list =
				cb_list_add (current_program->global_file_list,
					     CB_TREE (newptr));
		}
	} else {
		fileptr->handler = current_section;
	}
}


#line 356 "parser.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_ACCEPT = 3,                     /* ACCEPT  */
  YYSYMBOL_ACCESS = 4,                     /* ACCESS  */
  YYSYMBOL_ADD = 5,                        /* ADD  */
  YYSYMBOL_ADDRESS = 6,                    /* ADDRESS  */
  YYSYMBOL_ADVANCING = 7,                  /* ADVANCING  */
  YYSYMBOL_AFTER = 8,                      /* AFTER  */
  YYSYMBOL_ALL = 9,                        /* ALL  */
  YYSYMBOL_ALLOCATE = 10,                  /* ALLOCATE  */
  YYSYMBOL_ALPHABET = 11,                  /* ALPHABET  */
  YYSYMBOL_ALPHABETIC = 12,                /* ALPHABETIC  */
  YYSYMBOL_ALPHABETIC_LOWER = 13,          /* "ALPHABETIC-LOWER"  */
  YYSYMBOL_ALPHABETIC_UPPER = 14,          /* "ALPHABETIC-UPPER"  */
  YYSYMBOL_ALPHANUMERIC = 15,              /* ALPHANUMERIC  */
  YYSYMBOL_ALPHANUMERIC_EDITED = 16,       /* "ALPHANUMERIC-EDITED"  */
  YYSYMBOL_ALSO = 17,                      /* ALSO  */
  YYSYMBOL_ALTER = 18,                     /* ALTER  */
  YYSYMBOL_ALTERNATE = 19,                 /* ALTERNATE  */
  YYSYMBOL_AND = 20,                       /* AND  */
  YYSYMBOL_ANY = 21,                       /* ANY  */
  YYSYMBOL_APPLY = 22,                     /* APPLY  */
  YYSYMBOL_ARE = 23,                       /* ARE  */
  YYSYMBOL_AREA = 24,                      /* AREA  */
  YYSYMBOL_ARGUMENT_NUMBER = 25,           /* "ARGUMENT-NUMBER"  */
  YYSYMBOL_ARGUMENT_VALUE = 26,            /* "ARGUMENT-VALUE"  */
  YYSYMBOL_AS = 27,                        /* AS  */
  YYSYMBOL_ASCENDING = 28,                 /* ASCENDING  */
  YYSYMBOL_ASSIGN = 29,                    /* ASSIGN  */
  YYSYMBOL_AT = 30,                        /* AT  */
  YYSYMBOL_AUTO = 31,                      /* AUTO  */
  YYSYMBOL_AUTOMATIC = 32,                 /* AUTOMATIC  */
  YYSYMBOL_BACKGROUND_COLOR = 33,          /* "BACKGROUND-COLOR"  */
  YYSYMBOL_BASED = 34,                     /* BASED  */
  YYSYMBOL_BEFORE = 35,                    /* BEFORE  */
  YYSYMBOL_BELL = 36,                      /* BELL  */
  YYSYMBOL_BINARY = 37,                    /* BINARY  */
  YYSYMBOL_BINARY_C_LONG = 38,             /* "BINARY-C-LONG"  */
  YYSYMBOL_BINARY_CHAR = 39,               /* "BINARY-CHAR"  */
  YYSYMBOL_BINARY_DOUBLE = 40,             /* "BINARY-DOUBLE"  */
  YYSYMBOL_BINARY_LONG = 41,               /* "BINARY-LONG"  */
  YYSYMBOL_BINARY_SHORT = 42,              /* "BINARY-SHORT"  */
  YYSYMBOL_BLANK = 43,                     /* BLANK  */
  YYSYMBOL_BLANK_LINE = 44,                /* "BLANK-LINE"  */
  YYSYMBOL_BLANK_SCREEN = 45,              /* "BLANK-SCREEN"  */
  YYSYMBOL_BLINK = 46,                     /* BLINK  */
  YYSYMBOL_BLOCK = 47,                     /* BLOCK  */
  YYSYMBOL_BOTTOM = 48,                    /* BOTTOM  */
  YYSYMBOL_BY = 49,                        /* BY  */
  YYSYMBOL_BYTE_LENGTH = 50,               /* "BYTE-LENGTH"  */
  YYSYMBOL_CALL = 51,                      /* CALL  */
  YYSYMBOL_CANCEL = 52,                    /* CANCEL  */
  YYSYMBOL_CH = 53,                        /* CH  */
  YYSYMBOL_CHAINING = 54,                  /* CHAINING  */
  YYSYMBOL_CHARACTER = 55,                 /* CHARACTER  */
  YYSYMBOL_CHARACTERS = 56,                /* CHARACTERS  */
  YYSYMBOL_CLASS = 57,                     /* CLASS  */
  YYSYMBOL_CLASS_NAME = 58,                /* CLASS_NAME  */
  YYSYMBOL_CLOSE = 59,                     /* CLOSE  */
  YYSYMBOL_CLOSE_NOFEED = 60,              /* "CLOSE-NOFEED"  */
  YYSYMBOL_CODE = 61,                      /* CODE  */
  YYSYMBOL_CODE_SET = 62,                  /* "CODE-SET"  */
  YYSYMBOL_COLLATING = 63,                 /* COLLATING  */
  YYSYMBOL_COL = 64,                       /* COL  */
  YYSYMBOL_COLS = 65,                      /* COLS  */
  YYSYMBOL_COLUMN = 66,                    /* COLUMN  */
  YYSYMBOL_COLUMNS = 67,                   /* COLUMNS  */
  YYSYMBOL_COMMA = 68,                     /* COMMA  */
  YYSYMBOL_COMMAND_LINE = 69,              /* "COMMAND-LINE"  */
  YYSYMBOL_COMMA_DELIM = 70,               /* "comma delimiter"  */
  YYSYMBOL_COMMIT = 71,                    /* COMMIT  */
  YYSYMBOL_COMMITMENT_CONTROL = 72,        /* "COMMITMENT-CONTROL"  */
  YYSYMBOL_COMMON = 73,                    /* COMMON  */
  YYSYMBOL_COMP = 74,                      /* COMP  */
  YYSYMBOL_COMPUTE = 75,                   /* COMPUTE  */
  YYSYMBOL_COMP_1 = 76,                    /* "COMP-1"  */
  YYSYMBOL_COMP_2 = 77,                    /* "COMP-2"  */
  YYSYMBOL_COMP_3 = 78,                    /* "COMP-3"  */
  YYSYMBOL_COMP_4 = 79,                    /* "COMP-4"  */
  YYSYMBOL_COMP_5 = 80,                    /* "COMP-5"  */
  YYSYMBOL_COMP_X = 81,                    /* "COMP-X"  */
  YYSYMBOL_CONCATENATE_FUNC = 82,          /* "FUNCTION CONCATENATE"  */
  YYSYMBOL_CONFIGURATION = 83,             /* CONFIGURATION  */
  YYSYMBOL_CONSTANT = 84,                  /* CONSTANT  */
  YYSYMBOL_CONTAINS = 85,                  /* CONTAINS  */
  YYSYMBOL_CONTENT = 86,                   /* CONTENT  */
  YYSYMBOL_CONTINUE = 87,                  /* CONTINUE  */
  YYSYMBOL_CONTROL = 88,                   /* CONTROL  */
  YYSYMBOL_CONTROLS = 89,                  /* CONTROLS  */
  YYSYMBOL_CONTROL_FOOTING = 90,           /* "CONTROL FOOTING"  */
  YYSYMBOL_CONTROL_HEADING = 91,           /* "CONTROL HEADING"  */
  YYSYMBOL_CONVERTING = 92,                /* CONVERTING  */
  YYSYMBOL_CORE_INDEX = 93,                /* "CORE-INDEX"  */
  YYSYMBOL_CORRESPONDING = 94,             /* CORRESPONDING  */
  YYSYMBOL_COUNT = 95,                     /* COUNT  */
  YYSYMBOL_CRT = 96,                       /* CRT  */
  YYSYMBOL_CURRENCY = 97,                  /* CURRENCY  */
  YYSYMBOL_CURRENT_DATE_FUNC = 98,         /* "FUNCTION CURRENT-DATE"  */
  YYSYMBOL_CURSOR = 99,                    /* CURSOR  */
  YYSYMBOL_CYCLE = 100,                    /* CYCLE  */
  YYSYMBOL_CYL_OVERFLOW = 101,             /* "CYL-OVERFLOW"  */
  YYSYMBOL_DATA = 102,                     /* DATA  */
  YYSYMBOL_DATE = 103,                     /* DATE  */
  YYSYMBOL_DAY = 104,                      /* DAY  */
  YYSYMBOL_DAY_OF_WEEK = 105,              /* "DAY-OF-WEEK"  */
  YYSYMBOL_DE = 106,                       /* DE  */
  YYSYMBOL_DEBUGGING = 107,                /* DEBUGGING  */
  YYSYMBOL_DECIMAL_POINT = 108,            /* "DECIMAL-POINT"  */
  YYSYMBOL_DECLARATIVES = 109,             /* DECLARATIVES  */
  YYSYMBOL_DEFAULT = 110,                  /* DEFAULT  */
  YYSYMBOL_DELETE = 111,                   /* DELETE  */
  YYSYMBOL_DELIMITED = 112,                /* DELIMITED  */
  YYSYMBOL_DELIMITER = 113,                /* DELIMITER  */
  YYSYMBOL_DEPENDING = 114,                /* DEPENDING  */
  YYSYMBOL_DESCENDING = 115,               /* DESCENDING  */
  YYSYMBOL_DETAIL = 116,                   /* DETAIL  */
  YYSYMBOL_DISK = 117,                     /* DISK  */
  YYSYMBOL_DISPLAY = 118,                  /* DISPLAY  */
  YYSYMBOL_DIVIDE = 119,                   /* DIVIDE  */
  YYSYMBOL_DIVISION = 120,                 /* DIVISION  */
  YYSYMBOL_DOWN = 121,                     /* DOWN  */
  YYSYMBOL_DUPLICATES = 122,               /* DUPLICATES  */
  YYSYMBOL_DYNAMIC = 123,                  /* DYNAMIC  */
  YYSYMBOL_EBCDIC = 124,                   /* EBCDIC  */
  YYSYMBOL_ELSE = 125,                     /* ELSE  */
  YYSYMBOL_END = 126,                      /* END  */
  YYSYMBOL_END_ACCEPT = 127,               /* "END-ACCEPT"  */
  YYSYMBOL_END_ADD = 128,                  /* "END-ADD"  */
  YYSYMBOL_END_CALL = 129,                 /* "END-CALL"  */
  YYSYMBOL_END_COMPUTE = 130,              /* "END-COMPUTE"  */
  YYSYMBOL_END_DELETE = 131,               /* "END-DELETE"  */
  YYSYMBOL_END_DISPLAY = 132,              /* "END-DISPLAY"  */
  YYSYMBOL_END_DIVIDE = 133,               /* "END-DIVIDE"  */
  YYSYMBOL_END_EVALUATE = 134,             /* "END-EVALUATE"  */
  YYSYMBOL_END_FUNCTION = 135,             /* "END FUNCTION"  */
  YYSYMBOL_END_IF = 136,                   /* "END-IF"  */
  YYSYMBOL_END_MULTIPLY = 137,             /* "END-MULTIPLY"  */
  YYSYMBOL_END_PERFORM = 138,              /* "END-PERFORM"  */
  YYSYMBOL_END_PROGRAM = 139,              /* "END PROGRAM"  */
  YYSYMBOL_END_READ = 140,                 /* "END-READ"  */
  YYSYMBOL_END_RETURN = 141,               /* "END-RETURN"  */
  YYSYMBOL_END_REWRITE = 142,              /* "END-REWRITE"  */
  YYSYMBOL_END_SEARCH = 143,               /* "END-SEARCH"  */
  YYSYMBOL_END_START = 144,                /* "END-START"  */
  YYSYMBOL_END_STRING = 145,               /* "END-STRING"  */
  YYSYMBOL_END_SUBTRACT = 146,             /* "END-SUBTRACT"  */
  YYSYMBOL_END_UNSTRING = 147,             /* "END-UNSTRING"  */
  YYSYMBOL_END_WRITE = 148,                /* "END-WRITE"  */
  YYSYMBOL_ENTRY = 149,                    /* ENTRY  */
  YYSYMBOL_ENVIRONMENT = 150,              /* ENVIRONMENT  */
  YYSYMBOL_ENVIRONMENT_NAME = 151,         /* "ENVIRONMENT-NAME"  */
  YYSYMBOL_ENVIRONMENT_VALUE = 152,        /* "ENVIRONMENT-VALUE"  */
  YYSYMBOL_EOL = 153,                      /* EOL  */
  YYSYMBOL_EOP = 154,                      /* EOP  */
  YYSYMBOL_EOS = 155,                      /* EOS  */
  YYSYMBOL_EQUAL = 156,                    /* EQUAL  */
  YYSYMBOL_EQUALS = 157,                   /* EQUALS  */
  YYSYMBOL_ERASE = 158,                    /* ERASE  */
  YYSYMBOL_ERROR = 159,                    /* ERROR  */
  YYSYMBOL_ESCAPE = 160,                   /* ESCAPE  */
  YYSYMBOL_EVALUATE = 161,                 /* EVALUATE  */
  YYSYMBOL_EVENT_STATUS = 162,             /* "EVENT-STATUS"  */
  YYSYMBOL_EXCEPTION = 163,                /* EXCEPTION  */
  YYSYMBOL_EXCLUSIVE = 164,                /* EXCLUSIVE  */
  YYSYMBOL_EXIT = 165,                     /* EXIT  */
  YYSYMBOL_EXTEND = 166,                   /* EXTEND  */
  YYSYMBOL_EXTERNAL = 167,                 /* EXTERNAL  */
  YYSYMBOL_FD = 168,                       /* FD  */
  YYSYMBOL_FILE_CONTROL = 169,             /* "FILE-CONTROL"  */
  YYSYMBOL_FILE_ID = 170,                  /* "FILE-ID"  */
  YYSYMBOL_FILLER = 171,                   /* FILLER  */
  YYSYMBOL_FINAL = 172,                    /* FINAL  */
  YYSYMBOL_FIRST = 173,                    /* FIRST  */
  YYSYMBOL_FOOTING = 174,                  /* FOOTING  */
  YYSYMBOL_FOR = 175,                      /* FOR  */
  YYSYMBOL_FOREGROUND_COLOR = 176,         /* "FOREGROUND-COLOR"  */
  YYSYMBOL_FOREVER = 177,                  /* FOREVER  */
  YYSYMBOL_FORMS_OVERLAY = 178,            /* "FORMS-OVERLAY"  */
  YYSYMBOL_FREE = 179,                     /* FREE  */
  YYSYMBOL_FROM = 180,                     /* FROM  */
  YYSYMBOL_FULL = 181,                     /* FULL  */
  YYSYMBOL_FUNCTION = 182,                 /* FUNCTION  */
  YYSYMBOL_FUNCTION_ID = 183,              /* "FUNCTION-ID"  */
  YYSYMBOL_FUNCTION_NAME = 184,            /* "FUNCTION"  */
  YYSYMBOL_GE = 185,                       /* GE  */
  YYSYMBOL_GENERATE = 186,                 /* GENERATE  */
  YYSYMBOL_GIVING = 187,                   /* GIVING  */
  YYSYMBOL_GLOBAL = 188,                   /* GLOBAL  */
  YYSYMBOL_GO = 189,                       /* GO  */
  YYSYMBOL_GOBACK = 190,                   /* GOBACK  */
  YYSYMBOL_GREATER = 191,                  /* GREATER  */
  YYSYMBOL_GROUP = 192,                    /* GROUP  */
  YYSYMBOL_HEADING = 193,                  /* HEADING  */
  YYSYMBOL_HIGHLIGHT = 194,                /* HIGHLIGHT  */
  YYSYMBOL_HIGH_VALUE = 195,               /* "HIGH-VALUE"  */
  YYSYMBOL_IDENTIFICATION = 196,           /* IDENTIFICATION  */
  YYSYMBOL_IF = 197,                       /* IF  */
  YYSYMBOL_IGNORE = 198,                   /* IGNORE  */
  YYSYMBOL_IGNORING = 199,                 /* IGNORING  */
  YYSYMBOL_IN = 200,                       /* IN  */
  YYSYMBOL_INDEX = 201,                    /* INDEX  */
  YYSYMBOL_INDEXED = 202,                  /* INDEXED  */
  YYSYMBOL_INDICATE = 203,                 /* INDICATE  */
  YYSYMBOL_INITIALIZE = 204,               /* INITIALIZE  */
  YYSYMBOL_INITIALIZED = 205,              /* INITIALIZED  */
  YYSYMBOL_INITIATE = 206,                 /* INITIATE  */
  YYSYMBOL_INPUT = 207,                    /* INPUT  */
  YYSYMBOL_INPUT_OUTPUT = 208,             /* "INPUT-OUTPUT"  */
  YYSYMBOL_INSPECT = 209,                  /* INSPECT  */
  YYSYMBOL_INTO = 210,                     /* INTO  */
  YYSYMBOL_INTRINSIC = 211,                /* INTRINSIC  */
  YYSYMBOL_INVALID = 212,                  /* INVALID  */
  YYSYMBOL_INVALID_KEY = 213,              /* "INVALID KEY"  */
  YYSYMBOL_IS = 214,                       /* IS  */
  YYSYMBOL_I_O = 215,                      /* "I-O"  */
  YYSYMBOL_I_O_CONTROL = 216,              /* "I-O-CONTROL"  */
  YYSYMBOL_JUSTIFIED = 217,                /* JUSTIFIED  */
  YYSYMBOL_KEY = 218,                      /* KEY  */
  YYSYMBOL_LABEL = 219,                    /* LABEL  */
  YYSYMBOL_LAST = 220,                     /* LAST  */
  YYSYMBOL_LAST_DETAIL = 221,              /* "LAST DETAIL"  */
  YYSYMBOL_LE = 222,                       /* LE  */
  YYSYMBOL_LEADING = 223,                  /* LEADING  */
  YYSYMBOL_LEFT = 224,                     /* LEFT  */
  YYSYMBOL_LENGTH = 225,                   /* LENGTH  */
  YYSYMBOL_LESS = 226,                     /* LESS  */
  YYSYMBOL_LEVEL_NUMBER_WORD = 227,        /* LEVEL_NUMBER_WORD  */
  YYSYMBOL_LEVEL88_NUMBER_WORD = 228,      /* LEVEL88_NUMBER_WORD  */
  YYSYMBOL_LIMIT = 229,                    /* LIMIT  */
  YYSYMBOL_LIMITS = 230,                   /* LIMITS  */
  YYSYMBOL_LINAGE = 231,                   /* LINAGE  */
  YYSYMBOL_LINAGE_COUNTER = 232,           /* "LINAGE-COUNTER"  */
  YYSYMBOL_LINE = 233,                     /* LINE  */
  YYSYMBOL_LINES = 234,                    /* LINES  */
  YYSYMBOL_LINKAGE = 235,                  /* LINKAGE  */
  YYSYMBOL_LITERAL = 236,                  /* "Literal"  */
  YYSYMBOL_LOCALE = 237,                   /* LOCALE  */
  YYSYMBOL_LOCALE_DT_FUNC = 238,           /* "FUNCTION LOCALE"  */
  YYSYMBOL_LOCAL_STORAGE = 239,            /* "LOCAL-STORAGE"  */
  YYSYMBOL_LOCK = 240,                     /* LOCK  */
  YYSYMBOL_LOWER_CASE_FUNC = 241,          /* "FUNCTION LOWER-CASE"  */
  YYSYMBOL_LOWLIGHT = 242,                 /* LOWLIGHT  */
  YYSYMBOL_LOW_VALUE = 243,                /* "LOW-VALUE"  */
  YYSYMBOL_MANUAL = 244,                   /* MANUAL  */
  YYSYMBOL_MEMORY = 245,                   /* MEMORY  */
  YYSYMBOL_MERGE = 246,                    /* MERGE  */
  YYSYMBOL_MINUS = 247,                    /* MINUS  */
  YYSYMBOL_MNEMONIC_NAME = 248,            /* "MNEMONIC NAME"  */
  YYSYMBOL_MODE = 249,                     /* MODE  */
  YYSYMBOL_MOVE = 250,                     /* MOVE  */
  YYSYMBOL_MULTIPLE = 251,                 /* MULTIPLE  */
  YYSYMBOL_MULTIPLY = 252,                 /* MULTIPLY  */
  YYSYMBOL_NATIONAL = 253,                 /* NATIONAL  */
  YYSYMBOL_NATIONAL_EDITED = 254,          /* "NATIONAL-EDITED"  */
  YYSYMBOL_NATIVE = 255,                   /* NATIVE  */
  YYSYMBOL_NE = 256,                       /* NE  */
  YYSYMBOL_NEGATIVE = 257,                 /* NEGATIVE  */
  YYSYMBOL_NEXT = 258,                     /* NEXT  */
  YYSYMBOL_NEXT_SENTENCE = 259,            /* "NEXT SENTENCE"  */
  YYSYMBOL_NO = 260,                       /* NO  */
  YYSYMBOL_NOMINAL = 261,                  /* NOMINAL  */
  YYSYMBOL_NOT = 262,                      /* NOT  */
  YYSYMBOL_NOT_END = 263,                  /* "NOT END"  */
  YYSYMBOL_NOT_EOP = 264,                  /* "NOT EOP"  */
  YYSYMBOL_NOT_EXCEPTION = 265,            /* "NOT EXCEPTION"  */
  YYSYMBOL_NOT_INVALID_KEY = 266,          /* "NOT INVALID KEY"  */
  YYSYMBOL_NOT_OVERFLOW = 267,             /* "NOT OVERFLOW"  */
  YYSYMBOL_NOT_SIZE_ERROR = 268,           /* "NOT SIZE ERROR"  */
  YYSYMBOL_NO_ADVANCING = 269,             /* "NO ADVANCING"  */
  YYSYMBOL_NUMBER = 270,                   /* NUMBER  */
  YYSYMBOL_NUMBERS = 271,                  /* NUMBERS  */
  YYSYMBOL_NUMERIC = 272,                  /* NUMERIC  */
  YYSYMBOL_NUMERIC_EDITED = 273,           /* "NUMERIC-EDITED"  */
  YYSYMBOL_NUMVALC_FUNC = 274,             /* "FUNCTION NUMVALC"  */
  YYSYMBOL_OBJECT_COMPUTER = 275,          /* "OBJECT-COMPUTER"  */
  YYSYMBOL_OCCURS = 276,                   /* OCCURS  */
  YYSYMBOL_OF = 277,                       /* OF  */
  YYSYMBOL_OFF = 278,                      /* OFF  */
  YYSYMBOL_OMITTED = 279,                  /* OMITTED  */
  YYSYMBOL_ON = 280,                       /* ON  */
  YYSYMBOL_ONLY = 281,                     /* ONLY  */
  YYSYMBOL_OPEN = 282,                     /* OPEN  */
  YYSYMBOL_OPTIONAL = 283,                 /* OPTIONAL  */
  YYSYMBOL_OR = 284,                       /* OR  */
  YYSYMBOL_ORDER = 285,                    /* ORDER  */
  YYSYMBOL_ORGANIZATION = 286,             /* ORGANIZATION  */
  YYSYMBOL_OTHER = 287,                    /* OTHER  */
  YYSYMBOL_OUTPUT = 288,                   /* OUTPUT  */
  YYSYMBOL_OVERFLOW = 289,                 /* OVERFLOW  */
  YYSYMBOL_OVERLINE = 290,                 /* OVERLINE  */
  YYSYMBOL_PACKED_DECIMAL = 291,           /* "PACKED-DECIMAL"  */
  YYSYMBOL_PADDING = 292,                  /* PADDING  */
  YYSYMBOL_PAGE = 293,                     /* PAGE  */
  YYSYMBOL_PAGE_FOOTING = 294,             /* "PAGE FOOTING"  */
  YYSYMBOL_PAGE_HEADING = 295,             /* "PAGE HEADING"  */
  YYSYMBOL_PARAGRAPH = 296,                /* PARAGRAPH  */
  YYSYMBOL_PERFORM = 297,                  /* PERFORM  */
  YYSYMBOL_PICTURE = 298,                  /* PICTURE  */
  YYSYMBOL_PLUS = 299,                     /* PLUS  */
  YYSYMBOL_POINTER = 300,                  /* POINTER  */
  YYSYMBOL_POSITION = 301,                 /* POSITION  */
  YYSYMBOL_POSITIVE = 302,                 /* POSITIVE  */
  YYSYMBOL_PRESENT = 303,                  /* PRESENT  */
  YYSYMBOL_PREVIOUS = 304,                 /* PREVIOUS  */
  YYSYMBOL_PRINTER = 305,                  /* PRINTER  */
  YYSYMBOL_PRINTING = 306,                 /* PRINTING  */
  YYSYMBOL_PROCEDURE = 307,                /* PROCEDURE  */
  YYSYMBOL_PROCEDURES = 308,               /* PROCEDURES  */
  YYSYMBOL_PROCEED = 309,                  /* PROCEED  */
  YYSYMBOL_PROGRAM = 310,                  /* PROGRAM  */
  YYSYMBOL_PROGRAM_ID = 311,               /* "PROGRAM-ID"  */
  YYSYMBOL_PROGRAM_NAME = 312,             /* "Program name"  */
  YYSYMBOL_PROGRAM_POINTER = 313,          /* "PROGRAM-POINTER"  */
  YYSYMBOL_PROMPT = 314,                   /* PROMPT  */
  YYSYMBOL_QUOTE = 315,                    /* QUOTE  */
  YYSYMBOL_RANDOM = 316,                   /* RANDOM  */
  YYSYMBOL_RD = 317,                       /* RD  */
  YYSYMBOL_READ = 318,                     /* READ  */
  YYSYMBOL_RECORD = 319,                   /* RECORD  */
  YYSYMBOL_RECORDING = 320,                /* RECORDING  */
  YYSYMBOL_RECORDS = 321,                  /* RECORDS  */
  YYSYMBOL_RECURSIVE = 322,                /* RECURSIVE  */
  YYSYMBOL_REDEFINES = 323,                /* REDEFINES  */
  YYSYMBOL_REEL = 324,                     /* REEL  */
  YYSYMBOL_REFERENCE = 325,                /* REFERENCE  */
  YYSYMBOL_RELATIVE = 326,                 /* RELATIVE  */
  YYSYMBOL_RELEASE = 327,                  /* RELEASE  */
  YYSYMBOL_REMAINDER = 328,                /* REMAINDER  */
  YYSYMBOL_REMOVAL = 329,                  /* REMOVAL  */
  YYSYMBOL_RENAMES = 330,                  /* RENAMES  */
  YYSYMBOL_REPLACING = 331,                /* REPLACING  */
  YYSYMBOL_REPORT = 332,                   /* REPORT  */
  YYSYMBOL_REPORTING = 333,                /* REPORTING  */
  YYSYMBOL_REPORTS = 334,                  /* REPORTS  */
  YYSYMBOL_REPORT_FOOTING = 335,           /* "REPORT FOOTING"  */
  YYSYMBOL_REPORT_HEADING = 336,           /* "REPORT HEADING"  */
  YYSYMBOL_REPOSITORY = 337,               /* REPOSITORY  */
  YYSYMBOL_REQUIRED = 338,                 /* REQUIRED  */
  YYSYMBOL_RESERVE = 339,                  /* RESERVE  */
  YYSYMBOL_RETURN = 340,                   /* RETURN  */
  YYSYMBOL_RETURNING = 341,                /* RETURNING  */
  YYSYMBOL_REVERSE_FUNC = 342,             /* "FUNCTION REVERSE"  */
  YYSYMBOL_REVERSE_VIDEO = 343,            /* "REVERSE-VIDEO"  */
  YYSYMBOL_REWIND = 344,                   /* REWIND  */
  YYSYMBOL_REWRITE = 345,                  /* REWRITE  */
  YYSYMBOL_RIGHT = 346,                    /* RIGHT  */
  YYSYMBOL_ROLLBACK = 347,                 /* ROLLBACK  */
  YYSYMBOL_ROUNDED = 348,                  /* ROUNDED  */
  YYSYMBOL_RUN = 349,                      /* RUN  */
  YYSYMBOL_SAME = 350,                     /* SAME  */
  YYSYMBOL_SCREEN = 351,                   /* SCREEN  */
  YYSYMBOL_SCREEN_CONTROL = 352,           /* "SCREEN-CONTROL"  */
  YYSYMBOL_SCROLL = 353,                   /* SCROLL  */
  YYSYMBOL_SD = 354,                       /* SD  */
  YYSYMBOL_SEARCH = 355,                   /* SEARCH  */
  YYSYMBOL_SECTION = 356,                  /* SECTION  */
  YYSYMBOL_SECURE = 357,                   /* SECURE  */
  YYSYMBOL_SEGMENT_LIMIT = 358,            /* "SEGMENT-LIMIT"  */
  YYSYMBOL_SELECT = 359,                   /* SELECT  */
  YYSYMBOL_SEMI_COLON = 360,               /* "semi-colon"  */
  YYSYMBOL_SENTENCE = 361,                 /* SENTENCE  */
  YYSYMBOL_SEPARATE = 362,                 /* SEPARATE  */
  YYSYMBOL_SEQUENCE = 363,                 /* SEQUENCE  */
  YYSYMBOL_SEQUENTIAL = 364,               /* SEQUENTIAL  */
  YYSYMBOL_SET = 365,                      /* SET  */
  YYSYMBOL_SHARING = 366,                  /* SHARING  */
  YYSYMBOL_SIGN = 367,                     /* SIGN  */
  YYSYMBOL_SIGNED = 368,                   /* SIGNED  */
  YYSYMBOL_SIGNED_INT = 369,               /* "SIGNED-INT"  */
  YYSYMBOL_SIGNED_LONG = 370,              /* "SIGNED-LONG"  */
  YYSYMBOL_SIGNED_SHORT = 371,             /* "SIGNED-SHORT"  */
  YYSYMBOL_SIZE = 372,                     /* SIZE  */
  YYSYMBOL_SIZE_ERROR = 373,               /* "SIZE ERROR"  */
  YYSYMBOL_SORT = 374,                     /* SORT  */
  YYSYMBOL_SORT_MERGE = 375,               /* "SORT-MERGE"  */
  YYSYMBOL_SOURCE = 376,                   /* SOURCE  */
  YYSYMBOL_SOURCE_COMPUTER = 377,          /* "SOURCE-COMPUTER"  */
  YYSYMBOL_SPACE = 378,                    /* SPACE  */
  YYSYMBOL_SPECIAL_NAMES = 379,            /* "SPECIAL-NAMES"  */
  YYSYMBOL_STANDARD = 380,                 /* STANDARD  */
  YYSYMBOL_STANDARD_1 = 381,               /* "STANDARD-1"  */
  YYSYMBOL_STANDARD_2 = 382,               /* "STANDARD-2"  */
  YYSYMBOL_START = 383,                    /* START  */
  YYSYMBOL_STATUS = 384,                   /* STATUS  */
  YYSYMBOL_STOP = 385,                     /* STOP  */
  YYSYMBOL_STRING = 386,                   /* STRING  */
  YYSYMBOL_SUBSTITUTE_FUNC = 387,          /* "FUNCTION SUBSTITUTE"  */
  YYSYMBOL_SUBSTITUTE_CASE_FUNC = 388,     /* "FUNCTION SUBSTITUTE-CASE"  */
  YYSYMBOL_SUBTRACT = 389,                 /* SUBTRACT  */
  YYSYMBOL_SUM = 390,                      /* SUM  */
  YYSYMBOL_SUPPRESS = 391,                 /* SUPPRESS  */
  YYSYMBOL_SYMBOLIC = 392,                 /* SYMBOLIC  */
  YYSYMBOL_SYNCHRONIZED = 393,             /* SYNCHRONIZED  */
  YYSYMBOL_TALLYING = 394,                 /* TALLYING  */
  YYSYMBOL_TAPE = 395,                     /* TAPE  */
  YYSYMBOL_TERMINATE = 396,                /* TERMINATE  */
  YYSYMBOL_TEST = 397,                     /* TEST  */
  YYSYMBOL_THAN = 398,                     /* THAN  */
  YYSYMBOL_THEN = 399,                     /* THEN  */
  YYSYMBOL_THRU = 400,                     /* THRU  */
  YYSYMBOL_TIME = 401,                     /* TIME  */
  YYSYMBOL_TIMES = 402,                    /* TIMES  */
  YYSYMBOL_TO = 403,                       /* TO  */
  YYSYMBOL_TOK_FALSE = 404,                /* "FALSE"  */
  YYSYMBOL_TOK_FILE = 405,                 /* "FILE"  */
  YYSYMBOL_TOK_INITIAL = 406,              /* "INITIAL"  */
  YYSYMBOL_TOK_NULL = 407,                 /* "NULL"  */
  YYSYMBOL_TOK_TRUE = 408,                 /* "TRUE"  */
  YYSYMBOL_TOP = 409,                      /* TOP  */
  YYSYMBOL_TRACKS = 410,                   /* TRACKS  */
  YYSYMBOL_TRAILING = 411,                 /* TRAILING  */
  YYSYMBOL_TRANSFORM = 412,                /* TRANSFORM  */
  YYSYMBOL_TRIM_FUNCTION = 413,            /* "FUNCTION TRIM"  */
  YYSYMBOL_TYPE = 414,                     /* TYPE  */
  YYSYMBOL_UNDERLINE = 415,                /* UNDERLINE  */
  YYSYMBOL_UNIT = 416,                     /* UNIT  */
  YYSYMBOL_UNLOCK = 417,                   /* UNLOCK  */
  YYSYMBOL_UNSIGNED = 418,                 /* UNSIGNED  */
  YYSYMBOL_UNSIGNED_INT = 419,             /* "UNSIGNED-INT"  */
  YYSYMBOL_UNSIGNED_LONG = 420,            /* "UNSIGNED-LONG"  */
  YYSYMBOL_UNSIGNED_SHORT = 421,           /* "UNSIGNED-SHORT"  */
  YYSYMBOL_UNSTRING = 422,                 /* UNSTRING  */
  YYSYMBOL_UNTIL = 423,                    /* UNTIL  */
  YYSYMBOL_UP = 424,                       /* UP  */
  YYSYMBOL_UPDATE = 425,                   /* UPDATE  */
  YYSYMBOL_UPON = 426,                     /* UPON  */
  YYSYMBOL_UPON_ARGUMENT_NUMBER = 427,     /* "UPON ARGUMENT-NUMBER"  */
  YYSYMBOL_UPON_COMMAND_LINE = 428,        /* "UPON COMMAND-LINE"  */
  YYSYMBOL_UPON_ENVIRONMENT_NAME = 429,    /* "UPON ENVIRONMENT-NAME"  */
  YYSYMBOL_UPON_ENVIRONMENT_VALUE = 430,   /* "UPON ENVIRONMENT-VALUE"  */
  YYSYMBOL_UPPER_CASE_FUNC = 431,          /* "FUNCTION UPPER-CASE"  */
  YYSYMBOL_USAGE = 432,                    /* USAGE  */
  YYSYMBOL_USE = 433,                      /* USE  */
  YYSYMBOL_USING = 434,                    /* USING  */
  YYSYMBOL_VALUE = 435,                    /* VALUE  */
  YYSYMBOL_VARYING = 436,                  /* VARYING  */
  YYSYMBOL_WAIT = 437,                     /* WAIT  */
  YYSYMBOL_WHEN = 438,                     /* WHEN  */
  YYSYMBOL_WHEN_COMPILED_FUNC = 439,       /* "FUNCTION WHEN-COMPILED"  */
  YYSYMBOL_WHEN_OTHER = 440,               /* "WHEN OTHER"  */
  YYSYMBOL_WITH = 441,                     /* WITH  */
  YYSYMBOL_WORD = 442,                     /* "Identifier"  */
  YYSYMBOL_WORDS = 443,                    /* WORDS  */
  YYSYMBOL_WORKING_STORAGE = 444,          /* "WORKING-STORAGE"  */
  YYSYMBOL_WRITE = 445,                    /* WRITE  */
  YYSYMBOL_YYYYDDD = 446,                  /* YYYYDDD  */
  YYSYMBOL_YYYYMMDD = 447,                 /* YYYYMMDD  */
  YYSYMBOL_ZERO = 448,                     /* ZERO  */
  YYSYMBOL_EXEC_SQL_STATEMENT = 449,       /* "EXEC SQL statement"  */
  YYSYMBOL_450_ = 450,                     /* '+'  */
  YYSYMBOL_451_ = 451,                     /* '-'  */
  YYSYMBOL_452_ = 452,                     /* '*'  */
  YYSYMBOL_453_ = 453,                     /* '/'  */
  YYSYMBOL_UNARY_SIGN = 454,               /* UNARY_SIGN  */
  YYSYMBOL_455_ = 455,                     /* '^'  */
  YYSYMBOL_456_ = 456,                     /* '.'  */
  YYSYMBOL_457_ = 457,                     /* '='  */
  YYSYMBOL_458_ = 458,                     /* ')'  */
  YYSYMBOL_459_ = 459,                     /* '('  */
  YYSYMBOL_460_ = 460,                     /* '>'  */
  YYSYMBOL_461_ = 461,                     /* '<'  */
  YYSYMBOL_462_ = 462,                     /* ':'  */
  YYSYMBOL_463_ = 463,                     /* '&'  */
  YYSYMBOL_YYACCEPT = 464,                 /* $accept  */
  YYSYMBOL_start = 465,                    /* start  */
  YYSYMBOL_466_1 = 466,                    /* $@1  */
  YYSYMBOL_nested_list = 467,              /* nested_list  */
  YYSYMBOL_source_element = 468,           /* source_element  */
  YYSYMBOL_program_definition = 469,       /* program_definition  */
  YYSYMBOL_470_2 = 470,                    /* $@2  */
  YYSYMBOL_471_3 = 471,                    /* $@3  */
  YYSYMBOL_program_mandatory = 472,        /* program_mandatory  */
  YYSYMBOL_473_4 = 473,                    /* $@4  */
  YYSYMBOL_474_5 = 474,                    /* $@5  */
  YYSYMBOL_function_definition = 475,      /* function_definition  */
  YYSYMBOL_476_6 = 476,                    /* $@6  */
  YYSYMBOL_477_7 = 477,                    /* $@7  */
  YYSYMBOL_nested_prog = 478,              /* nested_prog  */
  YYSYMBOL_end_program = 479,              /* end_program  */
  YYSYMBOL_end_mandatory = 480,            /* end_mandatory  */
  YYSYMBOL_end_function = 481,             /* end_function  */
  YYSYMBOL_identification_division = 482,  /* identification_division  */
  YYSYMBOL_483_8 = 483,                    /* $@8  */
  YYSYMBOL_function_division = 484,        /* function_division  */
  YYSYMBOL_program_name = 485,             /* program_name  */
  YYSYMBOL_as_literal = 486,               /* as_literal  */
  YYSYMBOL_program_type = 487,             /* program_type  */
  YYSYMBOL_program_type_clause = 488,      /* program_type_clause  */
  YYSYMBOL__init_or_recurs = 489,          /* _init_or_recurs  */
  YYSYMBOL_environment_division = 490,     /* environment_division  */
  YYSYMBOL_configuration_section = 491,    /* configuration_section  */
  YYSYMBOL_configuration_list = 492,       /* configuration_list  */
  YYSYMBOL_configuration_paragraph = 493,  /* configuration_paragraph  */
  YYSYMBOL_source_computer_paragraph = 494, /* source_computer_paragraph  */
  YYSYMBOL_source_computer_entry = 495,    /* source_computer_entry  */
  YYSYMBOL_with_debugging_mode = 496,      /* with_debugging_mode  */
  YYSYMBOL_computer_name = 497,            /* computer_name  */
  YYSYMBOL_object_computer_paragraph = 498, /* object_computer_paragraph  */
  YYSYMBOL_object_computer_entry = 499,    /* object_computer_entry  */
  YYSYMBOL_object_clauses_list = 500,      /* object_clauses_list  */
  YYSYMBOL_object_clauses = 501,           /* object_clauses  */
  YYSYMBOL_object_computer_memory = 502,   /* object_computer_memory  */
  YYSYMBOL_object_char_or_word = 503,      /* object_char_or_word  */
  YYSYMBOL_object_computer_sequence = 504, /* object_computer_sequence  */
  YYSYMBOL_object_computer_segment = 505,  /* object_computer_segment  */
  YYSYMBOL_repository_paragraph = 506,     /* repository_paragraph  */
  YYSYMBOL_opt_repository = 507,           /* opt_repository  */
  YYSYMBOL_repository_list = 508,          /* repository_list  */
  YYSYMBOL_repository_name = 509,          /* repository_name  */
  YYSYMBOL_repository_literal_list = 510,  /* repository_literal_list  */
  YYSYMBOL_special_names_paragraph = 511,  /* special_names_paragraph  */
  YYSYMBOL_opt_special_names = 512,        /* opt_special_names  */
  YYSYMBOL_special_name_list = 513,        /* special_name_list  */
  YYSYMBOL_special_name = 514,             /* special_name  */
  YYSYMBOL_mnemonic_name_clause = 515,     /* mnemonic_name_clause  */
  YYSYMBOL_516_9 = 516,                    /* $@9  */
  YYSYMBOL_517_10 = 517,                   /* $@10  */
  YYSYMBOL_special_name_mnemonic_on_off_list = 518, /* special_name_mnemonic_on_off_list  */
  YYSYMBOL_special_name_mnemonic_on_off_list_mandatory = 519, /* special_name_mnemonic_on_off_list_mandatory  */
  YYSYMBOL_special_name_mnemonic_on_off = 520, /* special_name_mnemonic_on_off  */
  YYSYMBOL_on_or_off = 521,                /* on_or_off  */
  YYSYMBOL_alphabet_name_clause = 522,     /* alphabet_name_clause  */
  YYSYMBOL_523_11 = 523,                   /* $@11  */
  YYSYMBOL_alphabet_definition = 524,      /* alphabet_definition  */
  YYSYMBOL_alphabet_literal_list = 525,    /* alphabet_literal_list  */
  YYSYMBOL_alphabet_literal = 526,         /* alphabet_literal  */
  YYSYMBOL_527_12 = 527,                   /* @12  */
  YYSYMBOL_alphabet_also_sequence = 528,   /* alphabet_also_sequence  */
  YYSYMBOL_alphabet_lits = 529,            /* alphabet_lits  */
  YYSYMBOL_alphabet_also_literal = 530,    /* alphabet_also_literal  */
  YYSYMBOL_symbolic_characters_clause = 531, /* symbolic_characters_clause  */
  YYSYMBOL_symbolic_characters_list = 532, /* symbolic_characters_list  */
  YYSYMBOL_char_list = 533,                /* char_list  */
  YYSYMBOL_integer_list = 534,             /* integer_list  */
  YYSYMBOL_class_name_clause = 535,        /* class_name_clause  */
  YYSYMBOL_class_item_list = 536,          /* class_item_list  */
  YYSYMBOL_class_item = 537,               /* class_item  */
  YYSYMBOL_locale_clause = 538,            /* locale_clause  */
  YYSYMBOL_currency_sign_clause = 539,     /* currency_sign_clause  */
  YYSYMBOL_decimal_point_clause = 540,     /* decimal_point_clause  */
  YYSYMBOL_cursor_clause = 541,            /* cursor_clause  */
  YYSYMBOL_crt_status_clause = 542,        /* crt_status_clause  */
  YYSYMBOL_screen_control = 543,           /* screen_control  */
  YYSYMBOL_event_status = 544,             /* event_status  */
  YYSYMBOL_input_output_section = 545,     /* input_output_section  */
  YYSYMBOL_546_13 = 546,                   /* $@13  */
  YYSYMBOL_547_14 = 547,                   /* $@14  */
  YYSYMBOL_file_control_paragraph = 548,   /* file_control_paragraph  */
  YYSYMBOL_file_control_sequence = 549,    /* file_control_sequence  */
  YYSYMBOL_file_control_entry = 550,       /* file_control_entry  */
  YYSYMBOL_551_15 = 551,                   /* $@15  */
  YYSYMBOL_select_clause_sequence = 552,   /* select_clause_sequence  */
  YYSYMBOL_select_clause = 553,            /* select_clause  */
  YYSYMBOL_assign_clause = 554,            /* assign_clause  */
  YYSYMBOL__device = 555,                  /* _device  */
  YYSYMBOL__ext_clause = 556,              /* _ext_clause  */
  YYSYMBOL_assignment_name = 557,          /* assignment_name  */
  YYSYMBOL_assignment_device_name_list = 558, /* assignment_device_name_list  */
  YYSYMBOL_access_mode_clause = 559,       /* access_mode_clause  */
  YYSYMBOL_access_mode = 560,              /* access_mode  */
  YYSYMBOL_alternative_record_key_clause = 561, /* alternative_record_key_clause  */
  YYSYMBOL_split_key_list = 562,           /* split_key_list  */
  YYSYMBOL_563_16 = 563,                   /* $@16  */
  YYSYMBOL_split_key = 564,                /* split_key  */
  YYSYMBOL_key_is_eq = 565,                /* key_is_eq  */
  YYSYMBOL_collating_sequence_clause = 566, /* collating_sequence_clause  */
  YYSYMBOL_file_status_clause = 567,       /* file_status_clause  */
  YYSYMBOL_file_or_sort = 568,             /* file_or_sort  */
  YYSYMBOL_lock_mode_clause = 569,         /* lock_mode_clause  */
  YYSYMBOL_lock_mode = 570,                /* lock_mode  */
  YYSYMBOL_lock_with = 571,                /* lock_with  */
  YYSYMBOL_lock_records = 572,             /* lock_records  */
  YYSYMBOL_organization_clause = 573,      /* organization_clause  */
  YYSYMBOL_organization = 574,             /* organization  */
  YYSYMBOL_padding_character_clause = 575, /* padding_character_clause  */
  YYSYMBOL_record_delimiter_clause = 576,  /* record_delimiter_clause  */
  YYSYMBOL_record_key_clause = 577,        /* record_key_clause  */
  YYSYMBOL_relative_key_clause = 578,      /* relative_key_clause  */
  YYSYMBOL_reserve_clause = 579,           /* reserve_clause  */
  YYSYMBOL_sharing_clause = 580,           /* sharing_clause  */
  YYSYMBOL_sharing_option = 581,           /* sharing_option  */
  YYSYMBOL_nominal_key_clause = 582,       /* nominal_key_clause  */
  YYSYMBOL_i_o_control_paragraph = 583,    /* i_o_control_paragraph  */
  YYSYMBOL_opt_i_o_control = 584,          /* opt_i_o_control  */
  YYSYMBOL_i_o_control_list = 585,         /* i_o_control_list  */
  YYSYMBOL_i_o_control_clause = 586,       /* i_o_control_clause  */
  YYSYMBOL_same_clause = 587,              /* same_clause  */
  YYSYMBOL_same_option = 588,              /* same_option  */
  YYSYMBOL_multiple_file_tape_clause = 589, /* multiple_file_tape_clause  */
  YYSYMBOL_multiple_file_list = 590,       /* multiple_file_list  */
  YYSYMBOL_multiple_file = 591,            /* multiple_file  */
  YYSYMBOL_multiple_file_position = 592,   /* multiple_file_position  */
  YYSYMBOL_apply_clause_list = 593,        /* apply_clause_list  */
  YYSYMBOL_apply_clause = 594,             /* apply_clause  */
  YYSYMBOL_data_division = 595,            /* data_division  */
  YYSYMBOL_file_section = 596,             /* file_section  */
  YYSYMBOL_597_17 = 597,                   /* $@17  */
  YYSYMBOL_598_18 = 598,                   /* $@18  */
  YYSYMBOL_file_description_sequence = 599, /* file_description_sequence  */
  YYSYMBOL_file_description = 600,         /* file_description  */
  YYSYMBOL_file_description_sequence_without_type = 601, /* file_description_sequence_without_type  */
  YYSYMBOL_file_type = 602,                /* file_type  */
  YYSYMBOL_file_description_entry = 603,   /* file_description_entry  */
  YYSYMBOL_604_19 = 604,                   /* @19  */
  YYSYMBOL_file_description_clause_sequence = 605, /* file_description_clause_sequence  */
  YYSYMBOL_file_description_clause = 606,  /* file_description_clause  */
  YYSYMBOL_block_contains_clause = 607,    /* block_contains_clause  */
  YYSYMBOL__records_or_characters = 608,   /* _records_or_characters  */
  YYSYMBOL_record_clause = 609,            /* record_clause  */
  YYSYMBOL_record_depending = 610,         /* record_depending  */
  YYSYMBOL_opt_from_integer = 611,         /* opt_from_integer  */
  YYSYMBOL_opt_to_integer = 612,           /* opt_to_integer  */
  YYSYMBOL_label_records_clause = 613,     /* label_records_clause  */
  YYSYMBOL_label_option = 614,             /* label_option  */
  YYSYMBOL_value_of_clause = 615,          /* value_of_clause  */
  YYSYMBOL_valueof_name = 616,             /* valueof_name  */
  YYSYMBOL_data_records_clause = 617,      /* data_records_clause  */
  YYSYMBOL_linage_clause = 618,            /* linage_clause  */
  YYSYMBOL_linage_sequence = 619,          /* linage_sequence  */
  YYSYMBOL_linage_lines = 620,             /* linage_lines  */
  YYSYMBOL_linage_footing = 621,           /* linage_footing  */
  YYSYMBOL_linage_top = 622,               /* linage_top  */
  YYSYMBOL_linage_bottom = 623,            /* linage_bottom  */
  YYSYMBOL_recording_mode_clause = 624,    /* recording_mode_clause  */
  YYSYMBOL_code_set_clause = 625,          /* code_set_clause  */
  YYSYMBOL_report_clause = 626,            /* report_clause  */
  YYSYMBOL_working_storage_section = 627,  /* working_storage_section  */
  YYSYMBOL_628_20 = 628,                   /* $@20  */
  YYSYMBOL_record_description_list = 629,  /* record_description_list  */
  YYSYMBOL_record_description_list_1 = 630, /* record_description_list_1  */
  YYSYMBOL_631_21 = 631,                   /* $@21  */
  YYSYMBOL_record_description_list_2 = 632, /* record_description_list_2  */
  YYSYMBOL_exec_sql_data_statement = 633,  /* exec_sql_data_statement  */
  YYSYMBOL_data_description = 634,         /* data_description  */
  YYSYMBOL_635_22 = 635,                   /* $@22  */
  YYSYMBOL_636_23 = 636,                   /* $@23  */
  YYSYMBOL_level_number = 637,             /* level_number  */
  YYSYMBOL_level_number_88 = 638,          /* level_number_88  */
  YYSYMBOL__maybe_next_level_number = 639, /* _maybe_next_level_number  */
  YYSYMBOL_entry_name = 640,               /* entry_name  */
  YYSYMBOL_const_name = 641,               /* const_name  */
  YYSYMBOL_const_global = 642,             /* const_global  */
  YYSYMBOL_lit_or_length = 643,            /* lit_or_length  */
  YYSYMBOL_constant_entry = 644,           /* constant_entry  */
  YYSYMBOL_data_description_clause_sequence = 645, /* data_description_clause_sequence  */
  YYSYMBOL_data_description_clause = 646,  /* data_description_clause  */
  YYSYMBOL_redefines_clause = 647,         /* redefines_clause  */
  YYSYMBOL_external_clause = 648,          /* external_clause  */
  YYSYMBOL_as_extname = 649,               /* as_extname  */
  YYSYMBOL_global_clause = 650,            /* global_clause  */
  YYSYMBOL_picture_clause = 651,           /* picture_clause  */
  YYSYMBOL_usage_clause = 652,             /* usage_clause  */
  YYSYMBOL_usage = 653,                    /* usage  */
  YYSYMBOL_sign_clause = 654,              /* sign_clause  */
  YYSYMBOL_occurs_key_spec = 655,          /* occurs_key_spec  */
  YYSYMBOL_occurs_clause = 656,            /* occurs_clause  */
  YYSYMBOL_occurs_to_integer = 657,        /* occurs_to_integer  */
  YYSYMBOL_occurs_depending = 658,         /* occurs_depending  */
  YYSYMBOL__occurs_keys = 659,             /* _occurs_keys  */
  YYSYMBOL_occurs_keys = 660,              /* occurs_keys  */
  YYSYMBOL_occurs_key = 661,               /* occurs_key  */
  YYSYMBOL_occurs_key_list = 662,          /* occurs_key_list  */
  YYSYMBOL_ascending_or_descending = 663,  /* ascending_or_descending  */
  YYSYMBOL__occurs_indexed = 664,          /* _occurs_indexed  */
  YYSYMBOL_occurs_indexed = 665,           /* occurs_indexed  */
  YYSYMBOL_occurs_index_list = 666,        /* occurs_index_list  */
  YYSYMBOL_occurs_index = 667,             /* occurs_index  */
  YYSYMBOL_justified_clause = 668,         /* justified_clause  */
  YYSYMBOL_synchronized_clause = 669,      /* synchronized_clause  */
  YYSYMBOL_left_or_right = 670,            /* left_or_right  */
  YYSYMBOL_blank_clause = 671,             /* blank_clause  */
  YYSYMBOL_based_clause = 672,             /* based_clause  */
  YYSYMBOL_value_clause = 673,             /* value_clause  */
  YYSYMBOL_value_cond_clause = 674,        /* value_cond_clause  */
  YYSYMBOL_675_24 = 675,                   /* $@24  */
  YYSYMBOL_value_item_list = 676,          /* value_item_list  */
  YYSYMBOL_value_item = 677,               /* value_item  */
  YYSYMBOL_false_is = 678,                 /* false_is  */
  YYSYMBOL_renames_clause = 679,           /* renames_clause  */
  YYSYMBOL_any_length_clause = 680,        /* any_length_clause  */
  YYSYMBOL_varying_clause = 681,           /* varying_clause  */
  YYSYMBOL_local_storage_section = 682,    /* local_storage_section  */
  YYSYMBOL_683_25 = 683,                   /* $@25  */
  YYSYMBOL_linkage_section = 684,          /* linkage_section  */
  YYSYMBOL_685_26 = 685,                   /* $@26  */
  YYSYMBOL_report_section = 686,           /* report_section  */
  YYSYMBOL_687_27 = 687,                   /* $@27  */
  YYSYMBOL_opt_report_description_list = 688, /* opt_report_description_list  */
  YYSYMBOL_report_description_list = 689,  /* report_description_list  */
  YYSYMBOL_report_description_entry = 690, /* report_description_entry  */
  YYSYMBOL_report_description_options = 691, /* report_description_options  */
  YYSYMBOL_report_description_option = 692, /* report_description_option  */
  YYSYMBOL_control_clause = 693,           /* control_clause  */
  YYSYMBOL_control_field_list = 694,       /* control_field_list  */
  YYSYMBOL__final = 695,                   /* _final  */
  YYSYMBOL_identifier_list = 696,          /* identifier_list  */
  YYSYMBOL_page_limit_clause = 697,        /* page_limit_clause  */
  YYSYMBOL_heading_clause = 698,           /* heading_clause  */
  YYSYMBOL_first_detail = 699,             /* first_detail  */
  YYSYMBOL_last_heading = 700,             /* last_heading  */
  YYSYMBOL_last_detail = 701,              /* last_detail  */
  YYSYMBOL_footing_clause = 702,           /* footing_clause  */
  YYSYMBOL_page_line_column = 703,         /* page_line_column  */
  YYSYMBOL_line_or_lines = 704,            /* line_or_lines  */
  YYSYMBOL_report_group_description_list = 705, /* report_group_description_list  */
  YYSYMBOL_report_group_description_entry = 706, /* report_group_description_entry  */
  YYSYMBOL_report_group_options = 707,     /* report_group_options  */
  YYSYMBOL_report_group_option = 708,      /* report_group_option  */
  YYSYMBOL_type_clause = 709,              /* type_clause  */
  YYSYMBOL_type_option = 710,              /* type_option  */
  YYSYMBOL_next_group_clause = 711,        /* next_group_clause  */
  YYSYMBOL_column_clause = 712,            /* column_clause  */
  YYSYMBOL_sum_clause_list = 713,          /* sum_clause_list  */
  YYSYMBOL_sum_clause = 714,               /* sum_clause  */
  YYSYMBOL_ref_id_exp = 715,               /* ref_id_exp  */
  YYSYMBOL_present_when_condition = 716,   /* present_when_condition  */
  YYSYMBOL_line_clause = 717,              /* line_clause  */
  YYSYMBOL_line_keyword_clause = 718,      /* line_keyword_clause  */
  YYSYMBOL_report_line_integer_list = 719, /* report_line_integer_list  */
  YYSYMBOL_line_or_plus = 720,             /* line_or_plus  */
  YYSYMBOL__numbers = 721,                 /* _numbers  */
  YYSYMBOL_source_clause = 722,            /* source_clause  */
  YYSYMBOL_group_indicate_clause = 723,    /* group_indicate_clause  */
  YYSYMBOL__indicate = 724,                /* _indicate  */
  YYSYMBOL_report_name = 725,              /* report_name  */
  YYSYMBOL_screen_section = 726,           /* screen_section  */
  YYSYMBOL_727_28 = 727,                   /* $@28  */
  YYSYMBOL_procedure_division = 728,       /* procedure_division  */
  YYSYMBOL_729_29 = 729,                   /* $@29  */
  YYSYMBOL_730_30 = 730,                   /* $@30  */
  YYSYMBOL_procedure_using_chaining = 731, /* procedure_using_chaining  */
  YYSYMBOL_732_31 = 732,                   /* $@31  */
  YYSYMBOL_733_32 = 733,                   /* $@32  */
  YYSYMBOL_procedure_param_list = 734,     /* procedure_param_list  */
  YYSYMBOL_procedure_param = 735,          /* procedure_param  */
  YYSYMBOL_procedure_type = 736,           /* procedure_type  */
  YYSYMBOL_size_optional = 737,            /* size_optional  */
  YYSYMBOL_procedure_optional = 738,       /* procedure_optional  */
  YYSYMBOL_procedure_returning = 739,      /* procedure_returning  */
  YYSYMBOL_procedure_declaratives = 740,   /* procedure_declaratives  */
  YYSYMBOL_741_33 = 741,                   /* $@33  */
  YYSYMBOL_procedure_list = 742,           /* procedure_list  */
  YYSYMBOL_procedure = 743,                /* procedure  */
  YYSYMBOL_section_header = 744,           /* section_header  */
  YYSYMBOL_paragraph_header = 745,         /* paragraph_header  */
  YYSYMBOL_invalid_statement = 746,        /* invalid_statement  */
  YYSYMBOL_section_name = 747,             /* section_name  */
  YYSYMBOL_opt_segment = 748,              /* opt_segment  */
  YYSYMBOL_statement_list = 749,           /* statement_list  */
  YYSYMBOL_750_34 = 750,                   /* @34  */
  YYSYMBOL_751_35 = 751,                   /* @35  */
  YYSYMBOL_statements = 752,               /* statements  */
  YYSYMBOL_statement = 753,                /* statement  */
  YYSYMBOL_accept_statement = 754,         /* accept_statement  */
  YYSYMBOL_755_36 = 755,                   /* $@36  */
  YYSYMBOL_accept_body = 756,              /* accept_body  */
  YYSYMBOL_opt_at_line_column = 757,       /* opt_at_line_column  */
  YYSYMBOL_line_number = 758,              /* line_number  */
  YYSYMBOL_column_number = 759,            /* column_number  */
  YYSYMBOL_opt_accp_attr = 760,            /* opt_accp_attr  */
  YYSYMBOL_accp_attrs = 761,               /* accp_attrs  */
  YYSYMBOL_accp_attr = 762,                /* accp_attr  */
  YYSYMBOL_end_accept = 763,               /* end_accept  */
  YYSYMBOL_add_statement = 764,            /* add_statement  */
  YYSYMBOL_765_37 = 765,                   /* $@37  */
  YYSYMBOL_add_body = 766,                 /* add_body  */
  YYSYMBOL_add_to = 767,                   /* add_to  */
  YYSYMBOL_end_add = 768,                  /* end_add  */
  YYSYMBOL_allocate_statement = 769,       /* allocate_statement  */
  YYSYMBOL_770_38 = 770,                   /* $@38  */
  YYSYMBOL_allocate_body = 771,            /* allocate_body  */
  YYSYMBOL_allocate_returning = 772,       /* allocate_returning  */
  YYSYMBOL_alter_statement = 773,          /* alter_statement  */
  YYSYMBOL_774_39 = 774,                   /* $@39  */
  YYSYMBOL_alter_options = 775,            /* alter_options  */
  YYSYMBOL_alter_option = 776,             /* alter_option  */
  YYSYMBOL__proceed_to = 777,              /* _proceed_to  */
  YYSYMBOL_call_statement = 778,           /* call_statement  */
  YYSYMBOL_779_40 = 779,                   /* $@40  */
  YYSYMBOL_call_using = 780,               /* call_using  */
  YYSYMBOL_781_41 = 781,                   /* $@41  */
  YYSYMBOL_call_param_list = 782,          /* call_param_list  */
  YYSYMBOL_call_param = 783,               /* call_param  */
  YYSYMBOL_call_type = 784,                /* call_type  */
  YYSYMBOL_call_returning = 785,           /* call_returning  */
  YYSYMBOL_call_on_exception = 786,        /* call_on_exception  */
  YYSYMBOL_787_42 = 787,                   /* $@42  */
  YYSYMBOL_call_not_on_exception = 788,    /* call_not_on_exception  */
  YYSYMBOL_789_43 = 789,                   /* $@43  */
  YYSYMBOL_end_call = 790,                 /* end_call  */
  YYSYMBOL_cancel_statement = 791,         /* cancel_statement  */
  YYSYMBOL_792_44 = 792,                   /* $@44  */
  YYSYMBOL_cancel_list = 793,              /* cancel_list  */
  YYSYMBOL_close_statement = 794,          /* close_statement  */
  YYSYMBOL_795_45 = 795,                   /* $@45  */
  YYSYMBOL_close_list = 796,               /* close_list  */
  YYSYMBOL_close_option = 797,             /* close_option  */
  YYSYMBOL_reel_or_unit = 798,             /* reel_or_unit  */
  YYSYMBOL_compute_statement = 799,        /* compute_statement  */
  YYSYMBOL_800_46 = 800,                   /* $@46  */
  YYSYMBOL_compute_body = 801,             /* compute_body  */
  YYSYMBOL_end_compute = 802,              /* end_compute  */
  YYSYMBOL_comp_equal = 803,               /* comp_equal  */
  YYSYMBOL_commit_statement = 804,         /* commit_statement  */
  YYSYMBOL_continue_statement = 805,       /* continue_statement  */
  YYSYMBOL_delete_statement = 806,         /* delete_statement  */
  YYSYMBOL_807_47 = 807,                   /* $@47  */
  YYSYMBOL_end_delete = 808,               /* end_delete  */
  YYSYMBOL_delete_file_statement = 809,    /* delete_file_statement  */
  YYSYMBOL_810_48 = 810,                   /* $@48  */
  YYSYMBOL_display_statement = 811,        /* display_statement  */
  YYSYMBOL_812_49 = 812,                   /* $@49  */
  YYSYMBOL_display_body = 813,             /* display_body  */
  YYSYMBOL_with_clause = 814,              /* with_clause  */
  YYSYMBOL_disp_attrs = 815,               /* disp_attrs  */
  YYSYMBOL_disp_attr = 816,                /* disp_attr  */
  YYSYMBOL_end_display = 817,              /* end_display  */
  YYSYMBOL_divide_statement = 818,         /* divide_statement  */
  YYSYMBOL_819_50 = 819,                   /* $@50  */
  YYSYMBOL_divide_body = 820,              /* divide_body  */
  YYSYMBOL_end_divide = 821,               /* end_divide  */
  YYSYMBOL_entry_statement = 822,          /* entry_statement  */
  YYSYMBOL_823_51 = 823,                   /* $@51  */
  YYSYMBOL_evaluate_statement = 824,       /* evaluate_statement  */
  YYSYMBOL_825_52 = 825,                   /* $@52  */
  YYSYMBOL_evaluate_subject_list = 826,    /* evaluate_subject_list  */
  YYSYMBOL_evaluate_subject = 827,         /* evaluate_subject  */
  YYSYMBOL_evaluate_condition_list = 828,  /* evaluate_condition_list  */
  YYSYMBOL_evaluate_case_list = 829,       /* evaluate_case_list  */
  YYSYMBOL_evaluate_case = 830,            /* evaluate_case  */
  YYSYMBOL_831_53 = 831,                   /* $@53  */
  YYSYMBOL_evaluate_other = 832,           /* evaluate_other  */
  YYSYMBOL_833_54 = 833,                   /* $@54  */
  YYSYMBOL_evaluate_when_list = 834,       /* evaluate_when_list  */
  YYSYMBOL_evaluate_object_list = 835,     /* evaluate_object_list  */
  YYSYMBOL_evaluate_object = 836,          /* evaluate_object  */
  YYSYMBOL_opt_evaluate_thru_expr = 837,   /* opt_evaluate_thru_expr  */
  YYSYMBOL_end_evaluate = 838,             /* end_evaluate  */
  YYSYMBOL_exit_statement = 839,           /* exit_statement  */
  YYSYMBOL_840_55 = 840,                   /* $@55  */
  YYSYMBOL_exit_body = 841,                /* exit_body  */
  YYSYMBOL_free_statement = 842,           /* free_statement  */
  YYSYMBOL_843_56 = 843,                   /* $@56  */
  YYSYMBOL_generate_statement = 844,       /* generate_statement  */
  YYSYMBOL_845_57 = 845,                   /* $@57  */
  YYSYMBOL_goto_statement = 846,           /* goto_statement  */
  YYSYMBOL_847_58 = 847,                   /* $@58  */
  YYSYMBOL_goto_depending = 848,           /* goto_depending  */
  YYSYMBOL_goback_statement = 849,         /* goback_statement  */
  YYSYMBOL_850_59 = 850,                   /* $@59  */
  YYSYMBOL_if_statement = 851,             /* if_statement  */
  YYSYMBOL_852_60 = 852,                   /* $@60  */
  YYSYMBOL_853_61 = 853,                   /* $@61  */
  YYSYMBOL_if_else_sentence = 854,         /* if_else_sentence  */
  YYSYMBOL_855_62 = 855,                   /* $@62  */
  YYSYMBOL_end_if = 856,                   /* end_if  */
  YYSYMBOL_initialize_statement = 857,     /* initialize_statement  */
  YYSYMBOL_858_63 = 858,                   /* $@63  */
  YYSYMBOL_initialize_filler = 859,        /* initialize_filler  */
  YYSYMBOL_initialize_value = 860,         /* initialize_value  */
  YYSYMBOL_initialize_replacing = 861,     /* initialize_replacing  */
  YYSYMBOL_initialize_replacing_list = 862, /* initialize_replacing_list  */
  YYSYMBOL_initialize_replacing_item = 863, /* initialize_replacing_item  */
  YYSYMBOL_initialize_category = 864,      /* initialize_category  */
  YYSYMBOL_initialize_default = 865,       /* initialize_default  */
  YYSYMBOL_initiate_statement = 866,       /* initiate_statement  */
  YYSYMBOL_867_64 = 867,                   /* $@64  */
  YYSYMBOL_inspect_statement = 868,        /* inspect_statement  */
  YYSYMBOL_869_65 = 869,                   /* $@65  */
  YYSYMBOL_send_identifier = 870,          /* send_identifier  */
  YYSYMBOL_inspect_list = 871,             /* inspect_list  */
  YYSYMBOL_inspect_item = 872,             /* inspect_item  */
  YYSYMBOL_inspect_tallying = 873,         /* inspect_tallying  */
  YYSYMBOL_874_66 = 874,                   /* $@66  */
  YYSYMBOL_tallying_list = 875,            /* tallying_list  */
  YYSYMBOL_tallying_item = 876,            /* tallying_item  */
  YYSYMBOL_inspect_replacing = 877,        /* inspect_replacing  */
  YYSYMBOL_replacing_list = 878,           /* replacing_list  */
  YYSYMBOL_replacing_item = 879,           /* replacing_item  */
  YYSYMBOL_rep_keyword = 880,              /* rep_keyword  */
  YYSYMBOL_replacing_region = 881,         /* replacing_region  */
  YYSYMBOL_inspect_converting = 882,       /* inspect_converting  */
  YYSYMBOL_inspect_region = 883,           /* inspect_region  */
  YYSYMBOL__initial = 884,                 /* _initial  */
  YYSYMBOL_merge_statement = 885,          /* merge_statement  */
  YYSYMBOL_886_67 = 886,                   /* $@67  */
  YYSYMBOL_move_statement = 887,           /* move_statement  */
  YYSYMBOL_888_68 = 888,                   /* $@68  */
  YYSYMBOL_move_body = 889,                /* move_body  */
  YYSYMBOL_multiply_statement = 890,       /* multiply_statement  */
  YYSYMBOL_891_69 = 891,                   /* $@69  */
  YYSYMBOL_multiply_body = 892,            /* multiply_body  */
  YYSYMBOL_end_multiply = 893,             /* end_multiply  */
  YYSYMBOL_open_statement = 894,           /* open_statement  */
  YYSYMBOL_895_70 = 895,                   /* $@70  */
  YYSYMBOL_open_list = 896,                /* open_list  */
  YYSYMBOL_open_mode = 897,                /* open_mode  */
  YYSYMBOL_open_sharing = 898,             /* open_sharing  */
  YYSYMBOL_open_option = 899,              /* open_option  */
  YYSYMBOL_perform_statement = 900,        /* perform_statement  */
  YYSYMBOL_901_71 = 901,                   /* $@71  */
  YYSYMBOL_perform_body = 902,             /* perform_body  */
  YYSYMBOL_903_72 = 903,                   /* $@72  */
  YYSYMBOL_end_perform = 904,              /* end_perform  */
  YYSYMBOL_perform_procedure = 905,        /* perform_procedure  */
  YYSYMBOL_perform_option = 906,           /* perform_option  */
  YYSYMBOL_perform_test = 907,             /* perform_test  */
  YYSYMBOL_perform_varying_list = 908,     /* perform_varying_list  */
  YYSYMBOL_perform_varying = 909,          /* perform_varying  */
  YYSYMBOL_read_statement = 910,           /* read_statement  */
  YYSYMBOL_911_73 = 911,                   /* $@73  */
  YYSYMBOL_read_into = 912,                /* read_into  */
  YYSYMBOL_with_lock = 913,                /* with_lock  */
  YYSYMBOL_read_key = 914,                 /* read_key  */
  YYSYMBOL_read_handler = 915,             /* read_handler  */
  YYSYMBOL_end_read = 916,                 /* end_read  */
  YYSYMBOL_release_statement = 917,        /* release_statement  */
  YYSYMBOL_918_74 = 918,                   /* $@74  */
  YYSYMBOL_return_statement = 919,         /* return_statement  */
  YYSYMBOL_920_75 = 920,                   /* $@75  */
  YYSYMBOL_end_return = 921,               /* end_return  */
  YYSYMBOL_rewrite_statement = 922,        /* rewrite_statement  */
  YYSYMBOL_923_76 = 923,                   /* $@76  */
  YYSYMBOL_write_lock = 924,               /* write_lock  */
  YYSYMBOL_end_rewrite = 925,              /* end_rewrite  */
  YYSYMBOL_rollback_statement = 926,       /* rollback_statement  */
  YYSYMBOL_search_statement = 927,         /* search_statement  */
  YYSYMBOL_928_77 = 928,                   /* $@77  */
  YYSYMBOL_search_body = 929,              /* search_body  */
  YYSYMBOL_930_78 = 930,                   /* $@78  */
  YYSYMBOL_search_varying = 931,           /* search_varying  */
  YYSYMBOL_search_at_end = 932,            /* search_at_end  */
  YYSYMBOL_933_79 = 933,                   /* $@79  */
  YYSYMBOL_search_whens = 934,             /* search_whens  */
  YYSYMBOL_search_when = 935,              /* search_when  */
  YYSYMBOL_936_80 = 936,                   /* $@80  */
  YYSYMBOL_end_search = 937,               /* end_search  */
  YYSYMBOL_set_statement = 938,            /* set_statement  */
  YYSYMBOL_939_81 = 939,                   /* $@81  */
  YYSYMBOL_set_body = 940,                 /* set_body  */
  YYSYMBOL_set_environment = 941,          /* set_environment  */
  YYSYMBOL_set_to = 942,                   /* set_to  */
  YYSYMBOL_set_up_down = 943,              /* set_up_down  */
  YYSYMBOL_up_or_down = 944,               /* up_or_down  */
  YYSYMBOL_set_to_on_off_sequence = 945,   /* set_to_on_off_sequence  */
  YYSYMBOL_set_to_on_off = 946,            /* set_to_on_off  */
  YYSYMBOL_set_to_true_false_sequence = 947, /* set_to_true_false_sequence  */
  YYSYMBOL_set_to_true_false = 948,        /* set_to_true_false  */
  YYSYMBOL_sort_statement = 949,           /* sort_statement  */
  YYSYMBOL_950_82 = 950,                   /* $@82  */
  YYSYMBOL_sort_body = 951,                /* sort_body  */
  YYSYMBOL_952_83 = 952,                   /* $@83  */
  YYSYMBOL_sort_key_list = 953,            /* sort_key_list  */
  YYSYMBOL_opt_key_list = 954,             /* opt_key_list  */
  YYSYMBOL_sort_duplicates = 955,          /* sort_duplicates  */
  YYSYMBOL_sort_collating = 956,           /* sort_collating  */
  YYSYMBOL_sort_input = 957,               /* sort_input  */
  YYSYMBOL_sort_output = 958,              /* sort_output  */
  YYSYMBOL_start_statement = 959,          /* start_statement  */
  YYSYMBOL_960_84 = 960,                   /* $@84  */
  YYSYMBOL_961_85 = 961,                   /* @85  */
  YYSYMBOL_start_key = 962,                /* start_key  */
  YYSYMBOL_start_op = 963,                 /* start_op  */
  YYSYMBOL_end_start = 964,                /* end_start  */
  YYSYMBOL_stop_statement = 965,           /* stop_statement  */
  YYSYMBOL_966_86 = 966,                   /* $@86  */
  YYSYMBOL_967_87 = 967,                   /* $@87  */
  YYSYMBOL_stop_returning = 968,           /* stop_returning  */
  YYSYMBOL_string_statement = 969,         /* string_statement  */
  YYSYMBOL_970_88 = 970,                   /* $@88  */
  YYSYMBOL_string_item_list = 971,         /* string_item_list  */
  YYSYMBOL_string_item = 972,              /* string_item  */
  YYSYMBOL_opt_with_pointer = 973,         /* opt_with_pointer  */
  YYSYMBOL_end_string = 974,               /* end_string  */
  YYSYMBOL_subtract_statement = 975,       /* subtract_statement  */
  YYSYMBOL_976_89 = 976,                   /* $@89  */
  YYSYMBOL_subtract_body = 977,            /* subtract_body  */
  YYSYMBOL_end_subtract = 978,             /* end_subtract  */
  YYSYMBOL_suppress_statement = 979,       /* suppress_statement  */
  YYSYMBOL__printing = 980,                /* _printing  */
  YYSYMBOL_terminate_statement = 981,      /* terminate_statement  */
  YYSYMBOL_982_90 = 982,                   /* $@90  */
  YYSYMBOL_transform_statement = 983,      /* transform_statement  */
  YYSYMBOL_984_91 = 984,                   /* $@91  */
  YYSYMBOL_unlock_statement = 985,         /* unlock_statement  */
  YYSYMBOL_986_92 = 986,                   /* $@92  */
  YYSYMBOL_opt_record = 987,               /* opt_record  */
  YYSYMBOL_unstring_statement = 988,       /* unstring_statement  */
  YYSYMBOL_989_93 = 989,                   /* $@93  */
  YYSYMBOL_unstring_delimited = 990,       /* unstring_delimited  */
  YYSYMBOL_unstring_delimited_list = 991,  /* unstring_delimited_list  */
  YYSYMBOL_unstring_delimited_item = 992,  /* unstring_delimited_item  */
  YYSYMBOL_unstring_into = 993,            /* unstring_into  */
  YYSYMBOL_unstring_into_item = 994,       /* unstring_into_item  */
  YYSYMBOL_unstring_into_delimiter = 995,  /* unstring_into_delimiter  */
  YYSYMBOL_unstring_into_count = 996,      /* unstring_into_count  */
  YYSYMBOL_unstring_tallying = 997,        /* unstring_tallying  */
  YYSYMBOL_end_unstring = 998,             /* end_unstring  */
  YYSYMBOL_use_statement = 999,            /* use_statement  */
  YYSYMBOL_use_exception = 1000,           /* use_exception  */
  YYSYMBOL_use_global = 1001,              /* use_global  */
  YYSYMBOL_use_exception_target = 1002,    /* use_exception_target  */
  YYSYMBOL__after = 1003,                  /* _after  */
  YYSYMBOL__standard = 1004,               /* _standard  */
  YYSYMBOL_exception_or_error = 1005,      /* exception_or_error  */
  YYSYMBOL_exception_or_overflow = 1006,   /* exception_or_overflow  */
  YYSYMBOL_not_exception_or_overflow = 1007, /* not_exception_or_overflow  */
  YYSYMBOL__procedure = 1008,              /* _procedure  */
  YYSYMBOL_use_debugging = 1009,           /* use_debugging  */
  YYSYMBOL_use_debugging_target = 1010,    /* use_debugging_target  */
  YYSYMBOL_use_reporting = 1011,           /* use_reporting  */
  YYSYMBOL_write_statement = 1012,         /* write_statement  */
  YYSYMBOL_1013_94 = 1013,                 /* $@94  */
  YYSYMBOL_write_from = 1014,              /* write_from  */
  YYSYMBOL_write_option = 1015,            /* write_option  */
  YYSYMBOL_before_or_after = 1016,         /* before_or_after  */
  YYSYMBOL_write_handler = 1017,           /* write_handler  */
  YYSYMBOL_end_write = 1018,               /* end_write  */
  YYSYMBOL_on_accp_exception = 1019,       /* on_accp_exception  */
  YYSYMBOL_on_disp_exception = 1020,       /* on_disp_exception  */
  YYSYMBOL_opt_on_exception = 1021,        /* opt_on_exception  */
  YYSYMBOL_1022_95 = 1022,                 /* $@95  */
  YYSYMBOL_opt_not_on_exception = 1023,    /* opt_not_on_exception  */
  YYSYMBOL_1024_96 = 1024,                 /* $@96  */
  YYSYMBOL_on_size_error = 1025,           /* on_size_error  */
  YYSYMBOL_opt_on_size_error = 1026,       /* opt_on_size_error  */
  YYSYMBOL_1027_97 = 1027,                 /* $@97  */
  YYSYMBOL_opt_not_on_size_error = 1028,   /* opt_not_on_size_error  */
  YYSYMBOL_1029_98 = 1029,                 /* $@98  */
  YYSYMBOL_on_overflow = 1030,             /* on_overflow  */
  YYSYMBOL_opt_on_overflow = 1031,         /* opt_on_overflow  */
  YYSYMBOL_1032_99 = 1032,                 /* $@99  */
  YYSYMBOL_opt_not_on_overflow = 1033,     /* opt_not_on_overflow  */
  YYSYMBOL_1034_100 = 1034,                /* $@100  */
  YYSYMBOL_at_end = 1035,                  /* at_end  */
  YYSYMBOL_at_end_sentence = 1036,         /* at_end_sentence  */
  YYSYMBOL_1037_101 = 1037,                /* $@101  */
  YYSYMBOL_not_at_end_sentence = 1038,     /* not_at_end_sentence  */
  YYSYMBOL_1039_102 = 1039,                /* $@102  */
  YYSYMBOL_at_eop = 1040,                  /* at_eop  */
  YYSYMBOL_at_eop_sentence = 1041,         /* at_eop_sentence  */
  YYSYMBOL_1042_103 = 1042,                /* $@103  */
  YYSYMBOL_not_at_eop_sentence = 1043,     /* not_at_eop_sentence  */
  YYSYMBOL_1044_104 = 1044,                /* $@104  */
  YYSYMBOL_opt_invalid_key = 1045,         /* opt_invalid_key  */
  YYSYMBOL_invalid_key = 1046,             /* invalid_key  */
  YYSYMBOL_invalid_key_sentence = 1047,    /* invalid_key_sentence  */
  YYSYMBOL_1048_105 = 1048,                /* $@105  */
  YYSYMBOL_not_invalid_key_sentence = 1049, /* not_invalid_key_sentence  */
  YYSYMBOL_1050_106 = 1050,                /* $@106  */
  YYSYMBOL__opt_scroll_lines = 1051,       /* _opt_scroll_lines  */
  YYSYMBOL_condition = 1052,               /* condition  */
  YYSYMBOL_expr = 1053,                    /* expr  */
  YYSYMBOL_partial_expr = 1054,            /* partial_expr  */
  YYSYMBOL_1055_107 = 1055,                /* $@107  */
  YYSYMBOL_expr_tokens = 1056,             /* expr_tokens  */
  YYSYMBOL_expr_token = 1057,              /* expr_token  */
  YYSYMBOL_eq = 1058,                      /* eq  */
  YYSYMBOL_gt = 1059,                      /* gt  */
  YYSYMBOL_lt = 1060,                      /* lt  */
  YYSYMBOL_ge = 1061,                      /* ge  */
  YYSYMBOL_le = 1062,                      /* le  */
  YYSYMBOL_exp_list = 1063,                /* exp_list  */
  YYSYMBOL_e_sep = 1064,                   /* e_sep  */
  YYSYMBOL_exp = 1065,                     /* exp  */
  YYSYMBOL_linage_counter = 1066,          /* linage_counter  */
  YYSYMBOL_arithmetic_x_list = 1067,       /* arithmetic_x_list  */
  YYSYMBOL_arithmetic_x = 1068,            /* arithmetic_x  */
  YYSYMBOL_record_name = 1069,             /* record_name  */
  YYSYMBOL_table_name = 1070,              /* table_name  */
  YYSYMBOL_file_name_list = 1071,          /* file_name_list  */
  YYSYMBOL_file_name = 1072,               /* file_name  */
  YYSYMBOL_mnemonic_name_list = 1073,      /* mnemonic_name_list  */
  YYSYMBOL_mnemonic_name = 1074,           /* mnemonic_name  */
  YYSYMBOL_procedure_name_list = 1075,     /* procedure_name_list  */
  YYSYMBOL_procedure_name = 1076,          /* procedure_name  */
  YYSYMBOL_label = 1077,                   /* label  */
  YYSYMBOL_integer_label = 1078,           /* integer_label  */
  YYSYMBOL_reference_list = 1079,          /* reference_list  */
  YYSYMBOL_reference = 1080,               /* reference  */
  YYSYMBOL_no_reference_list = 1081,       /* no_reference_list  */
  YYSYMBOL_opt_reference = 1082,           /* opt_reference  */
  YYSYMBOL_reference_or_literal = 1083,    /* reference_or_literal  */
  YYSYMBOL_undefined_word = 1084,          /* undefined_word  */
  YYSYMBOL_target_x_list = 1085,           /* target_x_list  */
  YYSYMBOL_target_x = 1086,                /* target_x  */
  YYSYMBOL_x_list = 1087,                  /* x_list  */
  YYSYMBOL_x = 1088,                       /* x  */
  YYSYMBOL_arith_x = 1089,                 /* arith_x  */
  YYSYMBOL_prog_or_entry = 1090,           /* prog_or_entry  */
  YYSYMBOL_alnum_or_id = 1091,             /* alnum_or_id  */
  YYSYMBOL_simple_value = 1092,            /* simple_value  */
  YYSYMBOL_simple_all_value = 1093,        /* simple_all_value  */
  YYSYMBOL_id_or_lit = 1094,               /* id_or_lit  */
  YYSYMBOL_id_or_lit_or_func = 1095,       /* id_or_lit_or_func  */
  YYSYMBOL_num_id_or_lit = 1096,           /* num_id_or_lit  */
  YYSYMBOL_identifier = 1097,              /* identifier  */
  YYSYMBOL_identifier_1 = 1098,            /* identifier_1  */
  YYSYMBOL_qualified_word = 1099,          /* qualified_word  */
  YYSYMBOL_subref = 1100,                  /* subref  */
  YYSYMBOL_refmod = 1101,                  /* refmod  */
  YYSYMBOL_integer = 1102,                 /* integer  */
  YYSYMBOL_literal = 1103,                 /* literal  */
  YYSYMBOL_basic_literal = 1104,           /* basic_literal  */
  YYSYMBOL_basic_value = 1105,             /* basic_value  */
  YYSYMBOL_function = 1106,                /* function  */
  YYSYMBOL_func_refmod = 1107,             /* func_refmod  */
  YYSYMBOL_func_args = 1108,               /* func_args  */
  YYSYMBOL_list_func_args = 1109,          /* list_func_args  */
  YYSYMBOL_trim_args = 1110,               /* trim_args  */
  YYSYMBOL_numvalc_args = 1111,            /* numvalc_args  */
  YYSYMBOL_locale_dt_args = 1112,          /* locale_dt_args  */
  YYSYMBOL_not_const_word = 1113,          /* not_const_word  */
  YYSYMBOL_flag_all = 1114,                /* flag_all  */
  YYSYMBOL_flag_duplicates = 1115,         /* flag_duplicates  */
  YYSYMBOL_flag_initialized = 1116,        /* flag_initialized  */
  YYSYMBOL_flag_next = 1117,               /* flag_next  */
  YYSYMBOL_flag_not = 1118,                /* flag_not  */
  YYSYMBOL_flag_optional = 1119,           /* flag_optional  */
  YYSYMBOL_flag_rounded = 1120,            /* flag_rounded  */
  YYSYMBOL_flag_separate = 1121,           /* flag_separate  */
  YYSYMBOL_in_of = 1122,                   /* in_of  */
  YYSYMBOL_records = 1123,                 /* records  */
  YYSYMBOL_with_dups = 1124,               /* with_dups  */
  YYSYMBOL_coll_sequence = 1125,           /* coll_sequence  */
  YYSYMBOL__advancing = 1126,              /* _advancing  */
  YYSYMBOL__also = 1127,                   /* _also  */
  YYSYMBOL__are = 1128,                    /* _are  */
  YYSYMBOL__area = 1129,                   /* _area  */
  YYSYMBOL__as = 1130,                     /* _as  */
  YYSYMBOL__at = 1131,                     /* _at  */
  YYSYMBOL__binary = 1132,                 /* _binary  */
  YYSYMBOL__by = 1133,                     /* _by  */
  YYSYMBOL__character = 1134,              /* _character  */
  YYSYMBOL__characters = 1135,             /* _characters  */
  YYSYMBOL__contains = 1136,               /* _contains  */
  YYSYMBOL__data = 1137,                   /* _data  */
  YYSYMBOL__file = 1138,                   /* _file  */
  YYSYMBOL__for = 1139,                    /* _for  */
  YYSYMBOL__from = 1140,                   /* _from  */
  YYSYMBOL__in = 1141,                     /* _in  */
  YYSYMBOL__is = 1142,                     /* _is  */
  YYSYMBOL__is_are = 1143,                 /* _is_are  */
  YYSYMBOL__key = 1144,                    /* _key  */
  YYSYMBOL__line_or_lines = 1145,          /* _line_or_lines  */
  YYSYMBOL__lines = 1146,                  /* _lines  */
  YYSYMBOL__literal = 1147,                /* _literal  */
  YYSYMBOL__mode = 1148,                   /* _mode  */
  YYSYMBOL__number = 1149,                 /* _number  */
  YYSYMBOL__of = 1150,                     /* _of  */
  YYSYMBOL__on = 1151,                     /* _on  */
  YYSYMBOL__in_order = 1152,               /* _in_order  */
  YYSYMBOL__other = 1153,                  /* _other  */
  YYSYMBOL__program = 1154,                /* _program  */
  YYSYMBOL__record = 1155,                 /* _record  */
  YYSYMBOL__right = 1156,                  /* _right  */
  YYSYMBOL__set = 1157,                    /* _set  */
  YYSYMBOL__sign = 1158,                   /* _sign  */
  YYSYMBOL__sign_is = 1159,                /* _sign_is  */
  YYSYMBOL__size = 1160,                   /* _size  */
  YYSYMBOL__status = 1161,                 /* _status  */
  YYSYMBOL__tape = 1162,                   /* _tape  */
  YYSYMBOL__than = 1163,                   /* _than  */
  YYSYMBOL__then = 1164,                   /* _then  */
  YYSYMBOL__times = 1165,                  /* _times  */
  YYSYMBOL__to = 1166,                     /* _to  */
  YYSYMBOL__when = 1167,                   /* _when  */
  YYSYMBOL__with = 1168,                   /* _with  */
  YYSYMBOL_exec_sql_statement = 1169       /* exec_sql_statement  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int16 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   5340

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  464
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  706
/* YYNRULES -- Number of rules.  */
#define YYNRULES  1556
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  2294

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   705


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int16 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,   463,     2,
     459,   458,   452,   450,     2,   451,   456,   453,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,   462,     2,
     461,   457,   460,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,   455,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,    82,    83,    84,
      85,    86,    87,    88,    89,    90,    91,    92,    93,    94,
      95,    96,    97,    98,    99,   100,   101,   102,   103,   104,
     105,   106,   107,   108,   109,   110,   111,   112,   113,   114,
     115,   116,   117,   118,   119,   120,   121,   122,   123,   124,
     125,   126,   127,   128,   129,   130,   131,   132,   133,   134,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   162,   163,   164,
     165,   166,   167,   168,   169,   170,   171,   172,   173,   174,
     175,   176,   177,   178,   179,   180,   181,   182,   183,   184,
     185,   186,   187,   188,   189,   190,   191,   192,   193,   194,
     195,   196,   197,   198,   199,   200,   201,   202,   203,   204,
     205,   206,   207,   208,   209,   210,   211,   212,   213,   214,
     215,   216,   217,   218,   219,   220,   221,   222,   223,   224,
     225,   226,   227,   228,   229,   230,   231,   232,   233,   234,
     235,   236,   237,   238,   239,   240,   241,   242,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   292,   293,   294,
     295,   296,   297,   298,   299,   300,   301,   302,   303,   304,
     305,   306,   307,   308,   309,   310,   311,   312,   313,   314,
     315,   316,   317,   318,   319,   320,   321,   322,   323,   324,
     325,   326,   327,   328,   329,   330,   331,   332,   333,   334,
     335,   336,   337,   338,   339,   340,   341,   342,   343,   344,
     345,   346,   347,   348,   349,   350,   351,   352,   353,   354,
     355,   356,   357,   358,   359,   360,   361,   362,   363,   364,
     365,   366,   367,   368,   369,   370,   371,   372,   373,   374,
     375,   376,   377,   378,   379,   380,   381,   382,   383,   384,
     385,   386,   387,   388,   389,   390,   391,   392,   393,   394,
     395,   396,   397,   398,   399,   400,   401,   402,   403,   404,
     405,   406,   407,   408,   409,   410,   411,   412,   413,   414,
     415,   416,   417,   418,   419,   420,   421,   422,   423,   424,
     425,   426,   427,   428,   429,   430,   431,   432,   433,   434,
     435,   436,   437,   438,   439,   440,   441,   442,   443,   444,
     445,   446,   447,   448,   449,   454
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   775,   775,   775,   819,   820,   824,   825,   830,   831,
     829,   844,   845,   843,   858,   859,   857,   864,   865,   866,
     869,   870,   898,   924,   956,   955,  1001,  1045,  1046,  1050,
    1051,  1054,  1055,  1059,  1066,  1073,  1077,  1081,  1093,  1094,
    1104,  1105,  1114,  1115,  1119,  1120,  1121,  1122,  1131,  1134,
    1135,  1136,  1137,  1141,  1148,  1157,  1160,  1161,  1162,  1163,
    1167,  1168,  1172,  1173,  1174,  1178,  1185,  1186,  1190,  1197,
    1209,  1212,  1213,  1217,  1218,  1222,  1226,  1233,  1234,  1244,
    1247,  1248,  1249,  1253,  1254,  1258,  1259,  1260,  1261,  1262,
    1263,  1264,  1265,  1266,  1267,  1268,  1275,  1286,  1285,  1297,
    1296,  1305,  1319,  1333,  1347,  1363,  1364,  1368,  1369,  1373,
    1384,  1385,  1393,  1392,  1404,  1405,  1406,  1407,  1408,  1416,
    1417,  1422,  1423,  1425,  1424,  1436,  1437,  1441,  1442,  1443,
    1444,  1445,  1446,  1450,  1451,  1452,  1453,  1454,  1455,  1462,
    1473,  1485,  1486,  1490,  1491,  1498,  1507,  1508,  1512,  1513,
    1527,  1542,  1609,  1620,  1627,  1634,  1640,  1647,  1648,  1652,
    1651,  1661,  1660,  1676,  1677,  1680,  1681,  1686,  1685,  1706,
    1707,  1711,  1712,  1713,  1714,  1715,  1716,  1717,  1718,  1719,
    1720,  1721,  1722,  1723,  1724,  1725,  1732,  1736,  1741,  1748,
    1749,  1750,  1753,  1754,  1758,  1765,  1766,  1773,  1793,  1794,
    1800,  1804,  1805,  1806,  1813,  1833,  1876,  1876,  1880,  1884,
    1900,  1901,  1902,  1908,  1918,  1927,  1929,  1930,  1936,  1940,
    1941,  1942,  1945,  1946,  1947,  1951,  1955,  1956,  1962,  1963,
    1967,  1976,  1985,  1994,  2003,  2018,  2028,  2035,  2044,  2082,
    2089,  2090,  2097,  2101,  2102,  2103,  2109,  2116,  2117,  2120,
    2121,  2122,  2123,  2127,  2128,  2132,  2133,  2139,  2164,  2165,
    2166,  2167,  2173,  2180,  2181,  2185,  2188,  2189,  2195,  2196,
    2197,  2201,  2205,  2209,  2213,  2217,  2227,  2228,  2242,  2243,
    2243,  2246,  2245,  2258,  2259,  2263,  2275,  2284,  2288,  2289,
    2299,  2298,  2316,  2317,  2321,  2328,  2335,  2336,  2337,  2338,
    2339,  2340,  2341,  2342,  2343,  2344,  2351,  2355,  2355,  2355,
    2361,  2373,  2398,  2422,  2423,  2430,  2431,  2435,  2436,  2443,
    2450,  2451,  2458,  2462,  2471,  2472,  2478,  2488,  2506,  2507,
    2511,  2512,  2513,  2517,  2524,  2531,  2541,  2548,  2566,  2570,
    2581,  2582,  2582,  2593,  2594,  2598,  2598,  2615,  2616,  2618,
    2619,  2620,  2624,  2631,  2638,  2640,  2639,  2665,  2664,  2690,
    2694,  2701,  2703,  2725,  2730,  2736,  2745,  2753,  2754,  2762,
    2763,  2764,  2768,  2788,  2792,  2801,  2802,  2803,  2804,  2805,
    2806,  2807,  2808,  2809,  2810,  2811,  2812,  2813,  2814,  2815,
    2816,  2823,  2845,  2867,  2868,  2880,  2900,  2907,  2908,  2912,
    2913,  2914,  2919,  2924,  2925,  2926,  2927,  2928,  2929,  2930,
    2931,  2936,  2941,  2942,  2943,  2944,  2945,  2946,  2947,  2948,
    2949,  2950,  2951,  2952,  2953,  2954,  2955,  2956,  2957,  2958,
    2959,  2967,  2975,  2983,  2990,  2995,  3005,  3006,  3007,  3011,
    3028,  3029,  3032,  3033,  3039,  3039,  3042,  3066,  3082,  3083,
    3087,  3088,  3091,  3091,  3094,  3101,  3102,  3107,  3117,  3124,
    3127,  3128,  3129,  3136,  3143,  3168,  3172,  3172,  3177,  3178,
    3182,  3183,  3186,  3187,  3200,  3212,  3232,  3245,  3255,  3257,
    3256,  3277,  3278,  3278,  3291,  3293,  3292,  3304,  3305,  3309,
    3310,  3319,  3326,  3329,  3333,  3337,  3338,  3339,  3346,  3347,
    3351,  3354,  3354,  3357,  3358,  3364,  3369,  3370,  3373,  3374,
    3377,  3378,  3381,  3382,  3385,  3386,  3390,  3391,  3392,  3396,
    3397,  3400,  3401,  3405,  3409,  3410,  3414,  3415,  3416,  3417,
    3418,  3419,  3420,  3421,  3422,  3423,  3424,  3425,  3426,  3427,
    3428,  3429,  3433,  3437,  3438,  3439,  3440,  3441,  3442,  3443,
    3447,  3451,  3452,  3453,  3457,  3458,  3462,  3466,  3471,  3475,
    3479,  3483,  3484,  3488,  3489,  3493,  3494,  3495,  3498,  3498,
    3498,  3501,  3505,  3508,  3508,  3511,  3518,  3519,  3519,  3529,
    3531,  3545,  3530,  3572,  3574,  3573,  3580,  3579,  3588,  3589,
    3594,  3601,  3603,  3607,  3617,  3619,  3627,  3635,  3664,  3695,
    3697,  3707,  3712,  3723,  3724,  3724,  3751,  3752,  3756,  3757,
    3758,  3759,  3775,  3787,  3819,  3856,  3868,  3872,  3873,  3882,
    3886,  3882,  3899,  3920,  3924,  3925,  3926,  3927,  3928,  3929,
    3930,  3931,  3932,  3933,  3934,  3935,  3936,  3937,  3938,  3939,
    3940,  3941,  3942,  3943,  3944,  3945,  3946,  3947,  3948,  3949,
    3950,  3951,  3952,  3953,  3954,  3955,  3956,  3957,  3958,  3959,
    3960,  3961,  3962,  3963,  3964,  3965,  3966,  3967,  3968,  3969,
    3970,  3971,  3972,  3973,  3974,  3997,  3996,  4009,  4013,  4017,
    4021,  4025,  4029,  4033,  4037,  4041,  4045,  4049,  4053,  4057,
    4061,  4065,  4069,  4073,  4080,  4081,  4082,  4083,  4084,  4085,
    4089,  4093,  4094,  4097,  4098,  4102,  4103,  4107,  4108,  4109,
    4110,  4111,  4112,  4113,  4114,  4118,  4122,  4126,  4131,  4132,
    4133,  4134,  4135,  4136,  4140,  4141,  4150,  4150,  4156,  4160,
    4164,  4170,  4171,  4175,  4176,  4185,  4185,  4190,  4194,  4201,
    4202,  4211,  4211,  4216,  4217,  4221,  4227,  4227,  4235,  4235,
    4245,  4247,  4246,  4255,  4256,  4261,  4268,  4275,  4277,  4281,
    4289,  4300,  4301,  4302,  4307,  4311,  4310,  4322,  4326,  4325,
    4336,  4337,  4346,  4346,  4350,  4351,  4355,  4367,  4367,  4371,
    4372,  4383,  4384,  4385,  4386,  4387,  4390,  4390,  4398,  4398,
    4404,  4411,  4412,  4415,  4415,  4422,  4435,  4448,  4448,  4459,
    4460,  4469,  4469,  4489,  4488,  4501,  4505,  4509,  4513,  4517,
    4521,  4525,  4530,  4534,  4541,  4542,  4543,  4547,  4548,  4553,
    4554,  4555,  4556,  4557,  4558,  4559,  4560,  4561,  4562,  4566,
    4570,  4574,  4579,  4580,  4584,  4585,  4594,  4594,  4600,  4604,
    4608,  4612,  4616,  4623,  4624,  4633,  4633,  4655,  4654,  4673,
    4674,  4685,  4694,  4699,  4707,  4736,  4737,  4743,  4742,  4758,
    4762,  4761,  4776,  4777,  4782,  4783,  4794,  4823,  4824,  4825,
    4828,  4829,  4833,  4834,  4843,  4843,  4848,  4849,  4857,  4865,
    4873,  4891,  4916,  4916,  4929,  4929,  4942,  4942,  4951,  4955,
    4968,  4968,  4981,  4983,  4981,  4994,  4999,  5003,  5002,  5016,
    5017,  5026,  5026,  5034,  5035,  5039,  5040,  5041,  5045,  5046,
    5051,  5052,  5057,  5061,  5062,  5063,  5064,  5065,  5066,  5067,
    5071,  5072,  5081,  5081,  5094,  5093,  5103,  5104,  5105,  5109,
    5110,  5114,  5115,  5116,  5122,  5122,  5127,  5128,  5132,  5133,
    5134,  5135,  5136,  5137,  5143,  5147,  5148,  5152,  5157,  5161,
    5162,  5163,  5164,  5165,  5169,  5195,  5208,  5209,  5213,  5213,
    5221,  5221,  5231,  5231,  5236,  5240,  5252,  5252,  5258,  5262,
    5269,  5270,  5279,  5279,  5283,  5284,  5298,  5299,  5300,  5301,
    5305,  5306,  5310,  5311,  5312,  5324,  5324,  5329,  5334,  5333,
    5343,  5350,  5351,  5355,  5360,  5369,  5372,  5376,  5381,  5388,
    5395,  5396,  5400,  5401,  5406,  5418,  5418,  5445,  5446,  5450,
    5451,  5455,  5459,  5463,  5467,  5474,  5475,  5481,  5482,  5483,
    5487,  5488,  5497,  5497,  5512,  5512,  5523,  5524,  5533,  5533,
    5550,  5551,  5555,  5562,  5563,  5572,  5585,  5585,  5591,  5596,
    5595,  5606,  5607,  5611,  5613,  5612,  5623,  5624,  5629,  5628,
    5639,  5640,  5649,  5649,  5654,  5655,  5656,  5657,  5658,  5664,
    5673,  5677,  5686,  5693,  5694,  5700,  5701,  5705,  5714,  5715,
    5719,  5723,  5735,  5735,  5741,  5740,  5757,  5760,  5781,  5782,
    5785,  5786,  5790,  5791,  5796,  5801,  5809,  5821,  5826,  5834,
    5850,  5851,  5850,  5871,  5872,  5880,  5881,  5882,  5883,  5884,
    5888,  5889,  5898,  5898,  5903,  5903,  5910,  5911,  5912,  5921,
    5921,  5930,  5931,  5935,  5936,  5937,  5941,  5942,  5946,  5947,
    5956,  5956,  5962,  5966,  5970,  5977,  5978,  5987,  5994,  5995,
    6003,  6003,  6016,  6016,  6032,  6032,  6041,  6043,  6044,  6053,
    6053,  6063,  6064,  6069,  6070,  6075,  6082,  6083,  6088,  6095,
    6096,  6100,  6101,  6105,  6106,  6110,  6111,  6120,  6121,  6122,
    6126,  6150,  6153,  6161,  6171,  6176,  6181,  6186,  6193,  6194,
    6197,  6198,  6202,  6202,  6206,  6206,  6210,  6210,  6213,  6214,
    6218,  6225,  6226,  6230,  6242,  6242,  6259,  6260,  6265,  6268,
    6272,  6276,  6283,  6284,  6287,  6288,  6289,  6293,  6294,  6307,
    6315,  6322,  6324,  6323,  6333,  6335,  6334,  6349,  6353,  6355,
    6354,  6365,  6367,  6366,  6383,  6389,  6391,  6390,  6400,  6402,
    6401,  6417,  6422,  6427,  6437,  6436,  6448,  6447,  6463,  6468,
    6473,  6483,  6482,  6494,  6493,  6508,  6509,  6513,  6518,  6523,
    6533,  6532,  6544,  6543,  6560,  6563,  6575,  6582,  6589,  6589,
    6599,  6600,  6602,  6603,  6604,  6605,  6606,  6607,  6609,  6610,
    6611,  6612,  6613,  6614,  6616,  6617,  6619,  6620,  6621,  6624,
    6626,  6627,  6628,  6630,  6631,  6632,  6634,  6635,  6637,  6638,
    6639,  6640,  6641,  6643,  6644,  6645,  6646,  6647,  6648,  6650,
    6651,  6652,  6653,  6654,  6655,  6657,  6658,  6661,  6661,  6661,
    6662,  6662,  6663,  6663,  6664,  6664,  6664,  6665,  6665,  6665,
    6670,  6671,  6674,  6675,  6676,  6680,  6681,  6682,  6683,  6684,
    6685,  6686,  6687,  6688,  6699,  6711,  6726,  6727,  6732,  6738,
    6760,  6780,  6784,  6800,  6814,  6815,  6820,  6826,  6827,  6832,
    6841,  6842,  6843,  6847,  6858,  6859,  6863,  6873,  6874,  6878,
    6879,  6883,  6884,  6890,  6910,  6911,  6915,  6916,  6920,  6921,
    6925,  6926,  6927,  6928,  6929,  6930,  6931,  6932,  6933,  6937,
    6938,  6939,  6940,  6941,  6942,  6943,  6947,  6948,  6952,  6953,
    6957,  6958,  6962,  6963,  6974,  6975,  6979,  6980,  6981,  6985,
    6986,  6987,  6995,  6999,  7000,  7001,  7002,  7006,  7007,  7011,
    7021,  7035,  7058,  7070,  7071,  7081,  7082,  7086,  7087,  7088,
    7089,  7090,  7091,  7092,  7100,  7104,  7108,  7112,  7116,  7120,
    7124,  7128,  7132,  7136,  7140,  7144,  7151,  7152,  7153,  7157,
    7158,  7162,  7163,  7168,  7175,  7182,  7192,  7199,  7209,  7216,
    7230,  7240,  7241,  7245,  7246,  7250,  7251,  7255,  7256,  7257,
    7261,  7262,  7266,  7267,  7271,  7272,  7276,  7277,  7284,  7284,
    7285,  7285,  7286,  7286,  7287,  7287,  7289,  7289,  7290,  7290,
    7291,  7291,  7292,  7292,  7293,  7293,  7294,  7294,  7295,  7295,
    7296,  7296,  7297,  7297,  7298,  7298,  7299,  7299,  7300,  7300,
    7301,  7301,  7302,  7302,  7303,  7303,  7304,  7304,  7305,  7305,
    7306,  7306,  7306,  7307,  7307,  7308,  7308,  7308,  7309,  7309,
    7310,  7310,  7311,  7311,  7312,  7312,  7313,  7313,  7314,  7314,
    7315,  7315,  7315,  7316,  7316,  7317,  7317,  7318,  7318,  7319,
    7319,  7320,  7320,  7321,  7321,  7322,  7322,  7322,  7323,  7323,
    7324,  7324,  7325,  7325,  7326,  7326,  7327,  7327,  7328,  7328,
    7329,  7329,  7331,  7331,  7332,  7332,  7339
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "ACCEPT", "ACCESS",
  "ADD", "ADDRESS", "ADVANCING", "AFTER", "ALL", "ALLOCATE", "ALPHABET",
  "ALPHABETIC", "\"ALPHABETIC-LOWER\"", "\"ALPHABETIC-UPPER\"",
  "ALPHANUMERIC", "\"ALPHANUMERIC-EDITED\"", "ALSO", "ALTER", "ALTERNATE",
  "AND", "ANY", "APPLY", "ARE", "AREA", "\"ARGUMENT-NUMBER\"",
  "\"ARGUMENT-VALUE\"", "AS", "ASCENDING", "ASSIGN", "AT", "AUTO",
  "AUTOMATIC", "\"BACKGROUND-COLOR\"", "BASED", "BEFORE", "BELL", "BINARY",
  "\"BINARY-C-LONG\"", "\"BINARY-CHAR\"", "\"BINARY-DOUBLE\"",
  "\"BINARY-LONG\"", "\"BINARY-SHORT\"", "BLANK", "\"BLANK-LINE\"",
  "\"BLANK-SCREEN\"", "BLINK", "BLOCK", "BOTTOM", "BY", "\"BYTE-LENGTH\"",
  "CALL", "CANCEL", "CH", "CHAINING", "CHARACTER", "CHARACTERS", "CLASS",
  "CLASS_NAME", "CLOSE", "\"CLOSE-NOFEED\"", "CODE", "\"CODE-SET\"",
  "COLLATING", "COL", "COLS", "COLUMN", "COLUMNS", "COMMA",
  "\"COMMAND-LINE\"", "\"comma delimiter\"", "COMMIT",
  "\"COMMITMENT-CONTROL\"", "COMMON", "COMP", "COMPUTE", "\"COMP-1\"",
  "\"COMP-2\"", "\"COMP-3\"", "\"COMP-4\"", "\"COMP-5\"", "\"COMP-X\"",
  "\"FUNCTION CONCATENATE\"", "CONFIGURATION", "CONSTANT", "CONTAINS",
  "CONTENT", "CONTINUE", "CONTROL", "CONTROLS", "\"CONTROL FOOTING\"",
  "\"CONTROL HEADING\"", "CONVERTING", "\"CORE-INDEX\"", "CORRESPONDING",
  "COUNT", "CRT", "CURRENCY", "\"FUNCTION CURRENT-DATE\"", "CURSOR",
  "CYCLE", "\"CYL-OVERFLOW\"", "DATA", "DATE", "DAY", "\"DAY-OF-WEEK\"",
  "DE", "DEBUGGING", "\"DECIMAL-POINT\"", "DECLARATIVES", "DEFAULT",
  "DELETE", "DELIMITED", "DELIMITER", "DEPENDING", "DESCENDING", "DETAIL",
  "DISK", "DISPLAY", "DIVIDE", "DIVISION", "DOWN", "DUPLICATES", "DYNAMIC",
  "EBCDIC", "ELSE", "END", "\"END-ACCEPT\"", "\"END-ADD\"", "\"END-CALL\"",
  "\"END-COMPUTE\"", "\"END-DELETE\"", "\"END-DISPLAY\"", "\"END-DIVIDE\"",
  "\"END-EVALUATE\"", "\"END FUNCTION\"", "\"END-IF\"", "\"END-MULTIPLY\"",
  "\"END-PERFORM\"", "\"END PROGRAM\"", "\"END-READ\"", "\"END-RETURN\"",
  "\"END-REWRITE\"", "\"END-SEARCH\"", "\"END-START\"", "\"END-STRING\"",
  "\"END-SUBTRACT\"", "\"END-UNSTRING\"", "\"END-WRITE\"", "ENTRY",
  "ENVIRONMENT", "\"ENVIRONMENT-NAME\"", "\"ENVIRONMENT-VALUE\"", "EOL",
  "EOP", "EOS", "EQUAL", "EQUALS", "ERASE", "ERROR", "ESCAPE", "EVALUATE",
  "\"EVENT-STATUS\"", "EXCEPTION", "EXCLUSIVE", "EXIT", "EXTEND",
  "EXTERNAL", "FD", "\"FILE-CONTROL\"", "\"FILE-ID\"", "FILLER", "FINAL",
  "FIRST", "FOOTING", "FOR", "\"FOREGROUND-COLOR\"", "FOREVER",
  "\"FORMS-OVERLAY\"", "FREE", "FROM", "FULL", "FUNCTION",
  "\"FUNCTION-ID\"", "\"FUNCTION\"", "GE", "GENERATE", "GIVING", "GLOBAL",
  "GO", "GOBACK", "GREATER", "GROUP", "HEADING", "HIGHLIGHT",
  "\"HIGH-VALUE\"", "IDENTIFICATION", "IF", "IGNORE", "IGNORING", "IN",
  "INDEX", "INDEXED", "INDICATE", "INITIALIZE", "INITIALIZED", "INITIATE",
  "INPUT", "\"INPUT-OUTPUT\"", "INSPECT", "INTO", "INTRINSIC", "INVALID",
  "\"INVALID KEY\"", "IS", "\"I-O\"", "\"I-O-CONTROL\"", "JUSTIFIED",
  "KEY", "LABEL", "LAST", "\"LAST DETAIL\"", "LE", "LEADING", "LEFT",
  "LENGTH", "LESS", "LEVEL_NUMBER_WORD", "LEVEL88_NUMBER_WORD", "LIMIT",
  "LIMITS", "LINAGE", "\"LINAGE-COUNTER\"", "LINE", "LINES", "LINKAGE",
  "\"Literal\"", "LOCALE", "\"FUNCTION LOCALE\"", "\"LOCAL-STORAGE\"",
  "LOCK", "\"FUNCTION LOWER-CASE\"", "LOWLIGHT", "\"LOW-VALUE\"", "MANUAL",
  "MEMORY", "MERGE", "MINUS", "\"MNEMONIC NAME\"", "MODE", "MOVE",
  "MULTIPLE", "MULTIPLY", "NATIONAL", "\"NATIONAL-EDITED\"", "NATIVE",
  "NE", "NEGATIVE", "NEXT", "\"NEXT SENTENCE\"", "NO", "NOMINAL", "NOT",
  "\"NOT END\"", "\"NOT EOP\"", "\"NOT EXCEPTION\"", "\"NOT INVALID KEY\"",
  "\"NOT OVERFLOW\"", "\"NOT SIZE ERROR\"", "\"NO ADVANCING\"", "NUMBER",
  "NUMBERS", "NUMERIC", "\"NUMERIC-EDITED\"", "\"FUNCTION NUMVALC\"",
  "\"OBJECT-COMPUTER\"", "OCCURS", "OF", "OFF", "OMITTED", "ON", "ONLY",
  "OPEN", "OPTIONAL", "OR", "ORDER", "ORGANIZATION", "OTHER", "OUTPUT",
  "OVERFLOW", "OVERLINE", "\"PACKED-DECIMAL\"", "PADDING", "PAGE",
  "\"PAGE FOOTING\"", "\"PAGE HEADING\"", "PARAGRAPH", "PERFORM",
  "PICTURE", "PLUS", "POINTER", "POSITION", "POSITIVE", "PRESENT",
  "PREVIOUS", "PRINTER", "PRINTING", "PROCEDURE", "PROCEDURES", "PROCEED",
  "PROGRAM", "\"PROGRAM-ID\"", "\"Program name\"", "\"PROGRAM-POINTER\"",
  "PROMPT", "QUOTE", "RANDOM", "RD", "READ", "RECORD", "RECORDING",
  "RECORDS", "RECURSIVE", "REDEFINES", "REEL", "REFERENCE", "RELATIVE",
  "RELEASE", "REMAINDER", "REMOVAL", "RENAMES", "REPLACING", "REPORT",
  "REPORTING", "REPORTS", "\"REPORT FOOTING\"", "\"REPORT HEADING\"",
  "REPOSITORY", "REQUIRED", "RESERVE", "RETURN", "RETURNING",
  "\"FUNCTION REVERSE\"", "\"REVERSE-VIDEO\"", "REWIND", "REWRITE",
  "RIGHT", "ROLLBACK", "ROUNDED", "RUN", "SAME", "SCREEN",
  "\"SCREEN-CONTROL\"", "SCROLL", "SD", "SEARCH", "SECTION", "SECURE",
  "\"SEGMENT-LIMIT\"", "SELECT", "\"semi-colon\"", "SENTENCE", "SEPARATE",
  "SEQUENCE", "SEQUENTIAL", "SET", "SHARING", "SIGN", "SIGNED",
  "\"SIGNED-INT\"", "\"SIGNED-LONG\"", "\"SIGNED-SHORT\"", "SIZE",
  "\"SIZE ERROR\"", "SORT", "\"SORT-MERGE\"", "SOURCE",
  "\"SOURCE-COMPUTER\"", "SPACE", "\"SPECIAL-NAMES\"", "STANDARD",
  "\"STANDARD-1\"", "\"STANDARD-2\"", "START", "STATUS", "STOP", "STRING",
  "\"FUNCTION SUBSTITUTE\"", "\"FUNCTION SUBSTITUTE-CASE\"", "SUBTRACT",
  "SUM", "SUPPRESS", "SYMBOLIC", "SYNCHRONIZED", "TALLYING", "TAPE",
  "TERMINATE", "TEST", "THAN", "THEN", "THRU", "TIME", "TIMES", "TO",
  "\"FALSE\"", "\"FILE\"", "\"INITIAL\"", "\"NULL\"", "\"TRUE\"", "TOP",
  "TRACKS", "TRAILING", "TRANSFORM", "\"FUNCTION TRIM\"", "TYPE",
  "UNDERLINE", "UNIT", "UNLOCK", "UNSIGNED", "\"UNSIGNED-INT\"",
  "\"UNSIGNED-LONG\"", "\"UNSIGNED-SHORT\"", "UNSTRING", "UNTIL", "UP",
  "UPDATE", "UPON", "\"UPON ARGUMENT-NUMBER\"", "\"UPON COMMAND-LINE\"",
  "\"UPON ENVIRONMENT-NAME\"", "\"UPON ENVIRONMENT-VALUE\"",
  "\"FUNCTION UPPER-CASE\"", "USAGE", "USE", "USING", "VALUE", "VARYING",
  "WAIT", "WHEN", "\"FUNCTION WHEN-COMPILED\"", "\"WHEN OTHER\"", "WITH",
  "\"Identifier\"", "WORDS", "\"WORKING-STORAGE\"", "WRITE", "YYYYDDD",
  "YYYYMMDD", "ZERO", "\"EXEC SQL statement\"", "'+'", "'-'", "'*'", "'/'",
  "UNARY_SIGN", "'^'", "'.'", "'='", "')'", "'('", "'>'", "'<'", "':'",
  "'&'", "$accept", "start", "$@1", "nested_list", "source_element",
  "program_definition", "$@2", "$@3", "program_mandatory", "$@4", "$@5",
  "function_definition", "$@6", "$@7", "nested_prog", "end_program",
  "end_mandatory", "end_function", "identification_division", "$@8",
  "function_division", "program_name", "as_literal", "program_type",
  "program_type_clause", "_init_or_recurs", "environment_division",
  "configuration_section", "configuration_list", "configuration_paragraph",
  "source_computer_paragraph", "source_computer_entry",
  "with_debugging_mode", "computer_name", "object_computer_paragraph",
  "object_computer_entry", "object_clauses_list", "object_clauses",
  "object_computer_memory", "object_char_or_word",
  "object_computer_sequence", "object_computer_segment",
  "repository_paragraph", "opt_repository", "repository_list",
  "repository_name", "repository_literal_list", "special_names_paragraph",
  "opt_special_names", "special_name_list", "special_name",
  "mnemonic_name_clause", "$@9", "$@10",
  "special_name_mnemonic_on_off_list",
  "special_name_mnemonic_on_off_list_mandatory",
  "special_name_mnemonic_on_off", "on_or_off", "alphabet_name_clause",
  "$@11", "alphabet_definition", "alphabet_literal_list",
  "alphabet_literal", "@12", "alphabet_also_sequence", "alphabet_lits",
  "alphabet_also_literal", "symbolic_characters_clause",
  "symbolic_characters_list", "char_list", "integer_list",
  "class_name_clause", "class_item_list", "class_item", "locale_clause",
  "currency_sign_clause", "decimal_point_clause", "cursor_clause",
  "crt_status_clause", "screen_control", "event_status",
  "input_output_section", "$@13", "$@14", "file_control_paragraph",
  "file_control_sequence", "file_control_entry", "$@15",
  "select_clause_sequence", "select_clause", "assign_clause", "_device",
  "_ext_clause", "assignment_name", "assignment_device_name_list",
  "access_mode_clause", "access_mode", "alternative_record_key_clause",
  "split_key_list", "$@16", "split_key", "key_is_eq",
  "collating_sequence_clause", "file_status_clause", "file_or_sort",
  "lock_mode_clause", "lock_mode", "lock_with", "lock_records",
  "organization_clause", "organization", "padding_character_clause",
  "record_delimiter_clause", "record_key_clause", "relative_key_clause",
  "reserve_clause", "sharing_clause", "sharing_option",
  "nominal_key_clause", "i_o_control_paragraph", "opt_i_o_control",
  "i_o_control_list", "i_o_control_clause", "same_clause", "same_option",
  "multiple_file_tape_clause", "multiple_file_list", "multiple_file",
  "multiple_file_position", "apply_clause_list", "apply_clause",
  "data_division", "file_section", "$@17", "$@18",
  "file_description_sequence", "file_description",
  "file_description_sequence_without_type", "file_type",
  "file_description_entry", "@19", "file_description_clause_sequence",
  "file_description_clause", "block_contains_clause",
  "_records_or_characters", "record_clause", "record_depending",
  "opt_from_integer", "opt_to_integer", "label_records_clause",
  "label_option", "value_of_clause", "valueof_name", "data_records_clause",
  "linage_clause", "linage_sequence", "linage_lines", "linage_footing",
  "linage_top", "linage_bottom", "recording_mode_clause",
  "code_set_clause", "report_clause", "working_storage_section", "$@20",
  "record_description_list", "record_description_list_1", "$@21",
  "record_description_list_2", "exec_sql_data_statement",
  "data_description", "$@22", "$@23", "level_number", "level_number_88",
  "_maybe_next_level_number", "entry_name", "const_name", "const_global",
  "lit_or_length", "constant_entry", "data_description_clause_sequence",
  "data_description_clause", "redefines_clause", "external_clause",
  "as_extname", "global_clause", "picture_clause", "usage_clause", "usage",
  "sign_clause", "occurs_key_spec", "occurs_clause", "occurs_to_integer",
  "occurs_depending", "_occurs_keys", "occurs_keys", "occurs_key",
  "occurs_key_list", "ascending_or_descending", "_occurs_indexed",
  "occurs_indexed", "occurs_index_list", "occurs_index",
  "justified_clause", "synchronized_clause", "left_or_right",
  "blank_clause", "based_clause", "value_clause", "value_cond_clause",
  "$@24", "value_item_list", "value_item", "false_is", "renames_clause",
  "any_length_clause", "varying_clause", "local_storage_section", "$@25",
  "linkage_section", "$@26", "report_section", "$@27",
  "opt_report_description_list", "report_description_list",
  "report_description_entry", "report_description_options",
  "report_description_option", "control_clause", "control_field_list",
  "_final", "identifier_list", "page_limit_clause", "heading_clause",
  "first_detail", "last_heading", "last_detail", "footing_clause",
  "page_line_column", "line_or_lines", "report_group_description_list",
  "report_group_description_entry", "report_group_options",
  "report_group_option", "type_clause", "type_option", "next_group_clause",
  "column_clause", "sum_clause_list", "sum_clause", "ref_id_exp",
  "present_when_condition", "line_clause", "line_keyword_clause",
  "report_line_integer_list", "line_or_plus", "_numbers", "source_clause",
  "group_indicate_clause", "_indicate", "report_name", "screen_section",
  "$@28", "procedure_division", "$@29", "$@30", "procedure_using_chaining",
  "$@31", "$@32", "procedure_param_list", "procedure_param",
  "procedure_type", "size_optional", "procedure_optional",
  "procedure_returning", "procedure_declaratives", "$@33",
  "procedure_list", "procedure", "section_header", "paragraph_header",
  "invalid_statement", "section_name", "opt_segment", "statement_list",
  "@34", "@35", "statements", "statement", "accept_statement", "$@36",
  "accept_body", "opt_at_line_column", "line_number", "column_number",
  "opt_accp_attr", "accp_attrs", "accp_attr", "end_accept",
  "add_statement", "$@37", "add_body", "add_to", "end_add",
  "allocate_statement", "$@38", "allocate_body", "allocate_returning",
  "alter_statement", "$@39", "alter_options", "alter_option",
  "_proceed_to", "call_statement", "$@40", "call_using", "$@41",
  "call_param_list", "call_param", "call_type", "call_returning",
  "call_on_exception", "$@42", "call_not_on_exception", "$@43", "end_call",
  "cancel_statement", "$@44", "cancel_list", "close_statement", "$@45",
  "close_list", "close_option", "reel_or_unit", "compute_statement",
  "$@46", "compute_body", "end_compute", "comp_equal", "commit_statement",
  "continue_statement", "delete_statement", "$@47", "end_delete",
  "delete_file_statement", "$@48", "display_statement", "$@49",
  "display_body", "with_clause", "disp_attrs", "disp_attr", "end_display",
  "divide_statement", "$@50", "divide_body", "end_divide",
  "entry_statement", "$@51", "evaluate_statement", "$@52",
  "evaluate_subject_list", "evaluate_subject", "evaluate_condition_list",
  "evaluate_case_list", "evaluate_case", "$@53", "evaluate_other", "$@54",
  "evaluate_when_list", "evaluate_object_list", "evaluate_object",
  "opt_evaluate_thru_expr", "end_evaluate", "exit_statement", "$@55",
  "exit_body", "free_statement", "$@56", "generate_statement", "$@57",
  "goto_statement", "$@58", "goto_depending", "goback_statement", "$@59",
  "if_statement", "$@60", "$@61", "if_else_sentence", "$@62", "end_if",
  "initialize_statement", "$@63", "initialize_filler", "initialize_value",
  "initialize_replacing", "initialize_replacing_list",
  "initialize_replacing_item", "initialize_category", "initialize_default",
  "initiate_statement", "$@64", "inspect_statement", "$@65",
  "send_identifier", "inspect_list", "inspect_item", "inspect_tallying",
  "$@66", "tallying_list", "tallying_item", "inspect_replacing",
  "replacing_list", "replacing_item", "rep_keyword", "replacing_region",
  "inspect_converting", "inspect_region", "_initial", "merge_statement",
  "$@67", "move_statement", "$@68", "move_body", "multiply_statement",
  "$@69", "multiply_body", "end_multiply", "open_statement", "$@70",
  "open_list", "open_mode", "open_sharing", "open_option",
  "perform_statement", "$@71", "perform_body", "$@72", "end_perform",
  "perform_procedure", "perform_option", "perform_test",
  "perform_varying_list", "perform_varying", "read_statement", "$@73",
  "read_into", "with_lock", "read_key", "read_handler", "end_read",
  "release_statement", "$@74", "return_statement", "$@75", "end_return",
  "rewrite_statement", "$@76", "write_lock", "end_rewrite",
  "rollback_statement", "search_statement", "$@77", "search_body", "$@78",
  "search_varying", "search_at_end", "$@79", "search_whens", "search_when",
  "$@80", "end_search", "set_statement", "$@81", "set_body",
  "set_environment", "set_to", "set_up_down", "up_or_down",
  "set_to_on_off_sequence", "set_to_on_off", "set_to_true_false_sequence",
  "set_to_true_false", "sort_statement", "$@82", "sort_body", "$@83",
  "sort_key_list", "opt_key_list", "sort_duplicates", "sort_collating",
  "sort_input", "sort_output", "start_statement", "$@84", "@85",
  "start_key", "start_op", "end_start", "stop_statement", "$@86", "$@87",
  "stop_returning", "string_statement", "$@88", "string_item_list",
  "string_item", "opt_with_pointer", "end_string", "subtract_statement",
  "$@89", "subtract_body", "end_subtract", "suppress_statement",
  "_printing", "terminate_statement", "$@90", "transform_statement",
  "$@91", "unlock_statement", "$@92", "opt_record", "unstring_statement",
  "$@93", "unstring_delimited", "unstring_delimited_list",
  "unstring_delimited_item", "unstring_into", "unstring_into_item",
  "unstring_into_delimiter", "unstring_into_count", "unstring_tallying",
  "end_unstring", "use_statement", "use_exception", "use_global",
  "use_exception_target", "_after", "_standard", "exception_or_error",
  "exception_or_overflow", "not_exception_or_overflow", "_procedure",
  "use_debugging", "use_debugging_target", "use_reporting",
  "write_statement", "$@94", "write_from", "write_option",
  "before_or_after", "write_handler", "end_write", "on_accp_exception",
  "on_disp_exception", "opt_on_exception", "$@95", "opt_not_on_exception",
  "$@96", "on_size_error", "opt_on_size_error", "$@97",
  "opt_not_on_size_error", "$@98", "on_overflow", "opt_on_overflow",
  "$@99", "opt_not_on_overflow", "$@100", "at_end", "at_end_sentence",
  "$@101", "not_at_end_sentence", "$@102", "at_eop", "at_eop_sentence",
  "$@103", "not_at_eop_sentence", "$@104", "opt_invalid_key",
  "invalid_key", "invalid_key_sentence", "$@105",
  "not_invalid_key_sentence", "$@106", "_opt_scroll_lines", "condition",
  "expr", "partial_expr", "$@107", "expr_tokens", "expr_token", "eq", "gt",
  "lt", "ge", "le", "exp_list", "e_sep", "exp", "linage_counter",
  "arithmetic_x_list", "arithmetic_x", "record_name", "table_name",
  "file_name_list", "file_name", "mnemonic_name_list", "mnemonic_name",
  "procedure_name_list", "procedure_name", "label", "integer_label",
  "reference_list", "reference", "no_reference_list", "opt_reference",
  "reference_or_literal", "undefined_word", "target_x_list", "target_x",
  "x_list", "x", "arith_x", "prog_or_entry", "alnum_or_id", "simple_value",
  "simple_all_value", "id_or_lit", "id_or_lit_or_func", "num_id_or_lit",
  "identifier", "identifier_1", "qualified_word", "subref", "refmod",
  "integer", "literal", "basic_literal", "basic_value", "function",
  "func_refmod", "func_args", "list_func_args", "trim_args",
  "numvalc_args", "locale_dt_args", "not_const_word", "flag_all",
  "flag_duplicates", "flag_initialized", "flag_next", "flag_not",
  "flag_optional", "flag_rounded", "flag_separate", "in_of", "records",
  "with_dups", "coll_sequence", "_advancing", "_also", "_are", "_area",
  "_as", "_at", "_binary", "_by", "_character", "_characters", "_contains",
  "_data", "_file", "_for", "_from", "_in", "_is", "_is_are", "_key",
  "_line_or_lines", "_lines", "_literal", "_mode", "_number", "_of", "_on",
  "_in_order", "_other", "_program", "_record", "_right", "_set", "_sign",
  "_sign_is", "_size", "_status", "_tape", "_than", "_then", "_times",
  "_to", "_when", "_with", "exec_sql_statement", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-1744)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1555)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
   -1744,   366,    31, -1744,   163,   206,   146, -1744, -1744, -1744,
     571,   571,   672,   672, -1744, -1744,   635, -1744, -1744, -1744,
   -1744,   814,   814,   408,   786,   786,   671,   439, -1744,   853,
     858, -1744, -1744, -1744, -1744,   -63,   636,   965,   474,   724,
     724, -1744,   603,   235,   676,   682,   787,   716, -1744,   204,
    1067,   867,  1099, -1744,   -69, -1744, -1744,   936, -1744, -1744,
   -1744,   808, -1744, -1744, -1744,   914,   839, -1744,    47, -1744,
      37,   571,   672, -1744, -1744, -1744, -1744,   831, -1744,  1141,
     112,   859,   960,  1095,   898, -1744, -1744,  1010,   672, -1744,
   -1744, -1744,   902,   903,   908,   909,   913, -1744, -1744, -1744,
   -1744, -1744,  1011,   918,  1162,  1098,   976,   781, -1744,   382,
   -1744, -1744, -1744,    60, -1744, -1744,   934,  1033,  1158, -1744,
     387,   335, -1744,    69,    69,   952,   948,   949,   786, -1744,
     592,  1218,    43,  1240,  1123, -1744, -1744,   967, -1744,  1145,
    1152,  1032,  1159,  1035, -1744,  1044, -1744, -1744, -1744,  1417,
   -1744, -1744, -1744, -1744, -1744, -1744,   987,  1088,  1113, -1744,
     898, -1744, -1744,   997, -1744, -1744,    92, -1744,  -120,   -90,
      98, -1744, -1744, -1744, -1744,  1075,  1234, -1744,   541, -1744,
     659, -1744, -1744, -1744, -1744,    40,   135, -1744,   -68, -1744,
   -1744, -1744,   993,   679,  1343,  1012,  1234,  1234,  1012,  1071,
    1091,  1234,  1234,  1234,  1234,  1234,  1012,  1234,  1403,  1234,
   -1744,   886, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744,  1012,  1011,   112,  1021, -1744,
    1021,  1021, -1744,  1224,  1021, -1744,  1379, -1744,  1290,   387,
     335, -1744,  1013,  1112,  1121,   335,  1015,   547, -1744,   998,
    1048, -1744,  1234,  1101,  1191, -1744, -1744,  1366,   724,  1234,
    1246, -1744,   695, -1744, -1744,  1117, -1744,  1234,  1265, -1744,
     857, -1744, -1744, -1744, -1744,  1028,  1236, -1744, -1744,  1012,
    1012,  1234,  1234, -1744,  1234,  1021,  1418,  1012,  1012,  1021,
    1234,  1021, -1744,  1012,   -16, -1744, -1744, -1744, -1744,   709,
    1021, -1744, -1744,  1021,  1207,  1078,  1211, -1744,   898, -1744,
     898, -1744, -1744,   335, -1744,  1036,  1138, -1744, -1744, -1744,
   -1744, -1744,   998, -1744, -1744, -1744,   -58,    -5, -1744, -1744,
    1379,  1234,   983,   983,  1234,     6,  1248,  1234,  1475,  1225,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744,   502,   613,  1234, -1744,  1057,  1045, -1744,   867,  1246,
   -1744, -1744, -1744, -1744,  1021, -1744, -1744, -1744, -1744, -1744,
    1234, -1744, -1744,   838,  1021,  1269, -1744, -1744, -1744, -1744,
   -1744,  1021, -1744, -1744,    48, -1744, -1744,  1004, -1744, -1744,
   -1744, -1744,  1021, -1744,  1021,  1232,  1021,   898, -1744,  1214,
     898, -1744, -1744,   335, -1744,  1060, -1744, -1744,  1433, -1744,
    1434, -1744, -1744,  1246,  1081,  1234,  1475,  1021,   -66,   -62,
    1246,  1089, -1744,  1234,  1087, -1744,  1087,   -43, -1744, -1744,
   -1744, -1744, -1744,  1246, -1744, -1744, -1744,    44,    11, -1744,
     575, -1744, -1744, -1744, -1744, -1744, -1744, -1744,   838, -1744,
    1132, -1744, -1744, -1744, -1744, -1744, -1744,  1246, -1744, -1744,
    1004, -1744,  1149, -1744,   961, -1744,  1021,  1021,  1021, -1744,
    1246, -1744, -1744, -1744,  1217, -1744, -1744,   811,  1103,  1133,
   -1744, -1744, -1744,  1021, -1744, -1744, -1744, -1744, -1744, -1744,
    1306,    72,  1342,  1102, -1744, -1744, -1744,  1234,  1234, -1744,
   -1744,  2482,   672, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,   574, -1744,
      52, -1744,   838,  1246, -1744, -1744, -1744,  1234,  1004, -1744,
    1248,  1226,  1144, -1744,  1185,  1248,  1332,  1234,  1497,   278,
     -30,    18, -1744,  1114, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744,  1169, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744,  1234,  1021, -1744,  1087, -1744,  1217,
   -1744, -1744,  2119,  1527,  1371,   256, -1744,  1246,    61, -1744,
   -1744, -1744,  1246, -1744, -1744,  1188, -1744,   -35,   -35,  2624,
   -1744,  1107, -1744, -1744, -1744, -1744,  1209,  3348,  1110, -1744,
   -1744,   574, -1744, -1744,  1012, -1744,  1234,  1332, -1744,   132,
   -1744,  1234, -1744,  1234,   871, -1744,  1234, -1744,  1234,  1204,
    1234,  1234, -1744,  1417,    93,  1234,  1139, -1744, -1744, -1744,
    1349, -1744, -1744,   559,   598,   652,   668,   710,  1148, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,  1237, -1744,
   -1744,  1246, -1744, -1744, -1744, -1744,  1021,  1021,  1374, -1744,
   -1744, -1744,    -3, -1744, -1744, -1744,  1234,  1234,  1021, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744,   847,   117, -1744,
      95, -1744,   711, -1744, -1744, -1744, -1744,   247,  1403, -1744,
      57, -1744, -1744, -1744, -1744,  1480, -1744,  1354, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,  1189, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744,  1144, -1744,  1305, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744,   480, -1744, -1744,
    1287, -1744, -1744, -1744, -1744,   725, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744,   815, -1744, -1744,   285,  1234, -1744,
   -1744,   409,   125,  1021,  1558, -1744, -1744,   -62,  1216, -1744,
    1021,  1021, -1744,  1312,  1312,  1319, -1744,  1021, -1744,   142,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744,  1154, -1744, -1744,  1203, -1744,  1150,  1208, -1744,
   -1744, -1744, -1744,  2203,   711,  1430, -1744,  1584, -1744,  1250,
    1250,   838,  1159,  1159, -1744, -1744,  1153, -1744,   711, -1744,
    1215, -1744, -1744, -1744, -1744, -1744,    35,  1443, -1744, -1744,
    1133,  1246,  1172, -1744,  1174,  1021,  1989,  1183,    89,  2846,
    1618, -1744,  4489,   898,  1228,  4501,  4489,  1395,   758,   921,
      64,  1021, -1744, -1744,  1498, -1744,    64,  1021,  1555,  1021,
    3837,  4489, -1744,  2419,   898,  1021,   898,  1021,    46,    58,
    1021,   898, -1744, -1744,  4010,  4125, -1744, -1744,  1021,  1021,
     898,  1021, -1744,   911,  1528,  1021, -1744, -1744, -1744, -1744,
   -1744, -1744,  1621, -1744, -1744, -1744, -1744, -1744,  1021,     7,
      30,   633,  1198, -1744,  1198, -1744, -1744, -1744, -1744,   166,
   -1744, -1744, -1744, -1744, -1744,  1021,  1234,  1468,  1468,   256,
   -1744, -1744, -1744, -1744,  1454, -1744,  1246,  1239,  3526,  1184,
   -1744,  1021, -1744, -1744,  4489,  1408, -1744,  1497, -1744, -1744,
   -1744,  1021,  1021,   838,  1148, -1744,   711,   -62,   -62,  1620,
    1403, -1744, -1744, -1744,  1521,   663,  1159,  1192,  1021,  1193,
    1195,  1159,   709,  1197,  1199,  1205,  1206,  1221,  1231,  1245,
    1249,  1193,  1535, -1744,  4207, -1744, -1744, -1744, -1744,  1470,
   -1744,  1622, -1744, -1744, -1744,    89, -1744,  1273, -1744,   709,
   -1744, -1744,  1247, -1744, -1744, -1744,   103,   898,  1554,  1776,
   -1744,  1337,  1384,   898,   864,  1566,  3928,   893,   982,  1572,
     180,  1247, -1744, -1744,    41, -1744, -1744, -1744,  1607, -1744,
   -1744, -1744,  1159,    64, -1744, -1744, -1744, -1744, -1744,  1310,
   -1744,    79,  1021, -1744,   306, -1744, -1744, -1744, -1744, -1744,
    4489, -1744,  1308,  1576,  1665,   932, -1744,  1314, -1744,  4674,
    1579,   654,  1320,  1321,   251,  1324,   405,  1544, -1744,  1384,
    1544,  1021,  1586,  1299, -1744,   865, -1744, -1744, -1744, -1744,
   -1744,  1489, -1744,    64, -1744,   -52, -1744,    73, -1744, -1744,
   -1744,   431,  1691,  3087, -1744, -1744,  1021,  1595,  4292,  1021,
    1562,  1022,  1631, -1744,  1412,  1369,  1152,  1544,   815,   166,
   -1744,  1317, -1744,  1021,   -79, -1744, -1744, -1744,  1234,  1632,
   -1744, -1744, -1744, -1744, -1744, -1744,   103, -1744, -1744,  1021,
   -1744,  1246,  1534, -1744, -1744, -1744,  1653,  1159,  3526,  3526,
    3526,    65,   946, -1744, -1744, -1744,  1153, -1744,  3526, -1744,
   -1744,  1720, -1744, -1744, -1744, -1744, -1744,  1405, -1744, -1744,
    1306,   -62,  1657, -1744, -1744,   865,  1453,  1331,    74,   209,
    3526,  1373,  3526, -1744,  3526, -1744,  2809,  1336,  3526,  3526,
    3526,  3526,  3526,  3526,  3526,  3526, -1744, -1744, -1744,  4489,
    1587, -1744, -1744,  1438,  1470,  3425,  3154, -1744,  1471,  1545,
   -1744,   463, -1744, -1744, -1744,   708, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744,   458,   898, -1744, -1744,   304,
    1624,  1624,  1624,  1624, -1744, -1744,  4489,  4489, -1744, -1744,
      51,  1650,   906, -1744,  1350,   758, -1744,  1021, -1744,   -20,
   -1744, -1744,   986,  1619, -1744,   865,   113, -1744,   306, -1744,
   -1744, -1744, -1744,    96,  1386,    64, -1744, -1744,  4489, -1744,
   -1744, -1744, -1744,  1429, -1744, -1744, -1744, -1744,  1021,    89,
   -1744,   980, -1744, -1744,  1384,   103, -1744,  1589,  -108,   784,
   -1744, -1744,  1021,   784,  1394, -1744,  1153, -1744, -1744,    75,
    1004, -1744, -1744,  1344, -1744,  1751,  1583,  4489,  4489, -1744,
    4386,  1021, -1744,  1623, -1744, -1744,  4489,   865, -1744, -1744,
   -1744,  1691,  1592,  1021, -1744,  1029,    56,  -108, -1744, -1744,
   -1744,  1021, -1744,  1524, -1744, -1744, -1744,   -36,  1021, -1744,
    1021,  1612,    39,    -5, -1744,  1152,   619,  2809,  1352,  1352,
    1056, -1744, -1744, -1744,  3526,  3526,  3526,  3526,  3526,  3526,
    4594,   946,  4489, -1744,  1144, -1744,  1306,  1152, -1744, -1744,
   -1744,  1624, -1744, -1744,  1361,  1363, -1744,   865,  1624,  1593,
   -1744, -1744, -1744, -1744,  1420,  1624,  1540,  1540,  1540,    99,
    1581, -1744, -1744,   111, -1744,    67,   933,  1021,   978,    88,
    1357, -1744,  1153, -1744, -1744,   174,  1358,  1120,   465,  1359,
    1171,   101,   162,   969,  1360,  1219,  4407,   378,  4489,    64,
   -1744,  1478, -1744, -1744, -1744, -1744, -1744,  1144, -1744, -1744,
    1414, -1744, -1744,  1414, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744,  1419,    89, -1744,
     126,  1021,  1021,   605, -1744, -1744, -1744,   483,   897,  1447,
   -1744, -1744,  1690, -1744,  1557, -1744,    16,  1019,  1624,  1556,
   -1744, -1744,  1559, -1744, -1744, -1744,  1639,  4407,   392, -1744,
   -1744, -1744,  2876, -1744,  1427, -1744, -1744, -1744, -1744, -1744,
      51, -1744, -1744, -1744,  1152, -1744, -1744, -1744,  1144, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744,  1499,  1144, -1744,  1425,
   -1744,  1782, -1744, -1744, -1744,   764, -1744,   865,   698, -1744,
      40,   467,   179,    64,    64,  4407,   396,  1114,   898,  1694,
   -1744, -1744,  1826, -1744,  1656, -1744, -1744, -1744, -1744,  1589,
   -1744,  1021,   582,   458,   943,  1399,  1712, -1744,  1401,   865,
     792, -1744,   111, -1744, -1744, -1744,  4489,  1234,   458, -1744,
   -1744, -1744, -1744,  -114,  1021,  4407,   402,  1437,  1834,  1021,
     361, -1744, -1744, -1744,  1537,  1538, -1744, -1744,   980,   -36,
   -1744,   810, -1744, -1744, -1744, -1744,  1234,  1674, -1744, -1744,
    1246, -1744,  1021, -1744, -1744,  1691, -1744,  1646, -1744,   179,
    1332,   179, -1744,  1153, -1744, -1744,   933,   846,   846,  1352,
    1352,  1352, -1744,  1244, -1744,  1449, -1744,  1021, -1744,  1559,
   -1744, -1744,  1624, -1744, -1744, -1744,  1234, -1744, -1744,  1234,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744,    10, -1744, -1744,
   -1744,  1420, -1744, -1744, -1744,   103,   103,   103, -1744, -1744,
   -1744, -1744, -1744,  1193,  1337,  4783, -1744,  1021,  1193,  1193,
    3526, -1744,  1193,  1193,  1193,   353,  1193,  1193, -1744, -1744,
    1588,  4407, -1744,    64, -1744, -1744,   503,   707, -1744, -1744,
    3823, -1744,   727,    94, -1744, -1744, -1744, -1744,  1082, -1744,
    1522, -1744,  1511, -1744, -1744, -1744, -1744, -1744, -1744,    77,
      77,    77,    77,  1234, -1744, -1744, -1744, -1744,  1201,  1234,
   -1744, -1744, -1744, -1744,   115, -1744,  1019, -1744, -1744, -1744,
   -1744, -1744, -1744,  4489, -1744,  4489,    51, -1744, -1744, -1744,
    2876, -1744,  1021,  1732,  1426,   996,  1750,  1428,   706,   865,
   -1744, -1744,  1813, -1744, -1744, -1744, -1744,   698, -1744,  1689,
   -1744,  1234,  1580, -1744, -1744,  1332,    64, -1744,  4489,    93,
     420, -1744, -1744, -1744,  1021,  4489,   625, -1744, -1744, -1744,
    1726,  1605, -1744,  1727, -1744,  1633, -1744, -1744, -1744, -1744,
    1401, -1744, -1744, -1744,  1609,  1728,  1591,  1578,  1337, -1744,
    4489,   706, -1744,  1597, -1744,   865, -1744,  1763,  1488, -1744,
   -1744,  1152, -1744,   963,  1877, -1744,  1058, -1744, -1744, -1744,
    1246,  1769,  1668,  1822,  4884, -1744,  1448, -1744, -1744, -1744,
    1234, -1744, -1744, -1744,  1234, -1744, -1744, -1744, -1744,   244,
     244,    90,    90, -1744, -1744, -1744, -1744, -1744,  1447, -1744,
    1275, -1744, -1744, -1744,   933, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744,  1144,  1735,  1144,
    1736, -1744, -1744,  4489, -1744, -1744, -1744, -1744, -1744,  1764,
   -1744, -1744, -1744, -1744, -1744, -1744,  1624,  1624,  1624,  1624,
     244, -1744, -1744,   244,    90,    90, -1744, -1744, -1744,  4407,
    1570,  4407,  1573, -1744, -1744, -1744, -1744, -1744,  1758, -1744,
     996, -1744,  1798, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
     706,   980, -1744, -1744,   980,   102,  1021, -1744,  1234,  4407,
   -1744, -1744,   944,  3702, -1744,  1853,  1663,  1686,   610, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744,  1021,   900, -1744, -1744, -1744,  1760,  1640,  1021,
    1447,  4407, -1744,  1834, -1744,  1342,  1811,  1342,  1591,   -28,
   -1744, -1744,  1761, -1744,  1644, -1744, -1744, -1744,   404, -1744,
   -1744,  1234,  1819,  1692, -1744,   984, -1744,  1708,  1018,  1475,
    1722,  1474,  1234,  1159,  1234, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,  1525, -1744,
   -1744, -1744,   731, -1744, -1744, -1744,  1448, -1744,  1021,   711,
   -1744, -1744, -1744, -1744, -1744, -1744,   244, -1744, -1744, -1744,
   -1744, -1744, -1744,  1144, -1744,  1144, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744,  4489, -1744,  4489, -1744, -1744, -1744, -1744, -1744,  1867,
     980,   980, -1744,  1512,  1610,   898,   525, -1744, -1744, -1744,
   -1744,  1575,  4489, -1744,  1234,   901,  1680, -1744,  1681, -1744,
   -1744, -1744, -1744, -1744, -1744,  1021, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
    1021,  1342, -1744,  1021,  1775, -1744, -1744, -1744, -1744, -1744,
     898, -1744, -1744, -1744, -1744, -1744, -1744, -1744,  1097,  1246,
    1234,  1234,  1749, -1744,  1234, -1744, -1744, -1744, -1744,   256,
   -1744,  1234, -1744,  1021,  1021,   938, -1744,  1634,  1246,   731,
   -1744, -1744, -1744,  1021, -1744,  1097, -1744, -1744, -1744, -1744,
    1447,  1447, -1744,  4489,   980, -1744,  4489,  1234,   898,   898,
    1617, -1744,  1021, -1744,  1502,  1021,  1788, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744,  1021, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744,  1246,  1246,  1234, -1744,
    1246, -1744,  1246, -1744,  1337, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744,    89,   898,  1234, -1744, -1744,  1021, -1744,
   -1744, -1744, -1744, -1744, -1744,  1246, -1744, -1744, -1744, -1744,
      89, -1744, -1744, -1744
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
       2,     0,     0,     1,     0,     0,     0,     4,     6,     7,
      38,    38,     0,     0,     3,     5,     0,     8,    14,    28,
      27,    29,    29,     0,   276,   276,     0,     0,    24,    40,
       0,     9,    15,    30,    26,  1498,     0,   157,     0,   579,
     579,  1499,     0,     0,     0,     0,     0,     0,    39,   278,
       0,    17,     0,    25,    33,    37,    36,  1525,    35,    42,
     159,     0,   161,   288,   289,     0,   340,   281,   583,    18,
      20,    38,     0,    16,    34,  1526,    32,    41,   165,   163,
     249,     0,     0,   478,     0,   586,   584,   601,     0,    19,
      10,    11,     0,     0,     0,     0,     0,    43,    44,    45,
      47,    46,   160,     0,   247,     0,  1490,   258,   162,   251,
     253,   255,   256,   252,   269,   279,     0,     0,   481,  1333,
     282,   343,   290,   591,   591,     0,     0,     0,   276,    23,
      56,    71,    49,    80,  1452,   166,   165,     0,   158,     0,
    1518,     0,  1516,     0,  1491,  1542,   259,   260,   261,  1472,
     250,   254,   268,   270,   283,   341,     0,     0,   484,   287,
       0,   286,   344,  1440,   292,  1481,   591,   588,   594,     0,
     591,   602,   580,    21,    12,     0,  1498,    54,  1525,    55,
    1525,    60,    62,    63,    64,     0,     0,    70,     0,    73,
    1555,    48,     0,  1554,     0,     0,  1498,  1498,     0,     0,
    1533,  1498,  1498,  1498,  1498,  1498,     0,  1498,  1484,  1498,
      79,    81,    83,    85,    86,    87,    89,    88,    90,    91,
      92,    93,    94,    95,  1453,     0,   164,   249,     0,  1519,
       0,     0,  1517,     0,     0,  1543,  1486,  1473,  1492,   280,
     343,   479,     0,     0,   576,   343,   352,   346,   351,     0,
       0,   589,  1498,     0,   599,   592,   593,   603,   579,  1498,
       0,    57,  1525,    59,    61,     0,  1465,  1498,     0,    77,
       0,    72,    74,    52,    50,     0,     0,  1353,   112,     0,
       0,  1498,  1498,  1534,  1498,     0,     0,     0,     0,     0,
    1498,     0,  1485,     0,    99,    82,    84,   167,   248,  1397,
     275,  1344,  1346,   271,     0,     0,     0,  1487,     0,  1493,
       0,   284,   342,   343,   482,     0,     0,   277,   285,   353,
     349,   350,     0,   359,   360,   347,   363,   363,   354,   305,
    1486,  1498,     0,     0,  1498,  1486,  1512,  1498,  1470,     0,
     291,   293,   296,   297,   298,   299,   300,   301,   302,   303,
     304,     0,     0,  1498,   600,     0,     0,   581,    17,     0,
    1402,    69,    58,  1464,     0,    76,    75,    78,    51,    53,
    1498,   101,   102,     0,     0,     0,   153,   152,   103,   104,
     156,     0,   155,   139,  1500,   141,    96,     0,    97,   169,
    1458,  1459,     0,  1345,     0,     0,     0,   262,   263,   266,
     257,  1331,   480,   343,   485,     0,   348,   364,   365,   355,
       0,   365,   357,     0,     0,  1498,  1470,     0,     0,     0,
       0,     0,  1513,  1498,     0,  1471,     0,     0,   294,   295,
     595,   596,   598,     0,   590,   604,   606,     0,     0,    68,
       0,  1411,  1407,  1412,  1410,  1408,  1413,  1409,   145,   146,
     148,   154,   151,   150,  1502,  1501,   142,     0,   111,   110,
     100,   107,  1540,   105,     0,  1398,   273,     0,   274,   264,
       0,   265,  1332,   483,   487,   577,   373,   367,     0,   317,
     337,  1460,  1461,   326,  1347,   321,   320,   319,  1352,  1351,
    1508,  1484,  1496,     0,   575,   338,   339,  1498,  1498,   597,
     606,     0,     0,    13,    66,    67,    65,   117,   131,   127,
     132,   114,   130,   128,   115,   116,   129,   113,   118,   119,
     121,   147,     0,   140,   143,   108,  1541,  1498,    98,   184,
    1512,     0,  1550,   230,     0,  1512,  1503,  1498,  1482,  1503,
     233,     0,   232,  1554,   217,   216,   168,   170,   171,   172,
     173,   174,   175,     0,   176,   177,   229,   178,   179,   180,
     181,   182,   183,   185,  1498,   272,   267,     0,   486,   488,
     489,   578,     0,  1474,     0,  1500,   358,     0,   307,  1348,
    1509,   328,     0,   310,  1497,  1538,   336,     0,     0,     0,
     612,   616,   607,   608,   609,   610,   615,     0,     0,   120,
     123,     0,   149,   144,     0,   106,  1498,  1503,  1551,   192,
     234,  1498,  1504,  1498,     0,  1483,  1498,  1479,  1498,     0,
    1498,  1498,   241,  1472,     0,  1498,     0,   492,   490,   390,
       0,   464,   399,   432,   420,   429,   426,   423,  1552,   400,
     401,   402,   403,   404,   405,   406,   407,   408,  1529,   362,
     433,     0,   409,   396,   410,   411,     0,     0,  1536,   413,
     414,   412,   460,   416,   417,   415,  1498,  1498,   477,   356,
     374,   375,   376,   377,   378,   379,   397,   380,   381,   382,
     383,   384,   385,   386,   387,   388,   389,     0,     0,  1475,
       0,   368,     0,   318,   309,   308,   306,   327,  1484,  1539,
     315,   324,   323,   325,   322,     0,   614,   617,   675,   726,
     735,   741,   748,   772,   777,   795,   788,   796,   797,   803,
     836,   845,   847,   874,   882,   884,  1550,   890,     0,   901,
     922,   924,   960,   962,   966,   674,   972,   985,  1005,  1022,
    1024,  1028,  1035,  1036,  1052,  1072,  1090,     0,  1109,  1120,
    1128,  1130,  1132,  1134,  1139,  1161,  1184,  1556,   611,   623,
     624,   625,   626,   627,   628,   629,   630,   632,   631,   633,
     634,   635,   636,   637,   638,   639,   640,   641,   642,   643,
     644,   645,   646,   647,   648,   649,   650,   651,   652,   653,
     654,   655,   656,   657,   658,   659,   660,   661,   662,   663,
     664,   665,   666,   667,   668,   669,   670,   671,  1157,  1158,
    1159,   672,   673,    22,     0,   122,   109,     0,  1498,   194,
     193,   189,     0,     0,  1478,   233,   228,     0,     0,   231,
       0,     0,   240,  1523,  1523,     0,   242,     0,   213,  1498,
     476,   430,   431,   418,   419,   427,   428,   424,   425,   421,
     422,  1553,     0,  1530,   458,   440,   391,  1393,   474,  1537,
     461,   462,   459,     0,     0,     0,  1392,   393,   395,  1456,
    1456,     0,  1516,  1516,   372,   369,  1403,  1405,   466,   468,
     470,  1477,   329,   330,   331,   332,     0,     0,   311,  1495,
     317,     0,     0,   618,     0,     0,     0,  1248,     0,     0,
     774,   779,     0,     0,     0,     0,     0,     0,  1248,   876,
       0,     0,   886,   891,     0,  1248,     0,     0,     0,     0,
       0,     0,   974,   995,     0,     0,     0,     0,     0,     0,
       0,     0,  1104,  1102,     0,     0,  1129,  1127,     0,     0,
       0,     0,  1162,  1168,     0,     0,   137,   133,   138,   136,
     134,   135,   124,   125,   202,   203,   201,   200,     0,   187,
     188,  1510,   222,   221,   222,   218,   246,   235,   236,  1443,
     239,  1524,   243,   244,   245,  1349,  1498,   501,   501,  1500,
     521,   493,   496,   497,     0,   463,     0,  1548,     0,  1394,
    1395,     0,   398,   465,     0,     0,   392,  1482,   434,   435,
    1404,     0,     0,     0,  1552,   469,     0,     0,     0,  1476,
    1484,   316,   605,   613,   724,   694,  1516,     0,     0,  1426,
    1429,  1516,  1324,     0,     0,     0,     0,     0,     0,     0,
       0,  1426,   733,  1368,   731,  1358,  1360,  1366,  1367,  1445,
     736,     0,  1247,  1269,  1343,   742,   743,     0,  1339,  1341,
    1340,  1387,   750,  1386,  1388,   776,   773,   778,   791,     0,
    1326,  1454,  1527,     0,  1407,   834,   694,     0,  1360,   843,
       0,   750,   853,   852,  1468,   849,   851,   881,   878,   877,
     880,   875,  1516,   883,  1354,  1356,   885,  1337,   895,  1546,
    1246,   903,   923,   503,     0,   926,   927,   928,   961,  1076,
       0,   963,     0,   970,     0,   973,   996,  1343,   986,   995,
     988,     0,   993,     0,  1340,     0,  1447,  1186,  1329,  1527,
    1186,     0,  1050,  1041,  1330,     0,  1336,  1053,  1054,  1055,
    1056,  1057,  1065,  1058,  1068,     0,  1334,     0,  1073,  1091,
    1105,  1106,  1480,     0,  1111,  1113,     0,  1125,     0,  1131,
       0,  1136,  1141,  1169,     0,  1170,  1518,  1186,     0,  1443,
     196,   195,   186,     0,     0,   220,   219,  1463,  1498,     0,
     212,   206,   237,  1444,  1350,   214,     0,   502,   498,     0,
     499,     0,   491,   494,   441,  1549,   442,  1516,     0,     0,
       0,  1312,  1310,  1375,  1315,  1369,  1373,  1374,     0,  1396,
     475,     0,   394,  1457,   371,   370,  1406,  1531,   471,   335,
    1508,     0,   313,   725,   676,  1477,     0,   703,     0,     0,
       0,     0,     0,  1414,  1431,  1425,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1415,   734,   727,     0,
       0,  1359,  1446,   739,  1445,  1249,     0,   744,   746,     0,
     751,   761,  1385,   775,  1384,   781,   792,   789,   794,   793,
    1248,  1327,  1455,  1328,  1528,  1235,   802,   835,   804,   814,
    1201,  1201,  1201,  1201,   844,   837,     0,     0,   846,  1469,
    1248,   872,   859,   855,   857,  1248,   879,     0,  1355,   888,
    1547,   893,   905,     0,   504,     0,   949,   934,   925,   929,
     931,   932,   933,  1080,     0,     0,   971,   967,     0,   979,
     976,   978,   977,   980,   987,   990,   619,  1248,     0,     0,
     997,     0,  1448,  1449,  1527,     0,  1023,  1007,  1030,  1043,
    1051,  1037,     0,  1043,     0,  1380,  1381,  1066,  1069,     0,
       0,  1335,  1064,     0,  1063,     0,  1093,     0,     0,  1103,
       0,     0,  1112,     0,  1126,  1121,     0,     0,  1137,  1138,
    1135,  1480,     0,     0,  1171,     0,     0,  1030,   126,   206,
     204,   197,   198,     0,   225,   211,  1462,  1443,     0,   495,
     500,   506,   516,   363,   522,  1518,   436,     0,  1320,  1321,
       0,  1313,  1314,  1399,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1532,  1550,   334,  1508,  1518,   312,   699,
     690,  1201,   680,   687,   681,   683,   685,     0,  1201,     0,
     679,   686,   693,   692,     0,  1201,  1514,  1514,  1514,   697,
     698,  1377,  1376,     0,  1365,  1312,  1310,     0,     0,  1312,
       0,  1361,  1362,  1363,  1325,  1312,     0,     0,  1312,     0,
       0,  1312,  1312,  1312,     0,     0,  1208,  1454,     0,     0,
     737,     0,  1260,  1261,  1262,  1295,  1263,  1550,  1299,  1304,
    1544,  1270,  1307,  1544,  1288,  1267,  1277,  1259,  1258,  1296,
    1266,  1268,  1278,  1279,  1280,  1281,  1282,  1297,  1251,  1300,
    1302,  1283,  1284,  1285,  1286,  1287,  1254,  1255,  1256,  1257,
    1271,  1294,  1265,  1276,  1253,  1252,  1264,  1273,  1274,  1275,
    1272,  1289,  1290,  1291,  1292,  1293,  1250,     0,     0,  1342,
     757,     0,     0,   764,   786,   787,   780,   782,     0,  1208,
    1240,  1242,   799,  1236,  1237,  1238,     0,  1555,  1201,     0,
    1202,   807,  1204,   808,   805,   806,     0,  1208,  1454,   867,
     869,   868,   862,   864,   870,   873,   848,   860,   856,   854,
    1248,   619,   850,  1357,  1518,   887,  1338,   619,  1550,   913,
     914,   916,   918,   919,   915,   917,   908,  1550,   904,     0,
     950,     0,   952,   951,   953,   944,   945,     0,     0,   930,
    1082,  1520,     0,     0,   964,  1208,  1454,  1554,     0,   991,
     620,   998,   999,  1002,     0,   994,  1193,  1192,  1001,  1007,
    1187,     0,     0,  1235,     0,     0,     0,  1042,     0,     0,
       0,  1067,     0,  1071,  1070,  1061,     0,  1498,  1235,  1108,
    1107,  1114,  1115,  1116,     0,  1208,  1454,     0,  1441,     0,
    1116,  1183,  1173,  1172,  1178,     0,  1180,  1181,  1188,  1443,
     199,     0,   208,   209,   238,   207,  1498,   508,   519,   520,
     518,   524,     0,   450,   451,  1480,   439,   452,   448,   446,
    1503,   444,  1370,  1371,  1372,  1323,  1311,  1316,  1317,  1318,
    1319,  1322,  1400,     0,   559,   472,   333,     0,   691,  1204,
     682,   684,  1201,   688,   678,   718,  1498,   707,   708,  1498,
     719,   709,   710,   713,   723,   720,   711,     0,   721,   712,
     722,   704,   705,   677,  1515,     0,     0,     0,   695,   696,
    1379,  1364,  1378,  1426,  1454,     0,  1430,     0,  1426,  1426,
       0,  1423,  1426,  1426,  1426,     0,  1426,  1426,  1209,   728,
    1211,  1208,   740,     0,  1298,  1545,  1301,  1303,   747,   745,
     752,   753,   594,     0,   763,   762,  1174,  1175,   767,   765,
       0,   785,     0,   790,   619,   619,   800,   798,  1239,   814,
     814,   814,   814,  1498,   819,   832,   833,   820,     0,  1498,
     823,   824,   827,   825,     0,   826,   816,   817,   809,   815,
     619,  1205,  1200,     0,   838,     0,  1248,  1248,   866,   619,
     863,   858,     0,   896,     0,     0,   920,     0,     0,     0,
     946,   948,     0,   940,   956,   941,   942,   935,   936,   956,
    1074,  1498,     0,  1521,  1081,  1503,   965,   968,     0,     0,
     982,   992,   989,   622,     0,     0,  1009,  1008,  1224,  1226,
    1026,  1221,  1222,  1033,  1031,     0,  1248,  1044,  1248,  1038,
    1046,  1059,  1060,  1062,  1450,  1100,  1215,     0,  1454,  1122,
       0,     0,  1442,  1142,  1143,     0,  1146,  1149,  1153,  1147,
    1179,  1518,  1182,  1194,  1466,   205,     0,   226,   227,   223,
       0,     0,   510,     0,  1535,   443,     0,   437,   453,   449,
    1498,   438,   445,  1401,  1498,   467,   314,  1199,   689,     0,
       0,  1244,  1244,   706,   701,   700,   702,  1419,  1208,  1427,
       0,  1439,  1424,  1417,  1437,  1418,  1420,  1421,  1434,  1435,
    1422,  1416,   619,  1212,  1207,   729,   738,  1550,     0,  1550,
       0,   754,   755,     0,   759,   758,   760,  1176,  1177,   770,
     768,   619,   783,   784,  1241,  1243,  1201,  1201,  1201,  1201,
       0,   821,   822,     0,  1244,  1244,   818,  1203,   619,  1208,
    1326,  1208,  1326,   865,   871,   861,   889,   897,   899,   906,
     909,   910,  1488,   921,   902,   907,   956,  1382,  1383,   956,
       0,   939,   937,   938,   943,  1084,     0,  1522,  1498,  1208,
     981,   975,     0,   621,  1003,     0,     0,  1015,     0,   619,
     619,  1027,  1025,  1223,  1034,  1029,  1032,  1039,   619,  1048,
    1047,  1451,     0,     0,  1101,  1092,  1216,  1118,  1218,     0,
    1208,  1208,  1133,  1441,  1145,  1496,  1151,  1496,  1215,     0,
    1231,  1233,  1197,  1195,  1228,  1229,  1196,  1467,     0,   224,
     507,  1498,     0,   512,   517,  1514,   553,   573,   568,  1470,
       0,     0,  1498,  1516,  1498,   523,   529,   530,   531,   540,
     532,   534,   537,   541,   525,   526,   527,   533,   536,   554,
     538,   528,     0,   535,   539,   457,   454,   455,     0,     0,
    1391,   715,  1389,  1390,   714,   717,     0,   716,   730,  1428,
    1210,   619,  1306,  1550,  1309,  1550,   756,   771,   749,   619,
     766,   813,   812,   811,   810,   829,   828,   831,   830,  1206,
     840,     0,   839,     0,   619,   900,   894,   911,  1489,     0,
     955,   947,   956,   958,     0,     0,  1087,  1083,  1078,   969,
     984,     0,     0,  1010,  1498,  1017,     0,  1011,     0,  1014,
    1225,  1227,   619,  1045,   619,  1094,  1095,  1096,  1097,  1098,
    1099,   619,  1119,  1110,  1219,  1214,  1117,  1124,  1123,  1144,
       0,  1496,  1148,     0,  1155,  1167,  1164,  1166,  1165,  1160,
    1163,   619,   619,  1198,  1185,  1230,  1191,  1190,  1505,     0,
    1498,  1498,   514,   552,  1498,   574,   572,   569,   570,  1500,
     562,  1498,  1248,     0,     0,     0,   555,     0,     0,   560,
     563,   566,   456,   447,   473,  1505,  1213,  1305,  1308,   769,
    1208,  1208,   898,     0,   954,   959,     0,  1498,  1085,     0,
       0,  1075,  1077,   983,     0,     0,  1020,  1018,  1019,  1013,
    1012,  1040,  1049,  1217,   619,  1150,     0,  1154,  1156,  1140,
    1232,  1234,  1506,  1507,  1189,   509,     0,     0,  1498,   505,
       0,   561,     0,   558,  1454,   556,   557,   547,   545,   546,
     548,   544,   549,   543,   542,   567,   565,   564,  1245,   842,
     841,   912,   957,     0,  1088,  1498,  1079,  1248,  1016,  1021,
    1006,  1220,  1152,   511,   513,     0,   551,   550,   571,  1086,
       0,  1004,   515,  1089
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
   -1744, -1744, -1744, -1744,  1924, -1744, -1744, -1744,    19, -1744,
   -1744, -1744, -1744, -1744,  1577, -1744, -1744, -1744,  1222, -1744,
   -1744,    38,  1909, -1744, -1744,  1880,   646, -1744, -1744, -1744,
   -1744, -1744,  1743,  1805, -1744, -1744,  1766,   121, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744,  1753, -1744, -1744, -1744, -1744,
    1734, -1744, -1744, -1744, -1744, -1744,  -204,   606, -1744, -1744,
   -1744, -1744,  1431, -1744, -1744,  1346,   793, -1744, -1744, -1744,
   -1744, -1744, -1744,  1504, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744,  1814, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,   584, -1744,
     576,   796, -1744, -1744, -1744, -1744, -1744,   994,    81, -1744,
    1347, -1744, -1744, -1744, -1744, -1744, -1744,   134, -1744, -1744,
    1737, -1744,  1857, -1744, -1744, -1744, -1744,  1590, -1744, -1744,
    1854,   597, -1744, -1744, -1744, -1744,  1730, -1744,  1928,  1828,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,  1083, -1744,
   -1744, -1744,  1402, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744,   615, -1744, -1744, -1744,  1742,
    1669, -1744, -1744,   817, -1744, -1744,  -314, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744,   108,   109,  1137,
     120, -1744,   123, -1744, -1744, -1744,   325,   341, -1744,   421,
   -1744,   348, -1744,   -56,   137, -1744, -1744,   138, -1744,   141,
   -1744, -1744, -1744,  1140, -1744, -1744, -1744,   144, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744,  1457, -1744, -1744, -1744,
    1053, -1744,  -930, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
     -34, -1744, -1744, -1744, -1744, -1744,  -167, -1744, -1744, -1744,
   -1744,   287, -1744, -1744,   182, -1744, -1744, -1744, -1744, -1744,
    1911,  1115, -1744,   281, -1744, -1744, -1744, -1744,  1536, -1744,
   -1744, -1744, -1744, -1744, -1744,  -839, -1744, -1744,   205, -1744,
   -1744, -1744, -1744,   971,   609,   611, -1744, -1744,   330, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744,   999, -1744, -1744, -1744,   972, -1744, -1744,   296,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
    -356, -1744,   261, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744,   763, -1744, -1744,   767, -1744, -1744, -1744,
   -1744,   491,   257, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,    82,
     762, -1744, -1744, -1744, -1744, -1744, -1744, -1744,   759, -1744,
   -1744, -1744,   239, -1744, -1744,   475, -1744, -1744, -1744, -1191,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1464,   950, -1744, -1744,   227, -1744, -1744,   454, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
     697, -1744, -1744, -1744, -1744, -1744, -1744, -1744,   732, -1744,
     216, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744,   939, -1744,   941, -1744, -1744,  1142, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,   926,   436,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,    54, -1744,
     438, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
   -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744, -1744,
    -185, -1744, -1216, -1744, -1744, -1199, -1152, -1044, -1744,   390,
   -1744, -1278, -1744, -1744, -1744, -1744,    62, -1744, -1744, -1744,
   -1744,   -55, -1744, -1744,   243, -1744, -1744, -1744, -1744,    59,
   -1744,  -689, -1743, -1744, -1744,   551, -1744, -1010, -1301,  -883,
   -1219, -1744, -1744, -1744, -1223, -1222, -1215, -1213, -1206,    24,
    -234,  -354,  -618, -1123,  -890,   176,   973, -1054,   -84, -1744,
   -1116, -1744,  -836, -1744,   843,  -226,  -136, -1744, -1744,  -737,
      17,  -875,  -995,   145,  -861, -1744, -1744,   466, -1038, -1261,
   -1013,  1196,  -748,   750,  -641,  -192, -1744,  1108,  -223,  -672,
    -721,  -305,  -638,  -850, -1744, -1744, -1744, -1744, -1744,  1849,
   -1744, -1093,   855, -1744, -1744, -1744, -1667,  1233,    45,  1771,
     799,  -457, -1744,  1031,  -413,  1483, -1744,  -644, -1744, -1096,
    1111,  -435,   498, -1744, -1744,  -738, -1744, -1422,  -175,  -570,
    -529,   -96,  -842, -1744,   581, -1380,  -823, -1104, -1744,  1276,
    2054,  -996, -1744, -1744, -1744, -1744, -1744, -1744, -1744,   639,
   -1744, -1744,  -720,  1118,  -130, -1744
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     1,     2,     6,     7,     8,    24,    39,    69,   128,
     258,     9,    25,    40,    70,    90,   503,    73,    71,    35,
      11,    21,    27,    42,    57,    58,    17,    37,    77,    97,
      98,   191,   192,   178,    99,   179,   180,   181,   182,   506,
     183,   184,   100,   187,   188,   189,   270,   101,   210,   211,
     212,   213,   463,   387,   528,   460,   461,   462,   214,   370,
     517,   518,   519,   814,   952,   520,   953,   215,   383,   384,
     523,   216,   448,   449,   217,   218,   219,   220,   221,   222,
     223,    48,    78,    80,   104,   102,   135,   389,   464,   547,
     548,   961,   821,  1162,  1371,   549,   957,   550,  1377,  1378,
    1652,  1171,   551,   552,   553,   554,   965,  1165,  1879,   555,
     556,   557,   558,   559,   560,   561,   562,   836,   563,   138,
     108,   109,   110,   111,   149,   112,   397,   398,   471,   113,
     114,    31,    66,   154,    84,   239,   159,   120,   160,   121,
     164,   250,   341,   342,   696,   343,  1408,   890,   578,   344,
     487,   345,   702,   346,   347,   697,   882,   883,   884,   885,
     348,   349,   350,    83,   240,   161,   162,   163,   247,   248,
     325,   476,   478,   326,   327,   669,   409,   410,   573,   874,
     328,   572,   670,   671,   672,   996,   673,   674,   675,   676,
     677,  1666,   678,   987,  1386,  1891,  1667,  1668,  1669,  1670,
    1887,  1671,  2076,  2077,   679,   680,   862,   681,   682,   683,
     576,  1004,   878,   879,  1895,   684,   685,   686,   118,   313,
     158,   403,   244,   474,   568,   569,   570,   839,   981,   982,
    1178,  1179,  1092,   983,  1657,  1882,  2043,  2182,  2249,  1381,
    1660,  1182,  1384,  1884,  2064,  2065,  2264,  2066,  2067,  2068,
    2069,  2255,  2070,  2071,  2072,  2199,  2200,  2189,  2073,  2074,
    2186,   495,   317,   571,    51,   257,   436,    87,   124,   123,
     166,   167,   168,   254,   355,   126,   357,   500,   501,   592,
     593,   594,   595,   596,   894,  1599,  1600,  1833,   597,   759,
     760,   895,  1014,  1217,  1429,  1430,  1425,  1711,  1712,  1214,
     761,   896,  1032,  1240,  1238,   762,   897,  1040,  1460,   763,
     898,  1045,  1046,  1518,   764,   899,  1251,  1520,  1750,  1751,
    1752,  1523,  1758,  1941,  1939,  2099,  2098,   765,   900,  1056,
     766,   901,  1057,  1526,  1527,   767,   902,  1058,  1257,  1260,
     768,   769,   770,   903,  1767,   771,   904,   772,   905,  1065,
    1538,  1786,  1787,  1268,   773,   906,  1069,  1275,   774,   907,
     775,   908,  1074,  1075,  1281,  1282,  1283,  1561,  1559,  1799,
    1284,  1552,  1553,  1798,  1556,   776,   909,  1081,   777,   910,
     778,   911,   779,  1087,  1565,   780,   913,   781,   915,  1567,
    1968,  2114,  2116,   782,   916,  1292,  1576,  1806,  1970,  1971,
    1972,  1974,   783,   917,   784,   918,  1094,  1298,  1299,  1300,
    1588,  1817,  1818,  1301,  1585,  1586,  1587,  1811,  1302,  1981,
    2216,   785,   919,   786,   920,  1101,   787,   921,  1103,  1307,
     788,   922,  1105,  1313,  1598,  1991,   789,   923,  1108,  1316,
    1832,  1109,  1110,  1111,  1602,  1603,   790,   924,  1612,  1997,
    2135,  2226,  2280,   791,   925,   792,   926,  2002,   793,   927,
    1613,  2005,   794,   795,   928,  1122,  2142,  1333,  1615,  2008,
    1849,  1850,  2144,  1331,   796,   929,  1127,  1128,  1129,  1130,
    1345,  1131,  1132,  1133,  1134,   797,   930,  1098,  1985,  1303,
    2222,  1590,  1820,  2126,  2221,   798,   931,  1346,  1628,  2012,
    2015,   799,  1141,  1140,  1349,   800,   934,  1143,  1144,  1856,
    2153,   801,   935,  1147,  1355,   802,   937,   803,   938,   804,
     939,   805,   940,  1360,   806,   941,  1362,  1863,  1864,  1640,
    1866,  2026,  2162,  2028,  2239,   807,   808,   943,  2169,  1155,
    1365,  1644,  1759,  1940,  1871,   809,  1646,   810,   811,   945,
    1326,  1873,  2123,  2032,  2174,  1688,  1541,  1542,  1790,  1792,
    1958,  1739,  1740,  1922,  1924,  2091,  2017,  2018,  2151,  2155,
    2234,  1840,  1841,  1999,  1842,  2000,  2033,  2034,  2171,  2035,
    2172,  1532,  1533,  1534,  1764,  1535,  1765,  2085,  1089,  1090,
    1042,  1043,  1245,  1246,  1491,  1492,  1493,  1494,  1495,  1191,
    1394,  1436,  1033,  1059,  1261,  1117,  1123,   400,   401,  1135,
    1136,  1289,  1112,  1048,  1049,   300,   301,   483,  1175,   490,
     278,  1083,  1084,  1034,  1061,  1194,  1433,  1721,  1819,  1976,
    1067,  1113,  2081,  1036,   866,   857,   989,   990,  2083,  1037,
     876,   877,  1038,  1223,  1225,  1440,  1454,  1449,  1446,   249,
    1865,  1172,  1243,  1324,  2013,   225,  1263,   998,   392,   417,
    1173,   267,  2038,  1796,   426,   238,   690,  1218,   619,   169,
     616,   293,   308,  2119,   145,   310,   891,   585,    43,   457,
     613,  2244,   581,  1163,   423,  1715,   233,   230,  1824,   972,
     185,  1265,   854,  1404,   284,   688,   700,   527,   236,  1746,
    1291,  1186,   609,   852,  1539,   812
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
     122,   260,   194,   482,   303,   692,   912,   564,  1149,  1266,
     620,   621,  1060,   412,  1041,   856,  1601,   944,   875,  1341,
     880,   279,   280,  1511,  1512,  1076,   285,   286,   287,   288,
     289,  1513,   291,  1514,   294,  1035,   302,   361,   302,   302,
    1515,  1091,   302,  1253,  1035,  1070,  1350,  1716,  1717,  1001,
    1002,    22,  1366,   886,  1137,  1121,   583,  1908,  1279,  1102,
    1104,  1554,  1047,   194,  1082,  1645,  1370,   504,   450,   600,
    1082,   454,  1549,  1145,  1035,   351,   122,   352,   818,  1082,
     386,  1082,   105,  1007,   359,  1082,  1167,  1334,  1288,    89,
     967,   307,   364,   302,  1564,   304,  1288,   302,   306,   302,
    1423,    85,   833,   265,   871,  1608,   373,   374,   302,   375,
      92,   302,  1769,   407,   186,   381,  1456,   694,   165,  1543,
    1544,  1545,  1580,  1327, -1518,  -190,   127,   497,   292,   432,
    2036,  1901, -1554,  1201,   105,  1391,   438,  1391,  2165,   165,
    1426,   165,  1288,   450,   268,   872,    14,   165,  -191,   376,
   -1554,    41, -1554,   380,  1547,   382,   414,   962,  1391,   419,
     421,  1373,   424,  1379,   393,  1426,   407,   393,   466,  1581,
     468,  1391,   302,  1241,   488,   165,    88,  1409,   433,  2166,
    1934,  1236,   302,   502, -1503,  1595, -1554,  2167,   612,   302,
     479,  2020,   993,  1219,  1342,   440,  1126,   491,  1226,  1592,
     465,   701,   302,   976,   302,  1241,   880,  1663,  1125,  1047,
     499, -1518, -1480,   485,     4,   281,  1044,   602,  1167,  1693,
      41,   860,    52,   290,   399,   484,  1713,   302,   439,  1276,
     977,   978,  1391,  1635,   524,   255,  1954,   889,   451,  1304,
     481,   565,   297,  -190,  1391,   453,  1096,   566,   493,  1380,
   -1554,  1763,   252,    55,   360,   819,   525,  1579,  1339,  1287,
    2168,  1054,   455,   888,  1126,  1638,  -191,  1196,  1374,  1794,
    1209,  1210,  1658,  1659,   302,   302,   302,   881,   622,   454,
    1097,  1662,  1145,   489,  1654,  1054,  1582,  1241,  1167,   963,
     441,   579,  1044, -1494,  1664, -1476,   371,   372,   253,   820,
     603,   264,   574,  1687,   378,   379,  1126,  1427,    54,  2124,
     385,   388,  1610,   399,   486,   617,   472,  1827,   623,  1637,
     873,  1770,   587,   588,   605,  1044, -1480,   190,  1609,     4,
     393,   442,   393,   190,  1208,  1741,  1583,    56,   443,  1252,
     869,  1554,     5,   861,  1288,   256, -1554,  1720,     5,  1060,
    1197,  1340,   604,   834,   693,     5,    41,  1859,  1431,   698,
    1204,  1205,   614,   106,  1387,  1211,     3,  1689,  1405,   964,
    1193,   269,    63,   302,  1689,  1428,   229,  1529,  1457,  1692,
     299,  1689,   695,   264,   408,  1516,  1788,  1060,   271,   626,
    1277,   618,  2228,   -31, -1480,   703,   703,   687,  1295,   498,
    1428,   456,  1076,   266,  1336,  1169,   299,   299,   954,  1181,
     444,   835, -1503,   624,   119,  1546,  1548, -1480,  1060,  1935,
    1772, -1554,   299, -1480,  1753,  1392,   277,  1392,   855,   393,
    1594,   817,  1874,  -587,  1902,   979,   822,   411,   823,  -585,
     358,   827, -1498,   828,  1008,   830,   831,  1596,  1392,  -190,
     837, -1480,   601,  1566,   505,  1550,    89,     5,  1771,  1551,
    1802,  1392,   107,  1925,  1742,   858,  1060,  1196,  1196,  1196,
     455,  1054,  -191,   445,  1406,   582,  1343,  1196,  1620,  1280,
     360,    86,  1625,  1605,   190,   177,  1629,  1630,   299,  1632,
     277,   863,   864,  1898,  1336,  1636,   612,  1344,   299,  1196,
     299,  1196,   446,  1196, -1480,  1442,   299,  1196,  1196,  1196,
    1196,  1196,  1196,  1196,  1196,   299,   152,   299,  1537,  1432,
     190,   299,  1392,  1393,  1584,  1723,   959, -1480,   870,  1936,
    1647,   299, -1480, -1480,  1392,  1391,  2125,  1169, -1480,  1955,
     598,  1684,  1168,   447,  1830,   299, -1432,  2009,  -587,  1812,
    1197,  1197,  1197,   299,  -585,    63,  1875,    55,    64,  1733,
    1197, -1480,  -345,  -345,  1686,  -732,  1000,   887,  1060,  1886,
    1193,  1193,  1193, -1554,  1336,  1212,  1918,  1554,  1434,  1795,
    1193,  1851,  1197,  1828,  1197,  1441,  1197,  2288,  1443,  1860,
    1197,  1197,  1197,  1197,  1197,  1197,  1197,  1197,   980,  1288,
    2022,   955,  1193,  2160,  1193,  2163,  1193,  1169,  -210,    65,
    1193,  1193,  1193,  1193,  1193,  1193,  1193,  1193,  1347,    12,
    1734,   816,    32,  1170,  1395,  1396,  1397,  1398,  1984,  1399,
    2088,   302, -1438,   106,  1192,   302,  1336,  1296,   302,   302,
     360,    56, -1478,   958,   430,   302,  1563,  1663,  1689,   956,
    1521,   299,  1126, -1393,  1753, -1525, -1476,    18,   309,  1927,
   -1554, -1554,    13,  1322,   984,  2184,  1673,  1822,  1011,   428,
    1959,  1530,  1961,  1196,  1196,  1196,  1196,  1196,  1196,  1196,
   -1554,  2110,  1749,  2112,  1685,  1616,   299,   966,   190,  1616,
     429,   489,  2080,  1215,   969,   970,  1336,  2176,  1206,   507,
    1297,   975,  1904,  1905,  1906,  1989,  1050,  1813,  1838,  1323,
     988,  2129,  2219,   496,   960,   871,   932,    91,  1826,  2122,
     871,    16,  1801,   431,  1531,   174,  1262,  1099,  1803, -1476,
    1536,  1114,   107,  1118,  1664,  1118,  1124,  2021,  1099,  2236,
    1262,    64,  2157,  2158,  1262,  1537,  1672,  1744,  1926,  1674,
    1262,  1160,  1823,  1118,  1814,    23,  1197,  1197,  1197,  1197,
    1197,  1197,  1197,  1184,  1919,  1853,   302,  2029,  1756,   508,
     508,  1979,  1348,  1580, -1440, -1440,  1193,  1193,  1193,  1193,
    1193,  1193,  1193,   302,  -345,  2120,   175,  1928,  2121,  1760,
    2146,  2147,  1722,  1115,  2101,  2102,  2103,  2104,  2148,  1200,
    2149,  1176,   190,   299,  1522,  2086,  2086,  2150,  2136,  2289,
     509,   509, -1492,  2220,   881,   302,   302,   510,   510,  1062,
    1581,  1665,  1159, -1554,  1996,  1392,  2293,  2024,   413,   933,
     511,  1288, -1492,   420,  1388,  1389,  1390,   175,   150,  1174,
    1116,    26,  1119,  1216,  1401,  1839,   299,  1139,  1804,   360,
    2137,    75,  2080,  1050,   627,   312,  1151,  1807,  2086,  2086,
     318,   190,   119,  1929,    29, -1554,  1336,  1336,  1438,  1161,
    2138,   489,   489,  1907,  1445,  1447,  1448,  1450,  1912,  1913,
    1453,  1455,  1915,  1916,  1917, -1554,  1920,  1921,    30,   512,
     512,  2253,  2087,   441,  1757,    34, -1476,   195,  1336,   176,
     309,   441,    75,  1960,   175,  1962,   441,    33,    19,   390,
   -1476,   196,   197,   942,  1964,  1395,  1396,  1397,  1398,  1153,
    1399,  1815,  2177, -1436,  1843,  1944,  1945,   841,   402,  1124,
      49,  2214,  2269,  2270,   442,  1328,    36,  1582,  1060,  1855,
     175,   443,   442,   198,  2107,  2108,  1154,   442, -1554,   443,
     176,  1957,   513,   513,   443, -1525,   514,   515,  1382,  -949,
    1965,  1293,   529,  2007, -1476,   530,   843,   360, -1554,    75,
    1060,  1372,  1367,  1255,  1995,  2170,  2291,   842,    38,  1115,
     531,  1722,   199,   200,    20,   201,   391,  1583,  1606,  2197,
     532,  1930,    44,  1375,   202,  1568,   246,   261,  1569, -1498,
    -949,  1570,  1571,   320,  1196,    75,  1932,  -949,  1569,  1196,
     946,  1570,  1571,   444,   867,  1607,   844,   176,   473,   302,
     845,   444,   516,   516,   265,    41,   444,  1838,  2257,  2258,
    2198,    50,  1524,   441,   177,   868,   847,   203,   204,  1391,
    1676,  1677,  1678,  1679,  1680,  1681,  1683,  2139,   205,   329,
    1066,   947,  1773,   176,  2259,  1774,  1467,  1468,   948,    53,
     441,  1876, -1554,  1775,  1776,  1777,   190,  1227,   366,  1661,
     846,  2218,  2096,   533,   442,   489,   445,  1317,   849,  -949,
    1148,   443,  2145,  2090,   445,  1469,   848,  1197,  1336,   445,
    1318,  1470,  1197,   367,  1249,   330,  1336,  1050,  1309,   252,
     146,   442,  2100,  1120,   534,   446,    93,  1193,   443,  1816,
     331,   606,  1193,   446,  1530,   263,   611,  2030,   446,  2109,
     190,  1157,  1472,   206,  1525,  1528,  1473,  1050,   850,  1877,
     949,  1878,    59,  1821,    45,   274,  1978,  1761,    60,  1310,
     299,  1890,  -949,    61,  1336,   253,   447,  1311,   299,   190,
     332,   362,  2084,   444,   447,   147,   148,  1762,   139,   447,
    2140,  2141,  1072,   533,  1839,  2274,  1073,  1531,    94,  2143,
     140,  -949,    62,    46,  1050,  1584,  1530,  1778,     5,  1650,
     444,    47,   472,  1844,  2130,   302,   302,    68,  1642,  1978,
     824,   141,  1643,   950,   534,  1779,  1623,   825,  1614,   142,
    1624,   535,  2105,  1845,  2131,  2106,  -949,  2092,    95,  2094,
      96,  1727,  -949,  1780,  1730, -1498,   445,  1077,  1078,  1735,
    1312,  2210,   536,  2211,    10,   323,   324,  2031,    10,  1531,
    2194,  1079,  2260,  2261,    72,   542, -1498,  1614,   207,  1572,
    1573,  1653,  1653,   445,  1435,   446,    75,   537,  1439,  1572,
    1573,   195,  2206,   538,  1714,  2183,  1451,  1452,  1574,  1575,
    2209,  1781,    41,   951,    79,   196,   197,   333,  1574,  1575,
      81,  2224,   446,  2262,  2263,  2212,   143,  1080,   208,   334,
     539,   251,   458,    82,   459,   251,   447,   540,  2187,  2188,
    2178, -1385, -1385, -1385, -1385,  2278,  1988,   198,  1397,  1398,
     541,  1399,   415,  2231,   416,  2232,   914,   299,  1978,  1782,
     103,  -892,  2233,   447,  -892,   115,   116,  -892,  -892,  -892,
    1270,  1271,  1272,  1273,   266,   542,  1050,   543,   209,  1392,
    2242,  2243,  2240,  2241,   117,   544,   199,   200,  2205,   201,
     119,  1358,   295,  1359,  1280,  -215,  1557,  1937,   202,  1938,
    1016,   125,  2271,   871,  1951,  2272,  1952,  1487,   129,   130,
    1489,  1490,  1783,  -892,   131,   132,   545,   335,   336,   133,
     134,  1910,  1784,  2207,   136,  2208,  1914,  1877,   137,  1878,
     337,   144,   338,  1395,  1396,  1397,  1398,  -892,  1399,   156,
     155,   203,   204,   157,   171,  2281,  1395,  1396,  1397,  1398,
     186,  1399,   205,  -892,   172,   173,   224,  2204,  1400, -1384,
   -1384, -1384, -1384,  1946,  1947,  1948,  1949,   546,   865,  1395,
    1396,  1397,  1398,   227,  1399,   228,  1017, -1433,  1395,  1396,
    1397,  1398,   229,  1399,  1785,   231,   232,  1883,   234,   235,
    1725,   237,  1019,   241,   242,   243,   246,   259,    41,   273,
     276,  1695,  1854,  1696,   277,   282,  1697,   302,   283,   292,
     305,  -892,  -892,   299,   307,   309,  1698,  1829,   315,   314,
     302,   319,   316,   353,   354,   356,   365,   206,  1410,  1411,
     363,  1880,   360,   339,   368,   369,   377,   394,   395,  -892,
    -892,   396,   404,  1622,   405,   302,  -892,   422,   425,   434,
    -892,   435,   427,  1857,   340,   452,  1395,  1396,  1397,  1398,
    1857,  1399,   467,  1653,  1675,   470,   475,  -366,   477,  -892,
    1412,  1899,  1413,   480,  1900,   492,  1885,  -892,  1020,   494,
    -892,  -892,   522,   526,   567,   302,   577,  -892,   575,   441,
     580,  -892,   584,  -892,   586,   607,  -892,   608,  -892,   610,
     612,  1896,   615,   625,   689,   190,  1414,  1415,  1416,   691,
     699,  -892,  -892,   706,   871,   707,   813,  -892,   829,  1021,
    1395,  1396,  1397,  1398,   840,  1399,  1022,  -892,  1729,  -892,
     442,   838,  1023,   853,  -892,  1024,   851,   443,   859,   892,
     893,  1911,   207,   936,  -801,   617,  1699,   968,  1950,   971,
     974,  1700,   985,  1417,  1953,  1418,   986,  -892,   991,   988,
     994,   995,   997,  1419,  1701,  1006,  1003,  1009,  1025,  2251,
    -892,  1395,  1396,  1397,  1398,  1039,  1399,  1055,  1012,  1732,
    1013,  1071,   208,  1063,  1088,  1156,  2190,  1017,  1158,  1164,
    1177,  1185,  1183,  1198,  1202,  1015,  1986,  -892,  1213,  1053,
     881,  1220,  1222,  1019,  1224,  1068,  1228,  2040,  1229,   444,
    1085,  1086,  1702,  1237,  1230,  1231,  1085,  1093,  1095,  1395,
    1396,  1397,  1398,  1053,  1399,  1242,  1248,  1737,  1244,  1085,
    1232,  1250,   209,  -892,  1256,  1262,  1026,  1420,  1093,  1150,
    1233,  1152,  -892,  -892,  1395,  1396,  1397,  1398,  1267,  1399,
    1992,  1126,  1893,  1264,  1234,  1274,  1998,  1286,  1235,  1290,
    1703,  1305,  -892,  1306,  1308,  2078, -1387,  1315,  -892,  2079,
    1319,  1321,   445,  1320,  1325,  1395,  1396,  1397,  1398,  1330,
    1399,  1027,  1028,  2089,  1704,  1332,  -892,  1126,  1195,  1020,
     165,  1354,  1357,  1361,  -892,  1363,   472,  -892,  1623,  1364,
     441,   446,  1624,  -892,  1376,  -892,  -892,  1029,  1705, -1511,
    -892,   323,  -892,  1706,  -892,  -892,  -892,  1385,  1221,  1402,
    1403,  1407,  1424,  1707,  1458,  1030,  1437,  1708,  1444,  1459,
    1517,  1044,  1016,  1031,  1555,   871,   299,  1540,  1560,  1593,
    1578,   442,   447,  1023,   302,  1597,  1024,  1619,   443,  1611,
    1626,  1627,  1639,  1634,  1651,  1656,  1254,  1399,  1690,  1691,
    1714,  1694,  1745,  2128,  1427,  1726,  1728,  1731,  1736,  1743,
    1738,  1766,  1748,  1531,  1791,  1789,  1793,  1797,  1808,  1025,
    1805,  1809,  1831,  1085,  1834,  1709,  1835,  1846,  1847,  1848,
    1861,  1085,  1294,  1862,  1870,  1710,  1872,  1881,  1665,  2201,
    2127,  1942,  2203,  1894,  1421,  1943,  1923,  1967,  1017,  1053,
    1973,  1969,  1980,  1975,  1983,  1987,  2179,  2001,  1839,  2004,
     444,  2011,  2014,  2006,  1019,  1335,  2025,  2193,  2019,  2195,
    2016,  2023,  2027,  1085,  2037,  2041,   302,  1085,  2042,  2044,
    2075,  2093,  2095,  2097,  2115,  1422,  1353,  1026,  2111,  1294,
    2118,  2113,  2132,  2133,  2134,  2152,  2161,  2154,  2031,  2173,
    2180,  2185,  2192,  2181,  2191,  2053,  2213,  2217,  2215,  2223,
    2229,  2230,  2238,  2248,  2275,  2277,  1254,  2265,  2279,  1093,
      15,    28,  1258,   445,    74,   437,   275,   193,  1195,  1195,
    1195,   272,  1027,  1028,   262,   296,  1621,   815,  1195,   599,
     226,  1368,   521,  1649,  1655,  1369,  2245,  2039,  1166,  2225,
    1020,   826,   446,  1990,   298,  1335,   151,   153,  1029,   311,
    1195,   441,  1195,  1010,  1195,  2266,  2201,    67,  1195,  1195,
    1195,  1195,  1195,  1195,  1195,  1195,  1030,   469,   245,   321,
     704,   406,  2056,  2057,  1031,  1016,  1892,   299,   871,  1383,
     992,  1021,   302,   447,  2058,  2246,  2247,  2059,  1022,  2250,
    1889,   302,   442,  1825,  1023,  1888,  2252,  1024,  1005,   443,
    2202,  2060,  2061,  2283,  2284,  2062,   628,  2286,  2063,  2287,
    2276,  1180,  2267,  1933,  2196,   170,   589,  1269,  1993,  1719,
    1718,  1903,  2273,  1278,  1247,  1335,  1931,  1956,  1562,  1558,
    1025,  1800,  2117,  1963,  1577,  1085,  1982,  1589,  2256,  1314,
    1810,  1994,  2292,  1836,  1648,  1618,  2010,   393,  1604,  1352,
    1337,  1017,  1138,  2285,  1338,  1254,  1868,  2159,  1869,  1897,
    2227,  1050,  1617,  1018,  2003,  1768,   472,  1019,  1852,  1085,
    2164,   444,  1519,  2175,  1329,  1052,   322,  1199,  1050,  1461,
    2290,  1633,  1591,   999,   418,  1285,   832,  1335,  1203,  2268,
     973,    76,  1747,  1641,     0,     0,     0,     0,  1026,  -361,
     629,     0,  1207,     0,     0,     0,     0,     0,     0,     0,
    1294,     0,     0,     0,   472,     0,     0,     0,     0,     0,
     630,     0,     0,     0,  1195,  1195,  1195,  1195,  1195,  1195,
    1195,     0,     0,   631,   445,     0,   632,   633,   634,   635,
     636,   637,   638,  1027,  1028,     0,     0,  1335,     0,     0,
       0,     0,     0,  1020,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   446,   441,     0,     0,  1724,     0,  1029,
     472,     0,     0,   639,     0,   640,   641,   642,   643,   644,
     645,     0,     0,     0,     0,     0,     0,  1030,     0,  1085,
       0,     0,     0,     0,  1021,  1031,     0,     0,   299,     0,
       0,  1022,     0,     0,   447,   442,     0,  1023,     0,     0,
    1024,     0,   443,  1259,     0,     0,     0,   646,     0,     0,
     632,   633,   634,   635,   636,   637,     0,     0,     0,     0,
       0,     0,     0,     0,  -361,     0,     0,     0,  -361,     0,
       0,     0,     0,  1025,     0,     0,     0,     0,     0,     0,
       0,  1754,  1755,     0,     0,     0,     0,   639,     0,   640,
     641,   642,   643,   644,   645,     0, -1498,  -361,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  -361,     0,   444,     0,     0, -1498,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     647,   646,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1026,     0,    41,     0,     0,   648,  1335,  1335,     0,
       0,     0, -1535,  1085,  1085,     0,  -361,  -361,     0,     0,
       0,     0,     0,     0,  -361,   649,     0,     0,  -361,     0,
       0,  1837,     0,     0,     0,     0,     0,   445,     0,  1335,
       0,     0,   650,     0,     0,     0,  1027,  1028,     0,     0,
       0,     0,     0,     0,  1858,     0,     0,     0,     0,  1867,
    1867,     0,     0,     0,     0,   651,   446,     0,     0,     0,
       0,     0,  1029,     0,   647,     0,     0,     0,     0,     0,
     652,     0,     0,     0,     0,     0,     0,   653,     0,   654,
    1030,     0,     0,     0,     0,     0,  -361,     0,  1031,     0,
    -361,   299,   655,     0,     0,     0,     0,   447,     0,     0,
       0,     0,   656,     0,     0,     0,     0,     0,     0,   657,
       0,  -361,     0,     0,     0,     0,   650,     0,     0,     0,
       0,     0,     0,     0,     0,  1254,  1254,  1254,     0,     0,
    -361,     0,     0,  -361,     0,  1195,     0,     0,     0,     0,
    1195,     0,  -582,   590,     0,  -622,   658,  -622,   659,   660,
     661,     0,  -622,  1085,   652,     0,     0,     0,     0,     0,
    -622,  1017,     0,   654,     0,     0,     0,     0,     0,     0,
       0,     0,   662,     0,     0,     0,   655,  1019,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
   -1535,     0,     0,  -622,  -622,     0,     0,     0,   663,   664,
     665,  -622,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   666,  1966,  -622,   667,   668,     0,  -622,  1977,  1335,
       0,     0,     0,  -361,     0,     0,     0,  1335,  -361,  -622,
       0,     0,   659,   660,   661,  -361,  1085,     0,     0,     0,
       0,     0,     0,     0,  1604,     0,     0,     0,     0,     0,
       0,     0,     0,  -622,     0,     0,  1106,     0,     0,     0,
    -622,  -622,     0,  1020,     0,     0,     0,     0,     0,     0,
       0,  1977,     0,     0,     0,  1335,     0,  -582,     0,     0,
       0,  -582,   663,   664,   665,   590,     0,  -622,     0,  -622,
       0,  -622,     0,     0,  -622,     0,     0,     0,     0,     0,
       0,     0,  -622,  -622,     0,     0,     0,  -622,     0,  2082,
    2082,     0,     0,     0,     0,  1107,     0,  1023,     0,     0,
    1024,  -622,     0,     0,     0,  -582,     0,     0,  -622,     0,
       0,  -622,  -622,     0,     0,  -622,  -622,     0,     0,  -622,
       0,     0,     0,  -622,     0,     0,  -622,     0,  -622,     0,
       0,  -622,     0,  1025,     0,  -622,     0,     0,     0,  -622,
    2082,     0,     0,  2082,     0,     0,     0,     0,     0,     0,
       0,  -622,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  -622,     0,
    1977,     0,  -622,     0,  -622,  -622,     0,     0,     0,     0,
       0,  -622,  -622,  -622,     0,     0,     0,     0,     0,     0,
     705,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1026,  1093,     0,  -622,     0,     0,     0,     0,  2156,
       0,     0,     0,  -622,     0,     0,     0,     0,     0,  -622,
       0,     0,     0,     0,     0,  -622,     0,     0,  2082,  -622,
       0,     0,     0,  -582,     0,     0,     0,     0,     0,     0,
    -622,     0,     0,  -622,     0,     0,  1027,  1028,     0,  -622,
    -622,     0,     0,  -622,  -622,     0, -1554,     0,     0,     0,
       0,  -622,  -622,     0,     0,     0,     0,  -622,  -622,  -622,
    -622,     0,  1029,  -622,     0,     0,  2082,  -622,     0,     0,
       0,     0, -1000,     0,     0,     0,     0,  -622,     0,     0,
    1030,     0,     0,     0,     0, -1000,  -622,     0,  1031,     0,
     190,   299,     0,     0,     0,  -622,     0,  -622,  -622,     0,
    -622,  -622,     0,  -622,  -622,     0,  -622,     0,  -622,     0,
       0,     0, -1468,  -622,     0, -1468,     0,     0, -1468, -1468,
   -1468,  1017,     0,  1279,  -622,  1294,     0, -1468,     0,  -622,
       0,     0,     0,     0,  -622,     0,  -622,  1019,     0,     0,
    2235,     0,     0,  2237,     0,  -622,     0,     0,     0,     0,
       0,  -622,     0,     0,   591,     0,     0,  -622,  1017,     0,
       0,  -622,     0,     0, -1468,     0,     0,     0,  -622,     0,
       0,     0,  -622,  2254,  1019,     0,     0,     0,     0,     0,
       0,  -622,     0,     0,     0,     0,     0,     0, -1468,     0,
       0,     0,     0,     0,  -622,     0,     0,     0,     0,  -622,
       0,  -622,     0,     0, -1468,  1093,     0,     0,     0,  -622,
       0,     0,     0,     0,     0,     0,  2282,     0,     0,  -622,
       0,     0,     0,  1020,     0,     0,     0,     0,  -622,     0,
       0,     0,     0,     0,   441,     0,     0,  -622,     0,  -622,
    -622,     0,     0,  -622,     0,  -622,     0,     0,     0,     0,
    -622,     0,     0,     0,     0,     0,     0,     0,  1294,     0,
    1020,     0, -1468, -1468,     0,     0,  -622,     0,     0,     0,
       0,  -622,     0,     0,     0,   442,  -622,  1023,     0,     0,
    1024,     0,   443,     0,     0,     0,     0,  -622,     0,     0,
   -1468, -1468,     0,     0,     0,     0,   591, -1468,     0,  -622,
       0, -1468,     0,  -622,     0,     0,     0,     0,     0,     0,
    -622,     0,  1051,  1025,  1023,     0,     0,  1024,     0,     0,
   -1468,     0,     0,  1016,     0,     0,   871,     0, -1468,     0,
       0, -1468, -1468,     0,     0,     0,     0,     0, -1468,     0,
       0,     0, -1468,     0, -1468,     0,     0, -1468,     0, -1468,
    1025,     0,     0,     0,   444,     0,     0,     0,     0,     0,
       0,     0, -1468, -1468,     0,     0,     0,     0, -1468,     0,
       0,     0,     0,     0,     0,     0,     0,     0, -1468,     0,
   -1468,  1026,     0,     0,     0, -1468,     0,     0,     0,     0,
    1016,     0,     0,   871,     0,     0,  1496,  1497,  1498,  1017,
       0,     0,     0,     0,     0,     0,     0,     0, -1468,     0,
       0,     0,     0,     0,     0,  1019,     0,   445,  1026,     0,
       0, -1468,     0,     0,     0,     0,  1027,  1028,     0,  1142,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1499,     0,     0,     0,   446,     0, -1468,     0,
       0,     0,  1029,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1027,  1028,     0,  1017,     0,     0,     0,
    1030,     0,     0,     0,     0,     0,     0,     0,  1031,     0,
       0,   299,  1019,     0, -1468,     0,     0,   447,     0,  1029,
       0,     0,     0, -1468, -1468,     0,     0,     0,     0,     0,
       0,  1020,     0,     0,     0,     0,     0,  1030,     0,     0,
   -1468,     0,   441, -1468, -1468,  1031,     0,     0,   299, -1468,
       0,     0,     0,     0,     0,     0,     0,  1351,     0,     0,
       0,     0,     0,     0,     0,     0,     0, -1468,     0,     0,
    1467,  1468,  1021,     0,     0, -1468,     0,     0, -1468,  1022,
       0,     0,     0,   442, -1468,  1023, -1468, -1468,  1024,     0,
     443, -1468,     0, -1468,     0, -1468, -1468, -1468,  1020,  1469,
       0,     0,     0,     0,     0,  1470,     0,     0,     0,   441,
       0,   708,     0,   709,     0,     0,     0,     0,   710,     0,
       0,  1025,     0,     0,     0,     0,   711,     0,  1500,     0,
       0,     0,     0,     0,     0,     0,  1472,     0,     0,  1021,
    1473,     0,     0,     0,     0,     0,  1022,     0,     0,     0,
     442,     0,  1023,     0,     0,  1024,     0,   443,     0,   712,
     713,     0,   444,     0,     0,     0,     0,   714,     0,     0,
    1501,  1502,     0,     0,     0,     0,  1503,     0,     0,   715,
       0,     0,     0,   716,     0,     0,  1504,     0,  1025,  1026,
       0,     0,     0,  1505,     0,   717,     0,  1462,  1463,  1464,
       0,     0,     0,     0,     0,  1465,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1506,     0,     0,   718,
       0,     0,     0,     0,     0,   445,   719,   720,     0,   444,
       0,     0,     0,     0,  1027,  1028,     0,     0,     0,     0,
       0,     0,     0,  1466,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   446,     0,  1026,   721,     0,     0,
    1029,     0,     0,     0,     0,     0,     0,     0,     0,   722,
       0,     0,     0,   723,     0,     0,     0,     0,  1030,     0,
       0,     0,     0,     0,     0,     0,  1031,   724,     0,   299,
       0,     0,   445,     0,   725,   447,     0,   726,   727,     0,
       0,  1027,  1028,     0,     0,   728,     0,     0,     0,     0,
       0,     0,   729,     0,   730,     0,     0,   731,     0,     0,
       0,   446,     0,     0,     0,     0,     0,  1029,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1467,  1468,     0,     0,  1030,     0,     0,     0,     0,
       0,     0,     0,  1031,   732,     0,   299,     0,   733,     0,
     734,     0,   447,     0,  1507,  1508,     0,   735,  1017,  1509,
    1469,  1487,     0,  1510,  1489,  1490,  1470,     0,     0,     0,
       0,     0,     0,     0,  1019,     0,     0,     0,     0,     0,
     736,     0,     0,     0,     0,     0,     0,     0,     0,  1471,
       0,     0,     0,     0,     0,   737,     0,  1472,     0,     0,
       0,  1473,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   738,     0,     0,     0,
       0,     0,     0,     0,     0,   739,     0,     0,     0,     0,
       0,  1474,  1475,     0,     0,     0,     0,  1476,   740,     0,
       0,     0,     0,   741,     0,   742,     0,  1477,     0,     0,
       0,     0,     0,   743,  1478,   708,     0,   709,     0,  1479,
    1020,     0,   710,   744,     0,     0,     0,     0,     0,     0,
     711,   441,   745,     0,     0,     0,     0,  1480,     0,     0,
       0,   746,     0,   747,   748,     0,     0,   749,     0,   750,
       0,     0,     0,     0,   751,     0,     0,     0,     0,     0,
       0,  1187,     0,   712,   713,     0,     0,     0,  1022,     0,
     752,   714,   442,     0,  1023,   753,     0,  1024,     0,   443,
     754,     0,     0,   715,     0,     0,     0,   716,     0,     0,
       0,   755,     0,     0,     0,     0,     0,     0,     0,   717,
       0,     0,     0,   756,     0,     0,     0,   757,     0,     0,
    1025,     0,     0,     0,   758,     0,     0,     0,     0,     0,
       0,     0,     0,   718,     0,     0,     0,     0,     0,     0,
     719,   720,     0,     0,     0,     0,     0,     0,     0,  -757,
       0,     0,  -757,     0,     0,     0,     0,     0,     0,     0,
       0,   444,     0,  1016,     0,     0,   871,     0,     0,     0,
       0,   721,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   722,     0,     0,     0,   723,  1026,     0,
       0,     0,   165,  1481,     0,  1482,  1483,  1484,  1485,     0,
    1486,   724,  1487,  1488,     0,  1489,  1490,     0,   725,     0,
       0,   726,   727,     0,     0,     0,     0,     0,     0,   728,
       0,     0,     0,     0,   445,  -757,   729,     0,   730, -1480,
       0,   731,     0,  1027,  1028,     0,     0,     0,     0,  1017,
       0,  -757,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1100,     0,   446,  1016,  1019,     0,   871,     0,  1029,
       0,     0,     0,     0,     0,     0,     0,     0,   732,     0,
       0,     0,   733,     0,   734,     0,     0,  1030,  1215,     0,
       0,   735,     0,     0,     0,  1031,     0,     0,   299,     0,
       0,     0,     0,     0,   447,     0,  1188,  1189,     0,     0,
       0,     0,     0,     0,   736,  1190,     0,     0,     0,     0,
       0,     0,     0,     0, -1476,     0,     0,     0,     0,   737,
       0,     0,     0,     0,     0,     0,     0,  -757,     0,     0,
    1017,     0,     0,     0,     0,     0,  1016,     0,  -757,   871,
     738,  1020,     0,     0,     0,     0,  1019,     0,     0,   739,
       0,     0,   441,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   740,     0,     0,     0,     0,   741,  -757,   742,
       0,     0,     0,     0,     0,  -757,     0,   743,     0,  -757,
       0,  -757,  1021,     0,  -757,     0,  -757,   744,     0,  1022,
       0,     0,     0,   442,     0,  1023,   745,     0,  1024,     0,
     443,     0,     0,     0,     0,   746,     0,   747,   748,     0,
       0,   749,  1017,   750,     0,     0,     0,  -757,   751,     0,
       0,     0,  -757,     0,     0,     0,     0,     0,  1019,     0,
       0,  1025,  1020,     0,   752,     0,     0,     0,     0,   753,
       0,     0,  1142,   441,   754,     0,     0,     0,     0,     0,
       0,  1016,     0,     0,   871,   755,     0,     0,  -757,     0,
       0,     0,     0,     0,     0,     0,     0,   756, -1480,     0,
       0,   757,   444,  1021,     0,     0,     0,     0,     0,     0,
    1022, -1476,     0,     0,   442,  -757,  1023,     0,     0,  1024,
       0,   443,     0,     0,     0,     0,     0,     0,     0,  1026,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1020,  -757,     0,     0,     0,     0,
       0,  -757,  1025,     0,     0,   441,     0,  1017,     0,     0,
    -757,  -757,     0,  1016,     0,   445,   871,     0,     0,  1146,
       0,     0,     0,  1019,  1027,  1028,     0,     0,     0, -1476,
    -757,     0,     0,     0,     0,  1021,  -757,     0,     0,     0,
       0,  -757,  1022,   444,   446,     0,   442,     0,  1023,     0,
    1029,  1024,     0,   443,  -757,     0,     0,     0, -1480,     0,
       0,     0,  -757,     0,     0,  -757,     0,     0,  1030,     0,
    1026,  -757,     0,     0,     0,     0,  1031,     0,     0,   299,
       0,     0,     0,     0,  1025,   447,     0,     0,     0,  1017,
       0,     0,     0,     0,     0,     0,     0,     0,  1016,     0,
       0,   871,     0,     0,     0,  1019,   445,     0,     0,  1020,
       0,     0,     0,     0,     0,  1027,  1028,     0,     0,     0,
     441,     0,     0,     0,     0,   444,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   446,     0,     0,     0,     0,
       0,  1029,     0,     0,     0,     0,     0,     0,     0,     0,
    1021,     0,  1026,     0,     0,     0,     0,  1022,     0,  1030,
       0,   442,     0,  1023,     0,     0,  1024,  1031,   443,     0,
     299,     0,     0,     0,  1017,     0,   447,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   445,     0,
    1019,  1020,  1016,     0,     0,   871,     0,  1027,  1028,  1025,
       0,     0,   441,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1016,     0,     0,   871,   446,     0,     0,
       0,     0,     0,  1029,     0,     0,     0,     0,     0,     0,
       0,     0,  1021,     0,     0,     0,     0,     0,     0,  1022,
     444,  1030,     0,   442,     0,  1023,     0,     0,  1024,  1031,
     443,     0,   299,     0,     0,     0,     0,     0,   447,     0,
       0,     0,     0,     0,     0,     0,     0,  1026,  1017,     0,
       0,     0,  1356,     0,     0,     0,  1020,     0,     0,     0,
       0,  1025,     0,     0,  1019,     0,     0,   441,     0,  1017,
       0,     0,     0,     0,     0,  1016,     0,     0,   871,     0,
       0,     0,     0,   445,     0,  1019,     0,  1016,     0,     0,
     871,     0,  1027,  1028,     0,     0,     0,  1021,     0,     0,
       0,     0,   444,     0,  1022,     0,     0,     0,   442,     0,
    1023,     0,   446,  1024,     0,   443,     0,     0,  1029,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1026,
       0,     0,     0,     0,     0,     0,  1030,     0,     0,     0,
       0,     0,     0,     0,  1031,     0,  1025,   299,     0,     0,
    1020,  1017,     0,   447,     0,     0,     0,     0,     0,     0,
       0,   441,     0,  1017,     0,   445,     0,  1019,     0,     0,
       0,  1020,     0,     0,  1027,  1028,     0,     0,     0,  1019,
       0,     0,   441,     0,     0,     0,     0,   444,     0,     0,
    1239,  1021,     0,     0,   446,     0,     0,     0,  1022,     0,
    1029,     0,   442,     0,  1023,     0,     0,  1024,     0,   443,
       0,     0,  1021,     0,  1026,     0,     0,     0,  1030,  1022,
       0,     0,     0,   442,     0,  1023,  1031,     0,  1024,   299,
     443,     0,     0,     0,     0,   447,     0,     0,     0,     0,
    1025,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     445,     0,     0,  1020,     0,     0,  1017,     0,     0,  1027,
    1028,  1025,     0,     0,   441,  1020,     0,     0,     0,     0,
       0,     0,  1019,     0,     0,     0,   441,     0,     0,   446,
       0,   444,     0,     0,     0,  1029,     0,     0,     0,     0,
       0,     0,     0,     0,  1021,     0,     0,     0,     0,     0,
       0,  1022,   444,  1030,     0,   442,  1021,  1023,  1026,     0,
    1024,  1031,   443,  1022,   299,     0,     0,  1064,     0,  1023,
     447,     0,  1024,     0,   443,     0,     0,     0,     0,  1026,
       0,     0,     0,     0,     0,     0,  1017,     0,  1631,     0,
       0,     0,     0,  1025,   445,     0,     0,     0,     0,     0,
       0,     0,  1019,  1027,  1028,  1025,     0,     0,  1020,     0,
    1738,     0,     0,     0,     0,   445,     0,     0,     0,   441,
       0,     0,     0,   446,  1027,  1028,     0,     0,     0,  1029,
       0,     0,     0,     0,   444,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   446,     0,   444,  1030,     0,  1187,
    1029,     0,     0,     0,     0,  1031,  1022,     0,   299,     0,
     442,  1026,  1023,     0,   447,  1024,     0,   443,  1030,     0,
       0,     0,     0,  1026,     0,     0,  1031,     0,     0,   299,
       0,  1106,     0,     0,     0,   447,     0,     0,  1020,     0,
       0,     0,     0,     0,     0,  1017,     0,   445,  1025,     0,
       0,     0,     0,     0,     0,     0,  1027,  1028,     0,   445,
       0,  1019,     0,     0,     0,     0,     0,     0,  1027,  1028,
       0,     0,     0,     0,     0,     0,   446,     0,     0,     0,
       0,     0,  1029,     0,     0,     0,     0,     0,   446,   444,
    1051,     0,  1023,     0,  1029,  1024,     0,     0,     0,     0,
    1030,   632,   633,   634,   635,   636,   637,   638,  1031,     0,
       0,   299,  1030,     0,     0,     0,  1026,   447,     0,     0,
    1031,     0,     0,   299,     0,     0,     0,     0,  1025,   447,
    2045,  2046,     0,     0,     0,     0,     0,     0,   639,     0,
     640,   641,   642,   643,   644,   645,     0,  1020,     0,     0,
       0,     0,   445,     0,     0,     0,     0,     0,   441,     0,
       0,  1027,  1028,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   446,   646,     0,     0,     0,     0,  1029,  1187,     0,
       0,     0,     0,     0,     0,  1022,  1026,     0,     0,   442,
       0,  1023,     0,     0,  1024,  1030,   443,     0,     0,     0,
       0,     0,     0,  1031,     0,     0,   299,     0,     0,     0,
       0,     0,   447,     0,  1188,  1189,     0,     0,     0,     0,
       0,     0,  1682,  1190,     0,     0,     0,  1025,     0,     0,
       0,  1027,  1028,     0,     0,     0,     0,     0,     0,     0,
       0, -1554,     0,     0,     0,     0,  2047,     0,     0,     0,
       0,     0,     0,     0,     0,   647,     0,  1029,     0,     0,
       0,     0,     0,     0,     0,     0,     0, -1000,   444,     0,
       0,   648,     0,     0,     0,  1030,     0,     0,     0,     0,
   -1000,     0,     0,  1031,     0,   190,   299,  2048,  2049,     0,
       0,     0,     0,     0,     0,  1026,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   650,     0,     0,
       0,     0,  2050,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     651,   445,     0,     0,     0,     0,     0,     0,     0,     0,
    1027,  1028,     0,     0,     0,   652,     0,     0,     0,     0,
       0,     0,   653,     0,   654,     0,     0,  2051,     0,     0,
     446,     0,     0,     0,     0,     0,  1029,   655,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1030,     0,     0,     0,     0,     0,
       0,     0,  1031,     0,     0,   299,     0,     0,     0,     0,
       0,   447,     0,  1188,  1189,     0,     0,     0,     0,     0,
       0,  1909,  1190,     0,     0,     0,     0,     0,     0,     0,
       0,   658,     0,   659,   660,   661,     0,     0,     0,     0,
    2052,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2053,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2054,     0,
       0,     0,     0,   663,   664,   665,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   666,     0,     0,   667,
     668,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    2055
};

static const yytype_int16 yycheck[] =
{
      84,   176,   132,   416,   230,   575,   726,   464,   938,  1063,
     539,   540,   902,   327,   897,   656,  1317,   755,   690,  1135,
     692,   196,   197,  1246,  1246,   908,   201,   202,   203,   204,
     205,  1246,   207,  1246,   209,   896,   228,   260,   230,   231,
    1246,   916,   234,  1056,   905,   906,  1142,  1427,  1428,   872,
     873,    13,  1156,   697,   929,     9,   491,  1724,    17,   920,
     921,  1280,   898,   193,     6,     9,  1159,    56,   373,    17,
       6,    23,    21,   934,   935,   250,   160,   252,   607,     6,
      96,     6,    22,    48,   259,     6,   122,  1125,  1083,    70,
     827,    85,   267,   285,   114,   231,  1091,   289,   234,   291,
    1216,    54,     9,    63,     9,  1321,   281,   282,   300,   284,
      72,   303,    96,   171,   182,   290,  1239,    56,    49,  1271,
    1272,  1273,     9,  1119,    28,   118,    88,   170,    56,   352,
    1873,   121,   240,   994,    22,    70,   359,    70,   166,    49,
      66,    49,  1137,   448,     9,    50,     0,    49,   118,   285,
     107,   214,   260,   289,  1277,   291,   331,    32,    70,   334,
     335,   240,   337,  1176,   300,    66,   171,   303,   394,    56,
     396,    70,   364,  1034,   236,    49,   139,  1215,   353,   207,
      86,  1031,   374,   139,   214,  1308,   300,   215,   218,   381,
     413,  1858,   864,  1016,   121,   370,   248,   420,  1021,  1303,
     392,   236,   394,    61,   396,  1066,   878,    28,   150,  1045,
     433,   115,    86,   279,   183,   198,   236,   522,   122,  1418,
     214,   224,    40,   206,   308,   417,  1425,   419,   364,    49,
      88,    89,    70,  1356,   457,   325,   121,   180,   374,  1100,
     415,   467,   225,   236,    70,   381,   918,   470,   423,  1179,
     171,  1529,   372,   322,   236,   123,   460,  1295,  1133,  1082,
     288,   899,   214,   698,   248,  1361,   236,   988,   347,  1547,
    1007,  1008,   233,   234,   466,   467,   468,    30,   260,    23,
     918,  1385,  1143,   419,  1377,   923,   173,  1148,   122,   164,
     195,   483,   236,   236,   115,    48,   279,   280,   418,   167,
     523,   180,   477,  1407,   287,   288,   248,   233,    73,   207,
     293,   294,  1325,   397,   380,    37,   400,  1595,   541,  1357,
     225,   305,   497,   498,   528,   236,   236,   441,  1324,   183,
     466,   236,   468,   441,  1006,  1458,   223,   406,   243,   236,
     223,  1560,   311,   346,  1339,   435,   269,   236,   311,  1239,
     988,   403,   527,   260,   577,   311,   214,  1635,   149,   582,
    1001,  1002,   537,   251,  1187,  1009,     0,  1411,  1210,   244,
     988,   236,   168,   565,  1418,   301,   280,  1260,  1239,  1417,
     442,  1425,   321,   262,   442,  1246,  1538,  1277,   456,   564,
     210,   113,  2135,   456,   325,   587,   588,   572,    92,   442,
     301,   384,  1285,   363,  1125,   441,   442,   442,   123,   979,
     315,   318,   442,   543,   442,  1276,  1277,   325,  1308,   325,
    1536,   174,   442,   325,  1520,   360,   442,   360,   651,   565,
    1305,   606,  1648,   341,   424,   293,   611,   442,   613,   341,
     258,   616,   436,   618,   409,   620,   621,  1308,   360,   442,
     625,   325,   400,  1289,   443,   404,   437,   311,   442,   408,
    1564,   360,   350,  1741,  1459,   657,  1356,  1188,  1189,  1190,
     214,  1109,   442,   378,  1211,   403,   403,  1198,   403,   438,
     236,   434,  1343,  1319,   441,   442,  1347,  1348,   442,  1350,
     442,   666,   667,  1692,  1215,  1356,   218,   424,   442,  1220,
     442,  1222,   407,  1224,   435,  1226,   442,  1228,  1229,  1230,
    1231,  1232,  1233,  1234,  1235,   442,   456,   442,   441,   310,
     441,   442,   360,   458,   411,   458,   117,   435,   411,   435,
    1366,   442,   442,   435,   360,    70,   434,   441,   448,   424,
     502,  1402,   376,   448,  1598,   442,   458,  1848,   456,  1587,
    1188,  1189,  1190,   442,   456,   168,  1649,   322,   354,   458,
    1198,   435,   227,   228,  1406,   187,   871,   697,  1458,  1665,
    1188,  1189,  1190,   269,  1295,  1010,   223,  1796,  1219,   187,
    1198,  1619,  1220,   187,  1222,  1226,  1224,  2254,  1226,   187,
    1228,  1229,  1230,  1231,  1232,  1233,  1234,  1235,   456,  1594,
    1861,   316,  1220,  2025,  1222,  2027,  1224,   441,   442,   405,
    1228,  1229,  1230,  1231,  1232,  1233,  1234,  1235,   187,   456,
     458,   604,    25,   457,   450,   451,   452,   453,  1819,   455,
    1908,   823,   458,   251,   988,   827,  1357,   331,   830,   831,
     236,   406,   364,   818,    31,   837,  1287,    28,  1692,   364,
     187,   442,   248,   402,  1750,    63,   409,    11,   175,   156,
     240,   300,   456,   258,   839,  2045,  1387,   200,   891,   167,
    1793,   213,  1795,  1394,  1395,  1396,  1397,  1398,  1399,  1400,
     260,  1959,  1518,  1961,  1404,  1329,   442,   823,   441,  1333,
     188,   827,   448,    30,   830,   831,  1417,   293,  1003,   124,
     394,   837,  1715,  1716,  1717,  1828,   898,     9,   126,   304,
     459,  1989,   187,   426,   305,     9,   236,    71,  1593,  1980,
       9,   150,  1561,   110,   266,   128,   348,   919,  1567,    66,
     426,   923,   350,   925,   115,   927,   928,  1860,   930,  2161,
     348,   354,  2020,  2021,   348,   441,  1387,  1467,  1743,  1387,
     348,   118,   285,   945,    56,   120,  1394,  1395,  1396,  1397,
    1398,  1399,  1400,   986,   411,  1626,   958,  1871,   163,   195,
     195,  1809,   341,     9,   227,   228,  1394,  1395,  1396,  1397,
    1398,  1399,  1400,   975,   449,  1976,   245,   284,  1979,  1527,
    2013,  2013,  1433,   923,  1946,  1947,  1948,  1949,  2013,   991,
    2013,   976,   441,   442,   341,  1901,  1902,  2013,   198,  2273,
     236,   236,   329,   288,    30,  1007,  1008,   243,   243,   903,
      56,   202,   958,   198,   199,   360,  2290,  1865,   330,   349,
     255,  1826,   107,   335,  1188,  1189,  1190,   245,   456,   975,
     924,    27,   926,   180,  1198,   263,   442,   931,  1568,   236,
     240,   310,   448,  1045,   567,   240,   940,  1577,  1954,  1955,
     245,   441,   442,   156,   456,   240,  1587,  1588,  1222,   236,
     260,  1007,  1008,  1723,  1228,  1229,  1230,  1231,  1728,  1729,
    1234,  1235,  1732,  1733,  1734,   260,  1736,  1737,   102,   315,
     315,  2192,  1902,   195,   289,   456,   233,    11,  1619,   358,
     175,   195,   310,  1793,   245,  1795,   195,   236,   236,   200,
     126,    25,    26,   188,  1797,   450,   451,   452,   453,     8,
     455,   223,  2038,   458,  1613,  1764,  1765,   368,   313,  1121,
     456,  2122,  2210,  2211,   236,  1120,    83,   173,  1828,  1628,
     245,   243,   236,    57,  1954,  1955,    35,   236,   240,   243,
     358,  1790,   378,   378,   243,   363,   381,   382,  1181,   195,
    1799,  1091,     1,  1846,   301,     4,   368,   236,   260,   310,
    1860,  1163,  1157,  1057,  1835,  2029,  2277,   418,   120,  1109,
      19,  1622,    96,    97,   312,    99,   277,   223,     8,   258,
      29,   284,   356,  1168,   108,     9,   449,   456,    12,   188,
     236,    15,    16,   456,  1725,   310,   279,   243,    12,  1730,
     195,    15,    16,   315,   167,    35,   418,   358,   403,  1211,
     368,   315,   448,   448,    63,   214,   315,   126,    90,    91,
     299,   307,   324,   195,   442,   188,   368,   151,   152,    70,
    1394,  1395,  1396,  1397,  1398,  1399,  1400,   437,   162,     1,
     905,   236,    33,   358,   116,    36,   156,   157,   243,   456,
     195,   251,   437,    44,    45,    46,   441,  1022,   211,  1383,
     418,  2125,  1933,   202,   236,  1211,   378,   423,   368,   315,
     935,   243,  2012,  1922,   378,   185,   418,  1725,  1809,   378,
     436,   191,  1730,   236,  1049,    47,  1817,  1289,   166,   372,
     319,   236,  1941,   927,   233,   407,   275,  1725,   243,   411,
      62,   530,  1730,   407,   213,   456,   535,   154,   407,  1958,
     441,   945,   222,   237,   416,  1255,   226,  1319,   418,   319,
     315,   321,   456,  1590,   169,   456,  1808,   240,   456,   207,
     442,  1670,   378,   356,  1865,   418,   448,   215,   442,   441,
     102,   456,  1900,   315,   448,   374,   375,   260,    60,   448,
    1999,  2000,   404,   202,   263,  2219,   408,   266,   337,  2008,
      72,   407,   456,   208,  1366,   411,   213,   158,   311,  1371,
     315,   216,  1266,   240,   240,  1377,  1378,   120,   159,  1861,
     319,    93,   163,   378,   233,   176,   404,   326,  1328,   101,
     408,   240,  1950,   260,   260,  1953,   442,  1927,   377,  1929,
     379,  1445,   448,   194,  1448,   167,   378,   296,   297,  1453,
     288,  2111,   261,  2113,     2,   227,   228,   264,     6,   266,
    2053,   310,   294,   295,   135,   364,   188,  1367,   352,   253,
     254,  1377,  1378,   378,  1220,   407,   310,   286,  1224,   253,
     254,    11,  2091,   292,   270,   271,  1232,  1233,   272,   273,
    2099,   242,   214,   448,   456,    25,    26,   219,   272,   273,
     356,  2132,   407,   335,   336,  2114,   178,   356,   392,   231,
     319,   166,   278,   444,   280,   170,   448,   326,   270,   271,
    2038,   427,   428,   429,   430,  2225,  1825,    57,   452,   453,
     339,   455,   319,  2142,   321,  2144,     1,   442,  1980,   290,
     169,     6,  2151,   448,     9,   456,   356,    12,    13,    14,
     427,   428,   429,   430,   363,   364,  1518,   366,   442,   360,
     233,   234,  2171,  2172,   239,   374,    96,    97,  2086,    99,
     442,   319,   456,   321,   438,   384,   440,   265,   108,   267,
       6,   341,  2213,     9,   153,  2216,   155,   457,   456,   456,
     460,   461,   343,    58,   456,   456,   405,   319,   320,   456,
     359,  1725,   353,  2093,   456,  2095,  1730,   319,   216,   321,
     332,   405,   334,   450,   451,   452,   453,    82,   455,   356,
     456,   151,   152,   235,   442,  2234,   450,   451,   452,   453,
     182,   455,   162,    98,   456,   456,   283,  2079,   462,   427,
     428,   429,   430,  1769,  1770,  1771,  1772,   456,   668,   450,
     451,   452,   453,   456,   455,   280,    82,   458,   450,   451,
     452,   453,   280,   455,   415,   403,   277,  1660,   403,   395,
     462,    24,    98,   456,   356,   332,   449,   372,   214,   456,
     107,    31,  1627,    33,   442,   384,    36,  1649,   367,    56,
     236,   156,   157,   442,    85,   175,    46,  1597,   356,   456,
    1662,   456,   351,   372,   283,   109,   211,   237,    25,    26,
     363,  1656,   236,   435,   456,   249,    68,   280,   410,   184,
     185,   280,   456,   149,   356,  1687,   191,   249,    23,   442,
     195,   456,   277,  1633,   456,   236,   450,   451,   452,   453,
    1640,   455,   280,  1649,   458,   301,   456,    84,    84,   214,
      67,  1696,    69,   442,  1699,   436,  1662,   222,   184,   442,
     225,   226,   400,   384,   317,  1727,   403,   232,   435,   195,
     234,   236,   200,   238,   442,   319,   241,   403,   243,   364,
     218,  1687,    55,   384,    27,   441,   103,   104,   105,   188,
     372,   256,   257,   456,     9,   356,   456,   262,   364,   225,
     450,   451,   452,   453,   225,   455,   232,   272,   458,   274,
     236,   442,   238,   346,   279,   241,   438,   243,   214,   109,
     236,  1727,   352,   306,   405,    37,   176,   381,  1773,   287,
     281,   181,   448,   150,  1779,   152,   403,   302,   400,   459,
     180,    27,   362,   160,   194,   400,   463,   174,   274,  2189,
     315,   450,   451,   452,   453,   442,   455,     9,   456,   458,
     456,   236,   392,   405,   136,   107,  2049,    82,    17,   441,
     172,   402,   188,   459,   236,   895,  1821,   342,   127,   899,
      30,   459,   459,    98,   459,   905,   459,  1880,   459,   315,
     910,   911,   242,   128,   459,   459,   916,   917,   918,   450,
     451,   452,   453,   923,   455,   205,   403,   458,    56,   929,
     459,   434,   442,   378,   130,   348,   342,   234,   938,   939,
     459,   941,   387,   388,   450,   451,   452,   453,   132,   455,
    1830,   248,   458,   319,   459,   133,  1836,   100,   459,   399,
     290,   403,   407,   137,    49,  1890,   402,   138,   413,  1894,
     400,   397,   378,   402,   180,   450,   451,   452,   453,   143,
     455,   387,   388,   458,   314,   436,   431,   248,   988,   184,
      49,   146,   180,   112,   439,   333,  1830,   442,   404,   380,
     195,   407,   408,   448,   122,   450,   451,   413,   338,   442,
     455,   227,   457,   343,   459,   460,   461,   114,  1018,    49,
     365,   114,   441,   353,   187,   431,   403,   357,   442,   341,
     309,   236,     6,   439,   134,     9,   442,   163,   438,   403,
     171,   236,   448,   238,  1986,   366,   241,   403,   243,   210,
      49,   218,   210,   180,   280,   193,  1056,   455,   447,   446,
     270,   218,   398,  1988,   233,   458,   458,   458,   458,   341,
     373,   131,   403,   266,   265,   269,   187,   400,   403,   274,
     331,    49,   138,  1083,     8,   415,   180,   438,   126,   438,
     403,  1091,  1092,     9,   307,   425,   308,   173,   202,  2072,
    1986,   329,  2078,   404,   401,   344,   268,   125,    82,  1109,
     110,   435,    49,   435,   175,   285,  2041,   141,   263,   142,
     315,   262,   144,   240,    98,  1125,   113,  2052,   300,  2054,
     289,   284,   394,  1133,     7,   116,  2078,  1137,   220,    67,
     442,   156,   156,   129,   136,   442,  1146,   342,   328,  1149,
     102,   328,    49,   240,   218,   145,    95,   267,   264,   148,
      91,   203,   438,   221,   192,   390,    49,   307,   406,   344,
     240,   240,   147,   174,   307,   423,  1176,   293,   140,  1179,
       6,    22,   156,   378,    54,   358,   193,   132,  1188,  1189,
    1190,   188,   387,   388,   178,   211,  1340,   601,  1198,   518,
     136,  1158,   448,  1369,  1378,  1159,  2179,  1876,   964,  2134,
     184,   614,   407,  1829,   227,  1215,   109,   113,   413,   239,
    1220,   195,  1222,   890,  1224,  2198,  2199,    49,  1228,  1229,
    1230,  1231,  1232,  1233,  1234,  1235,   431,   397,   160,   247,
     588,   322,  1884,  1884,   439,     6,  1671,   442,     9,  1182,
     863,   225,  2194,   448,  1884,  2180,  2181,  1884,   232,  2184,
    1669,  2203,   236,  1592,   238,  1667,  2191,   241,   878,   243,
    2076,  1884,  1884,  2246,  2247,  1884,   569,  2250,  1884,  2252,
    2222,   978,  2199,  1752,  2068,   124,   500,  1066,  1833,  1430,
    1429,  1711,  2217,  1071,  1045,  1295,  1750,  1786,  1285,  1282,
     274,  1560,  1970,  1796,  1292,  1305,  1817,  1298,  2194,  1109,
    1585,  1834,  2285,  1609,  1367,  1333,  1850,  2203,  1318,  1143,
    1131,    82,   930,  2248,  1133,  1325,  1640,  2023,  1640,  1689,
    2135,  2273,  1332,    94,  1841,  1534,  2170,    98,  1622,  1339,
    2028,   315,  1249,  2034,  1121,   899,   247,   989,  2290,  1244,
    2275,  1351,  1303,   870,   333,  1074,   623,  1357,   997,  2205,
     834,    57,  1473,  1363,    -1,    -1,    -1,    -1,   342,     0,
       1,    -1,  1004,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1380,    -1,    -1,    -1,  2218,    -1,    -1,    -1,    -1,    -1,
      21,    -1,    -1,    -1,  1394,  1395,  1396,  1397,  1398,  1399,
    1400,    -1,    -1,    34,   378,    -1,    37,    38,    39,    40,
      41,    42,    43,   387,   388,    -1,    -1,  1417,    -1,    -1,
      -1,    -1,    -1,   184,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   407,   195,    -1,    -1,  1437,    -1,   413,
    2274,    -1,    -1,    74,    -1,    76,    77,    78,    79,    80,
      81,    -1,    -1,    -1,    -1,    -1,    -1,   431,    -1,  1459,
      -1,    -1,    -1,    -1,   225,   439,    -1,    -1,   442,    -1,
      -1,   232,    -1,    -1,   448,   236,    -1,   238,    -1,    -1,
     241,    -1,   243,   457,    -1,    -1,    -1,   118,    -1,    -1,
      37,    38,    39,    40,    41,    42,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   135,    -1,    -1,    -1,   139,    -1,
      -1,    -1,    -1,   274,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1521,  1522,    -1,    -1,    -1,    -1,    74,    -1,    76,
      77,    78,    79,    80,    81,    -1,   167,   168,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   183,    -1,   315,    -1,    -1,   188,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     201,   118,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   342,    -1,   214,    -1,    -1,   217,  1587,  1588,    -1,
      -1,    -1,   223,  1593,  1594,    -1,   227,   228,    -1,    -1,
      -1,    -1,    -1,    -1,   235,   236,    -1,    -1,   239,    -1,
      -1,  1611,    -1,    -1,    -1,    -1,    -1,   378,    -1,  1619,
      -1,    -1,   253,    -1,    -1,    -1,   387,   388,    -1,    -1,
      -1,    -1,    -1,    -1,  1634,    -1,    -1,    -1,    -1,  1639,
    1640,    -1,    -1,    -1,    -1,   276,   407,    -1,    -1,    -1,
      -1,    -1,   413,    -1,   201,    -1,    -1,    -1,    -1,    -1,
     291,    -1,    -1,    -1,    -1,    -1,    -1,   298,    -1,   300,
     431,    -1,    -1,    -1,    -1,    -1,   307,    -1,   439,    -1,
     311,   442,   313,    -1,    -1,    -1,    -1,   448,    -1,    -1,
      -1,    -1,   323,    -1,    -1,    -1,    -1,    -1,    -1,   330,
      -1,   332,    -1,    -1,    -1,    -1,   253,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1715,  1716,  1717,    -1,    -1,
     351,    -1,    -1,   354,    -1,  1725,    -1,    -1,    -1,    -1,
    1730,    -1,     0,     1,    -1,     3,   367,     5,   369,   370,
     371,    -1,    10,  1743,   291,    -1,    -1,    -1,    -1,    -1,
      18,    82,    -1,   300,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   393,    -1,    -1,    -1,   313,    98,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     411,    -1,    -1,    51,    52,    -1,    -1,    -1,   419,   420,
     421,    59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   432,  1802,    71,   435,   436,    -1,    75,  1808,  1809,
      -1,    -1,    -1,   444,    -1,    -1,    -1,  1817,   449,    87,
      -1,    -1,   369,   370,   371,   456,  1826,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1834,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   111,    -1,    -1,   177,    -1,    -1,    -1,
     118,   119,    -1,   184,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1861,    -1,    -1,    -1,  1865,    -1,   135,    -1,    -1,
      -1,   139,   419,   420,   421,     1,    -1,     3,    -1,     5,
      -1,   149,    -1,    -1,    10,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    18,   161,    -1,    -1,    -1,   165,    -1,  1899,
    1900,    -1,    -1,    -1,    -1,   236,    -1,   238,    -1,    -1,
     241,   179,    -1,    -1,    -1,   183,    -1,    -1,   186,    -1,
      -1,   189,   190,    -1,    -1,    51,    52,    -1,    -1,   197,
      -1,    -1,    -1,    59,    -1,    -1,   204,    -1,   206,    -1,
      -1,   209,    -1,   274,    -1,    71,    -1,    -1,    -1,    75,
    1950,    -1,    -1,  1953,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    87,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   246,    -1,
    1980,    -1,   250,    -1,   252,   111,    -1,    -1,    -1,    -1,
      -1,   259,   118,   119,    -1,    -1,    -1,    -1,    -1,    -1,
     126,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   342,  2012,    -1,   282,    -1,    -1,    -1,    -1,  2019,
      -1,    -1,    -1,   149,    -1,    -1,    -1,    -1,    -1,   297,
      -1,    -1,    -1,    -1,    -1,   161,    -1,    -1,  2038,   165,
      -1,    -1,    -1,   311,    -1,    -1,    -1,    -1,    -1,    -1,
     318,    -1,    -1,   179,    -1,    -1,   387,   388,    -1,   327,
     186,    -1,    -1,   189,   190,    -1,   397,    -1,    -1,    -1,
      -1,   197,   340,    -1,    -1,    -1,    -1,   345,   204,   347,
     206,    -1,   413,   209,    -1,    -1,  2086,   355,    -1,    -1,
      -1,    -1,   423,    -1,    -1,    -1,    -1,   365,    -1,    -1,
     431,    -1,    -1,    -1,    -1,   436,   374,    -1,   439,    -1,
     441,   442,    -1,    -1,    -1,   383,    -1,   385,   386,    -1,
     246,   389,    -1,   391,   250,    -1,   252,    -1,   396,    -1,
      -1,    -1,     6,   259,    -1,     9,    -1,    -1,    12,    13,
      14,    82,    -1,    17,   412,  2145,    -1,    21,    -1,   417,
      -1,    -1,    -1,    -1,   422,    -1,   282,    98,    -1,    -1,
    2160,    -1,    -1,  2163,    -1,   433,    -1,    -1,    -1,    -1,
      -1,   297,    -1,    -1,   442,    -1,    -1,   445,    82,    -1,
      -1,   449,    -1,    -1,    58,    -1,    -1,    -1,   456,    -1,
      -1,    -1,   318,  2193,    98,    -1,    -1,    -1,    -1,    -1,
      -1,   327,    -1,    -1,    -1,    -1,    -1,    -1,    82,    -1,
      -1,    -1,    -1,    -1,   340,    -1,    -1,    -1,    -1,   345,
      -1,   347,    -1,    -1,    98,  2225,    -1,    -1,    -1,   355,
      -1,    -1,    -1,    -1,    -1,    -1,  2236,    -1,    -1,   365,
      -1,    -1,    -1,   184,    -1,    -1,    -1,    -1,   374,    -1,
      -1,    -1,    -1,    -1,   195,    -1,    -1,   383,    -1,   385,
     386,    -1,    -1,   389,    -1,   391,    -1,    -1,    -1,    -1,
     396,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2278,    -1,
     184,    -1,   156,   157,    -1,    -1,   412,    -1,    -1,    -1,
      -1,   417,    -1,    -1,    -1,   236,   422,   238,    -1,    -1,
     241,    -1,   243,    -1,    -1,    -1,    -1,   433,    -1,    -1,
     184,   185,    -1,    -1,    -1,    -1,   442,   191,    -1,   445,
      -1,   195,    -1,   449,    -1,    -1,    -1,    -1,    -1,    -1,
     456,    -1,   236,   274,   238,    -1,    -1,   241,    -1,    -1,
     214,    -1,    -1,     6,    -1,    -1,     9,    -1,   222,    -1,
      -1,   225,   226,    -1,    -1,    -1,    -1,    -1,   232,    -1,
      -1,    -1,   236,    -1,   238,    -1,    -1,   241,    -1,   243,
     274,    -1,    -1,    -1,   315,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   256,   257,    -1,    -1,    -1,    -1,   262,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   272,    -1,
     274,   342,    -1,    -1,    -1,   279,    -1,    -1,    -1,    -1,
       6,    -1,    -1,     9,    -1,    -1,    12,    13,    14,    82,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   302,    -1,
      -1,    -1,    -1,    -1,    -1,    98,    -1,   378,   342,    -1,
      -1,   315,    -1,    -1,    -1,    -1,   387,   388,    -1,   112,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    58,    -1,    -1,    -1,   407,    -1,   342,    -1,
      -1,    -1,   413,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   387,   388,    -1,    82,    -1,    -1,    -1,
     431,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   439,    -1,
      -1,   442,    98,    -1,   378,    -1,    -1,   448,    -1,   413,
      -1,    -1,    -1,   387,   388,    -1,    -1,    -1,    -1,    -1,
      -1,   184,    -1,    -1,    -1,    -1,    -1,   431,    -1,    -1,
     404,    -1,   195,   407,   408,   439,    -1,    -1,   442,   413,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   210,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   431,    -1,    -1,
     156,   157,   225,    -1,    -1,   439,    -1,    -1,   442,   232,
      -1,    -1,    -1,   236,   448,   238,   450,   451,   241,    -1,
     243,   455,    -1,   457,    -1,   459,   460,   461,   184,   185,
      -1,    -1,    -1,    -1,    -1,   191,    -1,    -1,    -1,   195,
      -1,     3,    -1,     5,    -1,    -1,    -1,    -1,    10,    -1,
      -1,   274,    -1,    -1,    -1,    -1,    18,    -1,   214,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   222,    -1,    -1,   225,
     226,    -1,    -1,    -1,    -1,    -1,   232,    -1,    -1,    -1,
     236,    -1,   238,    -1,    -1,   241,    -1,   243,    -1,    51,
      52,    -1,   315,    -1,    -1,    -1,    -1,    59,    -1,    -1,
     256,   257,    -1,    -1,    -1,    -1,   262,    -1,    -1,    71,
      -1,    -1,    -1,    75,    -1,    -1,   272,    -1,   274,   342,
      -1,    -1,    -1,   279,    -1,    87,    -1,    12,    13,    14,
      -1,    -1,    -1,    -1,    -1,    20,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   302,    -1,    -1,   111,
      -1,    -1,    -1,    -1,    -1,   378,   118,   119,    -1,   315,
      -1,    -1,    -1,    -1,   387,   388,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    58,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   407,    -1,   342,   149,    -1,    -1,
     413,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   161,
      -1,    -1,    -1,   165,    -1,    -1,    -1,    -1,   431,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   439,   179,    -1,   442,
      -1,    -1,   378,    -1,   186,   448,    -1,   189,   190,    -1,
      -1,   387,   388,    -1,    -1,   197,    -1,    -1,    -1,    -1,
      -1,    -1,   204,    -1,   206,    -1,    -1,   209,    -1,    -1,
      -1,   407,    -1,    -1,    -1,    -1,    -1,   413,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   156,   157,    -1,    -1,   431,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   439,   246,    -1,   442,    -1,   250,    -1,
     252,    -1,   448,    -1,   450,   451,    -1,   259,    82,   455,
     185,   457,    -1,   459,   460,   461,   191,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    98,    -1,    -1,    -1,    -1,    -1,
     282,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   214,
      -1,    -1,    -1,    -1,    -1,   297,    -1,   222,    -1,    -1,
      -1,   226,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   318,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   327,    -1,    -1,    -1,    -1,
      -1,   256,   257,    -1,    -1,    -1,    -1,   262,   340,    -1,
      -1,    -1,    -1,   345,    -1,   347,    -1,   272,    -1,    -1,
      -1,    -1,    -1,   355,   279,     3,    -1,     5,    -1,   284,
     184,    -1,    10,   365,    -1,    -1,    -1,    -1,    -1,    -1,
      18,   195,   374,    -1,    -1,    -1,    -1,   302,    -1,    -1,
      -1,   383,    -1,   385,   386,    -1,    -1,   389,    -1,   391,
      -1,    -1,    -1,    -1,   396,    -1,    -1,    -1,    -1,    -1,
      -1,   225,    -1,    51,    52,    -1,    -1,    -1,   232,    -1,
     412,    59,   236,    -1,   238,   417,    -1,   241,    -1,   243,
     422,    -1,    -1,    71,    -1,    -1,    -1,    75,    -1,    -1,
      -1,   433,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    87,
      -1,    -1,    -1,   445,    -1,    -1,    -1,   449,    -1,    -1,
     274,    -1,    -1,    -1,   456,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   111,    -1,    -1,    -1,    -1,    -1,    -1,
     118,   119,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     6,
      -1,    -1,     9,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   315,    -1,     6,    -1,    -1,     9,    -1,    -1,    -1,
      -1,   149,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   161,    -1,    -1,    -1,   165,   342,    -1,
      -1,    -1,    49,   448,    -1,   450,   451,   452,   453,    -1,
     455,   179,   457,   458,    -1,   460,   461,    -1,   186,    -1,
      -1,   189,   190,    -1,    -1,    -1,    -1,    -1,    -1,   197,
      -1,    -1,    -1,    -1,   378,    82,   204,    -1,   206,    86,
      -1,   209,    -1,   387,   388,    -1,    -1,    -1,    -1,    82,
      -1,    98,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    94,    -1,   407,     6,    98,    -1,     9,    -1,   413,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   246,    -1,
      -1,    -1,   250,    -1,   252,    -1,    -1,   431,    30,    -1,
      -1,   259,    -1,    -1,    -1,   439,    -1,    -1,   442,    -1,
      -1,    -1,    -1,    -1,   448,    -1,   450,   451,    -1,    -1,
      -1,    -1,    -1,    -1,   282,   459,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    66,    -1,    -1,    -1,    -1,   297,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   184,    -1,    -1,
      82,    -1,    -1,    -1,    -1,    -1,     6,    -1,   195,     9,
     318,   184,    -1,    -1,    -1,    -1,    98,    -1,    -1,   327,
      -1,    -1,   195,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   340,    -1,    -1,    -1,    -1,   345,   225,   347,
      -1,    -1,    -1,    -1,    -1,   232,    -1,   355,    -1,   236,
      -1,   238,   225,    -1,   241,    -1,   243,   365,    -1,   232,
      -1,    -1,    -1,   236,    -1,   238,   374,    -1,   241,    -1,
     243,    -1,    -1,    -1,    -1,   383,    -1,   385,   386,    -1,
      -1,   389,    82,   391,    -1,    -1,    -1,   274,   396,    -1,
      -1,    -1,   279,    -1,    -1,    -1,    -1,    -1,    98,    -1,
      -1,   274,   184,    -1,   412,    -1,    -1,    -1,    -1,   417,
      -1,    -1,   112,   195,   422,    -1,    -1,    -1,    -1,    -1,
      -1,     6,    -1,    -1,     9,   433,    -1,    -1,   315,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   445,   325,    -1,
      -1,   449,   315,   225,    -1,    -1,    -1,    -1,    -1,    -1,
     232,   233,    -1,    -1,   236,   342,   238,    -1,    -1,   241,
      -1,   243,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   342,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   184,   372,    -1,    -1,    -1,    -1,
      -1,   378,   274,    -1,    -1,   195,    -1,    82,    -1,    -1,
     387,   388,    -1,     6,    -1,   378,     9,    -1,    -1,    94,
      -1,    -1,    -1,    98,   387,   388,    -1,    -1,    -1,   301,
     407,    -1,    -1,    -1,    -1,   225,   413,    -1,    -1,    -1,
      -1,   418,   232,   315,   407,    -1,   236,    -1,   238,    -1,
     413,   241,    -1,   243,   431,    -1,    -1,    -1,   435,    -1,
      -1,    -1,   439,    -1,    -1,   442,    -1,    -1,   431,    -1,
     342,   448,    -1,    -1,    -1,    -1,   439,    -1,    -1,   442,
      -1,    -1,    -1,    -1,   274,   448,    -1,    -1,    -1,    82,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     6,    -1,
      -1,     9,    -1,    -1,    -1,    98,   378,    -1,    -1,   184,
      -1,    -1,    -1,    -1,    -1,   387,   388,    -1,    -1,    -1,
     195,    -1,    -1,    -1,    -1,   315,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   407,    -1,    -1,    -1,    -1,
      -1,   413,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     225,    -1,   342,    -1,    -1,    -1,    -1,   232,    -1,   431,
      -1,   236,    -1,   238,    -1,    -1,   241,   439,   243,    -1,
     442,    -1,    -1,    -1,    82,    -1,   448,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   378,    -1,
      98,   184,     6,    -1,    -1,     9,    -1,   387,   388,   274,
      -1,    -1,   195,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     6,    -1,    -1,     9,   407,    -1,    -1,
      -1,    -1,    -1,   413,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   225,    -1,    -1,    -1,    -1,    -1,    -1,   232,
     315,   431,    -1,   236,    -1,   238,    -1,    -1,   241,   439,
     243,    -1,   442,    -1,    -1,    -1,    -1,    -1,   448,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   342,    82,    -1,
      -1,    -1,   180,    -1,    -1,    -1,   184,    -1,    -1,    -1,
      -1,   274,    -1,    -1,    98,    -1,    -1,   195,    -1,    82,
      -1,    -1,    -1,    -1,    -1,     6,    -1,    -1,     9,    -1,
      -1,    -1,    -1,   378,    -1,    98,    -1,     6,    -1,    -1,
       9,    -1,   387,   388,    -1,    -1,    -1,   225,    -1,    -1,
      -1,    -1,   315,    -1,   232,    -1,    -1,    -1,   236,    -1,
     238,    -1,   407,   241,    -1,   243,    -1,    -1,   413,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   342,
      -1,    -1,    -1,    -1,    -1,    -1,   431,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   439,    -1,   274,   442,    -1,    -1,
     184,    82,    -1,   448,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   195,    -1,    82,    -1,   378,    -1,    98,    -1,    -1,
      -1,   184,    -1,    -1,   387,   388,    -1,    -1,    -1,    98,
      -1,    -1,   195,    -1,    -1,    -1,    -1,   315,    -1,    -1,
     403,   225,    -1,    -1,   407,    -1,    -1,    -1,   232,    -1,
     413,    -1,   236,    -1,   238,    -1,    -1,   241,    -1,   243,
      -1,    -1,   225,    -1,   342,    -1,    -1,    -1,   431,   232,
      -1,    -1,    -1,   236,    -1,   238,   439,    -1,   241,   442,
     243,    -1,    -1,    -1,    -1,   448,    -1,    -1,    -1,    -1,
     274,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     378,    -1,    -1,   184,    -1,    -1,    82,    -1,    -1,   387,
     388,   274,    -1,    -1,   195,   184,    -1,    -1,    -1,    -1,
      -1,    -1,    98,    -1,    -1,    -1,   195,    -1,    -1,   407,
      -1,   315,    -1,    -1,    -1,   413,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   225,    -1,    -1,    -1,    -1,    -1,
      -1,   232,   315,   431,    -1,   236,   225,   238,   342,    -1,
     241,   439,   243,   232,   442,    -1,    -1,   236,    -1,   238,
     448,    -1,   241,    -1,   243,    -1,    -1,    -1,    -1,   342,
      -1,    -1,    -1,    -1,    -1,    -1,    82,    -1,   372,    -1,
      -1,    -1,    -1,   274,   378,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    98,   387,   388,   274,    -1,    -1,   184,    -1,
     373,    -1,    -1,    -1,    -1,   378,    -1,    -1,    -1,   195,
      -1,    -1,    -1,   407,   387,   388,    -1,    -1,    -1,   413,
      -1,    -1,    -1,    -1,   315,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   407,    -1,   315,   431,    -1,   225,
     413,    -1,    -1,    -1,    -1,   439,   232,    -1,   442,    -1,
     236,   342,   238,    -1,   448,   241,    -1,   243,   431,    -1,
      -1,    -1,    -1,   342,    -1,    -1,   439,    -1,    -1,   442,
      -1,   177,    -1,    -1,    -1,   448,    -1,    -1,   184,    -1,
      -1,    -1,    -1,    -1,    -1,    82,    -1,   378,   274,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   387,   388,    -1,   378,
      -1,    98,    -1,    -1,    -1,    -1,    -1,    -1,   387,   388,
      -1,    -1,    -1,    -1,    -1,    -1,   407,    -1,    -1,    -1,
      -1,    -1,   413,    -1,    -1,    -1,    -1,    -1,   407,   315,
     236,    -1,   238,    -1,   413,   241,    -1,    -1,    -1,    -1,
     431,    37,    38,    39,    40,    41,    42,    43,   439,    -1,
      -1,   442,   431,    -1,    -1,    -1,   342,   448,    -1,    -1,
     439,    -1,    -1,   442,    -1,    -1,    -1,    -1,   274,   448,
      66,    67,    -1,    -1,    -1,    -1,    -1,    -1,    74,    -1,
      76,    77,    78,    79,    80,    81,    -1,   184,    -1,    -1,
      -1,    -1,   378,    -1,    -1,    -1,    -1,    -1,   195,    -1,
      -1,   387,   388,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   407,   118,    -1,    -1,    -1,    -1,   413,   225,    -1,
      -1,    -1,    -1,    -1,    -1,   232,   342,    -1,    -1,   236,
      -1,   238,    -1,    -1,   241,   431,   243,    -1,    -1,    -1,
      -1,    -1,    -1,   439,    -1,    -1,   442,    -1,    -1,    -1,
      -1,    -1,   448,    -1,   450,   451,    -1,    -1,    -1,    -1,
      -1,    -1,   458,   459,    -1,    -1,    -1,   274,    -1,    -1,
      -1,   387,   388,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   397,    -1,    -1,    -1,    -1,   192,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   201,    -1,   413,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   423,   315,    -1,
      -1,   217,    -1,    -1,    -1,   431,    -1,    -1,    -1,    -1,
     436,    -1,    -1,   439,    -1,   441,   442,   233,   234,    -1,
      -1,    -1,    -1,    -1,    -1,   342,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   253,    -1,    -1,
      -1,    -1,   258,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     276,   378,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     387,   388,    -1,    -1,    -1,   291,    -1,    -1,    -1,    -1,
      -1,    -1,   298,    -1,   300,    -1,    -1,   303,    -1,    -1,
     407,    -1,    -1,    -1,    -1,    -1,   413,   313,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   431,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   439,    -1,    -1,   442,    -1,    -1,    -1,    -1,
      -1,   448,    -1,   450,   451,    -1,    -1,    -1,    -1,    -1,
      -1,   458,   459,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   367,    -1,   369,   370,   371,    -1,    -1,    -1,    -1,
     376,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   390,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   414,    -1,
      -1,    -1,    -1,   419,   420,   421,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   432,    -1,    -1,   435,
     436,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     456
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int16 yystos[] =
{
       0,   465,   466,     0,   183,   311,   467,   468,   469,   475,
     482,   484,   456,   456,     0,   468,   150,   490,   490,   236,
     312,   485,   485,   120,   470,   476,    27,   486,   486,   456,
     102,   595,   595,   236,   456,   483,    83,   491,   120,   471,
     477,   214,   487,  1142,   356,   169,   208,   216,   545,   456,
     307,   728,   728,   456,    73,   322,   406,   488,   489,   456,
     456,   356,   456,   168,   354,   405,   596,   602,   120,   472,
     478,   482,   135,   481,   489,   310,  1154,   492,   546,   456,
     547,   356,   444,   627,   598,    54,   434,   731,   139,   472,
     479,   490,   485,   275,   337,   377,   379,   493,   494,   498,
     506,   511,   549,   169,   548,    22,   251,   350,   584,   585,
     586,   587,   589,   593,   594,   456,   356,   239,   682,   442,
     601,   603,  1072,   733,   732,   341,   739,   485,   473,   456,
     456,   456,   456,   456,   359,   550,   456,   216,   583,    60,
      72,    93,   101,   178,   405,  1138,   319,   374,   375,   588,
     456,   586,   456,   594,   597,   456,   356,   235,   684,   600,
     602,   629,   630,   631,   604,    49,   734,   735,   736,  1133,
     734,   442,   456,   456,   595,   245,   358,   442,   497,   499,
     500,   501,   502,   504,   505,  1154,   182,   507,   508,   509,
     441,   495,   496,   497,  1168,    11,    25,    26,    57,    96,
      97,    99,   108,   151,   152,   162,   237,   352,   392,   442,
     512,   513,   514,   515,   522,   531,   535,   538,   539,   540,
     541,   542,   543,   544,   283,  1119,   549,   456,   280,   280,
    1151,   403,   277,  1150,   403,   395,  1162,    24,  1129,   599,
     628,   456,   356,   332,   686,   603,   449,   632,   633,  1113,
     605,   735,   372,   418,   737,   325,   435,   729,   474,   372,
    1142,   456,   500,   456,   501,    63,   363,  1125,     9,   236,
     510,   456,   509,   456,   456,   496,   107,   442,  1084,  1142,
    1142,  1084,   384,   367,  1158,  1142,  1142,  1142,  1142,  1142,
    1084,  1142,    56,  1135,  1142,   456,   514,  1084,   584,   442,
    1079,  1080,  1099,  1079,  1080,   236,  1080,    85,  1136,   175,
    1139,   600,   629,   683,   456,   356,   351,   726,   629,   456,
     456,   633,  1113,   227,   228,   634,   637,   638,   644,     1,
      47,    62,   102,   219,   231,   319,   320,   332,   334,   435,
     456,   606,   607,   609,   613,   615,   617,   618,   624,   625,
     626,  1142,  1142,   372,   283,   738,   109,   740,   728,  1142,
     236,  1102,   456,   363,  1142,   211,   211,   236,   456,   249,
     523,  1084,  1084,  1142,  1142,  1142,  1080,    68,  1084,  1084,
    1080,  1142,  1080,   532,   533,  1084,    96,   517,  1084,   551,
     200,   277,  1122,  1080,   280,   410,   280,   590,   591,  1072,
    1071,  1072,   629,   685,   456,   356,   634,   171,   442,   640,
     641,   442,   640,  1136,  1142,   319,   321,  1123,  1123,  1142,
    1136,  1142,   249,  1148,  1142,    23,  1128,   277,   167,   188,
      31,   110,  1102,  1142,   442,   456,   730,   478,  1102,  1080,
    1142,   195,   236,   243,   315,   378,   407,   448,   536,   537,
    1105,  1080,   236,  1080,    23,   214,  1084,  1143,   278,   280,
     519,   520,   521,   516,   552,  1099,  1079,   280,  1079,   591,
     301,   592,  1072,   629,   687,   456,   635,    84,   636,  1102,
     442,  1142,  1128,  1081,  1099,   279,   380,   614,   236,  1080,
    1083,  1102,   436,  1142,   442,   725,   725,   170,   442,  1102,
     741,   742,   139,   480,    56,   443,   503,   124,   195,   236,
     243,   255,   315,   378,   381,   382,   448,   524,   525,   526,
     529,   537,   400,   534,  1102,   520,   384,  1161,   518,     1,
       4,    19,    29,   202,   233,   240,   261,   286,   292,   319,
     326,   339,   364,   366,   374,   405,   456,   553,   554,   559,
     561,   566,   567,   568,   569,   573,   574,   575,   576,   577,
     578,   579,   580,   582,  1125,  1079,  1102,   317,   688,   689,
     690,   727,   645,   642,  1142,   435,   674,   403,   612,  1099,
     234,  1146,   403,  1135,   200,  1141,   442,  1142,  1142,   742,
       1,   442,   743,   744,   745,   746,   747,   752,   485,   526,
      17,   400,  1105,  1102,  1142,   520,  1148,   319,   403,  1166,
     364,  1148,   218,  1144,  1142,    55,  1134,    37,   113,  1132,
    1144,  1144,   260,  1102,  1168,   384,  1142,   725,   690,     1,
      21,    34,    37,    38,    39,    40,    41,    42,    43,    74,
      76,    77,    78,    79,    80,    81,   118,   201,   217,   236,
     253,   276,   291,   298,   300,   313,   323,   330,   367,   369,
     370,   371,   393,   419,   420,   421,   432,   435,   436,   639,
     646,   647,   648,   650,   651,   652,   653,   654,   656,   668,
     669,   671,   672,   673,   679,   680,   681,  1142,  1159,    27,
    1130,   188,  1143,  1102,    56,   321,   608,   619,  1102,   372,
    1160,   236,   616,  1099,   616,   126,   456,   356,     3,     5,
      10,    18,    51,    52,    59,    71,    75,    87,   111,   118,
     119,   149,   161,   165,   179,   186,   189,   190,   197,   204,
     206,   209,   246,   250,   252,   259,   282,   297,   318,   327,
     340,   345,   347,   355,   365,   374,   383,   385,   386,   389,
     391,   396,   412,   417,   422,   433,   445,   449,   456,   753,
     754,   764,   769,   773,   778,   791,   794,   799,   804,   805,
     806,   809,   811,   818,   822,   824,   839,   842,   844,   846,
     849,   851,   857,   866,   868,   885,   887,   890,   894,   900,
     910,   917,   919,   922,   926,   927,   938,   949,   959,   965,
     969,   975,   979,   981,   983,   985,   988,   999,  1000,  1009,
    1011,  1012,  1169,   456,   527,   529,  1084,  1142,  1144,   123,
     167,   556,  1142,  1142,   319,   326,   574,  1142,  1142,   364,
    1142,  1142,  1129,     9,   260,   318,   581,  1142,   442,   691,
     225,   368,   418,   368,   418,   368,   418,   368,   418,   368,
     418,   438,  1167,   346,  1156,  1102,  1098,  1099,  1099,   214,
     224,   346,   670,  1142,  1142,  1097,  1098,   167,   188,   223,
     411,     9,    50,   225,   643,  1103,  1104,  1105,   676,   677,
    1103,    30,   620,   621,   622,   623,  1131,  1168,  1135,   180,
     611,  1140,   109,   236,   748,   755,   765,   770,   774,   779,
     792,   795,   800,   807,   810,   812,   819,   823,   825,   840,
     843,   845,  1166,   850,     1,   852,   858,   867,   869,   886,
     888,   891,   895,   901,   911,   918,   920,   923,   928,   939,
     950,   960,   236,   349,   970,   976,   306,   980,   982,   984,
     986,   989,   188,  1001,  1139,  1013,   195,   236,   243,   315,
     378,   448,   528,   530,   123,   316,   364,   560,  1142,   117,
     305,   555,    32,   164,   244,   570,  1080,  1083,   381,  1080,
    1080,   287,  1153,  1153,   281,  1080,    61,    88,    89,   293,
     456,   692,   693,   697,  1142,   448,   403,   657,   459,  1100,
    1101,   400,   653,  1103,   180,    27,   649,   362,  1121,  1121,
    1105,  1150,  1150,   463,   675,   677,   400,    48,   409,   174,
     612,  1102,   456,   456,   756,  1097,     6,    82,    94,    98,
     184,   225,   232,   238,   241,   274,   342,   387,   388,   413,
     431,   439,   766,  1066,  1087,  1088,  1097,  1103,  1106,   442,
     771,  1053,  1054,  1055,   236,   775,   776,  1076,  1077,  1078,
    1099,   236,  1095,  1097,  1106,     9,   793,   796,   801,  1067,
    1068,  1088,  1072,   405,   236,   813,  1087,  1094,  1097,   820,
    1088,   236,   404,   408,   826,   827,  1053,   296,   297,   310,
     356,   841,     6,  1085,  1086,  1097,  1097,   847,   136,  1052,
    1053,  1085,   696,  1097,   870,  1097,  1103,  1106,   951,  1099,
      94,   889,  1088,   892,  1088,   896,   177,   236,   902,   905,
     906,   907,  1076,  1095,  1099,  1168,  1072,  1069,  1099,  1072,
    1069,     9,   929,  1070,  1099,   150,   248,   940,   941,   942,
     943,   945,   946,   947,   948,  1073,  1074,  1085,   951,  1072,
     967,   966,   112,   971,   972,  1088,    94,   977,  1087,   696,
    1097,  1072,  1097,     8,    35,  1003,   107,  1069,    17,  1080,
     118,   236,   557,  1147,   441,   571,   571,   122,   376,   441,
     457,   565,  1115,  1124,  1080,  1082,  1142,   172,   694,   695,
     694,  1143,   705,   188,  1102,   402,  1165,   225,   450,   451,
     459,  1063,  1065,  1066,  1089,  1097,  1104,  1106,   459,  1101,
    1099,  1088,   236,  1134,  1098,  1098,  1105,  1167,  1103,  1083,
    1083,  1131,  1135,   127,   763,    30,   180,   757,  1131,  1150,
     459,  1097,   459,  1107,   459,  1108,  1150,  1122,   459,   459,
     459,   459,   459,   459,   459,   459,  1107,   128,   768,   403,
     767,  1088,   205,  1116,    56,  1056,  1057,   776,   403,  1122,
     434,   780,   236,  1094,  1097,  1072,   130,   802,   156,   457,
     803,  1068,   348,  1120,   319,  1155,  1071,   132,   817,   757,
     427,   428,   429,   430,   133,   821,    49,   210,   780,    17,
     438,   828,   829,   830,   834,  1127,   100,  1150,  1086,  1075,
     399,  1164,   859,  1168,  1097,    92,   331,   394,   871,   872,
     873,   877,   882,   953,  1088,   403,   137,   893,    49,   166,
     207,   215,   288,   897,   906,   138,   903,   423,   436,   400,
     402,   397,   258,   304,  1117,   180,  1014,  1155,  1014,  1070,
     143,   937,   436,   931,  1092,  1097,  1104,   946,   948,  1085,
     403,  1074,   121,   403,   424,   944,   961,   187,   341,   968,
    1133,   210,   972,  1097,   146,   978,   180,   180,   319,   321,
     987,   112,   990,   333,   380,  1004,  1151,  1014,   530,   565,
    1115,   558,  1099,   240,   347,  1142,   122,   562,   563,  1094,
     696,   703,  1102,   637,   706,   114,   658,  1150,  1065,  1065,
    1065,    70,   360,   458,  1064,   450,   451,   452,   453,   455,
     462,  1065,    49,   365,  1157,  1146,  1083,   114,   610,  1092,
      25,    26,    67,    69,   103,   104,   105,   150,   152,   160,
     234,   401,   442,  1074,   441,   760,    66,   233,   301,   758,
     759,   149,   310,  1090,  1098,  1063,  1065,   403,  1065,  1063,
    1109,  1098,  1104,  1106,   442,  1065,  1112,  1065,  1065,  1111,
    1065,  1063,  1063,  1065,  1110,  1065,  1067,  1088,   187,   341,
     772,  1116,    12,    13,    14,    20,    58,   156,   157,   185,
     191,   214,   222,   226,   256,   257,   262,   272,   279,   284,
     302,   448,   450,   451,   452,   453,   455,   457,   458,   460,
     461,  1058,  1059,  1060,  1061,  1062,    12,    13,    14,    58,
     214,   256,   257,   262,   272,   279,   302,   450,   451,   455,
     459,  1058,  1059,  1060,  1061,  1062,  1088,   309,   777,  1078,
     781,   187,   341,   785,   324,   416,   797,   798,  1168,  1053,
     213,   266,  1045,  1046,  1047,  1049,   426,   441,   814,  1168,
     163,  1020,  1021,  1020,  1020,  1020,  1088,  1067,  1088,    21,
     404,   408,   835,   836,  1054,   134,   838,   440,   830,   832,
     438,   831,   827,  1098,   114,   848,  1076,   853,     9,    12,
      15,    16,   253,   254,   272,   273,   860,   864,   171,  1092,
       9,    56,   173,   223,   411,   878,   879,   880,   874,   872,
     955,  1124,  1151,   403,  1085,  1067,  1088,   366,   898,   749,
     750,  1052,   908,   909,  1097,  1076,     8,    35,  1016,  1155,
    1094,   210,   912,   924,  1168,   932,  1131,  1097,   932,   403,
     403,   521,   149,   404,   408,  1088,    49,   218,   962,  1088,
    1088,   372,  1088,  1097,   180,  1067,  1088,  1092,  1133,   210,
     993,  1097,   159,   163,  1005,     9,  1010,  1076,   924,   562,
    1099,   280,   564,  1080,  1115,   564,   193,   698,   233,   234,
     704,   640,  1151,    28,   115,   202,   655,   660,   661,   662,
     663,   665,  1098,  1104,  1106,   458,  1065,  1065,  1065,  1065,
    1065,  1065,   458,  1065,  1088,  1166,  1146,  1151,  1019,  1021,
     447,   446,  1092,  1019,   218,    31,    33,    36,    46,   176,
     181,   194,   242,   290,   314,   338,   343,   353,   357,   415,
     425,   761,   762,  1019,   270,  1149,  1149,  1149,   759,   758,
     236,  1091,  1098,   458,  1097,   462,   458,  1064,   458,   458,
    1064,   458,   458,   458,   458,  1064,   458,   458,   373,  1025,
    1026,  1067,  1086,   341,  1166,   398,  1163,  1163,   403,  1076,
     782,   783,   784,  1133,  1097,  1097,   163,   289,   786,  1006,
    1139,   240,   260,  1025,  1048,  1050,   131,   808,  1049,    96,
     305,   442,  1074,    33,    36,    44,    45,    46,   158,   176,
     194,   242,   290,   343,   353,   415,   815,   816,  1020,   269,
    1022,   265,  1023,   187,  1025,   187,  1127,   400,   837,   833,
     835,   749,  1151,   749,  1166,   331,   861,  1166,   403,    49,
     879,   881,  1092,     9,    56,   223,   411,   875,   876,  1092,
     956,  1125,   200,   285,  1152,   663,  1085,  1025,   187,  1168,
    1071,   138,   904,   751,     8,   180,   912,  1097,   126,   263,
    1035,  1036,  1038,  1045,   240,   260,   438,   126,   438,   934,
     935,  1092,  1091,  1088,  1142,  1045,   973,  1168,  1097,  1025,
     187,   403,     9,   991,   992,  1114,   994,  1097,   973,   994,
     307,  1008,   308,  1015,  1016,  1115,   251,   319,   321,   572,
    1142,   173,   699,  1102,   707,  1080,  1133,   664,   665,   661,
    1144,   659,   660,   458,   404,   678,  1080,  1023,  1019,  1142,
    1142,   121,   424,   762,  1094,  1094,  1094,  1107,  1120,   458,
    1065,  1080,  1107,  1107,  1065,  1107,  1107,  1107,   223,   411,
    1107,  1107,  1027,   268,  1028,  1025,  1086,   156,   284,   156,
     284,   783,   279,   737,    86,   325,   435,   265,   267,   788,
    1007,   787,   329,   344,   749,   749,   814,   814,   814,   814,
    1142,   153,   155,  1142,   121,   424,   816,   749,  1024,  1067,
    1068,  1067,  1068,   836,  1053,   749,  1097,   125,   854,   435,
     862,   863,   864,   110,   865,   435,  1093,  1097,  1103,  1092,
      49,   883,   876,   175,   883,   952,  1142,   285,  1144,  1067,
     581,   899,  1168,   752,   909,  1088,   199,   913,  1168,  1037,
    1039,   141,   921,  1038,   142,   925,   240,  1053,   933,  1052,
     934,   262,   963,  1118,   144,   964,   289,  1030,  1031,   300,
    1120,  1067,  1093,   284,  1092,   113,   995,   394,   997,  1151,
     154,   264,  1017,  1040,  1041,  1043,  1046,     7,  1126,   572,
    1102,   116,   220,   700,    67,    66,    67,   192,   233,   234,
     258,   303,   376,   390,   414,   456,   651,   652,   654,   656,
     668,   671,   673,   681,   708,   709,   711,   712,   713,   714,
     716,   717,   718,   722,   723,   442,   666,   667,  1142,  1142,
     448,  1096,  1097,  1102,  1096,  1051,  1133,  1051,  1025,   458,
     749,  1029,  1166,   156,  1166,   156,  1088,   129,   790,   789,
     749,  1020,  1020,  1020,  1020,  1096,  1096,  1051,  1051,   749,
    1025,   328,  1025,   328,   855,   136,   856,   863,   102,  1137,
     883,   883,  1093,  1016,   207,   434,   957,  1080,  1142,  1025,
     240,   260,    49,   240,   218,   914,   198,   240,   260,   437,
     749,   749,   930,   749,   936,   696,  1058,  1059,  1060,  1061,
    1062,  1032,   145,   974,   267,  1033,  1097,  1025,  1025,   992,
    1141,    95,   996,  1141,  1030,   166,   207,   215,   288,  1002,
    1071,  1042,  1044,   148,  1018,  1043,   293,  1074,  1096,  1142,
      91,   221,   701,   271,  1149,   203,   724,   270,   271,   721,
    1128,   192,   438,  1142,  1150,  1142,   714,   258,   299,   719,
     720,  1102,   667,  1079,  1103,  1096,   749,  1166,  1166,   749,
    1068,  1068,   749,    49,   883,   406,   884,   307,  1071,   187,
     288,   958,   954,   344,  1088,  1142,   915,  1035,  1046,   240,
     240,   749,   749,   749,  1034,  1097,  1141,  1097,   147,   998,
     749,   749,   233,   234,  1145,  1102,  1142,  1142,   174,   702,
    1142,  1143,  1142,  1052,  1097,   715,  1080,    90,    91,   116,
     294,   295,   335,   336,   710,   293,  1102,   720,  1145,  1025,
    1025,  1088,  1088,  1142,  1071,   307,  1099,   423,   696,   140,
     916,   749,  1097,  1102,  1102,  1142,  1102,  1102,  1120,   905,
    1142,  1052,  1102,   905
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int16 yyr1[] =
{
       0,   464,   466,   465,   467,   467,   468,   468,   470,   471,
     469,   473,   474,   472,   476,   477,   475,   478,   478,   478,
     479,   479,   480,   481,   483,   482,   484,   485,   485,   486,
     486,   487,   487,   488,   488,   488,   489,   489,   490,   490,
     491,   491,   492,   492,   493,   493,   493,   493,   494,   495,
     495,   495,   495,   496,   497,   498,   499,   499,   499,   499,
     500,   500,   501,   501,   501,   502,   503,   503,   504,   505,
     506,   507,   507,   508,   508,   509,   509,   510,   510,   511,
     512,   512,   512,   513,   513,   514,   514,   514,   514,   514,
     514,   514,   514,   514,   514,   514,   515,   516,   515,   517,
     515,   515,   515,   515,   515,   518,   518,   519,   519,   520,
     521,   521,   523,   522,   524,   524,   524,   524,   524,   525,
     525,   526,   526,   527,   526,   528,   528,   529,   529,   529,
     529,   529,   529,   530,   530,   530,   530,   530,   530,   531,
     532,   533,   533,   534,   534,   535,   536,   536,   537,   537,
     538,   539,   540,   541,   542,   543,   544,   545,   545,   546,
     545,   547,   545,   548,   548,   549,   549,   551,   550,   552,
     552,   553,   553,   553,   553,   553,   553,   553,   553,   553,
     553,   553,   553,   553,   553,   553,   554,   554,   554,   555,
     555,   555,   556,   556,   556,   557,   557,   557,   558,   558,
     559,   560,   560,   560,   561,   561,   563,   562,   562,   564,
     565,   565,   565,   566,   567,   568,   568,   568,   569,   570,
     570,   570,   571,   571,   571,   571,   572,   572,   573,   573,
     574,   574,   574,   574,   574,   575,   576,   577,   577,   578,
     579,   579,   580,   581,   581,   581,   582,   583,   583,   584,
     584,   584,   584,   585,   585,   586,   586,   587,   588,   588,
     588,   588,   589,   590,   590,   591,   592,   592,   593,   593,
     593,   594,   594,   594,   594,   594,   595,   595,   596,   597,
     596,   598,   596,   599,   599,   600,   601,   601,   602,   602,
     604,   603,   605,   605,   606,   606,   606,   606,   606,   606,
     606,   606,   606,   606,   606,   606,   607,   608,   608,   608,
     609,   609,   609,   610,   610,   611,   611,   612,   612,   613,
     614,   614,   615,   615,   616,   616,   617,   618,   619,   619,
     620,   620,   620,   621,   622,   623,   624,   625,   626,   626,
     627,   628,   627,   629,   629,   631,   630,   632,   632,   632,
     632,   632,   633,   633,   634,   635,   634,   636,   634,   637,
     638,   639,   639,   640,   640,   640,   641,   642,   642,   643,
     643,   643,   644,   645,   645,   646,   646,   646,   646,   646,
     646,   646,   646,   646,   646,   646,   646,   646,   646,   646,
     646,   647,   648,   649,   649,   650,   651,   652,   652,   653,
     653,   653,   653,   653,   653,   653,   653,   653,   653,   653,
     653,   653,   653,   653,   653,   653,   653,   653,   653,   653,
     653,   653,   653,   653,   653,   653,   653,   653,   653,   653,
     653,   653,   653,   653,   654,   654,   655,   655,   655,   656,
     657,   657,   658,   658,   659,   659,   660,   661,   662,   662,
     663,   663,   664,   664,   665,   666,   666,   667,   668,   669,
     670,   670,   670,   671,   672,   673,   675,   674,   676,   676,
     677,   677,   678,   678,   679,   679,   680,   681,   682,   683,
     682,   684,   685,   684,   686,   687,   686,   688,   688,   689,
     689,   690,   691,   691,   692,   692,   692,   692,   693,   693,
     694,   695,   695,   696,   696,   697,   698,   698,   699,   699,
     700,   700,   701,   701,   702,   702,   703,   703,   703,   704,
     704,   705,   705,   706,   707,   707,   708,   708,   708,   708,
     708,   708,   708,   708,   708,   708,   708,   708,   708,   708,
     708,   708,   709,   710,   710,   710,   710,   710,   710,   710,
     711,   712,   712,   712,   713,   713,   714,   715,   716,   681,
     717,   718,   718,   719,   719,   720,   720,   720,   721,   721,
     721,   722,   723,   724,   724,   725,   726,   727,   726,   728,
     729,   730,   728,   731,   732,   731,   733,   731,   734,   734,
     735,   736,   736,   736,   737,   737,   737,   737,   737,   738,
     738,   739,   739,   740,   741,   740,   742,   742,   743,   743,
     743,   743,   743,   744,   745,   746,   747,   748,   748,   750,
     751,   749,   752,   752,   753,   753,   753,   753,   753,   753,
     753,   753,   753,   753,   753,   753,   753,   753,   753,   753,
     753,   753,   753,   753,   753,   753,   753,   753,   753,   753,
     753,   753,   753,   753,   753,   753,   753,   753,   753,   753,
     753,   753,   753,   753,   753,   753,   753,   753,   753,   753,
     753,   753,   753,   753,   753,   755,   754,   756,   756,   756,
     756,   756,   756,   756,   756,   756,   756,   756,   756,   756,
     756,   756,   756,   756,   757,   757,   757,   757,   757,   757,
     758,   759,   759,   760,   760,   761,   761,   762,   762,   762,
     762,   762,   762,   762,   762,   762,   762,   762,   762,   762,
     762,   762,   762,   762,   763,   763,   765,   764,   766,   766,
     766,   767,   767,   768,   768,   770,   769,   771,   771,   772,
     772,   774,   773,   775,   775,   776,   777,   777,   779,   778,
     780,   781,   780,   782,   782,   783,   783,   784,   784,   784,
     784,   785,   785,   785,   786,   787,   786,   788,   789,   788,
     790,   790,   792,   791,   793,   793,   793,   795,   794,   796,
     796,   797,   797,   797,   797,   797,   798,   798,   800,   799,
     801,   802,   802,   803,   803,   804,   805,   807,   806,   808,
     808,   810,   809,   812,   811,   813,   813,   813,   813,   813,
     813,   813,   813,   813,   814,   814,   814,   815,   815,   816,
     816,   816,   816,   816,   816,   816,   816,   816,   816,   816,
     816,   816,   816,   816,   817,   817,   819,   818,   820,   820,
     820,   820,   820,   821,   821,   823,   822,   825,   824,   826,
     826,   827,   827,   827,   828,   829,   829,   831,   830,   832,
     833,   832,   834,   834,   835,   835,   836,   836,   836,   836,
     837,   837,   838,   838,   840,   839,   841,   841,   841,   841,
     841,   841,   843,   842,   845,   844,   847,   846,   848,   848,
     850,   849,   852,   853,   851,   851,   854,   855,   854,   856,
     856,   858,   857,   859,   859,   860,   860,   860,   861,   861,
     862,   862,   863,   864,   864,   864,   864,   864,   864,   864,
     865,   865,   867,   866,   869,   868,   870,   870,   870,   871,
     871,   872,   872,   872,   874,   873,   875,   875,   876,   876,
     876,   876,   876,   876,   877,   878,   878,   879,   879,   880,
     880,   880,   880,   880,   881,   882,   883,   883,   884,   884,
     886,   885,   888,   887,   889,   889,   891,   890,   892,   892,
     893,   893,   895,   894,   896,   896,   897,   897,   897,   897,
     898,   898,   899,   899,   899,   901,   900,   902,   903,   902,
     902,   904,   904,   905,   905,   906,   906,   906,   906,   906,
     907,   907,   908,   908,   909,   911,   910,   912,   912,   913,
     913,   913,   913,   913,   913,   914,   914,   915,   915,   915,
     916,   916,   918,   917,   920,   919,   921,   921,   923,   922,
     924,   924,   924,   925,   925,   926,   928,   927,   929,   930,
     929,   931,   931,   932,   933,   932,   934,   934,   936,   935,
     937,   937,   939,   938,   940,   940,   940,   940,   940,   941,
     942,   942,   943,   944,   944,   945,   945,   946,   947,   947,
     948,   948,   950,   949,   952,   951,   953,   953,   954,   954,
     955,   955,   956,   956,   957,   957,   957,   958,   958,   958,
     960,   961,   959,   962,   962,   963,   963,   963,   963,   963,
     964,   964,   966,   965,   967,   965,   968,   968,   968,   970,
     969,   971,   971,   972,   972,   972,   973,   973,   974,   974,
     976,   975,   977,   977,   977,   978,   978,   979,   980,   980,
     982,   981,   984,   983,   986,   985,   987,   987,   987,   989,
     988,   990,   990,   991,   991,   992,   993,   993,   994,   995,
     995,   996,   996,   997,   997,   998,   998,   999,   999,   999,
    1000,  1001,  1001,  1002,  1002,  1002,  1002,  1002,  1003,  1003,
    1004,  1004,  1005,  1005,  1006,  1006,  1007,  1007,  1008,  1008,
    1009,  1010,  1010,  1011,  1013,  1012,  1014,  1014,  1015,  1015,
    1015,  1015,  1016,  1016,  1017,  1017,  1017,  1018,  1018,  1019,
    1020,  1021,  1022,  1021,  1023,  1024,  1023,  1025,  1026,  1027,
    1026,  1028,  1029,  1028,  1030,  1031,  1032,  1031,  1033,  1034,
    1033,  1035,  1035,  1035,  1037,  1036,  1039,  1038,  1040,  1040,
    1040,  1042,  1041,  1044,  1043,  1045,  1045,  1046,  1046,  1046,
    1048,  1047,  1050,  1049,  1051,  1051,  1052,  1053,  1055,  1054,
    1056,  1056,  1056,  1056,  1056,  1056,  1056,  1056,  1056,  1056,
    1056,  1056,  1056,  1056,  1056,  1056,  1056,  1056,  1056,  1057,
    1057,  1057,  1057,  1057,  1057,  1057,  1057,  1057,  1057,  1057,
    1057,  1057,  1057,  1057,  1057,  1057,  1057,  1057,  1057,  1057,
    1057,  1057,  1057,  1057,  1057,  1057,  1057,  1058,  1058,  1058,
    1059,  1059,  1060,  1060,  1061,  1061,  1061,  1062,  1062,  1062,
    1063,  1063,  1064,  1064,  1064,  1065,  1065,  1065,  1065,  1065,
    1065,  1065,  1065,  1065,  1066,  1066,  1067,  1067,  1068,  1069,
    1070,  1071,  1071,  1072,  1073,  1073,  1074,  1075,  1075,  1076,
    1077,  1077,  1077,  1078,  1079,  1079,  1080,  1081,  1081,  1082,
    1082,  1083,  1083,  1084,  1085,  1085,  1086,  1086,  1087,  1087,
    1088,  1088,  1088,  1088,  1088,  1088,  1088,  1088,  1088,  1089,
    1089,  1089,  1089,  1089,  1089,  1089,  1090,  1090,  1091,  1091,
    1092,  1092,  1093,  1093,  1094,  1094,  1095,  1095,  1095,  1096,
    1096,  1096,  1097,  1098,  1098,  1098,  1098,  1099,  1099,  1100,
    1101,  1101,  1102,  1103,  1103,  1104,  1104,  1105,  1105,  1105,
    1105,  1105,  1105,  1105,  1106,  1106,  1106,  1106,  1106,  1106,
    1106,  1106,  1106,  1106,  1106,  1106,  1107,  1107,  1107,  1108,
    1108,  1109,  1109,  1110,  1110,  1110,  1111,  1111,  1112,  1112,
    1113,  1114,  1114,  1115,  1115,  1116,  1116,  1117,  1117,  1117,
    1118,  1118,  1119,  1119,  1120,  1120,  1121,  1121,  1122,  1122,
    1123,  1123,  1124,  1124,  1125,  1125,  1126,  1126,  1127,  1127,
    1128,  1128,  1129,  1129,  1130,  1130,  1131,  1131,  1132,  1132,
    1133,  1133,  1134,  1134,  1135,  1135,  1136,  1136,  1137,  1137,
    1138,  1138,  1139,  1139,  1140,  1140,  1141,  1141,  1142,  1142,
    1143,  1143,  1143,  1144,  1144,  1145,  1145,  1145,  1146,  1146,
    1147,  1147,  1148,  1148,  1149,  1149,  1150,  1150,  1151,  1151,
    1152,  1152,  1152,  1153,  1153,  1154,  1154,  1155,  1155,  1156,
    1156,  1157,  1157,  1158,  1158,  1159,  1159,  1159,  1160,  1160,
    1161,  1161,  1162,  1162,  1163,  1163,  1164,  1164,  1165,  1165,
    1166,  1166,  1167,  1167,  1168,  1168,  1169
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,     3,     1,     2,     1,     1,     0,     0,
       8,     0,     0,     8,     0,     0,     7,     0,     1,     2,
       0,     3,     3,     3,     0,     7,     5,     1,     1,     0,
       2,     0,     3,     1,     2,     1,     1,     1,     0,     5,
       0,     4,     0,     2,     1,     1,     1,     1,     3,     0,
       2,     3,     2,     3,     1,     3,     0,     2,     3,     2,
       1,     2,     1,     1,     1,     5,     1,     1,     4,     3,
       3,     0,     2,     1,     2,     3,     3,     1,     2,     3,
       0,     1,     2,     1,     2,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     3,     0,     5,     0,
       4,     3,     3,     3,     3,     0,     2,     1,     2,     4,
       1,     1,     0,     5,     1,     1,     1,     1,     1,     1,
       2,     1,     3,     0,     4,     1,     3,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     3,
       3,     1,     2,     1,     2,     4,     1,     2,     1,     3,
       4,     4,     3,     3,     4,     3,     3,     0,     5,     0,
       4,     0,     4,     0,     3,     0,     2,     0,     6,     0,
       2,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     5,     4,     4,     0,
       1,     1,     0,     1,     1,     1,     1,     2,     1,     2,
       4,     1,     1,     1,     6,     8,     0,     2,     2,     1,
       0,     2,     1,     3,     5,     0,     1,     1,     4,     2,
       2,     1,     0,     4,     5,     2,     1,     1,     3,     1,
       1,     3,     1,     1,     2,     4,     4,     5,     7,     4,
       3,     2,     3,     2,     2,     2,     4,     0,     3,     0,
       2,     1,     1,     1,     2,     1,     1,     5,     0,     1,
       1,     1,     5,     1,     2,     2,     0,     2,     2,     1,
       2,     4,     7,     6,     6,     4,     0,     9,     0,     0,
       5,     0,     3,     0,     2,     3,     2,     2,     1,     1,
       0,     4,     0,     2,     2,     2,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     5,     0,     1,     1,
       4,     6,     9,     0,     3,     0,     2,     0,     2,     3,
       1,     1,     5,     5,     1,     1,     3,     5,     0,     2,
       1,     1,     1,     5,     4,     3,     4,     3,     3,     3,
       0,     0,     5,     0,     1,     0,     2,     2,     3,     2,
       2,     1,     1,     2,     1,     0,     5,     0,     4,     1,
       1,     0,     1,     0,     1,     1,     1,     0,     2,     1,
       3,     3,     6,     0,     2,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     2,     3,     0,     2,     2,     1,     1,     3,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     2,     2,
       1,     2,     2,     1,     2,     2,     1,     2,     2,     1,
       2,     2,     1,     1,     3,     3,     0,     2,     2,     6,
       0,     2,     0,     3,     0,     1,     1,     4,     1,     2,
       1,     1,     0,     1,     3,     1,     2,     1,     2,     2,
       0,     1,     1,     3,     1,     3,     0,     8,     1,     2,
       1,     3,     0,     3,     2,     4,     2,     1,     0,     0,
       5,     0,     0,     5,     0,     0,     5,     0,     1,     1,
       2,     5,     0,     2,     2,     3,     1,     1,     2,     2,
       2,     0,     1,     1,     2,     8,     0,     3,     0,     4,
       0,     4,     0,     3,     0,     3,     1,     4,     2,     1,
       1,     0,     2,     4,     0,     2,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     3,     1,     1,     1,     1,     1,     1,     1,
       4,     4,     2,     1,     1,     2,     3,     1,     3,     6,
       2,     3,     2,     1,     2,     2,     1,     2,     0,     1,
       1,     4,     2,     0,     1,     1,     0,     0,     4,     0,
       0,     0,     9,     0,     0,     3,     0,     3,     1,     2,
       4,     0,     2,     2,     0,     3,     3,     4,     3,     0,
       1,     0,     2,     0,     0,     7,     0,     2,     1,     1,
       1,     2,     1,     4,     2,     1,     1,     0,     1,     0,
       0,     3,     0,     2,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     0,     4,     4,     4,     3,
       3,     3,     4,     3,     4,     3,     3,     3,     4,     5,
       3,     4,     3,     3,     0,     3,     3,     2,     2,     2,
       3,     3,     3,     0,     2,     1,     2,     1,     1,     1,
       1,     1,     1,     1,     3,     3,     3,     3,     1,     1,
       1,     1,     1,     1,     0,     1,     0,     4,     4,     5,
       6,     0,     2,     0,     1,     0,     3,     3,     5,     0,
       2,     0,     3,     1,     2,     4,     0,     2,     0,     8,
       0,     0,     3,     1,     2,     2,     3,     0,     2,     2,
       2,     0,     2,     2,     0,     0,     3,     0,     0,     3,
       0,     1,     0,     3,     0,     2,     1,     0,     3,     0,
       3,     0,     1,     3,     3,     2,     1,     1,     0,     4,
       4,     0,     1,     1,     1,     1,     1,     0,     6,     0,
       1,     0,     4,     0,     4,     3,     3,     3,     3,     4,
       6,     6,     6,     6,     0,     2,     2,     1,     2,     1,
       1,     2,     2,     1,     1,     1,     1,     1,     3,     3,
       3,     3,     1,     1,     0,     1,     0,     4,     4,     6,
       6,     8,     8,     0,     1,     0,     4,     0,     5,     1,
       3,     1,     1,     1,     2,     1,     2,     0,     3,     0,
       0,     3,     2,     3,     1,     3,     2,     1,     1,     1,
       0,     2,     0,     1,     0,     3,     0,     1,     1,     2,
       1,     1,     0,     3,     0,     3,     0,     5,     0,     3,
       0,     2,     0,     0,     8,     3,     0,     0,     3,     0,
       1,     0,     7,     0,     2,     0,     3,     3,     0,     2,
       1,     2,     4,     1,     1,     1,     1,     1,     1,     1,
       0,     1,     0,     3,     0,     4,     1,     1,     1,     1,
       2,     1,     1,     1,     0,     3,     1,     2,     2,     2,
       1,     1,     1,     2,     2,     1,     2,     4,     2,     0,
       1,     1,     1,     1,     4,     5,     0,     4,     0,     1,
       0,     3,     0,     3,     3,     4,     0,     4,     4,     6,
       0,     1,     0,     3,     0,     5,     1,     1,     1,     1,
       0,     3,     0,     3,     2,     0,     3,     2,     0,     4,
       2,     0,     1,     1,     3,     0,     1,     2,     3,     3,
       0,     3,     1,     3,     7,     0,    10,     0,     2,     0,
       2,     2,     3,     3,     2,     0,     3,     0,     1,     1,
       0,     1,     0,     4,     0,     7,     0,     1,     0,     7,
       0,     2,     3,     0,     1,     1,     0,     4,     4,     0,
       7,     0,     2,     0,     0,     4,     1,     2,     0,     4,
       0,     1,     0,     3,     1,     1,     1,     1,     1,     4,
       4,     3,     4,     1,     1,     1,     2,     3,     1,     2,
       3,     3,     0,     3,     0,     7,     0,     6,     0,     2,
       0,     2,     0,     3,     0,     2,     4,     0,     2,     4,
       0,     0,     7,     0,     4,     2,     2,     2,     2,     2,
       0,     1,     0,     4,     0,     3,     0,     2,     2,     0,
       8,     1,     2,     1,     3,     3,     0,     3,     0,     1,
       0,     4,     4,     6,     6,     0,     1,     2,     0,     1,
       0,     3,     0,     7,     0,     4,     0,     1,     1,     0,
       9,     0,     3,     1,     3,     2,     2,     2,     3,     0,
       3,     0,     3,     0,     3,     0,     1,     1,     1,     1,
       8,     0,     1,     1,     1,     1,     1,     1,     0,     1,
       0,     1,     1,     1,     1,     1,     1,     1,     0,     1,
       5,     1,     2,     5,     0,     8,     0,     2,     0,     4,
       3,     3,     1,     1,     0,     1,     1,     0,     1,     2,
       2,     0,     0,     3,     0,     0,     3,     2,     0,     0,
       3,     0,     0,     3,     2,     0,     0,     3,     0,     0,
       3,     1,     1,     2,     0,     3,     0,     3,     1,     1,
       2,     0,     3,     0,     3,     0,     1,     1,     1,     2,
       0,     3,     0,     3,     0,     3,     1,     1,     0,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     0,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     1,     2,     1,
       1,     2,     1,     2,     1,     5,     4,     1,     5,     4,
       1,     3,     0,     1,     1,     1,     3,     3,     3,     3,
       2,     2,     3,     3,     1,     3,     1,     2,     2,     1,
       1,     1,     2,     1,     1,     2,     1,     0,     2,     1,
       1,     1,     3,     1,     1,     2,     1,     1,     2,     0,
       1,     1,     1,     1,     1,     2,     1,     3,     1,     2,
       1,     3,     3,     3,     4,     3,     1,     1,     1,     1,
       3,     3,     3,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     2,     2,     3,     1,     3,     3,
       4,     5,     1,     1,     2,     1,     3,     1,     1,     1,
       1,     1,     1,     1,     2,     2,     5,     5,     5,     5,
       5,     5,     5,     4,     5,     2,     0,     4,     5,     0,
       3,     0,     1,     1,     3,     3,     1,     3,     1,     3,
       0,     0,     1,     0,     1,     0,     1,     0,     1,     1,
       0,     1,     0,     1,     0,     1,     0,     2,     1,     1,
       2,     2,     2,     1,     2,     1,     0,     1,     0,     1,
       0,     1,     0,     1,     0,     1,     0,     1,     0,     1,
       0,     1,     0,     1,     0,     1,     0,     1,     0,     1,
       0,     1,     0,     1,     0,     1,     0,     1,     0,     1,
       0,     1,     1,     0,     1,     0,     1,     1,     0,     1,
       0,     1,     0,     1,     0,     1,     0,     1,     0,     1,
       0,     1,     2,     0,     1,     0,     1,     0,     1,     0,
       1,     0,     1,     0,     1,     0,     1,     2,     0,     1,
       0,     1,     0,     1,     0,     1,     0,     1,     0,     1,
       0,     1,     0,     1,     0,     1,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= TOKEN_EOF)
    {
      yychar = TOKEN_EOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* $@1: %empty  */
#line 775 "parser.y"
  {
	perform_stack = NULL;
	current_statement = NULL;
	next_label_id = 0;
	current_linage = 0;
	current_storage = 0;
	eval_level = 0;
	eval_inc = 0;
	eval_inc2 = 0;
	prog_end = 0;
	depth = 0;
	inspect_keyword = 0;
	check_unreached = 0;
	samearea = 1;
	memset ((char *)eval_check, 0, sizeof(eval_check));
	memset ((char *)term_array, 0, sizeof(term_array));
	linage_file = NULL;
	next_label_list = NULL;
	current_program = cb_build_program (NULL, 0);
	cb_build_registers ();
	current_program->flag_main = cb_flag_main;
  }
#line 5190 "parser.c"
    break;

  case 3: /* start: $@1 nested_list "end of file"  */
#line 799 "parser.y"
  {
	current_section = NULL;
	current_paragraph = NULL;
	if (!current_program->flag_validated) {
		current_program->flag_validated = 1;
		cb_validate_program_body (current_program);
	}
	if (depth > 1) {
		cb_error_id (CB_DIAG_MISSING_END_PROGRAM, _("Multiple PROGRAM-ID's without matching END PROGRAM"));
	}
	if (errorcount > 0) {
		YYABORT;
	}
	if (!current_program->entry_list) {
		emit_entry (current_program->program_id, 0, NULL);
	}
  }
#line 5212 "parser.c"
    break;

  case 8: /* $@2: %empty  */
#line 830 "parser.y"
                        { cb_validate_program_environment (current_program); }
#line 5218 "parser.c"
    break;

  case 9: /* $@3: %empty  */
#line 831 "parser.y"
                        { cb_validate_program_data (current_program); }
#line 5224 "parser.c"
    break;

  case 10: /* program_definition: identification_division environment_division $@2 data_division $@3 procedure_division nested_prog end_program  */
#line 834 "parser.y"
              {
	cb_tree file = current_program->file_list;
	for(; file; file = CB_CHAIN(file)) {
		cb_validate_indexed_file_key(CB_FILE(CB_VALUE(file)));
	}
  }
#line 5235 "parser.c"
    break;

  case 11: /* $@4: %empty  */
#line 844 "parser.y"
                        { cb_validate_program_environment (current_program); }
#line 5241 "parser.c"
    break;

  case 12: /* $@5: %empty  */
#line 845 "parser.y"
                        { cb_validate_program_data (current_program); }
#line 5247 "parser.c"
    break;

  case 13: /* program_mandatory: identification_division environment_division $@4 data_division $@5 procedure_division nested_prog end_mandatory  */
#line 848 "parser.y"
                {
	cb_tree file = current_program->file_list;
	for(; file; file = CB_CHAIN(file)) {
		cb_validate_indexed_file_key(CB_FILE(CB_VALUE(file)));
	}
  }
#line 5258 "parser.c"
    break;

  case 14: /* $@6: %empty  */
#line 858 "parser.y"
                        { cb_validate_program_environment (current_program); }
#line 5264 "parser.c"
    break;

  case 15: /* $@7: %empty  */
#line 859 "parser.y"
                        { cb_validate_program_data (current_program); }
#line 5270 "parser.c"
    break;

  case 21: /* end_program: "END PROGRAM" program_name '.'  */
#line 871 "parser.y"
  {
	char			*s;

	current_section = NULL;
	current_paragraph = NULL;
	if (CB_LITERAL_P (yyvsp[-1])) {
		s = (char *)(CB_LITERAL (yyvsp[-1])->data);
	} else {
		s = (char *)(CB_NAME (yyvsp[-1]));
	}
	if (depth) {
		depth--;
	}
	if (cb_allow_end_program_with_wrong_name) {
		/* ignore wrong program-id. */
	} else if (strcmp (stack_progid[depth], s)) {
		cb_error_id (CB_DIAG_END_PROGRAM_MISMATCH, _("END PROGRAM '%s' is different to PROGRAM-ID '%s'"),
			s, stack_progid[depth]);
	}
	if (!current_program->flag_validated) {
		current_program->flag_validated = 1;
		cb_validate_program_body (current_program);
	}
  }
#line 5299 "parser.c"
    break;

  case 22: /* end_mandatory: "END PROGRAM" program_name '.'  */
#line 899 "parser.y"
  {
	char			*s;

	current_section = NULL;
	current_paragraph = NULL;
	if (CB_LITERAL_P (yyvsp[-1])) {
		s = (char *)(CB_LITERAL (yyvsp[-1])->data);
	} else {
		s = (char *)(CB_NAME (yyvsp[-1]));
	}
	if (depth) {
		depth--;
	}
	if (strcmp (stack_progid[depth], s)) {
		cb_error_id (CB_DIAG_END_PROGRAM_MISMATCH, _("END PROGRAM '%s' is different to PROGRAM-ID '%s'"),
			s, stack_progid[depth]);
	}
	if (!current_program->flag_validated) {
		current_program->flag_validated = 1;
		cb_validate_program_body (current_program);
	}
  }
#line 5326 "parser.c"
    break;

  case 23: /* end_function: "END FUNCTION" program_name '.'  */
#line 925 "parser.y"
  {
	char			*s;

	current_section = NULL;
	current_paragraph = NULL;
	if (CB_LITERAL_P (yyvsp[-1])) {
		s = (char *)(CB_LITERAL (yyvsp[-1])->data);
	} else {
		s = (char *)(CB_NAME (yyvsp[-1]));
	}
	if (depth) {
		depth--;
	}
	if (strcmp (stack_progid[depth], s)) {
		cb_error_id (CB_DIAG_END_PROGRAM_MISMATCH, _("END FUNCTION '%s' is different to FUNCTION-ID '%s'"),
			s, stack_progid[depth]);
	}
	if (!current_program->flag_validated) {
		current_program->flag_validated = 1;
		cb_validate_program_body (current_program);
	}
  }
#line 5353 "parser.c"
    break;

  case 24: /* $@8: %empty  */
#line 956 "parser.y"
  {
	current_section = NULL;
	current_paragraph = NULL;
	/* SQLCA 注入フラグはプログラム単位でリセットする。 */
	esql_sqlca_injected = 0;
	if (CB_LITERAL_P (yyvsp[-1])) {
		stack_progid[depth] = (char *)(CB_LITERAL (yyvsp[-1])->data);
	} else {
		stack_progid[depth] = (char *)(CB_NAME (yyvsp[-1]));
	}
	if(strcmp("MAIN", stack_progid[depth]) == 0) {
		cb_error_id (CB_DIAG_PROGRAM_ID_MAIN, _("PROGRAM-ID should not be MAIN"));
	}
	if (prog_end) {
		if (!current_program->flag_validated) {
			current_program->flag_validated = 1;
			cb_validate_program_body (current_program);
		}
		perform_stack = NULL;
		current_statement = NULL;
		next_label_id = 0;
		current_linage = 0;
		current_storage = 0;
		eval_level = 0;
		inspect_keyword = 0;
		check_unreached = 0;
		eval_inc = 0;
		eval_inc2 = 0;
		samearea = 1;
		memset ((char *)eval_check, 0, sizeof(eval_check));
		memset ((char *)term_array, 0, sizeof(term_array));
		linage_file = NULL;
		next_label_list = NULL;
		current_program = cb_build_program (current_program, depth);
		cb_build_registers ();
	} else {
		prog_end = 1;
	}
	depth++;
	current_program->program_id = cb_build_program_id (yyvsp[-1], yyvsp[0]);
  }
#line 5399 "parser.c"
    break;

  case 26: /* function_division: "FUNCTION-ID" '.' program_name as_literal '.'  */
#line 1002 "parser.y"
  {
	cb_error_id (CB_DIAG_UNSUPPORTED_FEATURE, _("FUNCTION-ID is not yet implemented"));
	current_section = NULL;
	current_paragraph = NULL;
	if (CB_LITERAL_P (yyvsp[-2])) {
		stack_progid[depth] = (char *)(CB_LITERAL (yyvsp[-2])->data);
	} else {
		stack_progid[depth] = (char *)(CB_NAME (yyvsp[-2]));
	}
	if (prog_end) {
		if (!current_program->flag_validated) {
			current_program->flag_validated = 1;
			cb_validate_program_body (current_program);
		}
		perform_stack = NULL;
		current_statement = NULL;
		next_label_id = 0;
		current_linage = 0;
		current_storage = 0;
		eval_level = 0;
		inspect_keyword = 0;
		check_unreached = 0;
		eval_inc = 0;
		eval_inc2 = 0;
		samearea = 1;
		memset ((char *)eval_check, 0, sizeof(eval_check));
		memset ((char *)term_array, 0, sizeof(term_array));
		linage_file = NULL;
		next_label_list = NULL;
		current_program = cb_build_program (current_program, depth);
		cb_build_registers ();
	} else {
		prog_end = 1;
	}
	depth++;
	current_program->program_id = cb_build_program_id (yyvsp[-2], yyvsp[-1]);
	current_program->prog_type = CB_FUNCTION_TYPE;
	current_program->flag_recursive = 1;
	current_program->flag_initial = 1;
  }
#line 5444 "parser.c"
    break;

  case 29: /* as_literal: %empty  */
#line 1050 "parser.y"
                                { yyval = NULL; }
#line 5450 "parser.c"
    break;

  case 30: /* as_literal: AS "Literal"  */
#line 1051 "parser.y"
                                { yyval = yyvsp[0]; }
#line 5456 "parser.c"
    break;

  case 33: /* program_type_clause: COMMON  */
#line 1060 "parser.y"
  {
	if (!current_program->nested_level) {
		cb_error_id (CB_DIAG_COMMON_OUTSIDE_NESTED, _("COMMON may only be used in a nested program"));
	}
	current_program->flag_common = 1;
  }
#line 5467 "parser.c"
    break;

  case 34: /* program_type_clause: COMMON _init_or_recurs  */
#line 1067 "parser.y"
  {
	if (!current_program->nested_level) {
		cb_error_id (CB_DIAG_COMMON_OUTSIDE_NESTED, _("COMMON may only be used in a nested program"));
	}
	current_program->flag_common = 1;
  }
#line 5478 "parser.c"
    break;

  case 36: /* _init_or_recurs: "INITIAL"  */
#line 1078 "parser.y"
  {
	current_program->flag_initial = 1;
  }
#line 5486 "parser.c"
    break;

  case 37: /* _init_or_recurs: RECURSIVE  */
#line 1082 "parser.y"
  {
	current_program->flag_recursive = 1;
	current_program->flag_initial = 1;
  }
#line 5495 "parser.c"
    break;

  case 41: /* configuration_section: CONFIGURATION SECTION '.' configuration_list  */
#line 1107 "parser.y"
  {
	if (current_program->nested_level) {
		cb_error_id (CB_DIAG_NESTED_PROGRAM_RESTRICTION, _("CONFIGURATION SECTION not allowed in nested programs"));
	}
  }
#line 5505 "parser.c"
    break;

  case 53: /* with_debugging_mode: _with DEBUGGING MODE  */
#line 1142 "parser.y"
  {
	cb_verify (cb_debugging_line, "DEBUGGING MODE");
  }
#line 5513 "parser.c"
    break;

  case 54: /* computer_name: "Identifier"  */
#line 1148 "parser.y"
       { }
#line 5519 "parser.c"
    break;

  case 65: /* object_computer_memory: MEMORY SIZE _is integer object_char_or_word  */
#line 1179 "parser.y"
  {
	cb_verify (cb_memory_size_clause, "MEMORY SIZE");
  }
#line 5527 "parser.c"
    break;

  case 68: /* object_computer_sequence: _program coll_sequence _is reference  */
#line 1191 "parser.y"
  {
	current_program->collating_sequence = yyvsp[0];
  }
#line 5535 "parser.c"
    break;

  case 69: /* object_computer_segment: "SEGMENT-LIMIT" _is integer  */
#line 1198 "parser.y"
  {
	/* Ignore */
  }
#line 5543 "parser.c"
    break;

  case 75: /* repository_name: FUNCTION repository_literal_list INTRINSIC  */
#line 1223 "parser.y"
  {
	current_program->function_spec_list = yyvsp[-1];
  }
#line 5551 "parser.c"
    break;

  case 76: /* repository_name: FUNCTION ALL INTRINSIC  */
#line 1227 "parser.y"
  {
	functions_are_all = 1;
  }
#line 5559 "parser.c"
    break;

  case 77: /* repository_literal_list: "Literal"  */
#line 1233 "parser.y"
                        { yyval = cb_list_init (yyvsp[0]); }
#line 5565 "parser.c"
    break;

  case 78: /* repository_literal_list: repository_literal_list "Literal"  */
#line 1235 "parser.y"
                        { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 5571 "parser.c"
    break;

  case 96: /* mnemonic_name_clause: "Identifier" _is CRT  */
#line 1276 "parser.y"
  {
	save_tree_1 = lookup_system_name (CB_NAME (yyvsp[-2]));
	if (save_tree_1 == cb_error_node) {
		cb_error_x_id (CB_DIAG_UNKNOWN_SYSTEM_NAME, yyvsp[-2], _("Unknown system-name '%s'"), CB_NAME (yyvsp[-2]));
	} else if (CB_SYSTEM_NAME(save_tree_1)->token != CB_DEVICE_CONSOLE) {
		cb_error_x_id (CB_DIAG_INVALID_SPECIAL_NAMES, save_tree_1, _("Invalid CRT clause"));
	}
	/* current_program->flag_screen = 1; */
  }
#line 5585 "parser.c"
    break;

  case 97: /* $@9: %empty  */
#line 1286 "parser.y"
  {
	save_tree_1 = lookup_system_name (CB_NAME (yyvsp[-2]));
	if (save_tree_1 == cb_error_node) {
		cb_error_x_id (CB_DIAG_UNKNOWN_SYSTEM_NAME, yyvsp[-2], _("Unknown system-name '%s'"), CB_NAME (yyvsp[-2]));
	} else {
		cb_define (yyvsp[0], save_tree_1);
	}
	save_tree_2 = yyvsp[0];
  }
#line 5599 "parser.c"
    break;

  case 99: /* $@10: %empty  */
#line 1297 "parser.y"
  {
	save_tree_1 = lookup_system_name (CB_NAME (yyvsp[-1]));
	if (save_tree_1 == cb_error_node) {
		cb_error_x_id (CB_DIAG_UNKNOWN_SYSTEM_NAME, yyvsp[-1], _("Unknown system-name '%s'"), CB_NAME (yyvsp[-1]));
	}
	save_tree_2 = NULL;
  }
#line 5611 "parser.c"
    break;

  case 101: /* mnemonic_name_clause: "ARGUMENT-NUMBER" _is undefined_word  */
#line 1306 "parser.y"
  {
	if (cb_enable_special_names_argument_clause) {
		save_tree_1 = lookup_system_name ("ARGUMENT-NUMBER");
		if (save_tree_1 == cb_error_node) {
			cb_error_x_id (CB_DIAG_UNKNOWN_SYSTEM_NAME, yyvsp[-2], _("Unknown system-name '%s'"), CB_NAME (yyvsp[-2]));
		} else {
			cb_define (yyvsp[0], save_tree_1);
		}
		save_tree_2 = yyvsp[0];
	} else {
		cb_error_id (CB_DIAG_UNSUPPORTED_FEATURE, _("SPECIAL-NAMES with ARGUMENT-NUMBER clause is not yet supported"));
	}
  }
#line 5629 "parser.c"
    break;

  case 102: /* mnemonic_name_clause: "ARGUMENT-VALUE" _is undefined_word  */
#line 1320 "parser.y"
  {
	if (cb_enable_special_names_argument_clause) {
		save_tree_1 = lookup_system_name ("ARGUMENT-VALUE");
		if (save_tree_1 == cb_error_node) {
			cb_error_x_id (CB_DIAG_UNKNOWN_SYSTEM_NAME, yyvsp[-2], _("Unknown system-name '%s'"), CB_NAME (yyvsp[-2]));
		} else {
			cb_define (yyvsp[0], save_tree_1);
		}
		save_tree_2 = yyvsp[0];
	} else {
		cb_error_id (CB_DIAG_UNSUPPORTED_FEATURE, _("SPECIAL-NAMES with ARGUMENT-VALUE clause is not yet supported"));
	}
  }
#line 5647 "parser.c"
    break;

  case 103: /* mnemonic_name_clause: "ENVIRONMENT-NAME" _is undefined_word  */
#line 1334 "parser.y"
  {
	if (cb_enable_special_names_environment_clause) {
		save_tree_1 = lookup_system_name ("ENVIRONMENT-NAME");
		if (save_tree_1 == cb_error_node) {
			cb_error_x_id (CB_DIAG_UNKNOWN_SYSTEM_NAME, yyvsp[-2], _("Unknown system-name '%s'"), CB_NAME (yyvsp[-2]));
		} else {
			cb_define (yyvsp[0], save_tree_1);
		}
		save_tree_2 = yyvsp[0];
	} else {
		cb_error_id (CB_DIAG_UNSUPPORTED_FEATURE, _("SPECIAL-NAMES with ENVIRONMENT-NAME clause is not yet supported"));
	}
  }
#line 5665 "parser.c"
    break;

  case 104: /* mnemonic_name_clause: "ENVIRONMENT-VALUE" _is undefined_word  */
#line 1348 "parser.y"
  {
	if (cb_enable_special_names_environment_clause) {
		save_tree_1 = lookup_system_name ("ENVIRONMENT-VALUE");
		if (save_tree_1 == cb_error_node) {
			cb_error_x_id (CB_DIAG_UNKNOWN_SYSTEM_NAME, yyvsp[-2], _("Unknown system-name '%s'"), CB_NAME (yyvsp[-2]));
		} else {
			cb_define (yyvsp[0], save_tree_1);
		}
		save_tree_2 = yyvsp[0];
	} else {
		cb_error_id (CB_DIAG_UNSUPPORTED_FEATURE, _("SPECIAL-NAMES with ENVIRONMENT-VALUE clause is not yet supported"));
	}
  }
#line 5683 "parser.c"
    break;

  case 109: /* special_name_mnemonic_on_off: on_or_off _status _is undefined_word  */
#line 1374 "parser.y"
  {
	if (!save_tree_2 && !cb_switch_no_mnemonic) {
		cb_error_x_id (CB_DIAG_INVALID_SPECIAL_NAMES, yyvsp[0], _("'%s' with no mnemonic name"), CB_NAME (yyvsp[0]));
	} else {
		cb_define_switch_name (yyvsp[0], save_tree_1, yyvsp[-3], save_tree_2);
	}
  }
#line 5695 "parser.c"
    break;

  case 110: /* on_or_off: ON  */
#line 1384 "parser.y"
                                { yyval = cb_int1; }
#line 5701 "parser.c"
    break;

  case 111: /* on_or_off: OFF  */
#line 1385 "parser.y"
                                { yyval = cb_int0; }
#line 5707 "parser.c"
    break;

  case 112: /* $@11: %empty  */
#line 1393 "parser.y"
  {
	save_tree_1 = yyvsp[0];
  }
#line 5715 "parser.c"
    break;

  case 113: /* alphabet_name_clause: ALPHABET undefined_word $@11 _is alphabet_definition  */
#line 1397 "parser.y"
  {
	current_program->alphabet_name_list =
		cb_list_add (current_program->alphabet_name_list, yyvsp[0]);
  }
#line 5724 "parser.c"
    break;

  case 114: /* alphabet_definition: NATIVE  */
#line 1404 "parser.y"
                { yyval = cb_build_alphabet_name (save_tree_1, CB_ALPHABET_NATIVE); }
#line 5730 "parser.c"
    break;

  case 115: /* alphabet_definition: "STANDARD-1"  */
#line 1405 "parser.y"
                { yyval = cb_build_alphabet_name (save_tree_1, CB_ALPHABET_STANDARD_1); }
#line 5736 "parser.c"
    break;

  case 116: /* alphabet_definition: "STANDARD-2"  */
#line 1406 "parser.y"
                { yyval = cb_build_alphabet_name (save_tree_1, CB_ALPHABET_STANDARD_2); }
#line 5742 "parser.c"
    break;

  case 117: /* alphabet_definition: EBCDIC  */
#line 1407 "parser.y"
                { yyval = cb_build_alphabet_name (save_tree_1, CB_ALPHABET_EBCDIC); }
#line 5748 "parser.c"
    break;

  case 118: /* alphabet_definition: alphabet_literal_list  */
#line 1409 "parser.y"
  {
	yyval = cb_build_alphabet_name (save_tree_1, CB_ALPHABET_CUSTOM);
	CB_ALPHABET_NAME (yyval)->custom_list = yyvsp[0];
  }
#line 5757 "parser.c"
    break;

  case 119: /* alphabet_literal_list: alphabet_literal  */
#line 1416 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 5763 "parser.c"
    break;

  case 120: /* alphabet_literal_list: alphabet_literal_list alphabet_literal  */
#line 1418 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 5769 "parser.c"
    break;

  case 121: /* alphabet_literal: alphabet_lits  */
#line 1422 "parser.y"
                                        { yyval = yyvsp[0]; }
#line 5775 "parser.c"
    break;

  case 122: /* alphabet_literal: alphabet_lits THRU alphabet_lits  */
#line 1423 "parser.y"
                                        { yyval = cb_build_pair (yyvsp[-2], yyvsp[0]); }
#line 5781 "parser.c"
    break;

  case 123: /* @12: %empty  */
#line 1425 "parser.y"
  {
	yyval = cb_list_init (yyvsp[-1]);
	save_tree_2 = yyval;
  }
#line 5790 "parser.c"
    break;

  case 124: /* alphabet_literal: alphabet_lits ALSO @12 alphabet_also_sequence  */
#line 1430 "parser.y"
  {
	yyval = yyvsp[-1];
  }
#line 5798 "parser.c"
    break;

  case 127: /* alphabet_lits: "Literal"  */
#line 1441 "parser.y"
                                { yyval = yyvsp[0]; }
#line 5804 "parser.c"
    break;

  case 128: /* alphabet_lits: SPACE  */
#line 1442 "parser.y"
                                { yyval = cb_space; }
#line 5810 "parser.c"
    break;

  case 129: /* alphabet_lits: ZERO  */
#line 1443 "parser.y"
                                { yyval = cb_zero; }
#line 5816 "parser.c"
    break;

  case 130: /* alphabet_lits: QUOTE  */
#line 1444 "parser.y"
                                { yyval = cb_quote; }
#line 5822 "parser.c"
    break;

  case 131: /* alphabet_lits: "HIGH-VALUE"  */
#line 1445 "parser.y"
                                { yyval = cb_norm_high; }
#line 5828 "parser.c"
    break;

  case 132: /* alphabet_lits: "LOW-VALUE"  */
#line 1446 "parser.y"
                                { yyval = cb_norm_low; }
#line 5834 "parser.c"
    break;

  case 133: /* alphabet_also_literal: "Literal"  */
#line 1450 "parser.y"
                                { cb_list_add (save_tree_2, yyvsp[0]); }
#line 5840 "parser.c"
    break;

  case 134: /* alphabet_also_literal: SPACE  */
#line 1451 "parser.y"
                                { cb_list_add (save_tree_2, cb_space); }
#line 5846 "parser.c"
    break;

  case 135: /* alphabet_also_literal: ZERO  */
#line 1452 "parser.y"
                                { cb_list_add (save_tree_2, cb_zero); }
#line 5852 "parser.c"
    break;

  case 136: /* alphabet_also_literal: QUOTE  */
#line 1453 "parser.y"
                                { cb_list_add (save_tree_2, cb_quote); }
#line 5858 "parser.c"
    break;

  case 137: /* alphabet_also_literal: "HIGH-VALUE"  */
#line 1454 "parser.y"
                                { cb_list_add (save_tree_2, cb_norm_high); }
#line 5864 "parser.c"
    break;

  case 138: /* alphabet_also_literal: "LOW-VALUE"  */
#line 1455 "parser.y"
                                { cb_list_add (save_tree_2, cb_norm_low); }
#line 5870 "parser.c"
    break;

  case 139: /* symbolic_characters_clause: SYMBOLIC _characters symbolic_characters_list  */
#line 1463 "parser.y"
  {
	if (yyvsp[0]) {
		current_program->symbolic_list =
			cb_list_add (current_program->symbolic_list, yyvsp[0]);
	}
	PENDING ("SYMBOLIC CHARACTERS");
  }
#line 5882 "parser.c"
    break;

  case 140: /* symbolic_characters_list: char_list _is_are integer_list  */
#line 1474 "parser.y"
  {
	if (cb_list_length (yyvsp[-2]) != cb_list_length (yyvsp[0])) {
		cb_error_id (CB_DIAG_INVALID_SPECIAL_NAMES, _("Invalid SYMBOLIC clause"));
		yyval = NULL;
	} else {
		yyval = NULL;
	}
  }
#line 5895 "parser.c"
    break;

  case 141: /* char_list: undefined_word  */
#line 1485 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 5901 "parser.c"
    break;

  case 142: /* char_list: char_list undefined_word  */
#line 1486 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 5907 "parser.c"
    break;

  case 143: /* integer_list: integer  */
#line 1490 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 5913 "parser.c"
    break;

  case 144: /* integer_list: integer_list integer  */
#line 1491 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 5919 "parser.c"
    break;

  case 145: /* class_name_clause: CLASS undefined_word _is class_item_list  */
#line 1499 "parser.y"
  {
	current_program->class_name_list =
			cb_list_add (current_program->class_name_list,
			cb_build_class_name (yyvsp[-2], yyvsp[0]));
  }
#line 5929 "parser.c"
    break;

  case 146: /* class_item_list: class_item  */
#line 1507 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 5935 "parser.c"
    break;

  case 147: /* class_item_list: class_item_list class_item  */
#line 1508 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 5941 "parser.c"
    break;

  case 148: /* class_item: basic_value  */
#line 1512 "parser.y"
                                { yyval = yyvsp[0]; }
#line 5947 "parser.c"
    break;

  case 149: /* class_item: basic_value THRU basic_value  */
#line 1514 "parser.y"
  {
	/* if (CB_LITERAL ($1)->data[0] < CB_LITERAL ($3)->data[0]) */
	if (literal_value (yyvsp[-2]) < literal_value (yyvsp[0])) {
		yyval = cb_build_pair (yyvsp[-2], yyvsp[0]);
	} else {
		yyval = cb_build_pair (yyvsp[0], yyvsp[-2]);
	}
  }
#line 5960 "parser.c"
    break;

  case 150: /* locale_clause: LOCALE undefined_word _is reference  */
#line 1528 "parser.y"
  {
	cb_tree	l;

	l = cb_build_locale_name (yyvsp[-2], yyvsp[0]);
	if (l != cb_error_node) {
		current_program->locale_list =
			cb_list_add (current_program->locale_list, l);
	}
  }
#line 5974 "parser.c"
    break;

  case 151: /* currency_sign_clause: CURRENCY _sign _is "Literal"  */
#line 1543 "parser.y"
  {
	unsigned char *s = CB_LITERAL (yyvsp[0])->data;

	if (CB_LITERAL (yyvsp[0])->size != 1) {
		cb_error_x_id (CB_DIAG_INVALID_SPECIAL_NAMES, yyvsp[0], _("Invalid currency sign '%s'"), s);
	}
	switch (*s) {
	case '0':
	case '1':
	case '2':
	case '3':
	case '4':
	case '5':
	case '6':
	case '7':
	case '8':
	case '9':
	case 'a':
	case 'A':
	case 'b':
	case 'B':
	case 'c':
	case 'C':
	case 'd':
	case 'D':
	case 'e':
	case 'E':
	case 'n':
	case 'N':
	case 'p':
	case 'P':
	case 'r':
	case 'R':
	case 's':
	case 'S':
	case 'v':
	case 'V':
	case 'x':
	case 'X':
	case 'z':
	case 'Z':
	case '+':
	case '-':
	case ',':
	case '.':
	case '*':
	case '/':
	case ';':
	case '(':
	case ')':
	case '=':
	case '"':
	case ' ':
		cb_error_x_id (CB_DIAG_INVALID_SPECIAL_NAMES, yyvsp[0], _("Invalid currency sign '%s'"), s);
		break;
	default:
		break;
	}
	current_program->currency_symbol = s[0];
  }
#line 6039 "parser.c"
    break;

  case 152: /* decimal_point_clause: "DECIMAL-POINT" _is COMMA  */
#line 1610 "parser.y"
  {
	current_program->decimal_point = ',';
	current_program->numeric_separator = '.';
  }
#line 6048 "parser.c"
    break;

  case 153: /* cursor_clause: CURSOR _is reference  */
#line 1620 "parser.y"
                                { current_program->cursor_pos = yyvsp[0]; }
#line 6054 "parser.c"
    break;

  case 154: /* crt_status_clause: CRT STATUS _is reference  */
#line 1627 "parser.y"
                                { current_program->crt_status = yyvsp[0]; }
#line 6060 "parser.c"
    break;

  case 155: /* screen_control: "SCREEN-CONTROL" _is reference  */
#line 1634 "parser.y"
                                {  PENDING ("SCREEN CONTROL"); }
#line 6066 "parser.c"
    break;

  case 156: /* event_status: "EVENT-STATUS" _is reference  */
#line 1640 "parser.y"
                                {  PENDING ("EVENT STATUS"); }
#line 6072 "parser.c"
    break;

  case 159: /* $@13: %empty  */
#line 1652 "parser.y"
  {
	/* hack for MF compatibility */
	if (cb_relaxed_syntax_check) {
		cb_warning_id (CB_DIAG_SECTION_HEADER_MISSING, _("INPUT-OUTPUT SECTION header missing - assumed"));
	} else {
		cb_error_id (CB_DIAG_SECTION_HEADER_MISSING, _("INPUT-OUTPUT SECTION header missing"));
	}
  }
#line 6085 "parser.c"
    break;

  case 161: /* $@14: %empty  */
#line 1661 "parser.y"
  {
	/* hack for MF compatibility */
	if (cb_relaxed_syntax_check) {
		cb_warning_id (CB_DIAG_SECTION_HEADER_MISSING, _("INPUT-OUTPUT SECTION header missing - assumed"));
	} else {
		cb_error_id (CB_DIAG_SECTION_HEADER_MISSING, _("INPUT-OUTPUT SECTION header missing"));
	}
  }
#line 6098 "parser.c"
    break;

  case 167: /* $@15: %empty  */
#line 1686 "parser.y"
  {
	organized_seen = 0;
	if (yyvsp[0] == cb_error_node) {
		YYERROR;
	}

	/* build new file */
	current_file = build_file (yyvsp[0]);
	current_file->optional = CB_INTEGER (yyvsp[-1])->val;

	/* register the file */
	current_program->file_list =
		cb_cons (CB_TREE (current_file), current_program->file_list);
  }
#line 6117 "parser.c"
    break;

  case 168: /* file_control_entry: SELECT flag_optional undefined_word $@15 select_clause_sequence '.'  */
#line 1701 "parser.y"
  {
	validate_file (current_file, yyvsp[-3]);
  }
#line 6125 "parser.c"
    break;

  case 186: /* assign_clause: ASSIGN _to _ext_clause _device assignment_name  */
#line 1733 "parser.y"
  {
	current_file->assign = cb_build_assignment_name (current_file, yyvsp[0]);
  }
#line 6133 "parser.c"
    break;

  case 187: /* assign_clause: ASSIGN _to _ext_clause DISK  */
#line 1737 "parser.y"
  {
	current_file->fileid_assign = 1;
	current_file->assign = cb_build_assignment_name (current_file, cb_build_reference ("DISK"));
  }
#line 6142 "parser.c"
    break;

  case 188: /* assign_clause: ASSIGN _to _ext_clause PRINTER  */
#line 1742 "parser.y"
  {
	current_file->fileid_assign = 1;
	current_file->assign = cb_build_assignment_name (current_file, cb_build_reference ("PRINTER"));
  }
#line 6151 "parser.c"
    break;

  case 191: /* _device: PRINTER  */
#line 1750 "parser.y"
                { current_file->organization = COB_ORG_LINE_SEQUENTIAL; }
#line 6157 "parser.c"
    break;

  case 193: /* _ext_clause: EXTERNAL  */
#line 1755 "parser.y"
  {
	current_file->external_assign = 1;
  }
#line 6165 "parser.c"
    break;

  case 194: /* _ext_clause: DYNAMIC  */
#line 1759 "parser.y"
  {
	current_file->external_assign = 0;
  }
#line 6173 "parser.c"
    break;

  case 196: /* assignment_name: DISPLAY  */
#line 1767 "parser.y"
  {
	const char	*s;

	s = "$#@DUMMY@#$";
	yyval = cb_build_alphanumeric_literal ((unsigned char *)s, strlen (s));
  }
#line 6184 "parser.c"
    break;

  case 197: /* assignment_name: _literal assignment_device_name_list  */
#line 1774 "parser.y"
  {

	if (!yyvsp[-1] || (yyvsp[-1] && CB_TREE_CLASS (yyvsp[-1]) == CB_CLASS_NUMERIC)) {
		if (yyvsp[0]) {
			if (CB_CHAIN (yyvsp[0])) {
				PENDING (_("ASSIGN TO multiple external device names"));
			}
			yyval = CB_VALUE (yyvsp[0]);
		}
	} else {
		if(yyvsp[0]) {
			PENDING (_("ASSIGN TO multiple external device names"));
		}
		yyval = yyvsp[-1];
	}
  }
#line 6205 "parser.c"
    break;

  case 198: /* assignment_device_name_list: qualified_word  */
#line 1793 "parser.y"
                                                { yyval = cb_list_init (yyvsp[0]); }
#line 6211 "parser.c"
    break;

  case 199: /* assignment_device_name_list: assignment_device_name_list qualified_word  */
#line 1794 "parser.y"
                                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 6217 "parser.c"
    break;

  case 201: /* access_mode: SEQUENTIAL  */
#line 1804 "parser.y"
                        { current_file->access_mode = COB_ACCESS_SEQUENTIAL; }
#line 6223 "parser.c"
    break;

  case 202: /* access_mode: DYNAMIC  */
#line 1805 "parser.y"
                        { current_file->access_mode = COB_ACCESS_DYNAMIC; }
#line 6229 "parser.c"
    break;

  case 203: /* access_mode: RANDOM  */
#line 1806 "parser.y"
                        { current_file->access_mode = COB_ACCESS_RANDOM; }
#line 6235 "parser.c"
    break;

  case 204: /* alternative_record_key_clause: ALTERNATE RECORD _key _is reference flag_duplicates  */
#line 1814 "parser.y"
  {
	struct cb_alt_key *p;
	struct cb_alt_key *l;

	p = cobc_malloc (sizeof (struct cb_alt_key));
	p->key = yyvsp[-1];
	p->duplicates = CB_INTEGER (yyvsp[0])->val;
	p->component_list = NULL;
	p->next = NULL;

	/* add to the end of list */
	if (current_file->alt_key_list == NULL) {
		current_file->alt_key_list = p;
	} else {
		l = current_file->alt_key_list;
		for (; l->next; l = l->next);
		l->next = p;
	}
  }
#line 6259 "parser.c"
    break;

  case 205: /* alternative_record_key_clause: ALTERNATE RECORD _key _is reference key_is_eq split_key_list flag_duplicates  */
#line 1834 "parser.y"
  {
	struct cb_alt_key *p;
	struct cb_alt_key *l;
	cb_tree composite_key;
	struct cb_key_component *comp;

	p = cobc_malloc (sizeof (struct cb_alt_key));
	/* generate field (in w-s) for composite-key */
	if (!yyvsp[-2]) {
		/* dialect */
		composite_key = cb_build_field (cb_build_anonymous ());
		comp = cobc_malloc (sizeof (struct cb_key_component));
		comp->next = key_component_list;
		comp->component = yyvsp[-3];
		key_component_list = comp;
	} else {
		/* standard or mf syntax */
		composite_key = cb_build_field (yyvsp[-3]);
	}
	if (composite_key == cb_error_node) {
		YYERROR;
	} else {
		composite_key->category = CB_CATEGORY_ALPHANUMERIC;
		((struct cb_field *)composite_key)->count = 1;
		p->key = cb_build_field_reference ((struct cb_field *)composite_key, NULL);
		p->component_list = key_component_list;
		p->duplicates = CB_INTEGER (yyvsp[0])->val;
		p->next = NULL;

		/* add to the end of list */
		if (current_file->alt_key_list == NULL) {
			current_file->alt_key_list = p;
		} else {
			l = current_file->alt_key_list;
			for (; l->next; l = l->next);
			l->next = p;
		}
	}
  }
#line 6303 "parser.c"
    break;

  case 206: /* $@16: %empty  */
#line 1876 "parser.y"
  {
	key_component_list = NULL;
  }
#line 6311 "parser.c"
    break;

  case 209: /* split_key: reference  */
#line 1885 "parser.y"
  {
	struct cb_key_component *c;
	struct cb_key_component *comp = cobc_malloc (sizeof (struct cb_key_component));
	comp->next = NULL;
	comp->component = yyvsp[0];
	if (key_component_list == NULL) {
		key_component_list = comp;
	} else {
		for (c = key_component_list; c->next != NULL; c = c->next);
		c->next = comp;
	}
  }
#line 6328 "parser.c"
    break;

  case 210: /* key_is_eq: %empty  */
#line 1900 "parser.y"
                { yyval = NULL; }
#line 6334 "parser.c"
    break;

  case 211: /* key_is_eq: SOURCE _is  */
#line 1901 "parser.y"
                { yyval = cb_int1; }
#line 6340 "parser.c"
    break;

  case 212: /* key_is_eq: '='  */
#line 1902 "parser.y"
                { yyval = cb_int('='); }
#line 6346 "parser.c"
    break;

  case 213: /* collating_sequence_clause: coll_sequence _is "Identifier"  */
#line 1909 "parser.y"
  {
	PENDING ("COLLATING SEQUENCE");
  }
#line 6354 "parser.c"
    break;

  case 214: /* file_status_clause: file_or_sort STATUS _is reference opt_reference  */
#line 1919 "parser.y"
  {
	current_file->file_status = yyvsp[-1];
	if (yyvsp[0]) {
		PENDING ("2nd FILE STATUS");
	}
  }
#line 6365 "parser.c"
    break;

  case 219: /* lock_mode: MANUAL lock_with  */
#line 1940 "parser.y"
                        { current_file->lock_mode = COB_LOCK_MANUAL; }
#line 6371 "parser.c"
    break;

  case 220: /* lock_mode: AUTOMATIC lock_with  */
#line 1941 "parser.y"
                        { current_file->lock_mode = COB_LOCK_AUTOMATIC; }
#line 6377 "parser.c"
    break;

  case 221: /* lock_mode: EXCLUSIVE  */
#line 1942 "parser.y"
                        { current_file->lock_mode = COB_LOCK_EXCLUSIVE; }
#line 6383 "parser.c"
    break;

  case 224: /* lock_with: WITH LOCK ON MULTIPLE lock_records  */
#line 1948 "parser.y"
  {
	current_file->lock_mode |= COB_LOCK_MULTIPLE;
  }
#line 6391 "parser.c"
    break;

  case 225: /* lock_with: WITH ROLLBACK  */
#line 1951 "parser.y"
                                { PENDING ("WITH ROLLBACK"); }
#line 6397 "parser.c"
    break;

  case 230: /* organization: INDEXED  */
#line 1968 "parser.y"
  {
	if (organized_seen) {
		cb_error_id (CB_DIAG_INVALID_ORGANIZATION, _("Invalid or duplicate ORGANIZED clause"));
	} else {
		current_file->organization = COB_ORG_INDEXED;
		organized_seen = 1;
	}
  }
#line 6410 "parser.c"
    break;

  case 231: /* organization: RECORD _binary SEQUENTIAL  */
#line 1977 "parser.y"
  {
	if (organized_seen) {
		cb_error_id (CB_DIAG_INVALID_ORGANIZATION, _("Invalid or duplicate ORGANIZED clause"));
	} else {
		current_file->organization = COB_ORG_SEQUENTIAL;
		organized_seen = 1;
	}
  }
#line 6423 "parser.c"
    break;

  case 232: /* organization: SEQUENTIAL  */
#line 1986 "parser.y"
  {
	if (organized_seen) {
		cb_error_id (CB_DIAG_INVALID_ORGANIZATION, _("Invalid or duplicate ORGANIZED clause"));
	} else {
		current_file->organization = cb_default_organization;
		organized_seen = 1;
	}
  }
#line 6436 "parser.c"
    break;

  case 233: /* organization: RELATIVE  */
#line 1995 "parser.y"
  {
	if (organized_seen) {
		cb_error_id (CB_DIAG_INVALID_ORGANIZATION, _("Invalid or duplicate ORGANIZED clause"));
	} else {
		current_file->organization = COB_ORG_RELATIVE;
		organized_seen = 1;
	}
  }
#line 6449 "parser.c"
    break;

  case 234: /* organization: LINE SEQUENTIAL  */
#line 2004 "parser.y"
  {
	if (organized_seen) {
		cb_error_id (CB_DIAG_INVALID_ORGANIZATION, _("Invalid or duplicate ORGANIZED clause"));
	} else {
		current_file->organization = COB_ORG_LINE_SEQUENTIAL;
		organized_seen = 1;
	}
  }
#line 6462 "parser.c"
    break;

  case 235: /* padding_character_clause: PADDING _character _is reference_or_literal  */
#line 2019 "parser.y"
  {
	cb_verify (cb_padding_character_clause, "PADDING CHARACTER");
  }
#line 6470 "parser.c"
    break;

  case 236: /* record_delimiter_clause: RECORD DELIMITER _is "STANDARD-1"  */
#line 2028 "parser.y"
                                        { /* ignored */ }
#line 6476 "parser.c"
    break;

  case 237: /* record_key_clause: RECORD _key _is reference flag_duplicates  */
#line 2036 "parser.y"
  {

	if(yyvsp[0] == cb_int1) {
		cb_error_id (CB_DIAG_UNSUPPORTED_FEATURE, _("Record keys with duplicates are not yet supported"));
	}

	current_file->key = yyvsp[-1];
  }
#line 6489 "parser.c"
    break;

  case 238: /* record_key_clause: RECORD _key _is reference key_is_eq split_key_list flag_duplicates  */
#line 2045 "parser.y"
  {
	/* SPLIT KEY use */

	cb_tree composite_key;	
	struct cb_key_component *comp;

	if(yyvsp[0] == cb_int1) {
		cb_error_id (CB_DIAG_UNSUPPORTED_FEATURE, _("Record keys with duplicates are not yet supported"));
	}

	/* generate field (in w-s) for composite-key */
	if (!yyvsp[-2]) {
		/* dialect */
		composite_key = cb_build_field (cb_build_anonymous ());
		comp = cobc_malloc (sizeof (struct cb_key_component));
		comp->next = key_component_list;
		comp->component = yyvsp[-3];
		key_component_list = comp;
	} else {
		/* standard or mf syntax */
		composite_key = cb_build_field (yyvsp[-3]);
	}
	if (composite_key == cb_error_node) {
		YYERROR;
	} else {
		composite_key->category = CB_CATEGORY_ALPHANUMERIC;
		((struct cb_field *)composite_key)->count = 1;
		current_file->key = cb_build_field_reference ((struct cb_field *)composite_key, NULL);
		current_file->component_list = key_component_list;
	}
  }
#line 6525 "parser.c"
    break;

  case 239: /* relative_key_clause: RELATIVE _key _is reference  */
#line 2082 "parser.y"
                                { current_file->key = yyvsp[0]; }
#line 6531 "parser.c"
    break;

  case 240: /* reserve_clause: RESERVE integer _area  */
#line 2089 "parser.y"
                                { /* ignored */ }
#line 6537 "parser.c"
    break;

  case 241: /* reserve_clause: RESERVE NO  */
#line 2090 "parser.y"
                                { /* ignored */ }
#line 6543 "parser.c"
    break;

  case 242: /* sharing_clause: SHARING _with sharing_option  */
#line 2097 "parser.y"
                                { current_file->sharing = yyvsp[0]; }
#line 6549 "parser.c"
    break;

  case 243: /* sharing_option: ALL _other  */
#line 2101 "parser.y"
                                { yyval = NULL; PENDING ("SHARING ALL OTHER"); }
#line 6555 "parser.c"
    break;

  case 244: /* sharing_option: NO _other  */
#line 2102 "parser.y"
                                { yyval = cb_int1; }
#line 6561 "parser.c"
    break;

  case 245: /* sharing_option: READ ONLY  */
#line 2103 "parser.y"
                                { yyval = cb_int0; }
#line 6567 "parser.c"
    break;

  case 246: /* nominal_key_clause: NOMINAL _key _is reference  */
#line 2109 "parser.y"
                                { PENDING ("NOMINAL KEY"); }
#line 6573 "parser.c"
    break;

  case 257: /* same_clause: SAME same_option _area _for file_name_list  */
#line 2140 "parser.y"
  {
	cb_tree l;

	switch (CB_INTEGER (yyvsp[-3])->val) {
	case 0:
		/* SAME AREA */
		break;
	case 1:
		/* SAME RECORD */
		for (l = yyvsp[0]; l; l = CB_CHAIN (l)) {
			if (CB_VALUE (l) != cb_error_node) {
				CB_FILE (cb_ref (CB_VALUE (l)))->same_clause = samearea;
			}
		}
		samearea++;
		break;
	case 2:
		/* SAME SORT-MERGE */
		break;
	}
  }
#line 6599 "parser.c"
    break;

  case 258: /* same_option: %empty  */
#line 2164 "parser.y"
                                { yyval = cb_int0; }
#line 6605 "parser.c"
    break;

  case 259: /* same_option: RECORD  */
#line 2165 "parser.y"
                                { yyval = cb_int1; }
#line 6611 "parser.c"
    break;

  case 260: /* same_option: SORT  */
#line 2166 "parser.y"
                                { yyval = cb_int2; }
#line 6617 "parser.c"
    break;

  case 261: /* same_option: "SORT-MERGE"  */
#line 2167 "parser.y"
                                { yyval = cb_int2; }
#line 6623 "parser.c"
    break;

  case 262: /* multiple_file_tape_clause: MULTIPLE _file _tape _contains multiple_file_list  */
#line 2174 "parser.y"
  {
	cb_verify (cb_multiple_file_tape_clause, "MULTIPLE FILE TAPE");
  }
#line 6631 "parser.c"
    break;

  case 265: /* multiple_file: file_name multiple_file_position  */
#line 2185 "parser.y"
                                   { }
#line 6637 "parser.c"
    break;

  case 271: /* apply_clause: APPLY "COMMITMENT-CONTROL" _on reference_list  */
#line 2202 "parser.y"
  {
	PENDING ("APPLY COMMITMENT-CONTROL");
  }
#line 6645 "parser.c"
    break;

  case 272: /* apply_clause: APPLY "CYL-OVERFLOW" _of "Literal" TRACKS ON reference_list  */
#line 2206 "parser.y"
  {
	PENDING ("APPLY CYL-OVERFLOW");
  }
#line 6653 "parser.c"
    break;

  case 273: /* apply_clause: APPLY "CORE-INDEX" TO reference ON reference_list  */
#line 2210 "parser.y"
  {
	PENDING ("APPLY CORE-INDEX");
  }
#line 6661 "parser.c"
    break;

  case 274: /* apply_clause: APPLY "FORMS-OVERLAY" TO reference ON reference_list  */
#line 2214 "parser.y"
  {
	PENDING ("APPLY FORMS-OVERLAY");
  }
#line 6669 "parser.c"
    break;

  case 275: /* apply_clause: APPLY "CLOSE-NOFEED" ON reference_list  */
#line 2218 "parser.y"
  {
	PENDING ("APPLY CLOSE-NOFEED");
  }
#line 6677 "parser.c"
    break;

  case 279: /* $@17: %empty  */
#line 2243 "parser.y"
                                { current_storage = CB_STORAGE_FILE; }
#line 6683 "parser.c"
    break;

  case 281: /* $@18: %empty  */
#line 2246 "parser.y"
  {
	/* hack for MF compatibility */
	if (cb_relaxed_syntax_check) {
		cb_warning_id (CB_DIAG_SECTION_HEADER_MISSING, _("FILE SECTION header missing - assumed"));
	} else {
		cb_error_id (CB_DIAG_SECTION_HEADER_MISSING, _("FILE SECTION header missing"));
	}
	current_storage = CB_STORAGE_FILE;
  }
#line 6697 "parser.c"
    break;

  case 285: /* file_description: file_type file_description_entry record_description_list  */
#line 2265 "parser.y"
  {
	if (yyvsp[0] && yyvsp[0] != cb_error_node) {
		finalize_file (current_file, CB_FIELD (yyvsp[0]));
	} else {
		cb_error_id (CB_DIAG_RECORD_DESCRIPTION_MISSING, _("RECORD description missing or invalid"));
	}
  }
#line 6709 "parser.c"
    break;

  case 286: /* file_description_sequence_without_type: file_description_entry record_description_list  */
#line 2277 "parser.y"
  {
	if (yyvsp[0] && yyvsp[0] != cb_error_node) {
		finalize_file (current_file, CB_FIELD (yyvsp[0]));
	} else {
		cb_error_id (CB_DIAG_RECORD_DESCRIPTION_MISSING, _("RECORD description missing or invalid"));
	}
  }
#line 6721 "parser.c"
    break;

  case 288: /* file_type: FD  */
#line 2288 "parser.y"
                               { yyval = cb_int0; }
#line 6727 "parser.c"
    break;

  case 289: /* file_type: SD  */
#line 2289 "parser.y"
                               { yyval = cb_int1; }
#line 6733 "parser.c"
    break;

  case 290: /* @19: %empty  */
#line 2299 "parser.y"
  {
	if (yyvsp[0] == cb_error_node) {
		YYERROR;
	}

	current_file = CB_FILE (cb_ref (yyvsp[0]));
	if (yyvsp[-1] == cb_int1) {
		current_file->organization = COB_ORG_SORT;
	}
  }
#line 6748 "parser.c"
    break;

  case 291: /* file_description_entry: file_name @19 file_description_clause_sequence '.'  */
#line 2310 "parser.y"
  {
	/* Shut up bison */
	dummy_tree = yyvsp[-2];
  }
#line 6757 "parser.c"
    break;

  case 294: /* file_description_clause: _is EXTERNAL  */
#line 2322 "parser.y"
  {
	if (current_file->global) {
		cb_error_id (CB_DIAG_CONFLICTING_CLAUSES, _("File cannot have both EXTERNAL and GLOBAL clauses"));
	}
	current_file->external = 1;
  }
#line 6768 "parser.c"
    break;

  case 295: /* file_description_clause: _is GLOBAL  */
#line 2329 "parser.y"
  {
	if (current_file->external) {
		cb_error_id (CB_DIAG_CONFLICTING_CLAUSES, _("File cannot have both EXTERNAL and GLOBAL clauses"));
	}
	current_file->global = 1;
  }
#line 6779 "parser.c"
    break;

  case 306: /* block_contains_clause: BLOCK _contains integer opt_to_integer _records_or_characters  */
#line 2352 "parser.y"
  { /* ignored */ }
#line 6785 "parser.c"
    break;

  case 310: /* record_clause: RECORD _contains integer _characters  */
#line 2362 "parser.y"
  {
	if (current_file->organization == COB_ORG_LINE_SEQUENTIAL) {
		cb_warning_id (CB_DIAG_CLAUSE_IGNORED, _("RECORD clause ignored for LINE SEQUENTIAL"));
	} else {
		current_file->record_max = cb_get_int (yyvsp[-1]);
		if (current_file->record_max < 1)  {
			current_file->record_max = 1;
			cb_error_id (CB_DIAG_INVALID_RECORD_CLAUSE, _("RECORD clause invalid"));
		}
	}
  }
#line 6801 "parser.c"
    break;

  case 311: /* record_clause: RECORD _contains integer TO integer _characters  */
#line 2374 "parser.y"
  {
	int	error_ind = 0;

	if (current_file->organization == COB_ORG_LINE_SEQUENTIAL) {
		cb_warning_id (CB_DIAG_CLAUSE_IGNORED, _("RECORD clause ignored for LINE SEQUENTIAL"));
	} else {
		current_file->record_min = cb_get_int (yyvsp[-3]);
		current_file->record_max = cb_get_int (yyvsp[-1]);
		if (current_file->record_min < 0)  {
			current_file->record_min = 0;
			error_ind = 1;
		}
		if (current_file->record_max < 1)  {
			current_file->record_max = 1;
			error_ind = 1;
		}
		if (current_file->record_max <= current_file->record_min)  {
			error_ind = 1;
		}
		if (error_ind) {
			cb_error_id (CB_DIAG_INVALID_RECORD_CLAUSE, _("RECORD clause invalid"));
		}
	}
  }
#line 6830 "parser.c"
    break;

  case 312: /* record_clause: RECORD _is VARYING _in _size opt_from_integer opt_to_integer _characters record_depending  */
#line 2400 "parser.y"
  {
	int	error_ind = 0;

	current_file->record_min = yyvsp[-3] ? cb_get_int (yyvsp[-3]) : 0;
	current_file->record_max = yyvsp[-2] ? cb_get_int (yyvsp[-2]) : 0;
	if (yyvsp[-3] && current_file->record_min < 0)  {
		current_file->record_min = 0;
		error_ind = 1;
	}
	if (yyvsp[-2] && current_file->record_max < 1)  {
		current_file->record_max = 1;
		error_ind = 1;
	}
	if ((yyvsp[-3] || yyvsp[-2]) && current_file->record_max <= current_file->record_min)  {
		error_ind = 1;
	}
	if (error_ind) {
		cb_error_id (CB_DIAG_INVALID_RECORD_CLAUSE, _("RECORD clause invalid"));
	}
  }
#line 6855 "parser.c"
    break;

  case 314: /* record_depending: DEPENDING _on reference  */
#line 2424 "parser.y"
  {
	current_file->record_depending = yyvsp[0];
  }
#line 6863 "parser.c"
    break;

  case 315: /* opt_from_integer: %empty  */
#line 2430 "parser.y"
                                { yyval = NULL; }
#line 6869 "parser.c"
    break;

  case 316: /* opt_from_integer: _from integer  */
#line 2431 "parser.y"
                                { yyval = yyvsp[0]; }
#line 6875 "parser.c"
    break;

  case 317: /* opt_to_integer: %empty  */
#line 2435 "parser.y"
                                { yyval = NULL; }
#line 6881 "parser.c"
    break;

  case 318: /* opt_to_integer: TO integer  */
#line 2436 "parser.y"
                                { yyval = yyvsp[0]; }
#line 6887 "parser.c"
    break;

  case 319: /* label_records_clause: LABEL records label_option  */
#line 2444 "parser.y"
  {
	cb_verify (cb_label_records_clause, "LABEL RECORDS");
  }
#line 6895 "parser.c"
    break;

  case 322: /* value_of_clause: VALUE OF "Identifier" _is valueof_name  */
#line 2459 "parser.y"
  {
	cb_verify (cb_value_of_clause, "VALUE OF");
  }
#line 6903 "parser.c"
    break;

  case 323: /* value_of_clause: VALUE OF "FILE-ID" _is valueof_name  */
#line 2463 "parser.y"
  {
	if (!current_file->assign) {
		current_file->assign = cb_build_assignment_name (current_file, yyvsp[0]);
	}
  }
#line 6913 "parser.c"
    break;

  case 326: /* data_records_clause: DATA records no_reference_list  */
#line 2479 "parser.y"
  {
	cb_verify (cb_data_records_clause, "DATA RECORDS");
  }
#line 6921 "parser.c"
    break;

  case 327: /* linage_clause: LINAGE _is reference_or_literal _lines linage_sequence  */
#line 2490 "parser.y"
  {
	if (current_file->organization != COB_ORG_LINE_SEQUENTIAL
	    && current_file->organization != COB_ORG_SEQUENTIAL) {
		cb_error_id (CB_DIAG_INVALID_FOR_FILE_TYPE, _("LINAGE clause with wrong file type"));
		yyval = cb_error_node;
	} else {
		current_file->linage = yyvsp[-2];
		current_file->organization = COB_ORG_LINE_SEQUENTIAL;
		if (current_linage == 0) {
			linage_file = current_file;
		}
		current_linage++;
	}
  }
#line 6940 "parser.c"
    break;

  case 333: /* linage_footing: _with FOOTING _at reference_or_literal _lines  */
#line 2518 "parser.y"
  {
	current_file->latfoot = yyvsp[-1];
  }
#line 6948 "parser.c"
    break;

  case 334: /* linage_top: _at TOP reference_or_literal _lines  */
#line 2525 "parser.y"
  {
	current_file->lattop = yyvsp[-1];
  }
#line 6956 "parser.c"
    break;

  case 335: /* linage_bottom: _at BOTTOM reference_or_literal  */
#line 2532 "parser.y"
  {
	current_file->latbot = yyvsp[0];
  }
#line 6964 "parser.c"
    break;

  case 336: /* recording_mode_clause: RECORDING _mode _is "Identifier"  */
#line 2541 "parser.y"
                                { /* ignore */ }
#line 6970 "parser.c"
    break;

  case 337: /* code_set_clause: "CODE-SET" _is "Identifier"  */
#line 2549 "parser.y"
  {
	if (yyvsp[0] != cb_error_node) {
		cb_tree x;

		x = cb_ref (yyvsp[0]);
		if (!CB_ALPHABET_NAME_P (x)) {
			cb_error_x_id (CB_DIAG_WRONG_NAME_KIND, yyvsp[0], _("Alphabet-name is expected '%s'"), cb_name (yyvsp[0]));
		} else if (CB_ALPHABET_NAME (x)->custom_list) {
			PENDING ("CODE-SET");
		}
	}
  }
#line 6987 "parser.c"
    break;

  case 338: /* report_clause: REPORT _is report_name  */
#line 2567 "parser.y"
  {
	cb_warning_id (CB_DIAG_UNSUPPORTED_FEATURE, _("file descriptor REPORT IS"));
  }
#line 6995 "parser.c"
    break;

  case 339: /* report_clause: REPORTS _are report_name  */
#line 2571 "parser.y"
  {
	cb_warning_id (CB_DIAG_UNSUPPORTED_FEATURE, _("file descriptor REPORTS ARE"));
  }
#line 7003 "parser.c"
    break;

  case 341: /* $@20: %empty  */
#line 2582 "parser.y"
                                { current_storage = CB_STORAGE_WORKING; }
#line 7009 "parser.c"
    break;

  case 342: /* working_storage_section: "WORKING-STORAGE" SECTION '.' $@20 record_description_list  */
#line 2584 "parser.y"
  {
	if (yyvsp[0]) {
		current_program->working_storage =
			cb_field_add (current_program->working_storage, CB_FIELD (yyvsp[0]));
	}
  }
#line 7020 "parser.c"
    break;

  case 343: /* record_description_list: %empty  */
#line 2593 "parser.y"
                                { yyval = NULL; }
#line 7026 "parser.c"
    break;

  case 344: /* record_description_list: record_description_list_1  */
#line 2594 "parser.y"
                                { yyval = yyvsp[0]; }
#line 7032 "parser.c"
    break;

  case 345: /* $@21: %empty  */
#line 2598 "parser.y"
  {
	current_field = NULL;
	description_field = NULL;
	cb_clear_real_field ();
  }
#line 7042 "parser.c"
    break;

  case 346: /* record_description_list_1: $@21 record_description_list_2  */
#line 2604 "parser.y"
  {
	struct cb_field *p;

	for (p = description_field; p; p = p->sister) {
		cb_validate_field (p);
	}
	yyval = CB_TREE (description_field);
  }
#line 7055 "parser.c"
    break;

  case 352: /* exec_sql_data_statement: "EXEC SQL statement"  */
#line 2625 "parser.y"
  {
	/* DATA DIVISION に渡ってきた EXEC SQL。INCLUDE SQLCA や DECLARE SECTION は
	   前処理 (pplex) 側で消費されるため通常ここには来ないが、その他の EXEC SQL
	   が来た場合に備えて受け取り (実行コードは生成しない)。 */
	(void) CB_LITERAL (yyvsp[0])->data;
  }
#line 7066 "parser.c"
    break;

  case 353: /* exec_sql_data_statement: "EXEC SQL statement" '.'  */
#line 2632 "parser.y"
  {
	(void) CB_LITERAL (yyvsp[-1])->data;
  }
#line 7074 "parser.c"
    break;

  case 355: /* $@22: %empty  */
#line 2640 "parser.y"
  {
	cb_tree x;

	x = cb_build_field_tree (yyvsp[-1], yyvsp[0], current_field, current_storage, current_file, cb_source_file, cb_source_line, prev_field_line_number);
	prev_field_line_number = cb_source_line;
	if (x == cb_error_node) {
		YYERROR;
	} else {
		current_field = CB_FIELD (x);
	}
  }
#line 7090 "parser.c"
    break;

  case 356: /* data_description: level_number entry_name $@22 data_description_clause_sequence _maybe_next_level_number  */
#line 2652 "parser.y"
  {
	if (!qualifier && (current_field->level == 66 || current_field->flag_item_78)) {
		cb_error_id (CB_DIAG_DATA_NAME_REQUIRED, _("Item requires a data name"));
	}
	if (current_field->flag_item_78) {
		/* Reset to last non-78 item */
		current_field = cb_validate_78_item (current_field);
	}
	if (!description_field) {
		description_field = current_field;
	}
  }
#line 7107 "parser.c"
    break;

  case 357: /* $@23: %empty  */
#line 2665 "parser.y"
  {
	cb_tree x;

	x = cb_build_field_tree (yyvsp[-1], yyvsp[0], current_field, current_storage, current_file, cb_source_file, cb_source_line, prev_field_line_number);
	prev_field_line_number = cb_source_line;
	if (x == cb_error_node) {
		YYERROR;
	} else {
		current_field = CB_FIELD (x);
	}
  }
#line 7123 "parser.c"
    break;

  case 358: /* data_description: level_number_88 entry_name $@23 value_cond_clause  */
#line 2677 "parser.y"
  {
	if (!qualifier) {
		cb_error_id (CB_DIAG_DATA_NAME_REQUIRED, _("Item requires a data name"));
	}
	cb_validate_88_item (current_field);
	if (!description_field) {
		description_field = current_field;
	}
	
  }
#line 7138 "parser.c"
    break;

  case 362: /* _maybe_next_level_number: "Literal"  */
#line 2704 "parser.y"
  {
	if (CB_TREE_CLASS (yyvsp[0]) == CB_CLASS_NUMERIC) {
		cb_tree x = cb_build_reference ((char *)CB_LITERAL(yyvsp[0])->data);
		int lev = cb_get_level (x);
		if (!lev) {
			/* do nothing expecting cb_get_level() had
			 * already given some error message. */
		} else if (lev == 88) {
			cb_unget_token (LEVEL88_NUMBER_WORD, x);
		} else {
			cb_unget_token (LEVEL_NUMBER_WORD, x);		  
		}
	} else {
		/* cause syntax error */
		cb_unget_token (LITERAL, yyvsp[0]);
	}
  }
#line 7160 "parser.c"
    break;

  case 363: /* entry_name: %empty  */
#line 2725 "parser.y"
  {
	yyval = cb_build_filler ();
	qualifier = NULL;
	non_const_word = 0;
  }
#line 7170 "parser.c"
    break;

  case 364: /* entry_name: FILLER  */
#line 2731 "parser.y"
  {
	yyval = cb_build_filler ();
	qualifier = NULL;
	non_const_word = 0;
  }
#line 7180 "parser.c"
    break;

  case 365: /* entry_name: "Identifier"  */
#line 2737 "parser.y"
  {
	yyval = yyvsp[0];
	qualifier = yyvsp[0];
	non_const_word = 0;
  }
#line 7190 "parser.c"
    break;

  case 366: /* const_name: "Identifier"  */
#line 2746 "parser.y"
  {
	yyval = yyvsp[0];
	qualifier = yyvsp[0];
	non_const_word = 0;
  }
#line 7200 "parser.c"
    break;

  case 368: /* const_global: _is GLOBAL  */
#line 2755 "parser.y"
  {
	current_field->flag_is_global = 1;
	cb_error_id (CB_DIAG_UNSUPPORTED_FEATURE, _("CONSTANT with GLOBAL clause is not yet supported"));
  }
#line 7209 "parser.c"
    break;

  case 369: /* lit_or_length: literal  */
#line 2762 "parser.y"
                                { yyval = yyvsp[0]; }
#line 7215 "parser.c"
    break;

  case 370: /* lit_or_length: LENGTH _of identifier_1  */
#line 2763 "parser.y"
                                { yyval = cb_build_const_length (yyvsp[0]); }
#line 7221 "parser.c"
    break;

  case 371: /* lit_or_length: "BYTE-LENGTH" _of identifier_1  */
#line 2764 "parser.y"
                                { yyval = cb_build_const_length (yyvsp[0]); }
#line 7227 "parser.c"
    break;

  case 372: /* constant_entry: level_number const_name CONSTANT const_global _as lit_or_length  */
#line 2769 "parser.y"
  {
	cb_tree x;
	int	level;

	level = cb_get_level (yyvsp[-5]);
	if (level && level != 1) {
		cb_error_id (CB_DIAG_LEVEL_CLAUSE_NOT_ALLOWED, _("CONSTANT item not at 01 level"));
	}
	x = cb_build_constant (yyvsp[-4], yyvsp[0]);
	CB_FIELD (x)->flag_item_78 = 1;
	CB_FIELD (x)->level = 1;
	cb_needs_01 = 1;
	/* Ignore return value */
	cb_validate_78_item (CB_FIELD (x));
  }
#line 7247 "parser.c"
    break;

  case 373: /* data_description_clause_sequence: %empty  */
#line 2788 "parser.y"
  {
	/* required to check redefines */
	yyval = NULL;
  }
#line 7256 "parser.c"
    break;

  case 374: /* data_description_clause_sequence: data_description_clause_sequence data_description_clause  */
#line 2794 "parser.y"
  {
	/* required to check redefines */
	yyval = cb_true;
  }
#line 7265 "parser.c"
    break;

  case 391: /* redefines_clause: REDEFINES identifier_1  */
#line 2824 "parser.y"
  {
	if (yyvsp[-2] != NULL) {
		/* hack for MF compatibility */
		if (cb_relaxed_syntax_check) {
			cb_warning_x_id (CB_DIAG_REDEFINES_POSITION, yyvsp[0], _("REDEFINES clause should follow entry-name"));
		} else {
			cb_error_x_id (CB_DIAG_REDEFINES_POSITION, yyvsp[0], _("REDEFINES clause must follow entry-name"));
		}
	}

	current_field->redefines = cb_resolve_redefines (current_field, yyvsp[0]);
	if (current_field->redefines == NULL) {
		YYERROR;
	}
  }
#line 7285 "parser.c"
    break;

  case 392: /* external_clause: _is EXTERNAL as_extname  */
#line 2846 "parser.y"
  {
	if (current_storage != CB_STORAGE_WORKING) {
		cb_error_id (CB_DIAG_CLAUSE_NOT_ALLOWED_HERE, _("EXTERNAL not allowed here"));
	} else if (current_field->level != 1 && current_field->level != 77) {
		cb_error_id (CB_DIAG_LEVEL_CLAUSE_NOT_ALLOWED, _("EXTERNAL only allowed at 01/77 level"));
	} else if (!qualifier) {
		cb_error_id (CB_DIAG_DATA_NAME_REQUIRED, _("EXTERNAL requires a data name"));
	} else if (current_field->flag_is_global) {
		cb_error_id (CB_DIAG_CONFLICTING_CLAUSES, _("GLOBAL and EXTERNAL are mutually exclusive"));
	} else if (current_field->flag_item_based) {
		cb_error_id (CB_DIAG_CONFLICTING_CLAUSES, _("BASED and EXTERNAL are mutually exclusive"));
	} else if (current_field->redefines) {
		cb_error_id (CB_DIAG_CONFLICTING_CLAUSES, _("EXTERNAL and REDEFINES are mutually exclusive"));
	} else {
		current_field->flag_external = 1;
		has_external = 1;
	}
  }
#line 7308 "parser.c"
    break;

  case 393: /* as_extname: %empty  */
#line 2867 "parser.y"
                                { current_field->ename = NULL; }
#line 7314 "parser.c"
    break;

  case 394: /* as_extname: AS "Literal"  */
#line 2869 "parser.y"
 {
	struct cb_field *x;

	x = CB_FIELD(cb_build_field (cb_build_reference ((char *)(CB_LITERAL (yyvsp[0])->data))));
	current_field->ename = x->name;
 }
#line 7325 "parser.c"
    break;

  case 395: /* global_clause: _is GLOBAL  */
#line 2881 "parser.y"
  {
	if (current_field->level != 1 && current_field->level != 77) {
		cb_error_id (CB_DIAG_LEVEL_CLAUSE_NOT_ALLOWED, _("GLOBAL only allowed at 01/77 level"));
	} else if (!qualifier) {
		cb_error_id (CB_DIAG_DATA_NAME_REQUIRED, _("GLOBAL requires a data name"));
	} else if (current_field->flag_external) {
		cb_error_id (CB_DIAG_CONFLICTING_CLAUSES, _("GLOBAL and EXTERNAL are mutually exclusive"));
	} else if (current_storage == CB_STORAGE_LOCAL) {
		cb_error_id (CB_DIAG_CLAUSE_NOT_ALLOWED_HERE, _("GLOBAL not allowed here"));
	} else {
		current_field->flag_is_global = 1;
	}
  }
#line 7343 "parser.c"
    break;

  case 396: /* picture_clause: PICTURE  */
#line 2900 "parser.y"
                                { current_field->pic = CB_PICTURE (yyvsp[0]); }
#line 7349 "parser.c"
    break;

  case 399: /* usage: BINARY  */
#line 2912 "parser.y"
                                { current_field->usage = CB_USAGE_BINARY; }
#line 7355 "parser.c"
    break;

  case 400: /* usage: COMP  */
#line 2913 "parser.y"
                                { current_field->usage = CB_USAGE_BINARY; }
#line 7361 "parser.c"
    break;

  case 401: /* usage: "COMP-1"  */
#line 2915 "parser.y"
{
	current_field->usage = CB_USAGE_FLOAT; 
	cb_error_id (CB_DIAG_UNSUPPORTED_FEATURE, _("COMP-1 not implemented"));
}
#line 7370 "parser.c"
    break;

  case 402: /* usage: "COMP-2"  */
#line 2920 "parser.y"
{ 
	current_field->usage = CB_USAGE_DOUBLE; 
	cb_error_id (CB_DIAG_UNSUPPORTED_FEATURE, _("COMP-2 not implemented"));
}
#line 7379 "parser.c"
    break;

  case 403: /* usage: "COMP-3"  */
#line 2924 "parser.y"
                                { current_field->usage = CB_USAGE_PACKED; }
#line 7385 "parser.c"
    break;

  case 404: /* usage: "COMP-4"  */
#line 2925 "parser.y"
                                { current_field->usage = CB_USAGE_BINARY; }
#line 7391 "parser.c"
    break;

  case 405: /* usage: "COMP-5"  */
#line 2926 "parser.y"
                                { current_field->usage = CB_USAGE_COMP_5; }
#line 7397 "parser.c"
    break;

  case 406: /* usage: "COMP-X"  */
#line 2927 "parser.y"
                                { current_field->usage = CB_USAGE_COMP_X; }
#line 7403 "parser.c"
    break;

  case 407: /* usage: DISPLAY  */
#line 2928 "parser.y"
                                { current_field->usage = CB_USAGE_DISPLAY; }
#line 7409 "parser.c"
    break;

  case 408: /* usage: INDEX  */
#line 2929 "parser.y"
                                { current_field->usage = CB_USAGE_INDEX; }
#line 7415 "parser.c"
    break;

  case 409: /* usage: "PACKED-DECIMAL"  */
#line 2930 "parser.y"
                                { current_field->usage = CB_USAGE_PACKED; }
#line 7421 "parser.c"
    break;

  case 410: /* usage: POINTER  */
#line 2932 "parser.y"
  {
	current_field->usage = CB_USAGE_POINTER;
	current_field->flag_is_pointer = 1;
  }
#line 7430 "parser.c"
    break;

  case 411: /* usage: "PROGRAM-POINTER"  */
#line 2937 "parser.y"
  {
	current_field->usage = CB_USAGE_PROGRAM_POINTER;
	current_field->flag_is_pointer = 1;
  }
#line 7439 "parser.c"
    break;

  case 412: /* usage: "SIGNED-SHORT"  */
#line 2941 "parser.y"
                                { current_field->usage = CB_USAGE_SIGNED_SHORT; }
#line 7445 "parser.c"
    break;

  case 413: /* usage: "SIGNED-INT"  */
#line 2942 "parser.y"
                                { current_field->usage = CB_USAGE_SIGNED_INT; }
#line 7451 "parser.c"
    break;

  case 414: /* usage: "SIGNED-LONG"  */
#line 2943 "parser.y"
                                { current_field->usage = CB_USAGE_SIGNED_LONG; }
#line 7457 "parser.c"
    break;

  case 415: /* usage: "UNSIGNED-SHORT"  */
#line 2944 "parser.y"
                                { current_field->usage = CB_USAGE_UNSIGNED_SHORT; }
#line 7463 "parser.c"
    break;

  case 416: /* usage: "UNSIGNED-INT"  */
#line 2945 "parser.y"
                                { current_field->usage = CB_USAGE_UNSIGNED_INT; }
#line 7469 "parser.c"
    break;

  case 417: /* usage: "UNSIGNED-LONG"  */
#line 2946 "parser.y"
                                { current_field->usage = CB_USAGE_UNSIGNED_LONG; }
#line 7475 "parser.c"
    break;

  case 418: /* usage: "BINARY-CHAR" SIGNED  */
#line 2947 "parser.y"
                                { current_field->usage = CB_USAGE_SIGNED_CHAR; }
#line 7481 "parser.c"
    break;

  case 419: /* usage: "BINARY-CHAR" UNSIGNED  */
#line 2948 "parser.y"
                                { current_field->usage = CB_USAGE_UNSIGNED_CHAR; }
#line 7487 "parser.c"
    break;

  case 420: /* usage: "BINARY-CHAR"  */
#line 2949 "parser.y"
                                { current_field->usage = CB_USAGE_SIGNED_CHAR; }
#line 7493 "parser.c"
    break;

  case 421: /* usage: "BINARY-SHORT" SIGNED  */
#line 2950 "parser.y"
                                { current_field->usage = CB_USAGE_SIGNED_SHORT; }
#line 7499 "parser.c"
    break;

  case 422: /* usage: "BINARY-SHORT" UNSIGNED  */
#line 2951 "parser.y"
                                { current_field->usage = CB_USAGE_UNSIGNED_SHORT; }
#line 7505 "parser.c"
    break;

  case 423: /* usage: "BINARY-SHORT"  */
#line 2952 "parser.y"
                                { current_field->usage = CB_USAGE_SIGNED_SHORT; }
#line 7511 "parser.c"
    break;

  case 424: /* usage: "BINARY-LONG" SIGNED  */
#line 2953 "parser.y"
                                { current_field->usage = CB_USAGE_SIGNED_INT; }
#line 7517 "parser.c"
    break;

  case 425: /* usage: "BINARY-LONG" UNSIGNED  */
#line 2954 "parser.y"
                                { current_field->usage = CB_USAGE_UNSIGNED_INT; }
#line 7523 "parser.c"
    break;

  case 426: /* usage: "BINARY-LONG"  */
#line 2955 "parser.y"
                                { current_field->usage = CB_USAGE_SIGNED_INT; }
#line 7529 "parser.c"
    break;

  case 427: /* usage: "BINARY-DOUBLE" SIGNED  */
#line 2956 "parser.y"
                                { current_field->usage = CB_USAGE_SIGNED_LONG; }
#line 7535 "parser.c"
    break;

  case 428: /* usage: "BINARY-DOUBLE" UNSIGNED  */
#line 2957 "parser.y"
                                { current_field->usage = CB_USAGE_UNSIGNED_LONG; }
#line 7541 "parser.c"
    break;

  case 429: /* usage: "BINARY-DOUBLE"  */
#line 2958 "parser.y"
                                { current_field->usage = CB_USAGE_SIGNED_LONG; }
#line 7547 "parser.c"
    break;

  case 430: /* usage: "BINARY-C-LONG" SIGNED  */
#line 2960 "parser.y"
  {
	if (sizeof(long) == 4) {
		current_field->usage = CB_USAGE_SIGNED_INT;
	} else {
		current_field->usage = CB_USAGE_SIGNED_LONG;
	}
  }
#line 7559 "parser.c"
    break;

  case 431: /* usage: "BINARY-C-LONG" UNSIGNED  */
#line 2968 "parser.y"
  {
	if (sizeof(long) == 4) {
		current_field->usage = CB_USAGE_UNSIGNED_INT;
	} else {
		current_field->usage = CB_USAGE_UNSIGNED_LONG;
	}
  }
#line 7571 "parser.c"
    break;

  case 432: /* usage: "BINARY-C-LONG"  */
#line 2976 "parser.y"
  {
	if (sizeof(long) == 4) {
		current_field->usage = CB_USAGE_SIGNED_INT;
	} else {
		current_field->usage = CB_USAGE_SIGNED_LONG;
	}
  }
#line 7583 "parser.c"
    break;

  case 433: /* usage: NATIONAL  */
#line 2983 "parser.y"
                                { PENDING ("USAGE NATIONAL");}
#line 7589 "parser.c"
    break;

  case 434: /* sign_clause: _sign_is LEADING flag_separate  */
#line 2991 "parser.y"
  {
	current_field->flag_sign_separate = CB_INTEGER (yyvsp[0])->val;
	current_field->flag_sign_leading  = 1;
  }
#line 7598 "parser.c"
    break;

  case 435: /* sign_clause: _sign_is TRAILING flag_separate  */
#line 2996 "parser.y"
  {
	current_field->flag_sign_separate = CB_INTEGER (yyvsp[0])->val;
	current_field->flag_sign_leading  = 0;
  }
#line 7607 "parser.c"
    break;

  case 439: /* occurs_clause: OCCURS integer occurs_to_integer _times occurs_depending occurs_key_spec  */
#line 3013 "parser.y"
  {
	if (current_field->occurs_depending && !(yyvsp[-3])) {
		cb_verify (cb_odo_without_to, "ODO without TO clause");
	}
	current_field->occurs_min = yyvsp[-3] ? cb_get_int (yyvsp[-4]) : 1;
	current_field->occurs_max = yyvsp[-3] ? cb_get_int (yyvsp[-3]) : cb_get_int (yyvsp[-4]);
	current_field->indexes++;
	if (current_field->indexes > COB_MAX_SUBSCRIPTS) {
		cb_error_id (CB_DIAG_OCCURS_DEPTH, _("Maximum OCCURS depth exceeded"));
	}
	current_field->flag_occurs = 1;
  }
#line 7624 "parser.c"
    break;

  case 440: /* occurs_to_integer: %empty  */
#line 3028 "parser.y"
                                { yyval = NULL; }
#line 7630 "parser.c"
    break;

  case 441: /* occurs_to_integer: TO integer  */
#line 3029 "parser.y"
                                { yyval = yyvsp[0]; }
#line 7636 "parser.c"
    break;

  case 443: /* occurs_depending: DEPENDING _on reference  */
#line 3034 "parser.y"
  {
	current_field->occurs_depending = yyvsp[0];
  }
#line 7644 "parser.c"
    break;

  case 446: /* occurs_keys: occurs_key_list  */
#line 3043 "parser.y"
  {
	if (yyvsp[0]) {
		cb_tree		l;
		struct cb_key	*keys;
		int		i;
		int		nkeys;

		l = yyvsp[0];
		nkeys = cb_list_length (yyvsp[0]);
		keys = cobc_malloc (sizeof (struct cb_key) * nkeys);

		for (i = 0; i < nkeys; i++) {
			keys[i].dir = CB_PURPOSE_INT (l);
			keys[i].key = CB_VALUE (l);
			l = CB_CHAIN (l);
		}
		current_field->keys = keys;
		current_field->nkeys = nkeys;
	}
  }
#line 7669 "parser.c"
    break;

  case 447: /* occurs_key: ascending_or_descending _key _is reference_list  */
#line 3067 "parser.y"
  {
	cb_tree l;

	for (l = yyvsp[0]; l; l = CB_CHAIN (l)) {
		CB_PURPOSE (l) = yyvsp[-3];
		if (qualifier && !CB_REFERENCE(CB_VALUE(l))->chain &&
		    strcasecmp (CB_NAME(CB_VALUE(l)), CB_NAME(qualifier))) {
			CB_REFERENCE(CB_VALUE(l))->chain = qualifier;
		}
	}
	yyval = yyvsp[0];
  }
#line 7686 "parser.c"
    break;

  case 448: /* occurs_key_list: occurs_key  */
#line 3082 "parser.y"
                                { yyval = yyvsp[0]; }
#line 7692 "parser.c"
    break;

  case 449: /* occurs_key_list: occurs_key_list occurs_key  */
#line 3083 "parser.y"
                                { yyval = cb_list_append (yyvsp[-1], yyvsp[0]); }
#line 7698 "parser.c"
    break;

  case 450: /* ascending_or_descending: ASCENDING  */
#line 3087 "parser.y"
                                { yyval = cb_int_flag (COB_ASCENDING, CB_INT_FLAG_SORT_DIR); }
#line 7704 "parser.c"
    break;

  case 451: /* ascending_or_descending: DESCENDING  */
#line 3088 "parser.y"
                                { yyval = cb_int_flag (COB_DESCENDING, CB_INT_FLAG_SORT_DIR); }
#line 7710 "parser.c"
    break;

  case 454: /* occurs_indexed: INDEXED _by occurs_index_list  */
#line 3095 "parser.y"
  {
	current_field->index_list = yyvsp[0];
  }
#line 7718 "parser.c"
    break;

  case 455: /* occurs_index_list: occurs_index  */
#line 3101 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 7724 "parser.c"
    break;

  case 456: /* occurs_index_list: occurs_index_list occurs_index  */
#line 3103 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 7730 "parser.c"
    break;

  case 457: /* occurs_index: "Identifier"  */
#line 3108 "parser.y"
  {
	yyval = cb_build_index (yyvsp[0], cb_int1, 1, current_field);
  }
#line 7738 "parser.c"
    break;

  case 458: /* justified_clause: JUSTIFIED _right  */
#line 3117 "parser.y"
                                { current_field->flag_justified = 1; }
#line 7744 "parser.c"
    break;

  case 459: /* synchronized_clause: SYNCHRONIZED left_or_right  */
#line 3124 "parser.y"
                                { current_field->flag_synchronized = 1; }
#line 7750 "parser.c"
    break;

  case 463: /* blank_clause: BLANK _when ZERO  */
#line 3136 "parser.y"
                                { current_field->flag_blank_zero = 1; }
#line 7756 "parser.c"
    break;

  case 464: /* based_clause: BASED  */
#line 3144 "parser.y"
  {
	if (current_storage != CB_STORAGE_WORKING &&
	    current_storage != CB_STORAGE_LINKAGE &&
	    current_storage != CB_STORAGE_LOCAL) {
		cb_error_id (CB_DIAG_CLAUSE_NOT_ALLOWED_HERE, _("BASED not allowed here"));
	} else if (current_field->level != 1 && current_field->level != 77) {
		cb_error_id (CB_DIAG_LEVEL_CLAUSE_NOT_ALLOWED, _("BASED only allowed at 01/77 level"));
	} else if (!qualifier) {
		cb_error_id (CB_DIAG_DATA_NAME_REQUIRED, _("BASED requires a data name"));
	} else if (current_field->flag_external) {
		cb_error_id (CB_DIAG_CONFLICTING_CLAUSES, _("BASED and EXTERNAL are mutually exclusive"));
	} else if (current_field->redefines) {
		cb_error_id (CB_DIAG_CONFLICTING_CLAUSES, _("BASED and REDEFINES are mutually exclusive"));
	} else if (current_field->flag_any_length) {
		cb_error_id (CB_DIAG_CONFLICTING_CLAUSES, _("BASED and ANY LENGTH are mutually exclusive"));
	} else {
		current_field->flag_item_based = 1;
	}
  }
#line 7780 "parser.c"
    break;

  case 465: /* value_clause: VALUE _is literal  */
#line 3168 "parser.y"
                                { current_field->values = cb_list_init (yyvsp[0]); }
#line 7786 "parser.c"
    break;

  case 466: /* $@24: %empty  */
#line 3172 "parser.y"
                                { current_field->values = yyvsp[0]; }
#line 7792 "parser.c"
    break;

  case 468: /* value_item_list: value_item  */
#line 3177 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 7798 "parser.c"
    break;

  case 469: /* value_item_list: value_item_list value_item  */
#line 3178 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 7804 "parser.c"
    break;

  case 470: /* value_item: literal  */
#line 3182 "parser.y"
                                { yyval = yyvsp[0]; }
#line 7810 "parser.c"
    break;

  case 471: /* value_item: literal THRU literal  */
#line 3183 "parser.y"
                                { yyval = cb_build_pair (yyvsp[-2], yyvsp[0]); }
#line 7816 "parser.c"
    break;

  case 473: /* false_is: "FALSE" _is literal  */
#line 3188 "parser.y"
  {
	if (current_field->level != 88) {
		cb_error_id (CB_DIAG_LEVEL_CLAUSE_NOT_ALLOWED, _("FALSE clause only allowed for 88 level"));
	}
	current_field->false_88 = cb_list_init (yyvsp[0]);
  }
#line 7827 "parser.c"
    break;

  case 474: /* renames_clause: RENAMES qualified_word  */
#line 3201 "parser.y"
  {
	if (cb_ref (yyvsp[0]) != cb_error_node) {
		if (CB_FIELD (cb_ref (yyvsp[0]))->level == 01 ||
		    CB_FIELD (cb_ref (yyvsp[0]))->level > 50) {
			cb_error_id (CB_DIAG_INVALID_RENAMES, _("RENAMES may not reference a level 01 or > 50"));
		} else {
			current_field->redefines = CB_FIELD (cb_ref (yyvsp[0]));
			current_field->pic = current_field->redefines->pic;
		}
	}
  }
#line 7843 "parser.c"
    break;

  case 475: /* renames_clause: RENAMES qualified_word THRU qualified_word  */
#line 3213 "parser.y"
  {
	if (cb_ref (yyvsp[-2]) != cb_error_node && cb_ref (yyvsp[0]) != cb_error_node) {
		if (CB_FIELD (cb_ref (yyvsp[-2]))->level == 01 ||
		    CB_FIELD (cb_ref (yyvsp[-2]))->level > 50) {
			cb_error_id (CB_DIAG_INVALID_RENAMES, _("RENAMES may not reference a level 01 or > 50"));
		} else if (CB_FIELD (cb_ref (yyvsp[0]))->level == 01 ||
		    CB_FIELD (cb_ref (yyvsp[0]))->level > 50) {
			cb_error_id (CB_DIAG_INVALID_RENAMES, _("RENAMES may not reference a level 01 or > 50"));
		} else {
			current_field->redefines = CB_FIELD (cb_ref (yyvsp[-2]));
			current_field->rename_thru = CB_FIELD (cb_ref (yyvsp[0]));
		}
	}
  }
#line 7862 "parser.c"
    break;

  case 476: /* any_length_clause: ANY LENGTH  */
#line 3233 "parser.y"
  {
	if (current_field->flag_item_based) {
		cb_error_id (CB_DIAG_CONFLICTING_CLAUSES, _("BASED and ANY LENGTH are mutually exclusive"));
	} else {
		current_field->flag_any_length = 1;
	}
  }
#line 7874 "parser.c"
    break;

  case 477: /* varying_clause: VARYING  */
#line 3246 "parser.y"
  {
	current_field->flag_varying = 1;
  }
#line 7882 "parser.c"
    break;

  case 479: /* $@25: %empty  */
#line 3257 "parser.y"
  {
	cb_error_id (CB_DIAG_UNSUPPORTED_FEATURE, _("LOCAL-STORAGE SECTION is not supported"));
	current_storage = CB_STORAGE_LOCAL;
	if (current_program->nested_level) {
		cb_error_id (CB_DIAG_NESTED_PROGRAM_RESTRICTION, _("LOCAL-STORAGE not allowed in nested programs"));
	}
  }
#line 7894 "parser.c"
    break;

  case 480: /* local_storage_section: "LOCAL-STORAGE" SECTION '.' $@25 record_description_list  */
#line 3265 "parser.y"
  {
	if (yyvsp[0]) {
		current_program->local_storage = CB_FIELD (yyvsp[0]);
	}
  }
#line 7904 "parser.c"
    break;

  case 482: /* $@26: %empty  */
#line 3278 "parser.y"
                                { current_storage = CB_STORAGE_LINKAGE; }
#line 7910 "parser.c"
    break;

  case 483: /* linkage_section: LINKAGE SECTION '.' $@26 record_description_list  */
#line 3280 "parser.y"
  {
	if (yyvsp[0]) {
		current_program->linkage_storage = CB_FIELD (yyvsp[0]);
	}
  }
#line 7920 "parser.c"
    break;

  case 485: /* $@27: %empty  */
#line 3293 "parser.y"
  {
	cb_error_id (CB_DIAG_UNSUPPORTED_FEATURE, _("REPORT SECTION not supported"));
	current_storage = CB_STORAGE_REPORT;
  }
#line 7929 "parser.c"
    break;

  case 492: /* report_description_options: %empty  */
#line 3326 "parser.y"
  {
	cb_warning_id (CB_DIAG_UNSUPPORTED_FEATURE, _("Report description using defaults"));
  }
#line 7937 "parser.c"
    break;

  case 494: /* report_description_option: _is GLOBAL  */
#line 3334 "parser.y"
  {
	cb_error_id (CB_DIAG_CONFLICTING_CLAUSES, _("GLOBAL is not allowed with RD"));
  }
#line 7945 "parser.c"
    break;

  case 503: /* identifier_list: identifier  */
#line 3357 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 7951 "parser.c"
    break;

  case 504: /* identifier_list: identifier_list identifier  */
#line 3358 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 7957 "parser.c"
    break;

  case 526: /* report_group_option: type_clause  */
#line 3414 "parser.y"
              { cb_warning_id (CB_DIAG_UNSUPPORTED_FEATURE, _("looking for Report line TYPE")); }
#line 7963 "parser.c"
    break;

  case 577: /* $@28: %empty  */
#line 3519 "parser.y"
                                { current_storage = CB_STORAGE_SCREEN; }
#line 7969 "parser.c"
    break;

  case 578: /* screen_section: SCREEN SECTION '.' $@28  */
#line 3520 "parser.y"
  {
	cb_error_id (CB_DIAG_UNSUPPORTED_FEATURE, _("SCREEN SECTION is not supported"));
  }
#line 7977 "parser.c"
    break;

  case 580: /* $@29: %empty  */
#line 3531 "parser.y"
  {
	/* SQLCA は実際の埋め込み SQL を最初に検出した時点で注入する
	   (esql_inject_sqlca。下記 exec_sql_statement を参照)。
	   ここでは注入しない: INCLUDE SQLCA や DECLARE SECTION だけで
	   実 SQL の無いプログラムには SQLCA を入れないため。 */
	current_section = NULL;
	current_paragraph = NULL;
	cb_define_system_name ("CONSOLE");
	cb_define_system_name ("SYSIN");
	cb_define_system_name ("SYSOUT");
	cb_define_system_name ("SYSERR");
	cb_set_in_procedure ();
  }
#line 7995 "parser.c"
    break;

  case 581: /* $@30: %empty  */
#line 3545 "parser.y"
  {
	if (current_program->flag_main && !current_program->flag_chained && yyvsp[-4]) {
		cb_error_id (CB_DIAG_EXECUTABLE_WITH_USING, _("Executable program requested but PROCEDURE/ENTRY has USING clause"));
	}
	emit_entry (current_program->program_id, 0, yyvsp[-4]); /* main entry point */
	if (current_program->source_name) {
		emit_entry (current_program->source_name, 1, yyvsp[-4]);
	}
  }
#line 8009 "parser.c"
    break;

  case 582: /* procedure_division: PROCEDURE DIVISION procedure_using_chaining procedure_returning '.' $@29 procedure_declaratives $@30 procedure_list  */
#line 3555 "parser.y"
  {
	if (current_paragraph) {
		if (current_paragraph->exit_label) {
			emit_statement (current_paragraph->exit_label);
		}
		emit_statement (cb_build_perform_exit (current_paragraph));
	}
	if (current_section) {
		if (current_section->exit_label) {
			emit_statement (current_section->exit_label);
		}
		emit_statement (cb_build_perform_exit (current_section));
	}
  }
#line 8028 "parser.c"
    break;

  case 583: /* procedure_using_chaining: %empty  */
#line 3572 "parser.y"
                                { yyval = NULL; }
#line 8034 "parser.c"
    break;

  case 584: /* $@31: %empty  */
#line 3574 "parser.y"
  {
	call_mode = CB_CALL_BY_REFERENCE;
	size_mode = CB_SIZE_4;
  }
#line 8043 "parser.c"
    break;

  case 585: /* procedure_using_chaining: USING $@31 procedure_param_list  */
#line 3578 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8049 "parser.c"
    break;

  case 586: /* $@32: %empty  */
#line 3580 "parser.y"
  {
	call_mode = CB_CALL_BY_REFERENCE;
	current_program->flag_chained = 1;
  }
#line 8058 "parser.c"
    break;

  case 587: /* procedure_using_chaining: CHAINING $@32 procedure_param_list  */
#line 3584 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8064 "parser.c"
    break;

  case 588: /* procedure_param_list: procedure_param  */
#line 3588 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8070 "parser.c"
    break;

  case 589: /* procedure_param_list: procedure_param_list procedure_param  */
#line 3590 "parser.y"
                                { yyval = cb_list_append (yyvsp[-1], yyvsp[0]); }
#line 8076 "parser.c"
    break;

  case 590: /* procedure_param: procedure_type size_optional procedure_optional "Identifier"  */
#line 3595 "parser.y"
  {
	yyval = cb_build_pair (cb_int (call_mode), cb_build_identifier (yyvsp[0]));
	CB_SIZES (yyval) = size_mode;
  }
#line 8085 "parser.c"
    break;

  case 592: /* procedure_type: _by REFERENCE  */
#line 3604 "parser.y"
  {
	call_mode = CB_CALL_BY_REFERENCE;
  }
#line 8093 "parser.c"
    break;

  case 593: /* procedure_type: _by VALUE  */
#line 3608 "parser.y"
  {
	if (current_program->flag_chained) {
		cb_error_id (CB_DIAG_INVALID_PARAMETER_MODE, _("BY VALUE not allowed in CHAINED program"));
	} else {
		call_mode = CB_CALL_BY_VALUE;
	}
  }
#line 8105 "parser.c"
    break;

  case 595: /* size_optional: SIZE _is AUTO  */
#line 3620 "parser.y"
  {
	if (call_mode != CB_CALL_BY_VALUE) {
		cb_error_id (CB_DIAG_INVALID_PARAMETER_MODE, _("SIZE only allowed for BY VALUE items"));
	} else {
		size_mode = CB_SIZE_AUTO;
	}
  }
#line 8117 "parser.c"
    break;

  case 596: /* size_optional: SIZE _is DEFAULT  */
#line 3628 "parser.y"
  {
	if (call_mode != CB_CALL_BY_VALUE) {
		cb_error_id (CB_DIAG_INVALID_PARAMETER_MODE, _("SIZE only allowed for BY VALUE items"));
	} else {
		size_mode = CB_SIZE_4;
	}
  }
#line 8129 "parser.c"
    break;

  case 597: /* size_optional: UNSIGNED SIZE _is integer  */
#line 3636 "parser.y"
  {
	unsigned char *s = CB_LITERAL (yyvsp[0])->data;

	if (call_mode != CB_CALL_BY_VALUE) {
		cb_error_id (CB_DIAG_INVALID_PARAMETER_MODE, _("SIZE only allowed for BY VALUE items"));
	} else if (CB_LITERAL (yyvsp[0])->size != 1) {
		cb_error_x_id (CB_DIAG_INVALID_SIZE, yyvsp[0], _("Invalid value for SIZE"));
	} else {
		size_mode = CB_SIZE_UNSIGNED;
		switch (*s) {
		case '1':
			size_mode |= CB_SIZE_1;
			break;
		case '2':
			size_mode |= CB_SIZE_2;
			break;
		case '4':
			size_mode |= CB_SIZE_4;
			break;
		case '8':
			size_mode |= CB_SIZE_8;
			break;
		default:
			cb_error_x_id (CB_DIAG_INVALID_SIZE, yyvsp[0], _("Invalid value for SIZE"));
			break;
		}
	}
  }
#line 8162 "parser.c"
    break;

  case 598: /* size_optional: SIZE _is integer  */
#line 3665 "parser.y"
  {
	unsigned char *s = CB_LITERAL (yyvsp[0])->data;

	if (call_mode != CB_CALL_BY_VALUE) {
		cb_error_id (CB_DIAG_INVALID_PARAMETER_MODE, _("SIZE only allowed for BY VALUE items"));
	} else if (CB_LITERAL (yyvsp[0])->size != 1) {
		cb_error_x_id (CB_DIAG_INVALID_SIZE, yyvsp[0], _("Invalid value for SIZE"));
	} else {
		size_mode = 0;
		switch (*s) {
		case '1':
			size_mode = CB_SIZE_1;
			break;
		case '2':
			size_mode = CB_SIZE_2;
			break;
		case '4':
			size_mode = CB_SIZE_4;
			break;
		case '8':
			size_mode = CB_SIZE_8;
			break;
		default:
			cb_error_x_id (CB_DIAG_INVALID_SIZE, yyvsp[0], _("Invalid value for SIZE"));
			break;
		}
	}
  }
#line 8195 "parser.c"
    break;

  case 600: /* procedure_optional: OPTIONAL  */
#line 3698 "parser.y"
  {
	if (call_mode != CB_CALL_BY_REFERENCE) {
		cb_error_id (CB_DIAG_INVALID_PARAMETER_MODE, _("OPTIONAL only allowed for BY REFERENCE items"));
	}
  }
#line 8205 "parser.c"
    break;

  case 601: /* procedure_returning: %empty  */
#line 3707 "parser.y"
  {
	if (current_program->prog_type == CB_FUNCTION_TYPE) {
		cb_error_id (CB_DIAG_RETURNING_REQUIRED, _("RETURNING clause is required for a FUNCTION"));
	}
  }
#line 8215 "parser.c"
    break;

  case 602: /* procedure_returning: RETURNING "Identifier"  */
#line 3713 "parser.y"
  {
	if (cb_ref (yyvsp[0]) != cb_error_node) {
		current_program->returning = yyvsp[0];
		if (cb_field (yyvsp[0])->storage != CB_STORAGE_LINKAGE) {
			cb_error_id (CB_DIAG_INVALID_RETURNING_ITEM, _("RETURNING item is not defined in LINKAGE SECTION"));
		}
	}
  }
#line 8228 "parser.c"
    break;

  case 604: /* $@33: %empty  */
#line 3724 "parser.y"
                        { in_declaratives = 1; }
#line 8234 "parser.c"
    break;

  case 605: /* procedure_declaratives: DECLARATIVES '.' $@33 procedure_list END DECLARATIVES '.'  */
#line 3727 "parser.y"
  {
	in_declaratives = 0;
	if (current_paragraph) {
		if (current_paragraph->exit_label) {
			emit_statement (current_paragraph->exit_label);
		}
		emit_statement (cb_build_perform_exit (current_paragraph));
		current_paragraph = NULL;
	}
	if (current_section) {
		if (current_section->exit_label) {
			emit_statement (current_section->exit_label);
		}
		emit_statement (cb_build_perform_exit (current_section));
		current_section = NULL;
	}
  }
#line 8256 "parser.c"
    break;

  case 611: /* procedure: statements '.'  */
#line 3760 "parser.y"
  {
	if (next_label_list) {
		cb_tree label;
		char name[16];

		sprintf (name, "L$%d", next_label_id);
		label = cb_build_reference (name);
		emit_statement (cb_build_label (label, current_section));
		current_program->label_list =
			cb_list_append (current_program->label_list, next_label_list);
		next_label_list = NULL;
		next_label_id++;
	}
	/* check_unreached = 0; */
  }
#line 8276 "parser.c"
    break;

  case 612: /* procedure: error  */
#line 3776 "parser.y"
  {
	check_unreached = 0;
  }
#line 8284 "parser.c"
    break;

  case 613: /* section_header: section_name SECTION opt_segment '.'  */
#line 3788 "parser.y"
  {
	non_const_word = 0;
	check_unreached = 0;
	if (yyvsp[-3] == cb_error_node) {
		YYERROR;
	}

	/* Exit the last section */
	if (current_paragraph) {
		if (current_paragraph->exit_label) {
			emit_statement (current_paragraph->exit_label);
		}
		emit_statement (cb_build_perform_exit (current_paragraph));
	}
	if (current_section) {
		if (current_section->exit_label) {
			emit_statement (current_section->exit_label);
		}
		emit_statement (cb_build_perform_exit (current_section));
	}

	/* Begin a new section */
	current_section = CB_LABEL (cb_build_label (yyvsp[-3], NULL));
	current_section->is_section = 1;
	current_section->segment = yyvsp[-1] ? cb_get_segment_number (yyvsp[-1]) : 0;
	current_paragraph = NULL;
	emit_statement (CB_TREE (current_section));
  }
#line 8317 "parser.c"
    break;

  case 614: /* paragraph_header: "Identifier" '.'  */
#line 3820 "parser.y"
  {
	cb_tree label;

	non_const_word = 0;
	check_unreached = 0;
	yyval = cb_build_section_name (yyvsp[-1], 1);
	/* if ($1 == cb_error_node) */
	if (yyval == cb_error_node) {
		YYERROR;
	}

	/* Exit the last paragraph */
	if (current_paragraph) {
		if (current_paragraph->exit_label) {
			emit_statement (current_paragraph->exit_label);
		}
		emit_statement (cb_build_perform_exit (current_paragraph));
	}

	/* Begin a new paragraph */
	if (!current_section) {
		label = cb_build_reference ("MAIN SECTION");
		current_section = CB_LABEL (cb_build_label (label, NULL));
		current_section->is_section = 1;
		emit_statement (CB_TREE (current_section));
	}
	current_paragraph = CB_LABEL (cb_build_label (yyval, current_section));
	if (current_section) {
		current_section->children =
			cb_cons (CB_TREE (current_paragraph), current_section->children);
	}
	emit_statement (CB_TREE (current_paragraph));
  }
#line 8355 "parser.c"
    break;

  case 615: /* invalid_statement: section_name  */
#line 3857 "parser.y"
  {
	non_const_word = 0;
	check_unreached = 0;
	if (yyvsp[0] != cb_error_node) {
		cb_error_x_id (CB_DIAG_UNKNOWN_STATEMENT, yyvsp[0], _("Unknown statement '%s'"), CB_NAME (yyvsp[0]));
	}
	YYERROR;
  }
#line 8368 "parser.c"
    break;

  case 616: /* section_name: "Identifier"  */
#line 3868 "parser.y"
                                { yyval = cb_build_section_name (yyvsp[0], 0); }
#line 8374 "parser.c"
    break;

  case 617: /* opt_segment: %empty  */
#line 3872 "parser.y"
                                { yyval = NULL; }
#line 8380 "parser.c"
    break;

  case 618: /* opt_segment: "Literal"  */
#line 3873 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8386 "parser.c"
    break;

  case 619: /* @34: %empty  */
#line 3882 "parser.y"
  {
	yyval = current_program->exec_list;
	current_program->exec_list = NULL;
  }
#line 8395 "parser.c"
    break;

  case 620: /* @35: %empty  */
#line 3886 "parser.y"
  {
	yyval = CB_TREE (current_statement);
	current_statement = NULL;
  }
#line 8404 "parser.c"
    break;

  case 621: /* statement_list: @34 @35 statements  */
#line 3891 "parser.y"
  {
	yyval = cb_list_reverse (current_program->exec_list);
	current_program->exec_list = yyvsp[-2];
	current_statement = CB_STATEMENT (yyvsp[-1]);
  }
#line 8414 "parser.c"
    break;

  case 622: /* statements: %empty  */
#line 3899 "parser.y"
  {
	cb_tree label;

	if (!current_section) {
		label = cb_build_reference ("MAIN");
		current_section = CB_LABEL (cb_build_label (label, NULL));
		current_section->is_section = 1;
		emit_statement (CB_TREE (current_section));
	}
	if (!current_paragraph) {
		const char* suffix = "_SECTION__DEFAULT_PARAGRAPH";
		char *label_name = malloc(strlen((char*)current_section->name) + strlen(suffix) + 1);
		sprintf(label_name, "%s%s", current_section->name, suffix);
		label = cb_build_reference (label_name);
		current_paragraph = CB_LABEL (cb_build_label (label, NULL));
		emit_statement (CB_TREE (current_paragraph));
		current_section->children =
			cb_cons (CB_TREE (current_paragraph), current_section->children);
	}
  }
#line 8439 "parser.c"
    break;

  case 674: /* statement: "NEXT SENTENCE"  */
#line 3975 "parser.y"
  {
	if (cb_verify (cb_next_sentence_phrase, "NEXT SENTENCE")) {
		cb_tree label;
		char	name[16];

		BEGIN_STATEMENT ("NEXT SENTENCE", 0);
		sprintf (name, "L$%d", next_label_id);
		label = cb_build_reference (name);
		next_label_list = cb_list_add (next_label_list, label);
		emit_statement (cb_build_goto (label, NULL));
	}
	check_unreached = 0;
  }
#line 8457 "parser.c"
    break;

  case 675: /* $@36: %empty  */
#line 3997 "parser.y"
  {
	BEGIN_STATEMENT ("ACCEPT", TERM_ACCEPT);
	dispattrs = 0;
	fgc = NULL;
	bgc = NULL;
	scroll = NULL;
  }
#line 8469 "parser.c"
    break;

  case 677: /* accept_body: identifier opt_at_line_column opt_accp_attr on_accp_exception  */
#line 4010 "parser.y"
  {
	cb_emit_accept (yyvsp[-3], yyvsp[-2], fgc, bgc, scroll, dispattrs);
  }
#line 8477 "parser.c"
    break;

  case 678: /* accept_body: identifier FROM ESCAPE KEY  */
#line 4014 "parser.y"
  {
	PENDING ("ACCEPT .. FROM ESCAPE KEY");
  }
#line 8485 "parser.c"
    break;

  case 679: /* accept_body: identifier FROM LINES  */
#line 4018 "parser.y"
  {
	cb_emit_accept_line_or_col (yyvsp[-2], 0);
  }
#line 8493 "parser.c"
    break;

  case 680: /* accept_body: identifier FROM COLUMNS  */
#line 4022 "parser.y"
  {
	cb_emit_accept_line_or_col (yyvsp[-2], 1);
  }
#line 8501 "parser.c"
    break;

  case 681: /* accept_body: identifier FROM DATE  */
#line 4026 "parser.y"
  {
	cb_emit_accept_date (yyvsp[-2]);
  }
#line 8509 "parser.c"
    break;

  case 682: /* accept_body: identifier FROM DATE YYYYMMDD  */
#line 4030 "parser.y"
  {
	cb_emit_accept_date_yyyymmdd (yyvsp[-3]);
  }
#line 8517 "parser.c"
    break;

  case 683: /* accept_body: identifier FROM DAY  */
#line 4034 "parser.y"
  {
	cb_emit_accept_day (yyvsp[-2]);
  }
#line 8525 "parser.c"
    break;

  case 684: /* accept_body: identifier FROM DAY YYYYDDD  */
#line 4038 "parser.y"
  {
	cb_emit_accept_day_yyyyddd (yyvsp[-3]);
  }
#line 8533 "parser.c"
    break;

  case 685: /* accept_body: identifier FROM "DAY-OF-WEEK"  */
#line 4042 "parser.y"
  {
	cb_emit_accept_day_of_week (yyvsp[-2]);
  }
#line 8541 "parser.c"
    break;

  case 686: /* accept_body: identifier FROM TIME  */
#line 4046 "parser.y"
  {
	cb_emit_accept_time (yyvsp[-2]);
  }
#line 8549 "parser.c"
    break;

  case 687: /* accept_body: identifier FROM "COMMAND-LINE"  */
#line 4050 "parser.y"
  {
	cb_emit_accept_command_line (yyvsp[-2]);
  }
#line 8557 "parser.c"
    break;

  case 688: /* accept_body: identifier FROM "ENVIRONMENT-VALUE" on_accp_exception  */
#line 4054 "parser.y"
  {
	cb_emit_accept_environment (yyvsp[-3]);
  }
#line 8565 "parser.c"
    break;

  case 689: /* accept_body: identifier FROM ENVIRONMENT simple_value on_accp_exception  */
#line 4058 "parser.y"
  { 
	cb_emit_get_environment (yyvsp[-1], yyvsp[-4]);
  }
#line 8573 "parser.c"
    break;

  case 690: /* accept_body: identifier FROM "ARGUMENT-NUMBER"  */
#line 4062 "parser.y"
  {
	cb_emit_accept_arg_number (yyvsp[-2]);
  }
#line 8581 "parser.c"
    break;

  case 691: /* accept_body: identifier FROM "ARGUMENT-VALUE" on_accp_exception  */
#line 4066 "parser.y"
  {
	cb_emit_accept_arg_value (yyvsp[-3]);
  }
#line 8589 "parser.c"
    break;

  case 692: /* accept_body: identifier FROM mnemonic_name  */
#line 4070 "parser.y"
  {
	cb_emit_accept_mnemonic (yyvsp[-2], yyvsp[0]);
  }
#line 8597 "parser.c"
    break;

  case 693: /* accept_body: identifier FROM "Identifier"  */
#line 4074 "parser.y"
  {
	cb_emit_accept_name (yyvsp[-2], yyvsp[0]);
  }
#line 8605 "parser.c"
    break;

  case 694: /* opt_at_line_column: %empty  */
#line 4080 "parser.y"
                                { yyval = NULL; }
#line 8611 "parser.c"
    break;

  case 695: /* opt_at_line_column: _at line_number column_number  */
#line 4081 "parser.y"
                                { yyval = cb_build_pair (yyvsp[-1], yyvsp[0]); }
#line 8617 "parser.c"
    break;

  case 696: /* opt_at_line_column: _at column_number line_number  */
#line 4082 "parser.y"
                                { yyval = cb_build_pair (yyvsp[0], yyvsp[-1]); }
#line 8623 "parser.c"
    break;

  case 697: /* opt_at_line_column: _at line_number  */
#line 4083 "parser.y"
                                { yyval = cb_build_pair (yyvsp[0], NULL); }
#line 8629 "parser.c"
    break;

  case 698: /* opt_at_line_column: _at column_number  */
#line 4084 "parser.y"
                                { yyval = cb_build_pair (NULL, yyvsp[0]); }
#line 8635 "parser.c"
    break;

  case 699: /* opt_at_line_column: AT simple_value  */
#line 4085 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8641 "parser.c"
    break;

  case 700: /* line_number: LINE _number id_or_lit  */
#line 4089 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8647 "parser.c"
    break;

  case 701: /* column_number: COLUMN _number id_or_lit  */
#line 4093 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8653 "parser.c"
    break;

  case 702: /* column_number: POSITION _number id_or_lit  */
#line 4094 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8659 "parser.c"
    break;

  case 707: /* accp_attr: BELL  */
#line 4107 "parser.y"
                { dispattrs |= COB_SCREEN_BELL; }
#line 8665 "parser.c"
    break;

  case 708: /* accp_attr: BLINK  */
#line 4108 "parser.y"
                { dispattrs |= COB_SCREEN_BLINK; }
#line 8671 "parser.c"
    break;

  case 709: /* accp_attr: HIGHLIGHT  */
#line 4109 "parser.y"
                { dispattrs |= COB_SCREEN_HIGHLIGHT; }
#line 8677 "parser.c"
    break;

  case 710: /* accp_attr: LOWLIGHT  */
#line 4110 "parser.y"
                { dispattrs |= COB_SCREEN_LOWLIGHT; }
#line 8683 "parser.c"
    break;

  case 711: /* accp_attr: "REVERSE-VIDEO"  */
#line 4111 "parser.y"
                { dispattrs |= COB_SCREEN_REVERSE; }
#line 8689 "parser.c"
    break;

  case 712: /* accp_attr: UNDERLINE  */
#line 4112 "parser.y"
                { dispattrs |= COB_SCREEN_UNDERLINE; }
#line 8695 "parser.c"
    break;

  case 713: /* accp_attr: OVERLINE  */
#line 4113 "parser.y"
                { dispattrs |= COB_SCREEN_OVERLINE; }
#line 8701 "parser.c"
    break;

  case 714: /* accp_attr: "FOREGROUND-COLOR" _is num_id_or_lit  */
#line 4115 "parser.y"
  {
	fgc = yyvsp[0];
  }
#line 8709 "parser.c"
    break;

  case 715: /* accp_attr: "BACKGROUND-COLOR" _is num_id_or_lit  */
#line 4119 "parser.y"
  {
	bgc = yyvsp[0];
  }
#line 8717 "parser.c"
    break;

  case 716: /* accp_attr: SCROLL UP _opt_scroll_lines  */
#line 4123 "parser.y"
  {
	scroll = yyvsp[0];
  }
#line 8725 "parser.c"
    break;

  case 717: /* accp_attr: SCROLL DOWN _opt_scroll_lines  */
#line 4127 "parser.y"
  {
	dispattrs |= COB_SCREEN_SCROLL_DOWN;
	scroll = yyvsp[0];
  }
#line 8734 "parser.c"
    break;

  case 718: /* accp_attr: AUTO  */
#line 4131 "parser.y"
                { dispattrs |= COB_SCREEN_AUTO; }
#line 8740 "parser.c"
    break;

  case 719: /* accp_attr: FULL  */
#line 4132 "parser.y"
                { dispattrs |= COB_SCREEN_FULL; }
#line 8746 "parser.c"
    break;

  case 720: /* accp_attr: REQUIRED  */
#line 4133 "parser.y"
                { dispattrs |= COB_SCREEN_REQUIRED; }
#line 8752 "parser.c"
    break;

  case 721: /* accp_attr: SECURE  */
#line 4134 "parser.y"
                { dispattrs |= COB_SCREEN_SECURE; }
#line 8758 "parser.c"
    break;

  case 722: /* accp_attr: UPDATE  */
#line 4135 "parser.y"
                { dispattrs |= COB_SCREEN_UPDATE; }
#line 8764 "parser.c"
    break;

  case 723: /* accp_attr: PROMPT  */
#line 4136 "parser.y"
                { dispattrs |= COB_SCREEN_PROMPT; }
#line 8770 "parser.c"
    break;

  case 724: /* end_accept: %empty  */
#line 4140 "parser.y"
                                { terminator_warning (TERM_ACCEPT); }
#line 8776 "parser.c"
    break;

  case 725: /* end_accept: "END-ACCEPT"  */
#line 4141 "parser.y"
                                { terminator_clear (TERM_ACCEPT); }
#line 8782 "parser.c"
    break;

  case 726: /* $@37: %empty  */
#line 4150 "parser.y"
                                { BEGIN_STATEMENT ("ADD", TERM_ADD); }
#line 8788 "parser.c"
    break;

  case 728: /* add_body: x_list TO arithmetic_x_list on_size_error  */
#line 4157 "parser.y"
  {
	cb_emit_arithmetic (yyvsp[-1], '+', cb_build_binary_list (yyvsp[-3], '+'));
  }
#line 8796 "parser.c"
    break;

  case 729: /* add_body: x_list add_to GIVING arithmetic_x_list on_size_error  */
#line 4161 "parser.y"
  {
	cb_emit_arithmetic (yyvsp[-1], 0, cb_build_binary_list (yyvsp[-4], '+'));
  }
#line 8804 "parser.c"
    break;

  case 730: /* add_body: CORRESPONDING identifier TO identifier flag_rounded on_size_error  */
#line 4165 "parser.y"
  {
	cb_emit_corresponding (cb_build_add, yyvsp[-2], yyvsp[-4], yyvsp[-1]);
  }
#line 8812 "parser.c"
    break;

  case 732: /* add_to: TO x  */
#line 4171 "parser.y"
                                { cb_list_add (yyvsp[-2], yyvsp[0]); }
#line 8818 "parser.c"
    break;

  case 733: /* end_add: %empty  */
#line 4175 "parser.y"
                                { terminator_warning (TERM_ADD); }
#line 8824 "parser.c"
    break;

  case 734: /* end_add: "END-ADD"  */
#line 4176 "parser.y"
                                { terminator_clear (TERM_ADD); }
#line 8830 "parser.c"
    break;

  case 735: /* $@38: %empty  */
#line 4185 "parser.y"
                                { BEGIN_STATEMENT ("ALLOCATE", 0); }
#line 8836 "parser.c"
    break;

  case 737: /* allocate_body: "Identifier" flag_initialized allocate_returning  */
#line 4191 "parser.y"
  {
	cb_emit_allocate (yyvsp[-2], yyvsp[0], NULL, yyvsp[-1]);
  }
#line 8844 "parser.c"
    break;

  case 738: /* allocate_body: expr CHARACTERS flag_initialized RETURNING target_x  */
#line 4195 "parser.y"
  {
	cb_emit_allocate (NULL, yyvsp[0], yyvsp[-4], yyvsp[-2]);
  }
#line 8852 "parser.c"
    break;

  case 739: /* allocate_returning: %empty  */
#line 4201 "parser.y"
                                { yyval = NULL; }
#line 8858 "parser.c"
    break;

  case 740: /* allocate_returning: RETURNING target_x  */
#line 4202 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8864 "parser.c"
    break;

  case 741: /* $@39: %empty  */
#line 4211 "parser.y"
                                { BEGIN_STATEMENT ("ALTER", 0); }
#line 8870 "parser.c"
    break;

  case 745: /* alter_option: procedure_name TO _proceed_to procedure_name  */
#line 4222 "parser.y"
  {
	cb_emit_alter (yyvsp[-3], yyvsp[0]);
  }
#line 8878 "parser.c"
    break;

  case 748: /* $@40: %empty  */
#line 4235 "parser.y"
                                { BEGIN_STATEMENT ("CALL", TERM_CALL); }
#line 8884 "parser.c"
    break;

  case 749: /* call_statement: CALL $@40 id_or_lit_or_func call_using call_returning call_on_exception call_not_on_exception end_call  */
#line 4239 "parser.y"
  {
	cb_emit_call (yyvsp[-5], yyvsp[-4], yyvsp[-3], yyvsp[-2], yyvsp[-1]);
  }
#line 8892 "parser.c"
    break;

  case 750: /* call_using: %empty  */
#line 4245 "parser.y"
                                { yyval = NULL; }
#line 8898 "parser.c"
    break;

  case 751: /* $@41: %empty  */
#line 4247 "parser.y"
  {
	call_mode = CB_CALL_BY_REFERENCE;
	size_mode = CB_SIZE_4;
  }
#line 8907 "parser.c"
    break;

  case 752: /* call_using: USING $@41 call_param_list  */
#line 4251 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8913 "parser.c"
    break;

  case 753: /* call_param_list: call_param  */
#line 4255 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8919 "parser.c"
    break;

  case 754: /* call_param_list: call_param_list call_param  */
#line 4257 "parser.y"
                                { yyval = cb_list_append (yyvsp[-1], yyvsp[0]); }
#line 8925 "parser.c"
    break;

  case 755: /* call_param: call_type OMITTED  */
#line 4262 "parser.y"
  {
	if (call_mode != CB_CALL_BY_REFERENCE) {
		cb_error_id (CB_DIAG_INVALID_PARAMETER_MODE, _("OMITTED only allowed with BY REFERENCE"));
	}
	yyval = cb_build_pair (cb_int (call_mode), cb_null);
  }
#line 8936 "parser.c"
    break;

  case 756: /* call_param: call_type size_optional x  */
#line 4269 "parser.y"
  {
	yyval = cb_build_pair (cb_int (call_mode), yyvsp[0]);
	CB_SIZES (yyval) = size_mode;
  }
#line 8945 "parser.c"
    break;

  case 758: /* call_type: _by REFERENCE  */
#line 4278 "parser.y"
  {
	call_mode = CB_CALL_BY_REFERENCE;
  }
#line 8953 "parser.c"
    break;

  case 759: /* call_type: _by CONTENT  */
#line 4282 "parser.y"
  {
	if (current_program->flag_chained) {
		cb_error_id (CB_DIAG_INVALID_PARAMETER_MODE, _("BY CONTENT not allowed in CHAINED program"));
	} else {
		call_mode = CB_CALL_BY_CONTENT;
	}
  }
#line 8965 "parser.c"
    break;

  case 760: /* call_type: _by VALUE  */
#line 4290 "parser.y"
  {
	if (current_program->flag_chained) {
		cb_error_id (CB_DIAG_INVALID_PARAMETER_MODE, _("BY VALUE not allowed in CHAINED program"));
	} else {
		call_mode = CB_CALL_BY_VALUE;
	}
  }
#line 8977 "parser.c"
    break;

  case 761: /* call_returning: %empty  */
#line 4300 "parser.y"
                                { yyval = NULL; }
#line 8983 "parser.c"
    break;

  case 762: /* call_returning: RETURNING identifier  */
#line 4301 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8989 "parser.c"
    break;

  case 763: /* call_returning: GIVING identifier  */
#line 4302 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8995 "parser.c"
    break;

  case 764: /* call_on_exception: %empty  */
#line 4307 "parser.y"
  {
	yyval = NULL;
  }
#line 9003 "parser.c"
    break;

  case 765: /* $@42: %empty  */
#line 4311 "parser.y"
  {
	check_unreached = 0;
  }
#line 9011 "parser.c"
    break;

  case 766: /* call_on_exception: exception_or_overflow $@42 statement_list  */
#line 4315 "parser.y"
  {
	yyval = yyvsp[0];
  }
#line 9019 "parser.c"
    break;

  case 767: /* call_not_on_exception: %empty  */
#line 4322 "parser.y"
  {
	yyval = NULL;
  }
#line 9027 "parser.c"
    break;

  case 768: /* $@43: %empty  */
#line 4326 "parser.y"
  {
	check_unreached = 0;
  }
#line 9035 "parser.c"
    break;

  case 769: /* call_not_on_exception: not_exception_or_overflow $@43 statement_list  */
#line 4330 "parser.y"
  {
	yyval = yyvsp[0];
  }
#line 9043 "parser.c"
    break;

  case 770: /* end_call: %empty  */
#line 4336 "parser.y"
                                { terminator_warning (TERM_CALL); }
#line 9049 "parser.c"
    break;

  case 771: /* end_call: "END-CALL"  */
#line 4337 "parser.y"
                                { terminator_clear (TERM_CALL); }
#line 9055 "parser.c"
    break;

  case 772: /* $@44: %empty  */
#line 4346 "parser.y"
                                { BEGIN_STATEMENT ("CANCEL", 0); }
#line 9061 "parser.c"
    break;

  case 775: /* cancel_list: cancel_list id_or_lit  */
#line 4352 "parser.y"
  {
	cb_emit_cancel (yyvsp[0]);
  }
#line 9069 "parser.c"
    break;

  case 776: /* cancel_list: ALL  */
#line 4356 "parser.y"
  {
	cb_emit_cancel_all ();
  }
#line 9077 "parser.c"
    break;

  case 777: /* $@45: %empty  */
#line 4367 "parser.y"
                                { BEGIN_STATEMENT ("CLOSE", 0); }
#line 9083 "parser.c"
    break;

  case 780: /* close_list: close_list file_name close_option  */
#line 4374 "parser.y"
  {
	BEGIN_IMPLICIT_STATEMENT (yyvsp[-1]);
	if (yyvsp[-1] != cb_error_node) {
		cb_emit_close (yyvsp[-1], yyvsp[0]);
	}
  }
#line 9094 "parser.c"
    break;

  case 781: /* close_option: %empty  */
#line 4383 "parser.y"
                                { yyval = cb_int_flag (COB_CLOSE_NORMAL, CB_INT_FLAG_CLOSE); }
#line 9100 "parser.c"
    break;

  case 782: /* close_option: reel_or_unit  */
#line 4384 "parser.y"
                                { yyval = cb_int_flag (COB_CLOSE_UNIT, CB_INT_FLAG_CLOSE); }
#line 9106 "parser.c"
    break;

  case 783: /* close_option: reel_or_unit _for REMOVAL  */
#line 4385 "parser.y"
                                { yyval = cb_int_flag (COB_CLOSE_UNIT_REMOVAL, CB_INT_FLAG_CLOSE); }
#line 9112 "parser.c"
    break;

  case 784: /* close_option: _with NO REWIND  */
#line 4386 "parser.y"
                                { yyval = cb_int_flag (COB_CLOSE_NO_REWIND, CB_INT_FLAG_CLOSE); }
#line 9118 "parser.c"
    break;

  case 785: /* close_option: _with LOCK  */
#line 4387 "parser.y"
                                { yyval = cb_int_flag (COB_CLOSE_LOCK, CB_INT_FLAG_CLOSE); }
#line 9124 "parser.c"
    break;

  case 788: /* $@46: %empty  */
#line 4398 "parser.y"
                                { BEGIN_STATEMENT ("COMPUTE", TERM_COMPUTE); }
#line 9130 "parser.c"
    break;

  case 790: /* compute_body: arithmetic_x_list comp_equal expr on_size_error  */
#line 4405 "parser.y"
  {
	cb_emit_arithmetic (yyvsp[-3], 0, yyvsp[-1]);
  }
#line 9138 "parser.c"
    break;

  case 791: /* end_compute: %empty  */
#line 4411 "parser.y"
                                { terminator_warning (TERM_COMPUTE); }
#line 9144 "parser.c"
    break;

  case 792: /* end_compute: "END-COMPUTE"  */
#line 4412 "parser.y"
                                { terminator_clear (TERM_COMPUTE); }
#line 9150 "parser.c"
    break;

  case 795: /* commit_statement: COMMIT  */
#line 4423 "parser.y"
  {
	BEGIN_STATEMENT ("COMMIT", 0);
	cb_emit_commit ();
  }
#line 9159 "parser.c"
    break;

  case 796: /* continue_statement: CONTINUE  */
#line 4436 "parser.y"
  {
	BEGIN_STATEMENT ("CONTINUE", 0);
	cb_emit_continue ();
  }
#line 9168 "parser.c"
    break;

  case 797: /* $@47: %empty  */
#line 4448 "parser.y"
                                { BEGIN_STATEMENT ("DELETE", TERM_DELETE); }
#line 9174 "parser.c"
    break;

  case 798: /* delete_statement: DELETE $@47 file_name _record opt_invalid_key end_delete  */
#line 4451 "parser.y"
  {
	if (yyvsp[-3] != cb_error_node) {
		cb_emit_delete (yyvsp[-3]);
	}
  }
#line 9184 "parser.c"
    break;

  case 799: /* end_delete: %empty  */
#line 4459 "parser.y"
                                { terminator_warning (TERM_DELETE); }
#line 9190 "parser.c"
    break;

  case 800: /* end_delete: "END-DELETE"  */
#line 4460 "parser.y"
                                { terminator_clear (TERM_DELETE); }
#line 9196 "parser.c"
    break;

  case 801: /* $@48: %empty  */
#line 4469 "parser.y"
                                  { BEGIN_STATEMENT ("DELETE-FILE", 0); }
#line 9202 "parser.c"
    break;

  case 802: /* delete_file_statement: DELETE $@48 "FILE" file_name_list  */
#line 4471 "parser.y"
  {
	cb_tree l;
	for (l = yyvsp[0]; l; l = CB_CHAIN (l)) {
		if (CB_VALUE (l) != cb_error_node) {
			BEGIN_IMPLICIT_STATEMENT (l);
			cb_emit_delete_file (CB_VALUE (l));
		}
	}
  }
#line 9216 "parser.c"
    break;

  case 803: /* $@49: %empty  */
#line 4489 "parser.y"
  {
	BEGIN_STATEMENT ("DISPLAY", TERM_DISPLAY);
	dispattrs = 0;
	fgc = NULL;
	bgc = NULL;
	scroll = NULL;
  }
#line 9228 "parser.c"
    break;

  case 805: /* display_body: id_or_lit "UPON ENVIRONMENT-NAME" on_disp_exception  */
#line 4502 "parser.y"
  {
	cb_emit_env_name (yyvsp[-2]);
  }
#line 9236 "parser.c"
    break;

  case 806: /* display_body: id_or_lit "UPON ENVIRONMENT-VALUE" on_disp_exception  */
#line 4506 "parser.y"
  {
	cb_emit_env_value (yyvsp[-2]);
  }
#line 9244 "parser.c"
    break;

  case 807: /* display_body: id_or_lit "UPON ARGUMENT-NUMBER" on_disp_exception  */
#line 4510 "parser.y"
  {
	cb_emit_arg_number (yyvsp[-2]);
  }
#line 9252 "parser.c"
    break;

  case 808: /* display_body: id_or_lit "UPON COMMAND-LINE" on_disp_exception  */
#line 4514 "parser.y"
  {
	cb_emit_command_line (yyvsp[-2]);
  }
#line 9260 "parser.c"
    break;

  case 809: /* display_body: x_list opt_at_line_column with_clause on_disp_exception  */
#line 4518 "parser.y"
  {
	cb_emit_display (yyvsp[-3], cb_int0, yyvsp[-1], yyvsp[-2], fgc, bgc, scroll, dispattrs);
  }
#line 9268 "parser.c"
    break;

  case 810: /* display_body: x_list opt_at_line_column UPON mnemonic_name with_clause on_disp_exception  */
#line 4522 "parser.y"
  {
	cb_emit_display_mnemonic (yyvsp[-5], yyvsp[-2], yyvsp[-1], yyvsp[-4], fgc, bgc, scroll, dispattrs);
  }
#line 9276 "parser.c"
    break;

  case 811: /* display_body: x_list opt_at_line_column UPON "Identifier" with_clause on_disp_exception  */
#line 4526 "parser.y"
  {
	cb_tree word = cb_build_display_upon_direct (yyvsp[-2]);
	cb_emit_display (yyvsp[-5], word, yyvsp[-1], yyvsp[-4], fgc, bgc, scroll, dispattrs);
  }
#line 9285 "parser.c"
    break;

  case 812: /* display_body: x_list opt_at_line_column UPON PRINTER with_clause on_disp_exception  */
#line 4531 "parser.y"
  {
	cb_emit_display (yyvsp[-5], cb_int0, yyvsp[-1], yyvsp[-4], fgc, bgc, scroll, dispattrs);
  }
#line 9293 "parser.c"
    break;

  case 813: /* display_body: x_list opt_at_line_column UPON CRT with_clause on_disp_exception  */
#line 4535 "parser.y"
  {
	cb_emit_display (yyvsp[-5], cb_int0, yyvsp[-1], yyvsp[-4], fgc, bgc, scroll, dispattrs);
  }
#line 9301 "parser.c"
    break;

  case 814: /* with_clause: %empty  */
#line 4541 "parser.y"
                                { yyval = cb_int1; }
#line 9307 "parser.c"
    break;

  case 815: /* with_clause: _with "NO ADVANCING"  */
#line 4542 "parser.y"
                                { yyval = cb_int0; }
#line 9313 "parser.c"
    break;

  case 816: /* with_clause: WITH disp_attrs  */
#line 4543 "parser.y"
                                { yyval = cb_int1; }
#line 9319 "parser.c"
    break;

  case 819: /* disp_attr: BELL  */
#line 4553 "parser.y"
                { dispattrs |= COB_SCREEN_BELL; }
#line 9325 "parser.c"
    break;

  case 820: /* disp_attr: BLINK  */
#line 4554 "parser.y"
                { dispattrs |= COB_SCREEN_BLINK; }
#line 9331 "parser.c"
    break;

  case 821: /* disp_attr: ERASE EOL  */
#line 4555 "parser.y"
                { dispattrs |= COB_SCREEN_ERASE_EOL; }
#line 9337 "parser.c"
    break;

  case 822: /* disp_attr: ERASE EOS  */
#line 4556 "parser.y"
                { dispattrs |= COB_SCREEN_ERASE_EOS; }
#line 9343 "parser.c"
    break;

  case 823: /* disp_attr: HIGHLIGHT  */
#line 4557 "parser.y"
                { dispattrs |= COB_SCREEN_HIGHLIGHT; }
#line 9349 "parser.c"
    break;

  case 824: /* disp_attr: LOWLIGHT  */
#line 4558 "parser.y"
                { dispattrs |= COB_SCREEN_LOWLIGHT; }
#line 9355 "parser.c"
    break;

  case 825: /* disp_attr: "REVERSE-VIDEO"  */
#line 4559 "parser.y"
                { dispattrs |= COB_SCREEN_REVERSE; }
#line 9361 "parser.c"
    break;

  case 826: /* disp_attr: UNDERLINE  */
#line 4560 "parser.y"
                { dispattrs |= COB_SCREEN_UNDERLINE; }
#line 9367 "parser.c"
    break;

  case 827: /* disp_attr: OVERLINE  */
#line 4561 "parser.y"
                { dispattrs |= COB_SCREEN_OVERLINE; }
#line 9373 "parser.c"
    break;

  case 828: /* disp_attr: "FOREGROUND-COLOR" _is num_id_or_lit  */
#line 4563 "parser.y"
  {
	fgc = yyvsp[0];
  }
#line 9381 "parser.c"
    break;

  case 829: /* disp_attr: "BACKGROUND-COLOR" _is num_id_or_lit  */
#line 4567 "parser.y"
  {
	bgc = yyvsp[0];
  }
#line 9389 "parser.c"
    break;

  case 830: /* disp_attr: SCROLL UP _opt_scroll_lines  */
#line 4571 "parser.y"
  {
	scroll = yyvsp[0];
  }
#line 9397 "parser.c"
    break;

  case 831: /* disp_attr: SCROLL DOWN _opt_scroll_lines  */
#line 4575 "parser.y"
  {
	dispattrs |= COB_SCREEN_SCROLL_DOWN;
	scroll = yyvsp[0];
  }
#line 9406 "parser.c"
    break;

  case 832: /* disp_attr: "BLANK-LINE"  */
#line 4579 "parser.y"
                { dispattrs |= COB_SCREEN_BLANK_LINE; }
#line 9412 "parser.c"
    break;

  case 833: /* disp_attr: "BLANK-SCREEN"  */
#line 4580 "parser.y"
                { dispattrs |= COB_SCREEN_BLANK_SCREEN; }
#line 9418 "parser.c"
    break;

  case 834: /* end_display: %empty  */
#line 4584 "parser.y"
                                { terminator_warning (TERM_DISPLAY); }
#line 9424 "parser.c"
    break;

  case 835: /* end_display: "END-DISPLAY"  */
#line 4585 "parser.y"
                                { terminator_clear (TERM_DISPLAY); }
#line 9430 "parser.c"
    break;

  case 836: /* $@50: %empty  */
#line 4594 "parser.y"
                                { BEGIN_STATEMENT ("DIVIDE", TERM_DIVIDE); }
#line 9436 "parser.c"
    break;

  case 838: /* divide_body: x INTO arithmetic_x_list on_size_error  */
#line 4601 "parser.y"
  {
	cb_emit_arithmetic (yyvsp[-1], '/', yyvsp[-3]);
  }
#line 9444 "parser.c"
    break;

  case 839: /* divide_body: x INTO x GIVING arithmetic_x_list on_size_error  */
#line 4605 "parser.y"
  {
	cb_emit_arithmetic (yyvsp[-1], 0, cb_build_binary_op (yyvsp[-3], '/', yyvsp[-5]));
  }
#line 9452 "parser.c"
    break;

  case 840: /* divide_body: x BY x GIVING arithmetic_x_list on_size_error  */
#line 4609 "parser.y"
  {
	cb_emit_arithmetic (yyvsp[-1], 0, cb_build_binary_op (yyvsp[-5], '/', yyvsp[-3]));
  }
#line 9460 "parser.c"
    break;

  case 841: /* divide_body: x INTO x GIVING arithmetic_x REMAINDER arithmetic_x on_size_error  */
#line 4613 "parser.y"
  {
	cb_emit_divide (yyvsp[-5], yyvsp[-7], yyvsp[-3], yyvsp[-1]);
  }
#line 9468 "parser.c"
    break;

  case 842: /* divide_body: x BY x GIVING arithmetic_x REMAINDER arithmetic_x on_size_error  */
#line 4617 "parser.y"
  {
	cb_emit_divide (yyvsp[-7], yyvsp[-5], yyvsp[-3], yyvsp[-1]);
  }
#line 9476 "parser.c"
    break;

  case 843: /* end_divide: %empty  */
#line 4623 "parser.y"
                                { terminator_warning (TERM_DIVIDE); }
#line 9482 "parser.c"
    break;

  case 844: /* end_divide: "END-DIVIDE"  */
#line 4624 "parser.y"
                                { terminator_clear (TERM_DIVIDE); }
#line 9488 "parser.c"
    break;

  case 845: /* $@51: %empty  */
#line 4633 "parser.y"
                                { BEGIN_STATEMENT ("ENTRY", 0); }
#line 9494 "parser.c"
    break;

  case 846: /* entry_statement: ENTRY $@51 "Literal" call_using  */
#line 4635 "parser.y"
  {
	if (current_program->nested_level) {
		cb_error_id (CB_DIAG_NESTED_PROGRAM_RESTRICTION, _("ENTRY is invalid in nested program"));
	} else if (cb_verify (cb_entry_statement, "ENTRY")) {
		if (cobc_check_valid_name ((char *)(CB_LITERAL (yyvsp[-1])->data))) {
			cb_error_id (CB_DIAG_INVALID_ENTRY, _("ENTRY '%s' invalid"), (char *)(CB_LITERAL (yyvsp[-1])->data));
		}
		emit_entry ((char *)(CB_LITERAL (yyvsp[-1])->data), 1, yyvsp[0]);
	}
	check_unreached = 0;
  }
#line 9510 "parser.c"
    break;

  case 847: /* $@52: %empty  */
#line 4655 "parser.y"
  {
	BEGIN_STATEMENT ("EVALUATE", TERM_EVALUATE);
	eval_level++;
	for (eval_inc = 0; eval_inc < 64; eval_inc++) {
		eval_check[eval_level][eval_inc] = 0;
	}
	eval_inc = 0;
	eval_inc2 = 0;
  }
#line 9524 "parser.c"
    break;

  case 848: /* evaluate_statement: EVALUATE $@52 evaluate_subject_list evaluate_condition_list end_evaluate  */
#line 4666 "parser.y"
  {
	cb_emit_evaluate (yyvsp[-2], yyvsp[-1]);
	eval_level--;
  }
#line 9533 "parser.c"
    break;

  case 849: /* evaluate_subject_list: evaluate_subject  */
#line 4673 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 9539 "parser.c"
    break;

  case 850: /* evaluate_subject_list: evaluate_subject_list _also evaluate_subject  */
#line 4676 "parser.y"
  {
 	if (!cb_allow_missing_also_clause_in_evaluate && yyvsp[-1] != cb_int1) {
 		cb_error_id  (CB_DIAG_INVALID_EXPRESSION, _("Invalid expression"));
 	}
 	yyval = cb_list_add (yyvsp[-2], yyvsp[0]);
  }
#line 9550 "parser.c"
    break;

  case 851: /* evaluate_subject: expr  */
#line 4686 "parser.y"
  {
	yyval = yyvsp[0];
	if (CB_REFERENCE_P (yyvsp[0])) {
		eval_check[eval_level][eval_inc++] = 0;
	} else {
		eval_check[eval_level][eval_inc++] = 1;
	}
  }
#line 9563 "parser.c"
    break;

  case 852: /* evaluate_subject: "TRUE"  */
#line 4695 "parser.y"
  {
	yyval = cb_true;
	eval_check[eval_level][eval_inc++] = 2;
  }
#line 9572 "parser.c"
    break;

  case 853: /* evaluate_subject: "FALSE"  */
#line 4700 "parser.y"
  {
	yyval = cb_false;
	eval_check[eval_level][eval_inc++] = 3;
  }
#line 9581 "parser.c"
    break;

  case 854: /* evaluate_condition_list: evaluate_case_list evaluate_other  */
#line 4708 "parser.y"
  {
	yyval = yyvsp[-1];
	if (yyvsp[0]) {
		if (cb_allow_empty_imperative_statement) {
			/*
			 * some compiler implementation allow empty
			 * imperative statements in WHEN phrases, and
			 * treats WHEN OTHER phrase following that
			 * asif the rest part of when_list belonging
			 * to that.
			 */
			cb_tree l, case_item;
			l = yyval;
			while (CB_CHAIN (l)) {
				l = CB_CHAIN (l);
			}
			case_item = CB_VALUE (l);
			if (!CB_VALUE (case_item)) {
				 /* warning: duplecates ptr. here */
				CB_VALUE (case_item) = CB_VALUE (yyvsp[0]);
			}
		}
		yyval = cb_list_add (yyval, yyvsp[0]);
	}
  }
#line 9611 "parser.c"
    break;

  case 855: /* evaluate_case_list: evaluate_case  */
#line 4736 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 9617 "parser.c"
    break;

  case 856: /* evaluate_case_list: evaluate_case_list evaluate_case  */
#line 4738 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 9623 "parser.c"
    break;

  case 857: /* $@53: %empty  */
#line 4743 "parser.y"
  {
	check_unreached = 0;
  }
#line 9631 "parser.c"
    break;

  case 858: /* evaluate_case: evaluate_when_list $@53 statement_list  */
#line 4747 "parser.y"
  {
	if (!cb_allow_empty_imperative_statement && yyvsp[0] == NULL) {
		cb_error_id (CB_DIAG_SYNTAX_ERROR, _("syntax error"));
	}
	yyval = cb_cons (yyvsp[0], yyvsp[-2]);
	eval_inc2 = 0;
  }
#line 9643 "parser.c"
    break;

  case 859: /* evaluate_other: %empty  */
#line 4758 "parser.y"
  {
	yyval = NULL;
  }
#line 9651 "parser.c"
    break;

  case 860: /* $@54: %empty  */
#line 4762 "parser.y"
  {
	check_unreached = 0;
  }
#line 9659 "parser.c"
    break;

  case 861: /* evaluate_other: "WHEN OTHER" $@54 statement_list  */
#line 4766 "parser.y"
  {
	if (!cb_allow_empty_imperative_statement && yyvsp[0] == NULL) {
		cb_error_id (CB_DIAG_SYNTAX_ERROR, _("syntax error"));
	}
	yyval = cb_cons (yyvsp[0], NULL);
	eval_inc2 = 0;
  }
#line 9671 "parser.c"
    break;

  case 862: /* evaluate_when_list: WHEN evaluate_object_list  */
#line 4776 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 9677 "parser.c"
    break;

  case 863: /* evaluate_when_list: evaluate_when_list WHEN evaluate_object_list  */
#line 4778 "parser.y"
                                { yyval = cb_list_add (yyvsp[-2], yyvsp[0]); }
#line 9683 "parser.c"
    break;

  case 864: /* evaluate_object_list: evaluate_object  */
#line 4782 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 9689 "parser.c"
    break;

  case 865: /* evaluate_object_list: evaluate_object_list _also evaluate_object  */
#line 4785 "parser.y"
  {
 	if (!cb_allow_missing_also_clause_in_evaluate && yyvsp[-1] != cb_int1) {
 		cb_error_id  (CB_DIAG_INVALID_EXPRESSION, _("Invalid expression"));
 	}
 	yyval = cb_list_add (yyvsp[-2], yyvsp[0]);
  }
#line 9700 "parser.c"
    break;

  case 866: /* evaluate_object: partial_expr opt_evaluate_thru_expr  */
#line 4795 "parser.y"
  {
	cb_tree not;
	cb_tree e1;
	cb_tree e2;

	not = cb_int0;
	e2 = yyvsp[0];
	/* in case the first token is NOT */
	if (CB_PURPOSE_INT (yyvsp[-1]) == '!') {
		if (eval_check[eval_level][eval_inc2] < 2) {
			not = cb_int1;
			yyvsp[-1] = CB_CHAIN (yyvsp[-1]);
		}
	}

	/* build expr now */
	e1 = cb_build_expr (yyvsp[-1]);

	if (e2 == NULL) {
		/* WHEN expr */
		eval_inc2++;
		yyval = cb_build_pair (not, cb_build_pair (e1, NULL));
	} else {
		/* WHEN expr THRU expr */
		yyval = cb_build_pair (not, cb_build_pair (e1, e2));
		eval_inc2++;
	}
  }
#line 9733 "parser.c"
    break;

  case 867: /* evaluate_object: ANY  */
#line 4823 "parser.y"
                                { yyval = cb_any; eval_inc2++; }
#line 9739 "parser.c"
    break;

  case 868: /* evaluate_object: "TRUE"  */
#line 4824 "parser.y"
                                { yyval = cb_true; eval_inc2++; }
#line 9745 "parser.c"
    break;

  case 869: /* evaluate_object: "FALSE"  */
#line 4825 "parser.y"
                                { yyval = cb_false; eval_inc2++; }
#line 9751 "parser.c"
    break;

  case 870: /* opt_evaluate_thru_expr: %empty  */
#line 4828 "parser.y"
                                { yyval = NULL; }
#line 9757 "parser.c"
    break;

  case 871: /* opt_evaluate_thru_expr: THRU expr  */
#line 4829 "parser.y"
                                { yyval = yyvsp[0]; }
#line 9763 "parser.c"
    break;

  case 872: /* end_evaluate: %empty  */
#line 4833 "parser.y"
                                { terminator_warning (TERM_EVALUATE); }
#line 9769 "parser.c"
    break;

  case 873: /* end_evaluate: "END-EVALUATE"  */
#line 4834 "parser.y"
                                { terminator_clear (TERM_EVALUATE); }
#line 9775 "parser.c"
    break;

  case 874: /* $@55: %empty  */
#line 4843 "parser.y"
                                { BEGIN_STATEMENT ("EXIT", 0); }
#line 9781 "parser.c"
    break;

  case 876: /* exit_body: %empty  */
#line 4848 "parser.y"
                                { /* nothing */ }
#line 9787 "parser.c"
    break;

  case 877: /* exit_body: PROGRAM  */
#line 4850 "parser.y"
  {
	if (in_declaratives && use_global_ind) {
		cb_error_id (CB_DIAG_INVALID_EXIT, _("EXIT PROGRAM is not allowed within a USE GLOBAL procedure"));
	}
	check_unreached = 1;
	cb_emit_exit (0);
  }
#line 9799 "parser.c"
    break;

  case 878: /* exit_body: PERFORM  */
#line 4858 "parser.y"
  {
	if (!perform_stack) {
		cb_error_id (CB_DIAG_INVALID_EXIT, _("EXIT PERFORM is only valid with inline PERFORM"));
	} else {
		cb_emit_java_break ();
	}
  }
#line 9811 "parser.c"
    break;

  case 879: /* exit_body: PERFORM CYCLE  */
#line 4866 "parser.y"
  {
	if (!perform_stack) {
		cb_error_id (CB_DIAG_INVALID_EXIT, _("EXIT PERFORM is only valid with inline PERFORM"));
	} else {
		cb_emit_java_continue ();
	}
  }
#line 9823 "parser.c"
    break;

  case 880: /* exit_body: SECTION  */
#line 4874 "parser.y"
  {
	cb_tree	plabel;
	char	name[64];

	if (!current_section) {
		cb_error_id (CB_DIAG_INVALID_EXIT, _("EXIT SECTION is only valid with an active SECTION"));
	} else {
		if (!current_section->exit_label) {
			sprintf (name, "EXIT SECTION %d", cb_id);
			plabel = cb_build_reference (name);
			current_section->exit_label = cb_build_label (plabel, current_section);
			current_section->exit_label_ref = plabel;
			CB_LABEL (current_section->exit_label)->need_begin = 1;
		}
		cb_emit_goto (cb_list_init (current_section->exit_label_ref), NULL);
	}
  }
#line 9845 "parser.c"
    break;

  case 881: /* exit_body: PARAGRAPH  */
#line 4892 "parser.y"
  {
	cb_tree	plabel;
	char	name[64];

	if (!current_paragraph) {
		cb_error_id (CB_DIAG_INVALID_EXIT, _("EXIT PARAGRAPH is only valid with an active PARAGRAPH"));
	} else {
		if (!current_paragraph->exit_label) {
			sprintf (name, "EXIT PARAGRAPH %d", cb_id);
			plabel = cb_build_reference (name);
			current_paragraph->exit_label = cb_build_label (plabel, current_section);
			current_paragraph->exit_label_ref = plabel;
			CB_LABEL (current_paragraph->exit_label)->need_begin = 1;
		}
		cb_emit_goto (cb_list_init (current_paragraph->exit_label_ref), NULL);
	}
  }
#line 9867 "parser.c"
    break;

  case 882: /* $@56: %empty  */
#line 4916 "parser.y"
                                { BEGIN_STATEMENT ("FREE", 0); }
#line 9873 "parser.c"
    break;

  case 883: /* free_statement: FREE $@56 target_x_list  */
#line 4918 "parser.y"
  {
	cb_emit_free (yyvsp[0]);
  }
#line 9881 "parser.c"
    break;

  case 884: /* $@57: %empty  */
#line 4929 "parser.y"
                                { BEGIN_STATEMENT ("GENERATE", 0); }
#line 9887 "parser.c"
    break;

  case 885: /* generate_statement: GENERATE $@57 identifier  */
#line 4931 "parser.y"
  {
	PENDING("GENERATE");
  }
#line 9895 "parser.c"
    break;

  case 886: /* $@58: %empty  */
#line 4942 "parser.y"
                                { BEGIN_STATEMENT ("GO TO", 0); }
#line 9901 "parser.c"
    break;

  case 887: /* goto_statement: GO _to $@58 procedure_name_list goto_depending  */
#line 4944 "parser.y"
  {
	cb_emit_goto (yyvsp[-1], yyvsp[0]);
  }
#line 9909 "parser.c"
    break;

  case 888: /* goto_depending: %empty  */
#line 4951 "parser.y"
  {
	check_unreached = 1;
	yyval = NULL;
  }
#line 9918 "parser.c"
    break;

  case 889: /* goto_depending: DEPENDING _on identifier  */
#line 4956 "parser.y"
  {
	check_unreached = 0;
	yyval = yyvsp[0];
  }
#line 9927 "parser.c"
    break;

  case 890: /* $@59: %empty  */
#line 4968 "parser.y"
                                { BEGIN_STATEMENT ("GOBACK", 0); }
#line 9933 "parser.c"
    break;

  case 891: /* goback_statement: GOBACK $@59  */
#line 4969 "parser.y"
  {
	check_unreached = 1;
	cb_emit_exit (1);
  }
#line 9942 "parser.c"
    break;

  case 892: /* $@60: %empty  */
#line 4981 "parser.y"
                                { BEGIN_STATEMENT ("IF", TERM_IF); }
#line 9948 "parser.c"
    break;

  case 893: /* $@61: %empty  */
#line 4983 "parser.y"
  {
	check_unreached = 0;
  }
#line 9956 "parser.c"
    break;

  case 894: /* if_statement: IF $@60 condition _then $@61 statement_list if_else_sentence end_if  */
#line 4988 "parser.y"
  {
	if (!cb_allow_empty_imperative_statement && yyvsp[-2] == NULL) {
		cb_error_id (CB_DIAG_SYNTAX_ERROR, _("syntax error"));
	}
	cb_emit_if (yyvsp[-5], yyvsp[-2], yyvsp[-1]);
  }
#line 9967 "parser.c"
    break;

  case 896: /* if_else_sentence: %empty  */
#line 4999 "parser.y"
  {
	yyval = NULL;
  }
#line 9975 "parser.c"
    break;

  case 897: /* $@62: %empty  */
#line 5003 "parser.y"
  {
	check_unreached = 0;
  }
#line 9983 "parser.c"
    break;

  case 898: /* if_else_sentence: ELSE $@62 statement_list  */
#line 5007 "parser.y"
  {
	if (!cb_allow_empty_imperative_statement && yyvsp[0] == NULL) {
		cb_error_id (CB_DIAG_SYNTAX_ERROR, _("syntax error"));
	}
	yyval = yyvsp[0];
  }
#line 9994 "parser.c"
    break;

  case 899: /* end_if: %empty  */
#line 5016 "parser.y"
                                { terminator_warning (TERM_IF); }
#line 10000 "parser.c"
    break;

  case 900: /* end_if: "END-IF"  */
#line 5017 "parser.y"
                                { terminator_clear (TERM_IF); }
#line 10006 "parser.c"
    break;

  case 901: /* $@63: %empty  */
#line 5026 "parser.y"
                                { BEGIN_STATEMENT ("INITIALIZE", 0); }
#line 10012 "parser.c"
    break;

  case 902: /* initialize_statement: INITIALIZE $@63 target_x_list initialize_filler initialize_value initialize_replacing initialize_default  */
#line 5028 "parser.y"
  {
	cb_emit_initialize (yyvsp[-4], yyvsp[-3], yyvsp[-2], yyvsp[-1], yyvsp[0]);
  }
#line 10020 "parser.c"
    break;

  case 903: /* initialize_filler: %empty  */
#line 5034 "parser.y"
                                { yyval = NULL; }
#line 10026 "parser.c"
    break;

  case 904: /* initialize_filler: _with FILLER  */
#line 5035 "parser.y"
                                { yyval = cb_true; }
#line 10032 "parser.c"
    break;

  case 905: /* initialize_value: %empty  */
#line 5039 "parser.y"
                                { yyval = NULL; }
#line 10038 "parser.c"
    break;

  case 906: /* initialize_value: ALL _to VALUE  */
#line 5040 "parser.y"
                                { yyval = cb_true; }
#line 10044 "parser.c"
    break;

  case 907: /* initialize_value: initialize_category _to VALUE  */
#line 5041 "parser.y"
                                { yyval = yyvsp[-2]; }
#line 10050 "parser.c"
    break;

  case 908: /* initialize_replacing: %empty  */
#line 5045 "parser.y"
                                { yyval = NULL; }
#line 10056 "parser.c"
    break;

  case 909: /* initialize_replacing: REPLACING initialize_replacing_list  */
#line 5047 "parser.y"
                                { yyval = yyvsp[0]; }
#line 10062 "parser.c"
    break;

  case 910: /* initialize_replacing_list: initialize_replacing_item  */
#line 5051 "parser.y"
                                { yyval = yyvsp[0]; }
#line 10068 "parser.c"
    break;

  case 911: /* initialize_replacing_list: initialize_replacing_list initialize_replacing_item  */
#line 5053 "parser.y"
                                { yyval = cb_list_append (yyvsp[-1], yyvsp[0]); }
#line 10074 "parser.c"
    break;

  case 912: /* initialize_replacing_item: initialize_category _data BY x  */
#line 5057 "parser.y"
                                 { yyval = cb_build_pair (yyvsp[-3], yyvsp[0]); }
#line 10080 "parser.c"
    break;

  case 913: /* initialize_category: ALPHABETIC  */
#line 5061 "parser.y"
                        { yyval = cb_int (CB_CATEGORY_ALPHABETIC); }
#line 10086 "parser.c"
    break;

  case 914: /* initialize_category: ALPHANUMERIC  */
#line 5062 "parser.y"
                        { yyval = cb_int (CB_CATEGORY_ALPHANUMERIC); }
#line 10092 "parser.c"
    break;

  case 915: /* initialize_category: NUMERIC  */
#line 5063 "parser.y"
                        { yyval = cb_int (CB_CATEGORY_NUMERIC); }
#line 10098 "parser.c"
    break;

  case 916: /* initialize_category: "ALPHANUMERIC-EDITED"  */
#line 5064 "parser.y"
                        { yyval = cb_int (CB_CATEGORY_ALPHANUMERIC_EDITED); }
#line 10104 "parser.c"
    break;

  case 917: /* initialize_category: "NUMERIC-EDITED"  */
#line 5065 "parser.y"
                        { yyval = cb_int (CB_CATEGORY_NUMERIC_EDITED); }
#line 10110 "parser.c"
    break;

  case 918: /* initialize_category: NATIONAL  */
#line 5066 "parser.y"
                        { yyval = cb_int (CB_CATEGORY_NATIONAL); }
#line 10116 "parser.c"
    break;

  case 919: /* initialize_category: "NATIONAL-EDITED"  */
#line 5067 "parser.y"
                        { yyval = cb_int (CB_CATEGORY_NATIONAL_EDITED); }
#line 10122 "parser.c"
    break;

  case 920: /* initialize_default: %empty  */
#line 5071 "parser.y"
                                { yyval = NULL; }
#line 10128 "parser.c"
    break;

  case 921: /* initialize_default: DEFAULT  */
#line 5072 "parser.y"
                                { yyval = cb_true; }
#line 10134 "parser.c"
    break;

  case 922: /* $@64: %empty  */
#line 5081 "parser.y"
                                { BEGIN_STATEMENT ("INITIATE", 0); }
#line 10140 "parser.c"
    break;

  case 923: /* initiate_statement: INITIATE $@64 identifier_list  */
#line 5083 "parser.y"
  {
	PENDING("INITIATE");
  }
#line 10148 "parser.c"
    break;

  case 924: /* $@65: %empty  */
#line 5094 "parser.y"
  {
	BEGIN_STATEMENT ("INSPECT", 0);
	sending_id = 0;
	inspect_keyword = 0;
  }
#line 10158 "parser.c"
    break;

  case 926: /* send_identifier: identifier  */
#line 5103 "parser.y"
                                { save_tree_1 = yyvsp[0]; sending_id = 0; }
#line 10164 "parser.c"
    break;

  case 927: /* send_identifier: literal  */
#line 5104 "parser.y"
                                { save_tree_1 = yyvsp[0]; sending_id = 1; }
#line 10170 "parser.c"
    break;

  case 928: /* send_identifier: function  */
#line 5105 "parser.y"
                                { save_tree_1 = yyvsp[0]; sending_id = 1; }
#line 10176 "parser.c"
    break;

  case 931: /* inspect_item: inspect_tallying  */
#line 5114 "parser.y"
                                { cb_emit_inspect (save_tree_1, yyvsp[0], cb_int0, 0); }
#line 10182 "parser.c"
    break;

  case 932: /* inspect_item: inspect_replacing  */
#line 5115 "parser.y"
                                { cb_emit_inspect (save_tree_1, yyvsp[0], cb_int1, 1); }
#line 10188 "parser.c"
    break;

  case 933: /* inspect_item: inspect_converting  */
#line 5116 "parser.y"
                                { cb_emit_inspect (save_tree_1, yyvsp[0], cb_int0, 2); }
#line 10194 "parser.c"
    break;

  case 934: /* $@66: %empty  */
#line 5122 "parser.y"
                                { cb_init_tarrying (); }
#line 10200 "parser.c"
    break;

  case 935: /* inspect_tallying: TALLYING $@66 tallying_list  */
#line 5123 "parser.y"
                                { yyval = yyvsp[0]; }
#line 10206 "parser.c"
    break;

  case 936: /* tallying_list: tallying_item  */
#line 5127 "parser.y"
                                { yyval = yyvsp[0]; }
#line 10212 "parser.c"
    break;

  case 937: /* tallying_list: tallying_list tallying_item  */
#line 5128 "parser.y"
                                { yyval = cb_list_append (yyvsp[-1], yyvsp[0]); }
#line 10218 "parser.c"
    break;

  case 938: /* tallying_item: simple_value FOR  */
#line 5132 "parser.y"
                                { yyval = cb_build_tarrying_data (yyvsp[-1]); }
#line 10224 "parser.c"
    break;

  case 939: /* tallying_item: CHARACTERS inspect_region  */
#line 5133 "parser.y"
                                { yyval = cb_build_tarrying_characters (yyvsp[0]); }
#line 10230 "parser.c"
    break;

  case 940: /* tallying_item: ALL  */
#line 5134 "parser.y"
                                { yyval = cb_build_tarrying_all (); }
#line 10236 "parser.c"
    break;

  case 941: /* tallying_item: LEADING  */
#line 5135 "parser.y"
                                { yyval = cb_build_tarrying_leading (); }
#line 10242 "parser.c"
    break;

  case 942: /* tallying_item: TRAILING  */
#line 5136 "parser.y"
                                { yyval = cb_build_tarrying_trailing (); }
#line 10248 "parser.c"
    break;

  case 943: /* tallying_item: simple_value inspect_region  */
#line 5137 "parser.y"
                                { yyval = cb_build_tarrying_value (yyvsp[-1], yyvsp[0]); }
#line 10254 "parser.c"
    break;

  case 944: /* inspect_replacing: REPLACING replacing_list  */
#line 5143 "parser.y"
                                { yyval = yyvsp[0]; inspect_keyword = 0; }
#line 10260 "parser.c"
    break;

  case 945: /* replacing_list: replacing_item  */
#line 5147 "parser.y"
                                { yyval = yyvsp[0]; }
#line 10266 "parser.c"
    break;

  case 946: /* replacing_list: replacing_list replacing_item  */
#line 5148 "parser.y"
                                { yyval = cb_list_append (yyvsp[-1], yyvsp[0]); }
#line 10272 "parser.c"
    break;

  case 947: /* replacing_item: CHARACTERS BY simple_value inspect_region  */
#line 5153 "parser.y"
  {
	yyval = cb_build_replacing_characters (yyvsp[-1], yyvsp[0], save_tree_1);
	inspect_keyword = 0;
  }
#line 10281 "parser.c"
    break;

  case 948: /* replacing_item: rep_keyword replacing_region  */
#line 5157 "parser.y"
                                        { yyval = yyvsp[0]; }
#line 10287 "parser.c"
    break;

  case 949: /* rep_keyword: %empty  */
#line 5161 "parser.y"
                                { /* Nothing */ }
#line 10293 "parser.c"
    break;

  case 950: /* rep_keyword: ALL  */
#line 5162 "parser.y"
                                { inspect_keyword = 1; }
#line 10299 "parser.c"
    break;

  case 951: /* rep_keyword: LEADING  */
#line 5163 "parser.y"
                                { inspect_keyword = 2; }
#line 10305 "parser.c"
    break;

  case 952: /* rep_keyword: FIRST  */
#line 5164 "parser.y"
                                { inspect_keyword = 3; }
#line 10311 "parser.c"
    break;

  case 953: /* rep_keyword: TRAILING  */
#line 5165 "parser.y"
                                { inspect_keyword = 4; }
#line 10317 "parser.c"
    break;

  case 954: /* replacing_region: simple_value BY simple_all_value inspect_region  */
#line 5170 "parser.y"
  {
	switch (inspect_keyword) {
		case 1:
			yyval = cb_build_replacing_all (yyvsp[-3], yyvsp[-1], yyvsp[0], save_tree_1);
			break;
		case 2:
			yyval = cb_build_replacing_leading (yyvsp[-3], yyvsp[-1], yyvsp[0]);
			break;
		case 3:
			yyval = cb_build_replacing_first (yyvsp[-3], yyvsp[-1], yyvsp[0]);
			break;
		case 4:
			yyval = cb_build_replacing_trailing (yyvsp[-3], yyvsp[-1], yyvsp[0]);
			break;
		default:
			cb_error_id (CB_DIAG_INSPECT_KEYWORD_MISSING, _("INSPECT missing a keyword"));
			yyval = cb_error_node;
			break;
	}
  }
#line 10342 "parser.c"
    break;

  case 955: /* inspect_converting: CONVERTING simple_value TO simple_all_value inspect_region  */
#line 5196 "parser.y"
  {
	if (cb_validate_inspect (save_tree_1, yyvsp[-3], yyvsp[-1]) < 0 ) {
		yyval = cb_error_node;
	} else {
		yyval = cb_build_converting (yyvsp[-3], yyvsp[-1], yyvsp[0]);
	}
  }
#line 10354 "parser.c"
    break;

  case 956: /* inspect_region: %empty  */
#line 5208 "parser.y"
                                { yyval = cb_build_inspect_region_start (); }
#line 10360 "parser.c"
    break;

  case 957: /* inspect_region: inspect_region before_or_after _initial x  */
#line 5210 "parser.y"
                                { yyval = cb_build_inspect_region (yyvsp[-3], yyvsp[-2], yyvsp[0]); }
#line 10366 "parser.c"
    break;

  case 960: /* $@67: %empty  */
#line 5221 "parser.y"
                                { BEGIN_STATEMENT ("MERGE", 0); }
#line 10372 "parser.c"
    break;

  case 962: /* $@68: %empty  */
#line 5231 "parser.y"
                                { BEGIN_STATEMENT ("MOVE", 0); }
#line 10378 "parser.c"
    break;

  case 964: /* move_body: x TO target_x_list  */
#line 5237 "parser.y"
  {
	cb_emit_move (yyvsp[-2], yyvsp[0]);
  }
#line 10386 "parser.c"
    break;

  case 965: /* move_body: CORRESPONDING x TO target_x_list  */
#line 5241 "parser.y"
  {
	cb_emit_move_corresponding (yyvsp[-2], yyvsp[0]);
  }
#line 10394 "parser.c"
    break;

  case 966: /* $@69: %empty  */
#line 5252 "parser.y"
                                { BEGIN_STATEMENT ("MULTIPLY", TERM_MULTIPLY); }
#line 10400 "parser.c"
    break;

  case 968: /* multiply_body: x BY arithmetic_x_list on_size_error  */
#line 5259 "parser.y"
  {
	cb_emit_arithmetic (yyvsp[-1], '*', yyvsp[-3]);
  }
#line 10408 "parser.c"
    break;

  case 969: /* multiply_body: x BY x GIVING arithmetic_x_list on_size_error  */
#line 5263 "parser.y"
  {
	cb_emit_arithmetic (yyvsp[-1], 0, cb_build_binary_op (yyvsp[-5], '*', yyvsp[-3]));
  }
#line 10416 "parser.c"
    break;

  case 970: /* end_multiply: %empty  */
#line 5269 "parser.y"
                                { terminator_warning (TERM_MULTIPLY); }
#line 10422 "parser.c"
    break;

  case 971: /* end_multiply: "END-MULTIPLY"  */
#line 5270 "parser.y"
                                { terminator_clear (TERM_MULTIPLY); }
#line 10428 "parser.c"
    break;

  case 972: /* $@70: %empty  */
#line 5279 "parser.y"
                                { BEGIN_STATEMENT ("OPEN", 0); }
#line 10434 "parser.c"
    break;

  case 975: /* open_list: open_list open_mode open_sharing file_name_list open_option  */
#line 5286 "parser.y"
  {
	cb_tree l;
	for (l = yyvsp[-1]; l; l = CB_CHAIN (l)) {
		if (CB_VALUE (l) != cb_error_node) {
			BEGIN_IMPLICIT_STATEMENT (l);
			cb_emit_open (CB_VALUE (l), yyvsp[-3], yyvsp[-2]);
		}
	}
  }
#line 10448 "parser.c"
    break;

  case 976: /* open_mode: INPUT  */
#line 5298 "parser.y"
                                { yyval = cb_int_flag (COB_OPEN_INPUT, CB_INT_FLAG_OPEN); }
#line 10454 "parser.c"
    break;

  case 977: /* open_mode: OUTPUT  */
#line 5299 "parser.y"
                                { yyval = cb_int_flag (COB_OPEN_OUTPUT, CB_INT_FLAG_OPEN); }
#line 10460 "parser.c"
    break;

  case 978: /* open_mode: "I-O"  */
#line 5300 "parser.y"
                                { yyval = cb_int_flag (COB_OPEN_I_O, CB_INT_FLAG_OPEN); }
#line 10466 "parser.c"
    break;

  case 979: /* open_mode: EXTEND  */
#line 5301 "parser.y"
                                { yyval = cb_int_flag (COB_OPEN_EXTEND, CB_INT_FLAG_OPEN); }
#line 10472 "parser.c"
    break;

  case 980: /* open_sharing: %empty  */
#line 5305 "parser.y"
                                { yyval = NULL; }
#line 10478 "parser.c"
    break;

  case 981: /* open_sharing: SHARING _with sharing_option  */
#line 5306 "parser.y"
                                { yyval = yyvsp[0]; }
#line 10484 "parser.c"
    break;

  case 982: /* open_option: %empty  */
#line 5310 "parser.y"
                                { yyval = NULL; }
#line 10490 "parser.c"
    break;

  case 983: /* open_option: _with NO REWIND  */
#line 5311 "parser.y"
                                { yyval = NULL; }
#line 10496 "parser.c"
    break;

  case 984: /* open_option: _with LOCK  */
#line 5312 "parser.y"
                                { PENDING ("OPEN ... WITH LOCK"); }
#line 10502 "parser.c"
    break;

  case 985: /* $@71: %empty  */
#line 5324 "parser.y"
                                { BEGIN_STATEMENT ("PERFORM", TERM_PERFORM); }
#line 10508 "parser.c"
    break;

  case 987: /* perform_body: perform_procedure perform_option  */
#line 5330 "parser.y"
  {
	cb_emit_perform (yyvsp[0], yyvsp[-1]);
  }
#line 10516 "parser.c"
    break;

  case 988: /* $@72: %empty  */
#line 5334 "parser.y"
  {
	perform_stack = cb_cons (yyvsp[0], perform_stack);
	check_unreached = 0;
  }
#line 10525 "parser.c"
    break;

  case 989: /* perform_body: perform_option $@72 statement_list end_perform  */
#line 5339 "parser.y"
  {
	perform_stack = CB_CHAIN (perform_stack);
	cb_emit_perform (yyvsp[-3], yyvsp[-1]);
  }
#line 10534 "parser.c"
    break;

  case 990: /* perform_body: perform_option "END-PERFORM"  */
#line 5344 "parser.y"
  {
	cb_emit_perform (yyvsp[-1], NULL);
  }
#line 10542 "parser.c"
    break;

  case 991: /* end_perform: %empty  */
#line 5350 "parser.y"
                                { terminator_error (); }
#line 10548 "parser.c"
    break;

  case 992: /* end_perform: "END-PERFORM"  */
#line 5351 "parser.y"
                                { terminator_clear (TERM_PERFORM); }
#line 10554 "parser.c"
    break;

  case 993: /* perform_procedure: procedure_name  */
#line 5356 "parser.y"
  {
	CB_REFERENCE (yyvsp[0])->length = cb_true; /* return from $1 */
	yyval = cb_build_pair (yyvsp[0], yyvsp[0]);
  }
#line 10563 "parser.c"
    break;

  case 994: /* perform_procedure: procedure_name THRU procedure_name  */
#line 5361 "parser.y"
  {
	CB_REFERENCE (yyvsp[0])->length = cb_true; /* return from $3 */
	yyval = cb_build_pair (yyvsp[-2], yyvsp[0]);
  }
#line 10572 "parser.c"
    break;

  case 995: /* perform_option: %empty  */
#line 5369 "parser.y"
  {
	yyval = cb_build_perform_once (NULL);
  }
#line 10580 "parser.c"
    break;

  case 996: /* perform_option: FOREVER  */
#line 5373 "parser.y"
  {
	yyval = cb_build_perform_forever (NULL);
  }
#line 10588 "parser.c"
    break;

  case 997: /* perform_option: id_or_lit_or_func TIMES  */
#line 5377 "parser.y"
  {
	yyval = cb_build_perform_times (yyvsp[-1]);
	current_program->loop_counter++;
  }
#line 10597 "parser.c"
    break;

  case 998: /* perform_option: perform_test UNTIL condition  */
#line 5382 "parser.y"
  {
	cb_tree varying;

	varying = cb_list_init (cb_build_perform_varying (NULL, NULL, NULL, yyvsp[0]));
	yyval = cb_build_perform_until (yyvsp[-2], varying);
  }
#line 10608 "parser.c"
    break;

  case 999: /* perform_option: perform_test VARYING perform_varying_list  */
#line 5389 "parser.y"
  {
	yyval = cb_build_perform_until (yyvsp[-2], yyvsp[0]);
  }
#line 10616 "parser.c"
    break;

  case 1000: /* perform_test: %empty  */
#line 5395 "parser.y"
                                { yyval = CB_BEFORE; }
#line 10622 "parser.c"
    break;

  case 1001: /* perform_test: _with TEST before_or_after  */
#line 5396 "parser.y"
                                { yyval = yyvsp[0]; }
#line 10628 "parser.c"
    break;

  case 1002: /* perform_varying_list: perform_varying  */
#line 5400 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 10634 "parser.c"
    break;

  case 1003: /* perform_varying_list: perform_varying_list AFTER perform_varying  */
#line 5402 "parser.y"
                                { yyval = cb_list_add (yyvsp[-2], yyvsp[0]); }
#line 10640 "parser.c"
    break;

  case 1004: /* perform_varying: identifier FROM x BY x UNTIL condition  */
#line 5407 "parser.y"
  {
	yyval = cb_build_perform_varying (yyvsp[-6], yyvsp[-4], yyvsp[-2], yyvsp[0]);
  }
#line 10648 "parser.c"
    break;

  case 1005: /* $@73: %empty  */
#line 5418 "parser.y"
                                { BEGIN_STATEMENT ("READ", TERM_READ); }
#line 10654 "parser.c"
    break;

  case 1006: /* read_statement: READ $@73 file_name flag_next _record read_into with_lock read_key read_handler end_read  */
#line 5421 "parser.y"
  {
	if (yyvsp[-7] != cb_error_node) {
		if (cb_use_invalidkey_handler_on_status34 &&
		    current_statement->handler_id == COB_EC_I_O_INVALID_KEY &&
		    (CB_FILE(cb_ref (yyvsp[-7]))->organization != COB_ORG_RELATIVE &&
		     CB_FILE(cb_ref (yyvsp[-7]))->organization != COB_ORG_INDEXED)) {
			current_statement->handler_id = COB_EC_I_O_PERMANENT_ERROR;
		}
		if (yyvsp[-2] &&
		      (CB_FILE(cb_ref (yyvsp[-7]))->organization != COB_ORG_RELATIVE &&
		       CB_FILE(cb_ref (yyvsp[-7]))->organization != COB_ORG_INDEXED)) {
			cb_error_id (CB_DIAG_INVALID_FOR_FILE_TYPE, _("KEY clause invalid with this file type"));
		} else if (current_statement->handler_id == COB_EC_I_O_INVALID_KEY &&
		      (CB_FILE(cb_ref (yyvsp[-7]))->organization != COB_ORG_RELATIVE &&
		       CB_FILE(cb_ref (yyvsp[-7]))->organization != COB_ORG_INDEXED)) {
			cb_error_id (CB_DIAG_INVALID_FOR_FILE_TYPE, _("INVALID KEY clause invalid with this file type"));
		} else {
			cb_emit_read (yyvsp[-7], yyvsp[-6], yyvsp[-4], yyvsp[-2], yyvsp[-3]);
		}
	}
  }
#line 10680 "parser.c"
    break;

  case 1007: /* read_into: %empty  */
#line 5445 "parser.y"
                                { yyval = NULL; }
#line 10686 "parser.c"
    break;

  case 1008: /* read_into: INTO identifier  */
#line 5446 "parser.y"
                                { yyval = yyvsp[0]; }
#line 10692 "parser.c"
    break;

  case 1009: /* with_lock: %empty  */
#line 5450 "parser.y"
                                { yyval = NULL; }
#line 10698 "parser.c"
    break;

  case 1010: /* with_lock: IGNORING LOCK  */
#line 5452 "parser.y"
  {
	yyval = cb_int3;
  }
#line 10706 "parser.c"
    break;

  case 1011: /* with_lock: _with LOCK  */
#line 5456 "parser.y"
  {
	yyval = cb_int1;
  }
#line 10714 "parser.c"
    break;

  case 1012: /* with_lock: _with NO LOCK  */
#line 5460 "parser.y"
  {
	yyval = cb_int2;
  }
#line 10722 "parser.c"
    break;

  case 1013: /* with_lock: _with IGNORE LOCK  */
#line 5464 "parser.y"
  {
	yyval = cb_int3;
  }
#line 10730 "parser.c"
    break;

  case 1014: /* with_lock: _with WAIT  */
#line 5468 "parser.y"
  {
	yyval = cb_int4;
  }
#line 10738 "parser.c"
    break;

  case 1015: /* read_key: %empty  */
#line 5474 "parser.y"
                                { yyval = NULL; }
#line 10744 "parser.c"
    break;

  case 1016: /* read_key: KEY _is identifier_list  */
#line 5476 "parser.y"
  {
	yyval = yyvsp[0];
  }
#line 10752 "parser.c"
    break;

  case 1020: /* end_read: %empty  */
#line 5487 "parser.y"
                                { terminator_warning (TERM_READ); }
#line 10758 "parser.c"
    break;

  case 1021: /* end_read: "END-READ"  */
#line 5488 "parser.y"
                                { terminator_clear (TERM_READ); }
#line 10764 "parser.c"
    break;

  case 1022: /* $@74: %empty  */
#line 5497 "parser.y"
                                { BEGIN_STATEMENT ("RELEASE", 0); }
#line 10770 "parser.c"
    break;

  case 1023: /* release_statement: RELEASE $@74 record_name write_from  */
#line 5499 "parser.y"
  {
	if (yyvsp[-1] != cb_error_node) {
		cb_emit_release (yyvsp[-1], yyvsp[0]);
	}
  }
#line 10780 "parser.c"
    break;

  case 1024: /* $@75: %empty  */
#line 5512 "parser.y"
                                { BEGIN_STATEMENT ("RETURN", TERM_RETURN); }
#line 10786 "parser.c"
    break;

  case 1025: /* return_statement: RETURN $@75 file_name _record read_into at_end end_return  */
#line 5515 "parser.y"
  {
	if (yyvsp[-4] != cb_error_node) {
		cb_emit_return (yyvsp[-4], yyvsp[-2]);
	}
  }
#line 10796 "parser.c"
    break;

  case 1026: /* end_return: %empty  */
#line 5523 "parser.y"
                                { terminator_warning (TERM_RETURN); }
#line 10802 "parser.c"
    break;

  case 1027: /* end_return: "END-RETURN"  */
#line 5524 "parser.y"
                                { terminator_clear (TERM_RETURN); }
#line 10808 "parser.c"
    break;

  case 1028: /* $@76: %empty  */
#line 5533 "parser.y"
                                { BEGIN_STATEMENT ("REWRITE", TERM_REWRITE); }
#line 10814 "parser.c"
    break;

  case 1029: /* rewrite_statement: REWRITE $@76 record_name write_from write_lock opt_invalid_key end_rewrite  */
#line 5536 "parser.y"
  {
	if (yyvsp[-4] != cb_error_node) {
		if (cb_use_invalidkey_handler_on_status34 &&
		    current_statement->handler_id == COB_EC_I_O_INVALID_KEY &&
		    (CB_FIELD(cb_ref (yyvsp[-4]))->file->organization != COB_ORG_RELATIVE &&
		     CB_FIELD(cb_ref (yyvsp[-4]))->file->organization != COB_ORG_INDEXED)) {
			current_statement->handler_id = COB_EC_I_O_PERMANENT_ERROR;
		}
		cb_emit_rewrite (yyvsp[-4], yyvsp[-3], yyvsp[-2]);
	}
  }
#line 10830 "parser.c"
    break;

  case 1030: /* write_lock: %empty  */
#line 5550 "parser.y"
                                { yyval = NULL; }
#line 10836 "parser.c"
    break;

  case 1031: /* write_lock: _with LOCK  */
#line 5552 "parser.y"
  {
	yyval = cb_int1;
  }
#line 10844 "parser.c"
    break;

  case 1032: /* write_lock: _with NO LOCK  */
#line 5556 "parser.y"
  {
	yyval = cb_int2;
  }
#line 10852 "parser.c"
    break;

  case 1033: /* end_rewrite: %empty  */
#line 5562 "parser.y"
                                { terminator_warning (TERM_REWRITE); }
#line 10858 "parser.c"
    break;

  case 1034: /* end_rewrite: "END-REWRITE"  */
#line 5563 "parser.y"
                                { terminator_clear (TERM_REWRITE); }
#line 10864 "parser.c"
    break;

  case 1035: /* rollback_statement: ROLLBACK  */
#line 5573 "parser.y"
  {
	BEGIN_STATEMENT ("ROLLBACK", 0);
	cb_emit_rollback ();
  }
#line 10873 "parser.c"
    break;

  case 1036: /* $@77: %empty  */
#line 5585 "parser.y"
                                { BEGIN_STATEMENT ("SEARCH", TERM_SEARCH); }
#line 10879 "parser.c"
    break;

  case 1038: /* search_body: table_name search_varying search_at_end search_whens  */
#line 5592 "parser.y"
  {
	cb_emit_search (yyvsp[-3], yyvsp[-2], yyvsp[-1], yyvsp[0]);
  }
#line 10887 "parser.c"
    break;

  case 1039: /* $@78: %empty  */
#line 5596 "parser.y"
  {
	check_unreached = 0;
  }
#line 10895 "parser.c"
    break;

  case 1040: /* search_body: ALL table_name search_at_end WHEN expr $@78 statement_list  */
#line 5600 "parser.y"
  {
	cb_emit_search_all (yyvsp[-5], yyvsp[-4], yyvsp[-2], yyvsp[0]);
  }
#line 10903 "parser.c"
    break;

  case 1041: /* search_varying: %empty  */
#line 5606 "parser.y"
                                { yyval = NULL; }
#line 10909 "parser.c"
    break;

  case 1042: /* search_varying: VARYING identifier  */
#line 5607 "parser.y"
                                { yyval = yyvsp[0]; }
#line 10915 "parser.c"
    break;

  case 1043: /* search_at_end: %empty  */
#line 5611 "parser.y"
                                { yyval = NULL; }
#line 10921 "parser.c"
    break;

  case 1044: /* $@79: %empty  */
#line 5613 "parser.y"
  {
	check_unreached = 0;
  }
#line 10929 "parser.c"
    break;

  case 1045: /* search_at_end: _at END $@79 statement_list  */
#line 5617 "parser.y"
  {
	yyval = yyvsp[0];
  }
#line 10937 "parser.c"
    break;

  case 1046: /* search_whens: search_when  */
#line 5623 "parser.y"
                                { yyval = yyvsp[0]; }
#line 10943 "parser.c"
    break;

  case 1047: /* search_whens: search_when search_whens  */
#line 5624 "parser.y"
                                { yyval = yyvsp[-1]; CB_IF (yyvsp[-1])->stmt2 = yyvsp[0]; }
#line 10949 "parser.c"
    break;

  case 1048: /* $@80: %empty  */
#line 5629 "parser.y"
  {
	check_unreached = 0;
  }
#line 10957 "parser.c"
    break;

  case 1049: /* search_when: WHEN condition $@80 statement_list  */
#line 5633 "parser.y"
  {
	yyval = cb_build_if (yyvsp[-2], yyvsp[0], NULL);
  }
#line 10965 "parser.c"
    break;

  case 1050: /* end_search: %empty  */
#line 5639 "parser.y"
                                { terminator_warning (TERM_SEARCH); }
#line 10971 "parser.c"
    break;

  case 1051: /* end_search: "END-SEARCH"  */
#line 5640 "parser.y"
                                { terminator_clear (TERM_SEARCH); }
#line 10977 "parser.c"
    break;

  case 1052: /* $@81: %empty  */
#line 5649 "parser.y"
                                { BEGIN_STATEMENT ("SET", 0); }
#line 10983 "parser.c"
    break;

  case 1059: /* set_environment: ENVIRONMENT simple_value TO simple_value  */
#line 5665 "parser.y"
  {
	cb_emit_setenv (yyvsp[-2], yyvsp[0]);
  }
#line 10991 "parser.c"
    break;

  case 1060: /* set_to: target_x_list TO ENTRY alnum_or_id  */
#line 5674 "parser.y"
  {
	cb_emit_set_to (yyvsp[-3], cb_build_ppointer (yyvsp[0]));
  }
#line 10999 "parser.c"
    break;

  case 1061: /* set_to: target_x_list TO x  */
#line 5678 "parser.y"
  {
	cb_emit_set_to (yyvsp[-2], yyvsp[0]);
  }
#line 11007 "parser.c"
    break;

  case 1062: /* set_up_down: target_x_list up_or_down BY x  */
#line 5687 "parser.y"
  {
	cb_emit_set_up_down (yyvsp[-3], yyvsp[-2], yyvsp[0]);
  }
#line 11015 "parser.c"
    break;

  case 1063: /* up_or_down: UP  */
#line 5693 "parser.y"
                                { yyval = cb_int0; }
#line 11021 "parser.c"
    break;

  case 1064: /* up_or_down: DOWN  */
#line 5694 "parser.y"
                                { yyval = cb_int1; }
#line 11027 "parser.c"
    break;

  case 1067: /* set_to_on_off: mnemonic_name_list TO on_or_off  */
#line 5706 "parser.y"
  {
	cb_emit_set_on_off (yyvsp[-2], yyvsp[0]);
  }
#line 11035 "parser.c"
    break;

  case 1070: /* set_to_true_false: target_x_list TO "TRUE"  */
#line 5720 "parser.y"
  {
	cb_emit_set_true (yyvsp[-2]);
  }
#line 11043 "parser.c"
    break;

  case 1071: /* set_to_true_false: target_x_list TO "FALSE"  */
#line 5724 "parser.y"
  {
	cb_emit_set_false (yyvsp[-2]);
  }
#line 11051 "parser.c"
    break;

  case 1072: /* $@82: %empty  */
#line 5735 "parser.y"
                                { BEGIN_STATEMENT ("SORT", 0); }
#line 11057 "parser.c"
    break;

  case 1074: /* $@83: %empty  */
#line 5741 "parser.y"
  {
	cb_emit_sort_init (yyvsp[-3], yyvsp[-2], yyvsp[0]);
	if (CB_FILE_P (cb_ref (yyvsp[-3])) && yyvsp[-2] == NULL) {
		cb_error_id (CB_DIAG_INVALID_SORT, _("File sort requires KEY phrase"));
	}
	/* used in sort_input/sort_output */
	save_tree_1 = yyvsp[-3];
  }
#line 11070 "parser.c"
    break;

  case 1075: /* sort_body: qualified_word sort_key_list sort_duplicates sort_collating $@83 sort_input sort_output  */
#line 5750 "parser.y"
  {
	cb_emit_sort_finish (yyvsp[-6]);
  }
#line 11078 "parser.c"
    break;

  case 1076: /* sort_key_list: %empty  */
#line 5757 "parser.y"
  {
	yyval = NULL;
  }
#line 11086 "parser.c"
    break;

  case 1077: /* sort_key_list: sort_key_list _on ascending_or_descending _key _is opt_key_list  */
#line 5762 "parser.y"
  {
	cb_tree l;

	if (!cb_allow_is_in_sort_key_spec && yyvsp[-1] != NULL) {
		cb_error_id (CB_DIAG_SYNTAX_ERROR, _("syntax error"));
		yyval = cb_error_node;
	} else {
		if (yyvsp[0] == NULL) {
			yyvsp[0] = cb_list_init (NULL);
		}
		for (l = yyvsp[0]; l; l = CB_CHAIN (l)) {
			CB_PURPOSE (l) = yyvsp[-3];
		}
		yyval = cb_list_append (yyvsp[-5], yyvsp[0]);
	}
  }
#line 11107 "parser.c"
    break;

  case 1078: /* opt_key_list: %empty  */
#line 5781 "parser.y"
                                { yyval = NULL; }
#line 11113 "parser.c"
    break;

  case 1079: /* opt_key_list: opt_key_list qualified_word  */
#line 5782 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 11119 "parser.c"
    break;

  case 1081: /* sort_duplicates: with_dups _in_order  */
#line 5786 "parser.y"
                                { /* nothing */ }
#line 11125 "parser.c"
    break;

  case 1082: /* sort_collating: %empty  */
#line 5790 "parser.y"
                                        { yyval = cb_null; }
#line 11131 "parser.c"
    break;

  case 1083: /* sort_collating: coll_sequence _is reference  */
#line 5791 "parser.y"
                                        { yyval = cb_ref (yyvsp[0]); }
#line 11137 "parser.c"
    break;

  case 1084: /* sort_input: %empty  */
#line 5796 "parser.y"
  {
	if (CB_FILE_P (cb_ref (save_tree_1))) {
		cb_error_id (CB_DIAG_INVALID_SORT, _("File sort requires USING or INPUT PROCEDURE"));
	}
  }
#line 11147 "parser.c"
    break;

  case 1085: /* sort_input: USING file_name_list  */
#line 5802 "parser.y"
  {
	if (!CB_FILE_P (cb_ref (save_tree_1))) {
		cb_error_id (CB_DIAG_INVALID_SORT, _("USING invalid with table SORT"));
	} else {
		cb_emit_sort_using (save_tree_1, yyvsp[0]);
	}
  }
#line 11159 "parser.c"
    break;

  case 1086: /* sort_input: INPUT PROCEDURE _is perform_procedure  */
#line 5810 "parser.y"
  {
	if (!CB_FILE_P (cb_ref (save_tree_1))) {
		cb_error_id (CB_DIAG_INVALID_SORT, _("INPUT PROCEDURE invalid with table SORT"));
	} else {
		cb_emit_sort_input (yyvsp[0], save_tree_1);
	}
  }
#line 11171 "parser.c"
    break;

  case 1087: /* sort_output: %empty  */
#line 5821 "parser.y"
  {
	if (CB_FILE_P (cb_ref (save_tree_1))) {
		cb_error_id (CB_DIAG_INVALID_SORT, _("File sort requires GIVING or OUTPUT PROCEDURE"));
	}
  }
#line 11181 "parser.c"
    break;

  case 1088: /* sort_output: GIVING file_name_list  */
#line 5827 "parser.y"
  {
	if (!CB_FILE_P (cb_ref (save_tree_1))) {
		cb_error_id (CB_DIAG_INVALID_SORT, _("GIVING invalid with table SORT"));
	} else {
		cb_emit_sort_giving (save_tree_1, yyvsp[0]);
	}
  }
#line 11193 "parser.c"
    break;

  case 1089: /* sort_output: OUTPUT PROCEDURE _is perform_procedure  */
#line 5835 "parser.y"
  {
	if (!CB_FILE_P (cb_ref (save_tree_1))) {
		cb_error_id (CB_DIAG_INVALID_SORT, _("OUTPUT PROCEDURE invalid with table SORT"));
	} else {
		cb_emit_sort_output (yyvsp[0], save_tree_1);
	}
  }
#line 11205 "parser.c"
    break;

  case 1090: /* $@84: %empty  */
#line 5850 "parser.y"
                                { BEGIN_STATEMENT ("START", TERM_START); }
#line 11211 "parser.c"
    break;

  case 1091: /* @85: %empty  */
#line 5851 "parser.y"
                                { yyval = cb_int_flag (COB_EQ, CB_INT_FLAG_START); }
#line 11217 "parser.c"
    break;

  case 1092: /* start_statement: START $@84 file_name @85 start_key opt_invalid_key end_start  */
#line 5854 "parser.y"
  {
	if (CB_FILE_P (cb_ref (yyvsp[-4]))) {
		if (CB_FILE (cb_ref (yyvsp[-4]))->organization != COB_ORG_INDEXED &&
		     CB_FILE (cb_ref (yyvsp[-4]))->organization != COB_ORG_RELATIVE) {
			cb_error_id (CB_DIAG_INVALID_FOR_FILE_TYPE, _("START not allowed on SEQUENTIAL files"));
			yyval = cb_error_node;
		} else {
			cb_emit_start (yyvsp[-4], yyvsp[-3], yyvsp[-2]);
		}
	} else {
		cb_error_x_id (CB_DIAG_WRONG_NAME_KIND, yyvsp[-4], _("'%s' is not a file name"), CB_NAME (yyvsp[-4]));
		yyval = cb_error_node;
	}
  }
#line 11236 "parser.c"
    break;

  case 1093: /* start_key: %empty  */
#line 5871 "parser.y"
                                { yyval = NULL; }
#line 11242 "parser.c"
    break;

  case 1094: /* start_key: KEY _is start_op identifier_list  */
#line 5873 "parser.y"
  {
	yyvsp[-4] = yyvsp[-1];
	yyval = yyvsp[0];
  }
#line 11251 "parser.c"
    break;

  case 1095: /* start_op: flag_not eq  */
#line 5880 "parser.y"
                        { yyval = cb_int_flag ((yyvsp[-1] == cb_int1) ? COB_NE : COB_EQ, CB_INT_FLAG_START); }
#line 11257 "parser.c"
    break;

  case 1096: /* start_op: flag_not gt  */
#line 5881 "parser.y"
                        { yyval = cb_int_flag ((yyvsp[-1] == cb_int1) ? COB_LE : COB_GT, CB_INT_FLAG_START); }
#line 11263 "parser.c"
    break;

  case 1097: /* start_op: flag_not lt  */
#line 5882 "parser.y"
                        { yyval = cb_int_flag ((yyvsp[-1] == cb_int1) ? COB_GE : COB_LT, CB_INT_FLAG_START); }
#line 11269 "parser.c"
    break;

  case 1098: /* start_op: flag_not ge  */
#line 5883 "parser.y"
                        { yyval = cb_int_flag ((yyvsp[-1] == cb_int1) ? COB_LT : COB_GE, CB_INT_FLAG_START); }
#line 11275 "parser.c"
    break;

  case 1099: /* start_op: flag_not le  */
#line 5884 "parser.y"
                        { yyval = cb_int_flag ((yyvsp[-1] == cb_int1) ? COB_GT : COB_LE, CB_INT_FLAG_START); }
#line 11281 "parser.c"
    break;

  case 1100: /* end_start: %empty  */
#line 5888 "parser.y"
                                { terminator_warning (TERM_START); }
#line 11287 "parser.c"
    break;

  case 1101: /* end_start: "END-START"  */
#line 5889 "parser.y"
                                { terminator_clear (TERM_START); }
#line 11293 "parser.c"
    break;

  case 1102: /* $@86: %empty  */
#line 5898 "parser.y"
                                { BEGIN_STATEMENT ("STOP", 0); }
#line 11299 "parser.c"
    break;

  case 1103: /* stop_statement: STOP RUN $@86 stop_returning  */
#line 5900 "parser.y"
  {
	cb_emit_stop_run (yyvsp[0]);
  }
#line 11307 "parser.c"
    break;

  case 1104: /* $@87: %empty  */
#line 5903 "parser.y"
                                { BEGIN_STATEMENT ("STOP", 0); }
#line 11313 "parser.c"
    break;

  case 1105: /* stop_statement: STOP "Literal" $@87  */
#line 5904 "parser.y"
  {
	cb_verify (cb_stop_literal_statement, "STOP literal");
  }
#line 11321 "parser.c"
    break;

  case 1106: /* stop_returning: %empty  */
#line 5910 "parser.y"
                        { yyval = current_program->cb_return_code; }
#line 11327 "parser.c"
    break;

  case 1107: /* stop_returning: RETURNING x  */
#line 5911 "parser.y"
                        { yyval = yyvsp[0]; }
#line 11333 "parser.c"
    break;

  case 1108: /* stop_returning: GIVING x  */
#line 5912 "parser.y"
                        { yyval = yyvsp[0]; }
#line 11339 "parser.c"
    break;

  case 1109: /* $@88: %empty  */
#line 5921 "parser.y"
                                { BEGIN_STATEMENT ("STRING", TERM_STRING); }
#line 11345 "parser.c"
    break;

  case 1110: /* string_statement: STRING $@88 string_item_list INTO identifier opt_with_pointer on_overflow end_string  */
#line 5924 "parser.y"
  {
	cb_emit_string (yyvsp[-5], yyvsp[-3], yyvsp[-2]);
  }
#line 11353 "parser.c"
    break;

  case 1111: /* string_item_list: string_item  */
#line 5930 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 11359 "parser.c"
    break;

  case 1112: /* string_item_list: string_item_list string_item  */
#line 5931 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 11365 "parser.c"
    break;

  case 1113: /* string_item: x  */
#line 5935 "parser.y"
                                { yyval = yyvsp[0]; }
#line 11371 "parser.c"
    break;

  case 1114: /* string_item: DELIMITED _by SIZE  */
#line 5936 "parser.y"
                                { yyval = cb_build_pair (cb_int0, NULL); }
#line 11377 "parser.c"
    break;

  case 1115: /* string_item: DELIMITED _by x  */
#line 5937 "parser.y"
                                { yyval = cb_build_pair (yyvsp[0], NULL); }
#line 11383 "parser.c"
    break;

  case 1116: /* opt_with_pointer: %empty  */
#line 5941 "parser.y"
                                { yyval = cb_int0; }
#line 11389 "parser.c"
    break;

  case 1117: /* opt_with_pointer: _with POINTER identifier  */
#line 5942 "parser.y"
                                { yyval = yyvsp[0]; }
#line 11395 "parser.c"
    break;

  case 1118: /* end_string: %empty  */
#line 5946 "parser.y"
                                { terminator_warning (TERM_STRING); }
#line 11401 "parser.c"
    break;

  case 1119: /* end_string: "END-STRING"  */
#line 5947 "parser.y"
                                { terminator_clear (TERM_STRING); }
#line 11407 "parser.c"
    break;

  case 1120: /* $@89: %empty  */
#line 5956 "parser.y"
                                { BEGIN_STATEMENT ("SUBTRACT", TERM_SUBTRACT); }
#line 11413 "parser.c"
    break;

  case 1122: /* subtract_body: x_list FROM arithmetic_x_list on_size_error  */
#line 5963 "parser.y"
  {
	cb_emit_arithmetic (yyvsp[-1], '-', cb_build_binary_list (yyvsp[-3], '+'));
  }
#line 11421 "parser.c"
    break;

  case 1123: /* subtract_body: x_list FROM x GIVING arithmetic_x_list on_size_error  */
#line 5967 "parser.y"
  {
	cb_emit_arithmetic (yyvsp[-1], 0, cb_build_binary_list (cb_cons (yyvsp[-3], yyvsp[-5]), '-'));
  }
#line 11429 "parser.c"
    break;

  case 1124: /* subtract_body: CORRESPONDING identifier FROM identifier flag_rounded on_size_error  */
#line 5971 "parser.y"
  {
	cb_emit_corresponding (cb_build_sub, yyvsp[-2], yyvsp[-4], yyvsp[-1]);
  }
#line 11437 "parser.c"
    break;

  case 1125: /* end_subtract: %empty  */
#line 5977 "parser.y"
                                { terminator_warning (TERM_SUBTRACT); }
#line 11443 "parser.c"
    break;

  case 1126: /* end_subtract: "END-SUBTRACT"  */
#line 5978 "parser.y"
                                { terminator_clear (TERM_SUBTRACT); }
#line 11449 "parser.c"
    break;

  case 1127: /* suppress_statement: SUPPRESS _printing  */
#line 5988 "parser.y"
  {
	BEGIN_STATEMENT ("SUPPRESS", 0);
	PENDING("SUPPRESS");
  }
#line 11458 "parser.c"
    break;

  case 1130: /* $@90: %empty  */
#line 6003 "parser.y"
                                { BEGIN_STATEMENT ("TERMINATE", 0); }
#line 11464 "parser.c"
    break;

  case 1131: /* terminate_statement: TERMINATE $@90 identifier_list  */
#line 6005 "parser.y"
  {
	PENDING("TERMINATE");
  }
#line 11472 "parser.c"
    break;

  case 1132: /* $@91: %empty  */
#line 6016 "parser.y"
                                { BEGIN_STATEMENT ("TRANSFORM", 0); }
#line 11478 "parser.c"
    break;

  case 1133: /* transform_statement: TRANSFORM $@91 identifier FROM simple_value TO simple_all_value  */
#line 6018 "parser.y"
  {
	cb_tree		x;

	x = cb_build_converting (yyvsp[-2], yyvsp[0], cb_build_inspect_region_start ());
	cb_emit_inspect (yyvsp[-4], x, cb_int0, 2);
  }
#line 11489 "parser.c"
    break;

  case 1134: /* $@92: %empty  */
#line 6032 "parser.y"
                                { BEGIN_STATEMENT ("UNLOCK", 0); }
#line 11495 "parser.c"
    break;

  case 1135: /* unlock_statement: UNLOCK $@92 file_name opt_record  */
#line 6034 "parser.y"
  {
	if (yyvsp[-1] != cb_error_node) {
		cb_emit_unlock (yyvsp[-1]);
	}
  }
#line 11505 "parser.c"
    break;

  case 1139: /* $@93: %empty  */
#line 6053 "parser.y"
                                { BEGIN_STATEMENT ("UNSTRING", TERM_UNSTRING); }
#line 11511 "parser.c"
    break;

  case 1140: /* unstring_statement: UNSTRING $@93 identifier unstring_delimited unstring_into opt_with_pointer unstring_tallying on_overflow end_unstring  */
#line 6057 "parser.y"
  {
	cb_emit_unstring (yyvsp[-6], yyvsp[-5], yyvsp[-4], yyvsp[-3], yyvsp[-2]);
  }
#line 11519 "parser.c"
    break;

  case 1141: /* unstring_delimited: %empty  */
#line 6063 "parser.y"
                                { yyval = NULL; }
#line 11525 "parser.c"
    break;

  case 1142: /* unstring_delimited: DELIMITED _by unstring_delimited_list  */
#line 6065 "parser.y"
                                { yyval = yyvsp[0]; }
#line 11531 "parser.c"
    break;

  case 1143: /* unstring_delimited_list: unstring_delimited_item  */
#line 6069 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 11537 "parser.c"
    break;

  case 1144: /* unstring_delimited_list: unstring_delimited_list OR unstring_delimited_item  */
#line 6071 "parser.y"
                                { yyval = cb_list_add (yyvsp[-2], yyvsp[0]); }
#line 11543 "parser.c"
    break;

  case 1145: /* unstring_delimited_item: flag_all simple_value  */
#line 6076 "parser.y"
  {
	yyval = cb_build_unstring_delimited (yyvsp[-1], yyvsp[0]);
  }
#line 11551 "parser.c"
    break;

  case 1146: /* unstring_into: INTO unstring_into_item  */
#line 6082 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 11557 "parser.c"
    break;

  case 1147: /* unstring_into: unstring_into unstring_into_item  */
#line 6084 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 11563 "parser.c"
    break;

  case 1148: /* unstring_into_item: identifier unstring_into_delimiter unstring_into_count  */
#line 6089 "parser.y"
  {
	yyval = cb_build_unstring_into (yyvsp[-2], yyvsp[-1], yyvsp[0]);
  }
#line 11571 "parser.c"
    break;

  case 1149: /* unstring_into_delimiter: %empty  */
#line 6095 "parser.y"
                                { yyval = NULL; }
#line 11577 "parser.c"
    break;

  case 1150: /* unstring_into_delimiter: DELIMITER _in identifier  */
#line 6096 "parser.y"
                                { yyval = yyvsp[0]; }
#line 11583 "parser.c"
    break;

  case 1151: /* unstring_into_count: %empty  */
#line 6100 "parser.y"
                                { yyval = NULL; }
#line 11589 "parser.c"
    break;

  case 1152: /* unstring_into_count: COUNT _in identifier  */
#line 6101 "parser.y"
                                { yyval = yyvsp[0]; }
#line 11595 "parser.c"
    break;

  case 1153: /* unstring_tallying: %empty  */
#line 6105 "parser.y"
                                { yyval = NULL; }
#line 11601 "parser.c"
    break;

  case 1154: /* unstring_tallying: TALLYING _in identifier  */
#line 6106 "parser.y"
                                { yyval = yyvsp[0]; }
#line 11607 "parser.c"
    break;

  case 1155: /* end_unstring: %empty  */
#line 6110 "parser.y"
                                { terminator_warning (TERM_UNSTRING); }
#line 11613 "parser.c"
    break;

  case 1156: /* end_unstring: "END-UNSTRING"  */
#line 6111 "parser.y"
                                { terminator_clear (TERM_UNSTRING); }
#line 11619 "parser.c"
    break;

  case 1160: /* use_exception: USE use_global _after _standard exception_or_error _procedure _on use_exception_target  */
#line 6129 "parser.y"
  {
	if (!in_declaratives) {
		cb_error_id (CB_DIAG_USE_OUTSIDE_DECLARATIVES, _("USE statement must be within DECLARATIVES"));
	} else if (!current_section) {
		cb_error_id (CB_DIAG_SECTION_HEADER_MISSING, _("SECTION header missing before USE statement"));
	} else {
		current_section->need_begin = 1;
		current_section->need_return = 1;
		CB_EXCEPTION_ENABLE (COB_EC_I_O) = 1;
		if (use_global_ind) {
			current_section->is_global = 1;
			current_program->global_list =
				cb_list_add (current_program->global_list,
					     CB_TREE (current_section));
		}
	}
  }
#line 11641 "parser.c"
    break;

  case 1161: /* use_global: %empty  */
#line 6150 "parser.y"
  {
	use_global_ind = 0;
  }
#line 11649 "parser.c"
    break;

  case 1162: /* use_global: GLOBAL  */
#line 6154 "parser.y"
  {
	use_global_ind = 1;
	current_program->flag_global_use = 1;
  }
#line 11658 "parser.c"
    break;

  case 1163: /* use_exception_target: file_name_list  */
#line 6162 "parser.y"
  {
	cb_tree		l;

	for (l = yyvsp[0]; l; l = CB_CHAIN (l)) {
		if (CB_VALUE (l) != cb_error_node) {
			setup_use_file (CB_FILE (cb_ref (CB_VALUE (l))));
		}
	}
  }
#line 11672 "parser.c"
    break;

  case 1164: /* use_exception_target: INPUT  */
#line 6172 "parser.y"
  {
	current_program->global_handler[COB_OPEN_INPUT].handler_label = current_section;
	current_program->global_handler[COB_OPEN_INPUT].handler_prog = current_program;
  }
#line 11681 "parser.c"
    break;

  case 1165: /* use_exception_target: OUTPUT  */
#line 6177 "parser.y"
  {
	current_program->global_handler[COB_OPEN_OUTPUT].handler_label = current_section;
	current_program->global_handler[COB_OPEN_OUTPUT].handler_prog = current_program;
  }
#line 11690 "parser.c"
    break;

  case 1166: /* use_exception_target: "I-O"  */
#line 6182 "parser.y"
  {
	current_program->global_handler[COB_OPEN_I_O].handler_label = current_section;
	current_program->global_handler[COB_OPEN_I_O].handler_prog = current_program;
  }
#line 11699 "parser.c"
    break;

  case 1167: /* use_exception_target: EXTEND  */
#line 6187 "parser.y"
  {
	current_program->global_handler[COB_OPEN_EXTEND].handler_label = current_section;
	current_program->global_handler[COB_OPEN_EXTEND].handler_prog = current_program;
  }
#line 11708 "parser.c"
    break;

  case 1180: /* use_debugging: USE _for DEBUGGING _on use_debugging_target  */
#line 6219 "parser.y"
  {
	PENDING ("USE FOR DEBUGGING");
  }
#line 11716 "parser.c"
    break;

  case 1183: /* use_reporting: USE use_global BEFORE REPORTING identifier  */
#line 6231 "parser.y"
  {
	PENDING ("USE BEFORE REPORTING");
  }
#line 11724 "parser.c"
    break;

  case 1184: /* $@94: %empty  */
#line 6242 "parser.y"
                                { BEGIN_STATEMENT ("WRITE", TERM_WRITE); }
#line 11730 "parser.c"
    break;

  case 1185: /* write_statement: WRITE $@94 record_name write_from write_lock write_option write_handler end_write  */
#line 6245 "parser.y"
  {
	if (yyvsp[-5] != cb_error_node) {
		if (cb_use_invalidkey_handler_on_status34 &&
		    current_statement->handler_id == COB_EC_I_O_INVALID_KEY &&
		    (CB_FIELD(cb_ref (yyvsp[-5]))->file->organization != COB_ORG_RELATIVE &&
		     CB_FIELD(cb_ref (yyvsp[-5]))->file->organization != COB_ORG_INDEXED)) {
			current_statement->handler_id = COB_EC_I_O_PERMANENT_ERROR;
		}
		cb_emit_write (yyvsp[-5], yyvsp[-4], yyvsp[-2], yyvsp[-3]);
	}
  }
#line 11746 "parser.c"
    break;

  case 1186: /* write_from: %empty  */
#line 6259 "parser.y"
                                { yyval = NULL; }
#line 11752 "parser.c"
    break;

  case 1187: /* write_from: FROM id_or_lit  */
#line 6260 "parser.y"
                                { yyval = yyvsp[0]; }
#line 11758 "parser.c"
    break;

  case 1188: /* write_option: %empty  */
#line 6265 "parser.y"
  {
	yyval = cb_int0;
  }
#line 11766 "parser.c"
    break;

  case 1189: /* write_option: before_or_after _advancing num_id_or_lit _line_or_lines  */
#line 6269 "parser.y"
  {
	yyval = cb_build_write_advancing_lines (yyvsp[-3], yyvsp[-1]);
  }
#line 11774 "parser.c"
    break;

  case 1190: /* write_option: before_or_after _advancing mnemonic_name  */
#line 6273 "parser.y"
  {
	yyval = cb_build_write_advancing_mnemonic (yyvsp[-2], yyvsp[0]);
  }
#line 11782 "parser.c"
    break;

  case 1191: /* write_option: before_or_after _advancing PAGE  */
#line 6277 "parser.y"
  {
	yyval = cb_build_write_advancing_page (yyvsp[-2]);
  }
#line 11790 "parser.c"
    break;

  case 1192: /* before_or_after: BEFORE  */
#line 6283 "parser.y"
                                { yyval = CB_BEFORE; }
#line 11796 "parser.c"
    break;

  case 1193: /* before_or_after: AFTER  */
#line 6284 "parser.y"
                                { yyval = CB_AFTER; }
#line 11802 "parser.c"
    break;

  case 1197: /* end_write: %empty  */
#line 6293 "parser.y"
                                { terminator_warning (TERM_WRITE); }
#line 11808 "parser.c"
    break;

  case 1198: /* end_write: "END-WRITE"  */
#line 6294 "parser.y"
                                { terminator_clear (TERM_WRITE); }
#line 11814 "parser.c"
    break;

  case 1199: /* on_accp_exception: opt_on_exception opt_not_on_exception  */
#line 6309 "parser.y"
  {
	current_statement->handler_id = COB_EC_IMP_ACCEPT;
  }
#line 11822 "parser.c"
    break;

  case 1200: /* on_disp_exception: opt_on_exception opt_not_on_exception  */
#line 6317 "parser.y"
  {
	current_statement->handler_id = COB_EC_IMP_DISPLAY;
  }
#line 11830 "parser.c"
    break;

  case 1202: /* $@95: %empty  */
#line 6324 "parser.y"
  {
	check_unreached = 0;
  }
#line 11838 "parser.c"
    break;

  case 1203: /* opt_on_exception: EXCEPTION $@95 statement_list  */
#line 6328 "parser.y"
  {
	current_statement->handler1 = yyvsp[0];
  }
#line 11846 "parser.c"
    break;

  case 1205: /* $@96: %empty  */
#line 6335 "parser.y"
  {
	check_unreached = 0;
  }
#line 11854 "parser.c"
    break;

  case 1206: /* opt_not_on_exception: "NOT EXCEPTION" $@96 statement_list  */
#line 6339 "parser.y"
  {
	current_statement->handler2 = yyvsp[0];
  }
#line 11862 "parser.c"
    break;

  case 1209: /* $@97: %empty  */
#line 6355 "parser.y"
  {
	check_unreached = 0;
	current_statement->handler_id = COB_EC_SIZE;
  }
#line 11871 "parser.c"
    break;

  case 1210: /* opt_on_size_error: "SIZE ERROR" $@97 statement_list  */
#line 6360 "parser.y"
  {
	current_statement->handler1 = yyvsp[0];
  }
#line 11879 "parser.c"
    break;

  case 1212: /* $@98: %empty  */
#line 6367 "parser.y"
  {
	check_unreached = 0;
	current_statement->handler_id = COB_EC_SIZE;
  }
#line 11888 "parser.c"
    break;

  case 1213: /* opt_not_on_size_error: "NOT SIZE ERROR" $@98 statement_list  */
#line 6372 "parser.y"
  {
	current_statement->handler2 = yyvsp[0];
  }
#line 11896 "parser.c"
    break;

  case 1214: /* on_overflow: opt_on_overflow opt_not_on_overflow  */
#line 6384 "parser.y"
  {
	current_statement->handler_id = COB_EC_OVERFLOW;
  }
#line 11904 "parser.c"
    break;

  case 1216: /* $@99: %empty  */
#line 6391 "parser.y"
  {
	check_unreached = 0;
  }
#line 11912 "parser.c"
    break;

  case 1217: /* opt_on_overflow: OVERFLOW $@99 statement_list  */
#line 6395 "parser.y"
  {
	current_statement->handler1 = yyvsp[0];
  }
#line 11920 "parser.c"
    break;

  case 1219: /* $@100: %empty  */
#line 6402 "parser.y"
  {
	check_unreached = 0;
  }
#line 11928 "parser.c"
    break;

  case 1220: /* opt_not_on_overflow: "NOT OVERFLOW" $@100 statement_list  */
#line 6406 "parser.y"
  {
	current_statement->handler2 = yyvsp[0];
  }
#line 11936 "parser.c"
    break;

  case 1221: /* at_end: at_end_sentence  */
#line 6418 "parser.y"
  {
	current_statement->handler_id = COB_EC_I_O_AT_END;
	current_statement->handler1 = yyvsp[0];
  }
#line 11945 "parser.c"
    break;

  case 1222: /* at_end: not_at_end_sentence  */
#line 6423 "parser.y"
  {
	current_statement->handler_id = COB_EC_I_O_AT_END;
	current_statement->handler2 = yyvsp[0];
  }
#line 11954 "parser.c"
    break;

  case 1223: /* at_end: at_end_sentence not_at_end_sentence  */
#line 6428 "parser.y"
  {
	current_statement->handler_id = COB_EC_I_O_AT_END;
	current_statement->handler1 = yyvsp[-1];
	current_statement->handler2 = yyvsp[0];
  }
#line 11964 "parser.c"
    break;

  case 1224: /* $@101: %empty  */
#line 6437 "parser.y"
  {
	check_unreached = 0;
  }
#line 11972 "parser.c"
    break;

  case 1225: /* at_end_sentence: END $@101 statement_list  */
#line 6441 "parser.y"
  {
	yyval = yyvsp[0];
  }
#line 11980 "parser.c"
    break;

  case 1226: /* $@102: %empty  */
#line 6448 "parser.y"
  {
	check_unreached = 0;
  }
#line 11988 "parser.c"
    break;

  case 1227: /* not_at_end_sentence: "NOT END" $@102 statement_list  */
#line 6452 "parser.y"
  {
	yyval = yyvsp[0];
  }
#line 11996 "parser.c"
    break;

  case 1228: /* at_eop: at_eop_sentence  */
#line 6464 "parser.y"
  {
	current_statement->handler_id = COB_EC_I_O_EOP;
	current_statement->handler1 = yyvsp[0];
  }
#line 12005 "parser.c"
    break;

  case 1229: /* at_eop: not_at_eop_sentence  */
#line 6469 "parser.y"
  {
	current_statement->handler_id = COB_EC_I_O_EOP;
	current_statement->handler2 = yyvsp[0];
  }
#line 12014 "parser.c"
    break;

  case 1230: /* at_eop: at_eop_sentence not_at_eop_sentence  */
#line 6474 "parser.y"
  {
	current_statement->handler_id = COB_EC_I_O_EOP;
	current_statement->handler1 = yyvsp[-1];
	current_statement->handler2 = yyvsp[0];
  }
#line 12024 "parser.c"
    break;

  case 1231: /* $@103: %empty  */
#line 6483 "parser.y"
  {
	check_unreached = 0;
  }
#line 12032 "parser.c"
    break;

  case 1232: /* at_eop_sentence: EOP $@103 statement_list  */
#line 6487 "parser.y"
  {
	yyval = yyvsp[0];
  }
#line 12040 "parser.c"
    break;

  case 1233: /* $@104: %empty  */
#line 6494 "parser.y"
  {
	check_unreached = 0;
  }
#line 12048 "parser.c"
    break;

  case 1234: /* not_at_eop_sentence: "NOT EOP" $@104 statement_list  */
#line 6498 "parser.y"
  {
	yyval = yyvsp[0];
  }
#line 12056 "parser.c"
    break;

  case 1237: /* invalid_key: invalid_key_sentence  */
#line 6514 "parser.y"
  {
	current_statement->handler_id = COB_EC_I_O_INVALID_KEY;
	current_statement->handler1 = yyvsp[0];
  }
#line 12065 "parser.c"
    break;

  case 1238: /* invalid_key: not_invalid_key_sentence  */
#line 6519 "parser.y"
  {
	current_statement->handler_id = COB_EC_I_O_INVALID_KEY;
	current_statement->handler2 = yyvsp[0];
  }
#line 12074 "parser.c"
    break;

  case 1239: /* invalid_key: invalid_key_sentence not_invalid_key_sentence  */
#line 6524 "parser.y"
  {
	current_statement->handler_id = COB_EC_I_O_INVALID_KEY;
	current_statement->handler1 = yyvsp[-1];
	current_statement->handler2 = yyvsp[0];
  }
#line 12084 "parser.c"
    break;

  case 1240: /* $@105: %empty  */
#line 6533 "parser.y"
  {
	check_unreached = 0;
  }
#line 12092 "parser.c"
    break;

  case 1241: /* invalid_key_sentence: "INVALID KEY" $@105 statement_list  */
#line 6537 "parser.y"
  {
	yyval = yyvsp[0];
  }
#line 12100 "parser.c"
    break;

  case 1242: /* $@106: %empty  */
#line 6544 "parser.y"
  {
	check_unreached = 0;
  }
#line 12108 "parser.c"
    break;

  case 1243: /* not_invalid_key_sentence: "NOT INVALID KEY" $@106 statement_list  */
#line 6548 "parser.y"
  {
	yyval = yyvsp[0];
  }
#line 12116 "parser.c"
    break;

  case 1244: /* _opt_scroll_lines: %empty  */
#line 6560 "parser.y"
  {
	yyval = cb_one;
  }
#line 12124 "parser.c"
    break;

  case 1245: /* _opt_scroll_lines: _by num_id_or_lit _line_or_lines  */
#line 6564 "parser.y"
  {
	yyval = yyvsp[-1];
  }
#line 12132 "parser.c"
    break;

  case 1246: /* condition: expr  */
#line 6576 "parser.y"
  {
	yyval = cb_build_cond (yyvsp[0]);
  }
#line 12140 "parser.c"
    break;

  case 1247: /* expr: partial_expr  */
#line 6583 "parser.y"
  {
	yyval = cb_build_expr (yyvsp[0]);
  }
#line 12148 "parser.c"
    break;

  case 1248: /* $@107: %empty  */
#line 6589 "parser.y"
  {
	current_expr = NULL;
  }
#line 12156 "parser.c"
    break;

  case 1249: /* partial_expr: $@107 expr_tokens  */
#line 6593 "parser.y"
  {
	yyval = cb_list_reverse (current_expr);
  }
#line 12164 "parser.c"
    break;

  case 1250: /* expr_tokens: expr_token x  */
#line 6599 "parser.y"
                        { push_expr ('x', yyvsp[0]); }
#line 12170 "parser.c"
    break;

  case 1251: /* expr_tokens: expr_tokens ')'  */
#line 6600 "parser.y"
                        { push_expr (')', NULL); }
#line 12176 "parser.c"
    break;

  case 1252: /* expr_tokens: expr_token OMITTED  */
#line 6602 "parser.y"
                                { push_expr ('O', NULL); }
#line 12182 "parser.c"
    break;

  case 1253: /* expr_tokens: expr_token NUMERIC  */
#line 6603 "parser.y"
                                { push_expr ('9', NULL); }
#line 12188 "parser.c"
    break;

  case 1254: /* expr_tokens: expr_token ALPHABETIC  */
#line 6604 "parser.y"
                                { push_expr ('A', NULL); }
#line 12194 "parser.c"
    break;

  case 1255: /* expr_tokens: expr_token "ALPHABETIC-LOWER"  */
#line 6605 "parser.y"
                                { push_expr ('L', NULL); }
#line 12200 "parser.c"
    break;

  case 1256: /* expr_tokens: expr_token "ALPHABETIC-UPPER"  */
#line 6606 "parser.y"
                                { push_expr ('U', NULL); }
#line 12206 "parser.c"
    break;

  case 1257: /* expr_tokens: expr_token CLASS_NAME  */
#line 6607 "parser.y"
                                { push_expr ('x', yyvsp[0]); }
#line 12212 "parser.c"
    break;

  case 1258: /* expr_tokens: expr_tokens OMITTED  */
#line 6609 "parser.y"
                                        { push_expr ('O', NULL); }
#line 12218 "parser.c"
    break;

  case 1259: /* expr_tokens: expr_tokens NUMERIC  */
#line 6610 "parser.y"
                                        { push_expr ('9', NULL); }
#line 12224 "parser.c"
    break;

  case 1260: /* expr_tokens: expr_tokens ALPHABETIC  */
#line 6611 "parser.y"
                                        { push_expr ('A', NULL); }
#line 12230 "parser.c"
    break;

  case 1261: /* expr_tokens: expr_tokens "ALPHABETIC-LOWER"  */
#line 6612 "parser.y"
                                        { push_expr ('L', NULL); }
#line 12236 "parser.c"
    break;

  case 1262: /* expr_tokens: expr_tokens "ALPHABETIC-UPPER"  */
#line 6613 "parser.y"
                                        { push_expr ('U', NULL); }
#line 12242 "parser.c"
    break;

  case 1263: /* expr_tokens: expr_tokens CLASS_NAME  */
#line 6614 "parser.y"
                                        { push_expr ('x', yyvsp[0]); }
#line 12248 "parser.c"
    break;

  case 1264: /* expr_tokens: expr_token POSITIVE  */
#line 6616 "parser.y"
                        { push_expr ('P', NULL); }
#line 12254 "parser.c"
    break;

  case 1265: /* expr_tokens: expr_token NEGATIVE  */
#line 6617 "parser.y"
                        { push_expr ('N', NULL); }
#line 12260 "parser.c"
    break;

  case 1266: /* expr_tokens: expr_tokens POSITIVE  */
#line 6619 "parser.y"
                        { push_expr ('P', NULL); }
#line 12266 "parser.c"
    break;

  case 1267: /* expr_tokens: expr_tokens NEGATIVE  */
#line 6620 "parser.y"
                        { push_expr ('N', NULL); }
#line 12272 "parser.c"
    break;

  case 1268: /* expr_tokens: expr_tokens ZERO  */
#line 6621 "parser.y"
                        { push_expr ('x', cb_zero); }
#line 12278 "parser.c"
    break;

  case 1272: /* expr_token: expr_token '('  */
#line 6628 "parser.y"
                        { push_expr ('(', NULL); }
#line 12284 "parser.c"
    break;

  case 1273: /* expr_token: expr_token '+'  */
#line 6630 "parser.y"
                        { push_expr ('+', NULL); }
#line 12290 "parser.c"
    break;

  case 1274: /* expr_token: expr_token '-'  */
#line 6631 "parser.y"
                        { push_expr ('-', NULL); }
#line 12296 "parser.c"
    break;

  case 1275: /* expr_token: expr_token '^'  */
#line 6632 "parser.y"
                        { push_expr ('^', NULL); }
#line 12302 "parser.c"
    break;

  case 1276: /* expr_token: expr_token NOT  */
#line 6634 "parser.y"
                        { push_expr ('!', NULL); }
#line 12308 "parser.c"
    break;

  case 1277: /* expr_token: expr_tokens NOT  */
#line 6635 "parser.y"
                        { push_expr ('!', NULL); }
#line 12314 "parser.c"
    break;

  case 1278: /* expr_token: expr_tokens '+'  */
#line 6637 "parser.y"
                        { push_expr ('+', NULL); }
#line 12320 "parser.c"
    break;

  case 1279: /* expr_token: expr_tokens '-'  */
#line 6638 "parser.y"
                        { push_expr ('-', NULL); }
#line 12326 "parser.c"
    break;

  case 1280: /* expr_token: expr_tokens '*'  */
#line 6639 "parser.y"
                        { push_expr ('*', NULL); }
#line 12332 "parser.c"
    break;

  case 1281: /* expr_token: expr_tokens '/'  */
#line 6640 "parser.y"
                        { push_expr ('/', NULL); }
#line 12338 "parser.c"
    break;

  case 1282: /* expr_token: expr_tokens '^'  */
#line 6641 "parser.y"
                        { push_expr ('^', NULL); }
#line 12344 "parser.c"
    break;

  case 1283: /* expr_token: expr_tokens eq  */
#line 6643 "parser.y"
                        { push_expr ('=', NULL); }
#line 12350 "parser.c"
    break;

  case 1284: /* expr_token: expr_tokens gt  */
#line 6644 "parser.y"
                        { push_expr ('>', NULL); }
#line 12356 "parser.c"
    break;

  case 1285: /* expr_token: expr_tokens lt  */
#line 6645 "parser.y"
                        { push_expr ('<', NULL); }
#line 12362 "parser.c"
    break;

  case 1286: /* expr_token: expr_tokens ge  */
#line 6646 "parser.y"
                        { push_expr (']', NULL); }
#line 12368 "parser.c"
    break;

  case 1287: /* expr_token: expr_tokens le  */
#line 6647 "parser.y"
                        { push_expr ('[', NULL); }
#line 12374 "parser.c"
    break;

  case 1288: /* expr_token: expr_tokens NE  */
#line 6648 "parser.y"
                        { push_expr ('~', NULL); }
#line 12380 "parser.c"
    break;

  case 1289: /* expr_token: expr_token eq  */
#line 6650 "parser.y"
                        { push_expr ('=', NULL); }
#line 12386 "parser.c"
    break;

  case 1290: /* expr_token: expr_token gt  */
#line 6651 "parser.y"
                        { push_expr ('>', NULL); }
#line 12392 "parser.c"
    break;

  case 1291: /* expr_token: expr_token lt  */
#line 6652 "parser.y"
                        { push_expr ('<', NULL); }
#line 12398 "parser.c"
    break;

  case 1292: /* expr_token: expr_token ge  */
#line 6653 "parser.y"
                        { push_expr (']', NULL); }
#line 12404 "parser.c"
    break;

  case 1293: /* expr_token: expr_token le  */
#line 6654 "parser.y"
                        { push_expr ('[', NULL); }
#line 12410 "parser.c"
    break;

  case 1294: /* expr_token: expr_token NE  */
#line 6655 "parser.y"
                        { push_expr ('~', NULL); }
#line 12416 "parser.c"
    break;

  case 1295: /* expr_token: expr_tokens AND  */
#line 6657 "parser.y"
                        { push_expr ('&', NULL); }
#line 12422 "parser.c"
    break;

  case 1296: /* expr_token: expr_tokens OR  */
#line 6658 "parser.y"
                        { push_expr ('|', NULL); }
#line 12428 "parser.c"
    break;

  case 1310: /* exp_list: exp  */
#line 6670 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 12434 "parser.c"
    break;

  case 1311: /* exp_list: exp_list e_sep exp  */
#line 6671 "parser.y"
                                { yyval = cb_list_add (yyvsp[-2], yyvsp[0]); }
#line 12440 "parser.c"
    break;

  case 1315: /* exp: arith_x  */
#line 6680 "parser.y"
                                { yyval = yyvsp[0]; }
#line 12446 "parser.c"
    break;

  case 1316: /* exp: exp '+' exp  */
#line 6681 "parser.y"
                                { yyval = cb_build_binary_op (yyvsp[-2], '+', yyvsp[0]); }
#line 12452 "parser.c"
    break;

  case 1317: /* exp: exp '-' exp  */
#line 6682 "parser.y"
                                { yyval = cb_build_binary_op (yyvsp[-2], '-', yyvsp[0]); }
#line 12458 "parser.c"
    break;

  case 1318: /* exp: exp '*' exp  */
#line 6683 "parser.y"
                                { yyval = cb_build_binary_op (yyvsp[-2], '*', yyvsp[0]); }
#line 12464 "parser.c"
    break;

  case 1319: /* exp: exp '/' exp  */
#line 6684 "parser.y"
                                { yyval = cb_build_binary_op (yyvsp[-2], '/', yyvsp[0]); }
#line 12470 "parser.c"
    break;

  case 1320: /* exp: '+' exp  */
#line 6685 "parser.y"
                                { yyval = yyvsp[0]; }
#line 12476 "parser.c"
    break;

  case 1321: /* exp: '-' exp  */
#line 6686 "parser.y"
                                { yyval = cb_build_binary_op (cb_zero, '-', yyvsp[0]); }
#line 12482 "parser.c"
    break;

  case 1322: /* exp: exp '^' exp  */
#line 6687 "parser.y"
                                { yyval = cb_build_binary_op (yyvsp[-2], '^', yyvsp[0]); }
#line 12488 "parser.c"
    break;

  case 1323: /* exp: '(' exp ')'  */
#line 6688 "parser.y"
                                { yyval = yyvsp[-1]; }
#line 12494 "parser.c"
    break;

  case 1324: /* linage_counter: "LINAGE-COUNTER"  */
#line 6700 "parser.y"
  {
	if (current_linage > 1) {
		cb_error_id (CB_DIAG_INVALID_LINAGE_COUNTER, _("LINAGE-COUNTER must be qualified here"));
		yyval = cb_error_node;
	} else if (current_linage == 0) {
		cb_error_id (CB_DIAG_INVALID_LINAGE_COUNTER, _("Invalid LINAGE-COUNTER usage"));
		yyval = cb_error_node;
	} else {
		yyval = linage_file->linage_ctr;
	}
  }
#line 12510 "parser.c"
    break;

  case 1325: /* linage_counter: "LINAGE-COUNTER" in_of "Identifier"  */
#line 6712 "parser.y"
  {
	if (CB_FILE_P (cb_ref (yyvsp[0]))) {
		yyval = CB_FILE (cb_ref (yyvsp[0]))->linage_ctr;
	} else {
		cb_error_x_id (CB_DIAG_WRONG_NAME_KIND, yyvsp[0], _("'%s' is not a file name"), CB_NAME (yyvsp[0]));
		yyval = cb_error_node;
	}
  }
#line 12523 "parser.c"
    break;

  case 1326: /* arithmetic_x_list: arithmetic_x  */
#line 6726 "parser.y"
                                { yyval = yyvsp[0]; }
#line 12529 "parser.c"
    break;

  case 1327: /* arithmetic_x_list: arithmetic_x_list arithmetic_x  */
#line 6728 "parser.y"
                                { yyval = cb_list_append (yyvsp[-1], yyvsp[0]); }
#line 12535 "parser.c"
    break;

  case 1328: /* arithmetic_x: x flag_rounded  */
#line 6732 "parser.y"
                                { yyval = cb_build_pair (yyvsp[0], yyvsp[-1]); }
#line 12541 "parser.c"
    break;

  case 1329: /* record_name: qualified_word  */
#line 6739 "parser.y"
  {
	cb_tree x;
	cb_tree r;

	if ((x = cb_build_identifier (yyvsp[0])) != cb_error_node &&
	    (r = cb_ref (x)) != cb_error_node) {
		if (!CB_FIELD_P(r)) {
			cb_error_x_id (CB_DIAG_WRONG_NAME_KIND, x, _("Field name expected."));
			x = cb_error_node;
		} else if (!CB_FIELD(r)->file) {
			cb_error_x_id (CB_DIAG_WRONG_NAME_KIND, x, _("Record name expected."));
			x = cb_error_node;
		}
	}
	yyval = x;
  }
#line 12562 "parser.c"
    break;

  case 1330: /* table_name: qualified_word  */
#line 6761 "parser.y"
  {
	cb_tree x;

	x = cb_ref (yyvsp[0]);
	if (!CB_FIELD_P (x)) {
		yyval = cb_error_node;
	} else if (!CB_FIELD (x)->index_list) {
		cb_error_x_id (CB_DIAG_NOT_INDEXED, yyvsp[0], _("'%s' not indexed"), cb_name (yyvsp[0]));
		cb_error_x_related (x, _("'%s' defined here"), cb_name (x));
		yyval = cb_error_node;
	} else {
		yyval = yyvsp[0];
	}
  }
#line 12581 "parser.c"
    break;

  case 1331: /* file_name_list: file_name  */
#line 6781 "parser.y"
  {
	yyval = cb_list_init (yyvsp[0]);
  }
#line 12589 "parser.c"
    break;

  case 1332: /* file_name_list: file_name_list file_name  */
#line 6785 "parser.y"
  {
	cb_tree		l;

	if (yyvsp[0] != cb_error_node) {
		for (l = yyvsp[-1]; l; l = CB_CHAIN (l)) {
			if (!strcasecmp (CB_NAME (yyvsp[0]), CB_NAME (CB_VALUE (l)))) {
				cb_error_x_id (CB_DIAG_DUPLICATE_REFERENCE, yyvsp[0], _("Multiple reference to '%s' "), CB_NAME (yyvsp[0]));
			}
		}
		yyval = cb_list_add (yyvsp[-1], yyvsp[0]);
	}
  }
#line 12606 "parser.c"
    break;

  case 1333: /* file_name: "Identifier"  */
#line 6801 "parser.y"
  {
	if (CB_FILE_P (cb_ref (yyvsp[0]))) {
		yyval = yyvsp[0];
	} else {
		cb_error_x_id (CB_DIAG_WRONG_NAME_KIND, yyvsp[0], _("'%s' is not a file name"), CB_NAME (yyvsp[0]));
		yyval = cb_error_node;
	}
  }
#line 12619 "parser.c"
    break;

  case 1334: /* mnemonic_name_list: mnemonic_name  */
#line 6814 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 12625 "parser.c"
    break;

  case 1335: /* mnemonic_name_list: mnemonic_name_list mnemonic_name  */
#line 6816 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 12631 "parser.c"
    break;

  case 1336: /* mnemonic_name: "MNEMONIC NAME"  */
#line 6820 "parser.y"
                                { yyval = yyvsp[0]; }
#line 12637 "parser.c"
    break;

  case 1337: /* procedure_name_list: %empty  */
#line 6826 "parser.y"
                                { yyval = NULL; }
#line 12643 "parser.c"
    break;

  case 1338: /* procedure_name_list: procedure_name_list procedure_name  */
#line 6828 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 12649 "parser.c"
    break;

  case 1339: /* procedure_name: label  */
#line 6833 "parser.y"
  {
	yyval = yyvsp[0];
	CB_REFERENCE (yyval)->offset = CB_TREE (current_section);
	current_program->label_list = cb_cons (yyval, current_program->label_list);
  }
#line 12659 "parser.c"
    break;

  case 1343: /* integer_label: "Literal"  */
#line 6848 "parser.y"
  {
	yyval = cb_build_reference ((char *)(CB_LITERAL (yyvsp[0])->data));
	yyval->source_file = yyvsp[0]->source_file;
	yyval->source_line = yyvsp[0]->source_line;
  }
#line 12669 "parser.c"
    break;

  case 1344: /* reference_list: reference  */
#line 6858 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 12675 "parser.c"
    break;

  case 1345: /* reference_list: reference_list reference  */
#line 6859 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 12681 "parser.c"
    break;

  case 1346: /* reference: qualified_word  */
#line 6864 "parser.y"
  {
	yyval = yyvsp[0];
	current_program->reference_list = cb_cons (yyval, current_program->reference_list);
  }
#line 12690 "parser.c"
    break;

  case 1347: /* no_reference_list: qualified_word  */
#line 6873 "parser.y"
                                        { yyval = cb_list_init (yyvsp[0]); }
#line 12696 "parser.c"
    break;

  case 1348: /* no_reference_list: no_reference_list qualified_word  */
#line 6874 "parser.y"
                                        { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 12702 "parser.c"
    break;

  case 1349: /* opt_reference: %empty  */
#line 6878 "parser.y"
                                { yyval = NULL; }
#line 12708 "parser.c"
    break;

  case 1350: /* opt_reference: reference  */
#line 6879 "parser.y"
                                { yyval = yyvsp[0]; }
#line 12714 "parser.c"
    break;

  case 1353: /* undefined_word: "Identifier"  */
#line 6891 "parser.y"
  {
	yyval = yyvsp[0];
	if (CB_REFERENCE (yyval)->word->count > 0) {
		redefinition_error (yyval);
		yyval = cb_error_node;
	}
  }
#line 12726 "parser.c"
    break;

  case 1354: /* target_x_list: target_x  */
#line 6910 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 12732 "parser.c"
    break;

  case 1355: /* target_x_list: target_x_list target_x  */
#line 6911 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 12738 "parser.c"
    break;

  case 1357: /* target_x: ADDRESS _of identifier_1  */
#line 6916 "parser.y"
                                { yyval = cb_build_address (yyvsp[0]); }
#line 12744 "parser.c"
    break;

  case 1358: /* x_list: x  */
#line 6920 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 12750 "parser.c"
    break;

  case 1359: /* x_list: x_list x  */
#line 6921 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 12756 "parser.c"
    break;

  case 1361: /* x: LENGTH _of identifier_1  */
#line 6926 "parser.y"
                                                { yyval = cb_build_length (yyvsp[0]); }
#line 12762 "parser.c"
    break;

  case 1362: /* x: LENGTH _of basic_literal  */
#line 6927 "parser.y"
                                                { yyval = cb_build_length (yyvsp[0]); }
#line 12768 "parser.c"
    break;

  case 1363: /* x: LENGTH _of function  */
#line 6928 "parser.y"
                                                { yyval = cb_build_length (yyvsp[0]); }
#line 12774 "parser.c"
    break;

  case 1364: /* x: ADDRESS _of prog_or_entry alnum_or_id  */
#line 6929 "parser.y"
                                                { yyval = cb_build_ppointer (yyvsp[0]); }
#line 12780 "parser.c"
    break;

  case 1365: /* x: ADDRESS _of identifier_1  */
#line 6930 "parser.y"
                                                { yyval = cb_build_address (yyvsp[0]); }
#line 12786 "parser.c"
    break;

  case 1370: /* arith_x: LENGTH _of identifier_1  */
#line 6938 "parser.y"
                                                { yyval = cb_build_length (yyvsp[0]); }
#line 12792 "parser.c"
    break;

  case 1371: /* arith_x: LENGTH _of basic_literal  */
#line 6939 "parser.y"
                                                { yyval = cb_build_length (yyvsp[0]); }
#line 12798 "parser.c"
    break;

  case 1372: /* arith_x: LENGTH _of function  */
#line 6940 "parser.y"
                                                { yyval = cb_build_length (yyvsp[0]); }
#line 12804 "parser.c"
    break;

  case 1378: /* alnum_or_id: identifier_1  */
#line 6952 "parser.y"
                        { yyval = yyvsp[0]; }
#line 12810 "parser.c"
    break;

  case 1379: /* alnum_or_id: "Literal"  */
#line 6953 "parser.y"
                        { yyval = yyvsp[0]; }
#line 12816 "parser.c"
    break;

  case 1391: /* num_id_or_lit: ZERO  */
#line 6987 "parser.y"
                                { yyval = cb_zero; }
#line 12822 "parser.c"
    break;

  case 1392: /* identifier: identifier_1  */
#line 6995 "parser.y"
                                { yyval = cb_build_identifier (yyvsp[0]); }
#line 12828 "parser.c"
    break;

  case 1393: /* identifier_1: qualified_word  */
#line 6999 "parser.y"
                                { yyval = yyvsp[0]; }
#line 12834 "parser.c"
    break;

  case 1394: /* identifier_1: qualified_word subref  */
#line 7000 "parser.y"
                                { yyval = yyvsp[-1]; }
#line 12840 "parser.c"
    break;

  case 1395: /* identifier_1: qualified_word refmod  */
#line 7001 "parser.y"
                                { yyval = yyvsp[-1]; }
#line 12846 "parser.c"
    break;

  case 1396: /* identifier_1: qualified_word subref refmod  */
#line 7002 "parser.y"
                                { yyval = yyvsp[-2]; }
#line 12852 "parser.c"
    break;

  case 1397: /* qualified_word: "Identifier"  */
#line 7006 "parser.y"
                                { yyval = yyvsp[0]; }
#line 12858 "parser.c"
    break;

  case 1398: /* qualified_word: "Identifier" in_of qualified_word  */
#line 7007 "parser.y"
                                { yyval = yyvsp[-2]; CB_REFERENCE (yyvsp[-2])->chain = yyvsp[0]; }
#line 12864 "parser.c"
    break;

  case 1399: /* subref: '(' exp_list ')'  */
#line 7012 "parser.y"
  {
	if (cb_ref (yyvsp[-3]) != cb_error_node) {
		yyval = yyvsp[-3];
		CB_REFERENCE (yyvsp[-3])->subs = cb_list_reverse (yyvsp[-1]);
	}
  }
#line 12875 "parser.c"
    break;

  case 1400: /* refmod: '(' exp ':' ')'  */
#line 7022 "parser.y"
  {
	if (cb_ref (yyvsp[-4]) != cb_error_node) {
		CB_REFERENCE (yyvsp[-4])->value = CB_TREE (cb_field (yyvsp[-4]));
		if (cb_tree_category (yyvsp[-4]) == CB_CATEGORY_NATIONAL ||
		    cb_tree_category (yyvsp[-4]) == CB_CATEGORY_NATIONAL_EDITED) {
			yyvsp[-2] = cb_build_binary_op (yyvsp[-2], '*', cb_int2);
			yyvsp[-2] = cb_build_binary_op (yyvsp[-2], '-', cb_int1);
		} else {
			CB_TREE (yyvsp[-4])->category = CB_CATEGORY_ALPHANUMERIC;
		}
		CB_REFERENCE (yyvsp[-4])->offset = yyvsp[-2];
	}
  }
#line 12893 "parser.c"
    break;

  case 1401: /* refmod: '(' exp ':' exp ')'  */
#line 7036 "parser.y"
  {
	if (cb_ref (yyvsp[-5]) != cb_error_node) {
		CB_REFERENCE (yyvsp[-5])->value = CB_TREE (cb_field (yyvsp[-5]));
		if (cb_tree_category (yyvsp[-5]) == CB_CATEGORY_NATIONAL ||
		    cb_tree_category (yyvsp[-5]) == CB_CATEGORY_NATIONAL_EDITED) {
			yyvsp[-3] = cb_build_binary_op (yyvsp[-3], '*', cb_int2);
			yyvsp[-3] = cb_build_binary_op (yyvsp[-3], '-', cb_int1);
			yyvsp[-1] = cb_build_binary_op (yyvsp[-1], '*', cb_int2);
		} else {
			CB_TREE (yyvsp[-5])->category = CB_CATEGORY_ALPHANUMERIC;
		}
		CB_REFERENCE (yyvsp[-5])->offset = yyvsp[-3];
		CB_REFERENCE (yyvsp[-5])->length = yyvsp[-1];
	}
  }
#line 12913 "parser.c"
    break;

  case 1402: /* integer: "Literal"  */
#line 7059 "parser.y"
  {
	if (cb_tree_category (yyvsp[0]) != CB_CATEGORY_NUMERIC) {
		cb_error_id (CB_DIAG_INTEGER_EXPECTED, _("Integer value expected"));
	} else if (CB_LITERAL (yyvsp[0])->sign < 0 || CB_LITERAL (yyvsp[0])->scale) {
		cb_error_id (CB_DIAG_INTEGER_EXPECTED, _("Integer value expected"));
	}
	yyval = yyvsp[0];
  }
#line 12926 "parser.c"
    break;

  case 1403: /* literal: basic_literal  */
#line 7070 "parser.y"
                                { yyval = yyvsp[0]; }
#line 12932 "parser.c"
    break;

  case 1404: /* literal: ALL basic_value  */
#line 7072 "parser.y"
  {
	yyval = yyvsp[0];
	if (CB_LITERAL_P (yyvsp[0])) {
		CB_LITERAL (yyvsp[0])->all = 1;
	}
  }
#line 12943 "parser.c"
    break;

  case 1405: /* basic_literal: basic_value  */
#line 7081 "parser.y"
                                { yyval = yyvsp[0]; }
#line 12949 "parser.c"
    break;

  case 1406: /* basic_literal: basic_literal '&' basic_value  */
#line 7082 "parser.y"
                                { yyval = cb_concat_literals (yyvsp[-2], yyvsp[0]); }
#line 12955 "parser.c"
    break;

  case 1407: /* basic_value: "Literal"  */
#line 7086 "parser.y"
                                { yyval = yyvsp[0]; }
#line 12961 "parser.c"
    break;

  case 1408: /* basic_value: SPACE  */
#line 7087 "parser.y"
                                { yyval = cb_space; }
#line 12967 "parser.c"
    break;

  case 1409: /* basic_value: ZERO  */
#line 7088 "parser.y"
                                { yyval = cb_zero; }
#line 12973 "parser.c"
    break;

  case 1410: /* basic_value: QUOTE  */
#line 7089 "parser.y"
                                { yyval = cb_quote; }
#line 12979 "parser.c"
    break;

  case 1411: /* basic_value: "HIGH-VALUE"  */
#line 7090 "parser.y"
                                { yyval = cb_high; }
#line 12985 "parser.c"
    break;

  case 1412: /* basic_value: "LOW-VALUE"  */
#line 7091 "parser.y"
                                { yyval = cb_low; }
#line 12991 "parser.c"
    break;

  case 1413: /* basic_value: "NULL"  */
#line 7092 "parser.y"
                                { yyval = cb_null; }
#line 12997 "parser.c"
    break;

  case 1414: /* function: "FUNCTION CURRENT-DATE" func_refmod  */
#line 7101 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-1], NULL, yyvsp[0]);
  }
#line 13005 "parser.c"
    break;

  case 1415: /* function: "FUNCTION WHEN-COMPILED" func_refmod  */
#line 7105 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-1], NULL, yyvsp[0]);
  }
#line 13013 "parser.c"
    break;

  case 1416: /* function: "FUNCTION UPPER-CASE" '(' exp ')' func_refmod  */
#line 7109 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-4], cb_list_init (yyvsp[-2]), yyvsp[0]);
  }
#line 13021 "parser.c"
    break;

  case 1417: /* function: "FUNCTION LOWER-CASE" '(' exp ')' func_refmod  */
#line 7113 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-4], cb_list_init (yyvsp[-2]), yyvsp[0]);
  }
#line 13029 "parser.c"
    break;

  case 1418: /* function: "FUNCTION REVERSE" '(' exp ')' func_refmod  */
#line 7117 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-4], cb_list_init (yyvsp[-2]), yyvsp[0]);
  }
#line 13037 "parser.c"
    break;

  case 1419: /* function: "FUNCTION CONCATENATE" '(' exp_list ')' func_refmod  */
#line 7121 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-4], yyvsp[-2], yyvsp[0]);
  }
#line 13045 "parser.c"
    break;

  case 1420: /* function: "FUNCTION SUBSTITUTE" '(' exp_list ')' func_refmod  */
#line 7125 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-4], yyvsp[-2], yyvsp[0]);
  }
#line 13053 "parser.c"
    break;

  case 1421: /* function: "FUNCTION SUBSTITUTE-CASE" '(' exp_list ')' func_refmod  */
#line 7129 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-4], yyvsp[-2], yyvsp[0]);
  }
#line 13061 "parser.c"
    break;

  case 1422: /* function: "FUNCTION TRIM" '(' trim_args ')' func_refmod  */
#line 7133 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-4], yyvsp[-2], yyvsp[0]);
  }
#line 13069 "parser.c"
    break;

  case 1423: /* function: "FUNCTION NUMVALC" '(' numvalc_args ')'  */
#line 7137 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-3], yyvsp[-1], NULL);
  }
#line 13077 "parser.c"
    break;

  case 1424: /* function: "FUNCTION LOCALE" '(' locale_dt_args ')' func_refmod  */
#line 7141 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-4], yyvsp[-2], yyvsp[0]);
  }
#line 13085 "parser.c"
    break;

  case 1425: /* function: "FUNCTION" func_args  */
#line 7145 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-1], yyvsp[0], NULL);
  }
#line 13093 "parser.c"
    break;

  case 1426: /* func_refmod: %empty  */
#line 7151 "parser.y"
                                { yyval = NULL; }
#line 13099 "parser.c"
    break;

  case 1427: /* func_refmod: '(' exp ':' ')'  */
#line 7152 "parser.y"
                                { yyval = cb_build_pair (yyvsp[-2], NULL); }
#line 13105 "parser.c"
    break;

  case 1428: /* func_refmod: '(' exp ':' exp ')'  */
#line 7153 "parser.y"
                                { yyval = cb_build_pair (yyvsp[-3], yyvsp[-1]); }
#line 13111 "parser.c"
    break;

  case 1429: /* func_args: %empty  */
#line 7157 "parser.y"
                                { yyval = NULL; }
#line 13117 "parser.c"
    break;

  case 1430: /* func_args: '(' list_func_args ')'  */
#line 7158 "parser.y"
                                { yyval = yyvsp[-1]; }
#line 13123 "parser.c"
    break;

  case 1431: /* list_func_args: %empty  */
#line 7162 "parser.y"
                                { yyval = NULL; }
#line 13129 "parser.c"
    break;

  case 1432: /* list_func_args: exp_list  */
#line 7163 "parser.y"
                                { yyval = yyvsp[0]; }
#line 13135 "parser.c"
    break;

  case 1433: /* trim_args: exp  */
#line 7169 "parser.y"
  {
	cb_tree	x;

	x = cb_list_init (yyvsp[0]);
	yyval = cb_list_add (x, cb_int0);
  }
#line 13146 "parser.c"
    break;

  case 1434: /* trim_args: exp e_sep LEADING  */
#line 7176 "parser.y"
  {
	cb_tree	x;

	x = cb_list_init (yyvsp[-2]);
	yyval = cb_list_add (x, cb_int1);
  }
#line 13157 "parser.c"
    break;

  case 1435: /* trim_args: exp e_sep TRAILING  */
#line 7183 "parser.y"
  {
	cb_tree	x;

	x = cb_list_init (yyvsp[-2]);
	yyval = cb_list_add (x, cb_int2);
  }
#line 13168 "parser.c"
    break;

  case 1436: /* numvalc_args: exp  */
#line 7193 "parser.y"
  {
	cb_tree	x;

	x = cb_list_init (yyvsp[0]);
	yyval = cb_list_add (x, cb_null);
  }
#line 13179 "parser.c"
    break;

  case 1437: /* numvalc_args: exp e_sep exp  */
#line 7200 "parser.y"
  {
	cb_tree	x;

	x = cb_list_init (yyvsp[-2]);
	yyval = cb_list_add (x, yyvsp[0]);
  }
#line 13190 "parser.c"
    break;

  case 1438: /* locale_dt_args: exp  */
#line 7210 "parser.y"
  {
	cb_tree	x;

	x = cb_list_init (yyvsp[0]);
	yyval = cb_list_add (x, cb_null);
  }
#line 13201 "parser.c"
    break;

  case 1439: /* locale_dt_args: exp e_sep reference  */
#line 7217 "parser.y"
  {
	cb_tree	x;

	x = cb_list_init (yyvsp[-2]);
	yyval = cb_list_add (x, cb_ref (yyvsp[0]));
  }
#line 13212 "parser.c"
    break;

  case 1440: /* not_const_word: %empty  */
#line 7230 "parser.y"
  {
	non_const_word = 1;
  }
#line 13220 "parser.c"
    break;

  case 1441: /* flag_all: %empty  */
#line 7240 "parser.y"
                                { yyval = cb_int0; }
#line 13226 "parser.c"
    break;

  case 1442: /* flag_all: ALL  */
#line 7241 "parser.y"
                                { yyval = cb_int1; }
#line 13232 "parser.c"
    break;

  case 1443: /* flag_duplicates: %empty  */
#line 7245 "parser.y"
                                { yyval = cb_int0; }
#line 13238 "parser.c"
    break;

  case 1444: /* flag_duplicates: with_dups  */
#line 7246 "parser.y"
                                { yyval = cb_int1; }
#line 13244 "parser.c"
    break;

  case 1445: /* flag_initialized: %empty  */
#line 7250 "parser.y"
                                { yyval = NULL; }
#line 13250 "parser.c"
    break;

  case 1446: /* flag_initialized: INITIALIZED  */
#line 7251 "parser.y"
                                { yyval = cb_int1; }
#line 13256 "parser.c"
    break;

  case 1447: /* flag_next: %empty  */
#line 7255 "parser.y"
                                { yyval = cb_int0; }
#line 13262 "parser.c"
    break;

  case 1448: /* flag_next: NEXT  */
#line 7256 "parser.y"
                                { yyval = cb_int1; }
#line 13268 "parser.c"
    break;

  case 1449: /* flag_next: PREVIOUS  */
#line 7257 "parser.y"
                                { yyval = cb_int2; }
#line 13274 "parser.c"
    break;

  case 1450: /* flag_not: %empty  */
#line 7261 "parser.y"
                                { yyval = cb_int0; }
#line 13280 "parser.c"
    break;

  case 1451: /* flag_not: NOT  */
#line 7262 "parser.y"
                                { yyval = cb_int1; }
#line 13286 "parser.c"
    break;

  case 1452: /* flag_optional: %empty  */
#line 7266 "parser.y"
                                { yyval = cb_int0; }
#line 13292 "parser.c"
    break;

  case 1453: /* flag_optional: OPTIONAL  */
#line 7267 "parser.y"
                                { yyval = cb_int1; }
#line 13298 "parser.c"
    break;

  case 1454: /* flag_rounded: %empty  */
#line 7271 "parser.y"
                                { yyval = cb_int0; }
#line 13304 "parser.c"
    break;

  case 1455: /* flag_rounded: ROUNDED  */
#line 7272 "parser.y"
                                { yyval = cb_int1; }
#line 13310 "parser.c"
    break;

  case 1456: /* flag_separate: %empty  */
#line 7276 "parser.y"
                                { yyval = cb_int0; }
#line 13316 "parser.c"
    break;

  case 1457: /* flag_separate: SEPARATE _character  */
#line 7277 "parser.y"
                                { yyval = cb_int1; }
#line 13322 "parser.c"
    break;

  case 1469: /* _also: ALSO  */
#line 7290 "parser.y"
                       { yyval = cb_int1; }
#line 13328 "parser.c"
    break;

  case 1498: /* _is: %empty  */
#line 7305 "parser.y"
                { yyval = NULL; }
#line 13334 "parser.c"
    break;

  case 1499: /* _is: IS  */
#line 7305 "parser.y"
                                    { yyval = cb_int1; }
#line 13340 "parser.c"
    break;

  case 1510: /* _literal: %empty  */
#line 7310 "parser.y"
                { yyval = NULL; }
#line 13346 "parser.c"
    break;

  case 1511: /* _literal: "Literal"  */
#line 7310 "parser.y"
                                         { yyval = yyvsp[0]; }
#line 13352 "parser.c"
    break;

  case 1556: /* exec_sql_statement: "EXEC SQL statement"  */
#line 7340 "parser.y"
  {
	cb_tree sql_node;
	/* 実際の埋め込み SQL (PROCEDURE DIVISION の EXEC SQL) を初めて検出した
	   時点で SQLCA を一度だけ暗黙に注入する。EXEC SQL INCLUDE SQLCA END-EXEC が
	   書かれていない場合はコンパイル時に警告する (INCLUDE SQLCA の有無は
	   前処理段で cb_sqlca_include_seen に記録される)。 */
	if (!esql_sqlca_injected) {
		esql_sqlca_injected = 1;
		esql_inject_sqlca ();
		if (!cb_sqlca_include_seen) {
			cb_warning_x_id (CB_DIAG_IMPLICIT_SQLCA, yyvsp[0],
				_("embedded SQL is used without 'EXEC SQL INCLUDE SQLCA END-EXEC'; SQLCA is declared implicitly"));
		}
	}
	BEGIN_STATEMENT ("EXEC SQL", 0);
	/* BEGIN_STATEMENT は cb_source_line (= END-EXEC 行) を入れる。
	   $1 のリテラルには scanner が EXEC SQL 開始行を入れているので、
	   そちらで上書きして「コメントは EXEC SQL の行を指す」ようにする。 */
	if (yyvsp[0]->source_line) {
		CB_TREE (current_statement)->source_line = yyvsp[0]->source_line;
	}
	sql_node = cb_parse_exec_sql ((char *)CB_LITERAL (yyvsp[0])->data);
	if (sql_node != cb_error_node) {
		current_statement->body =
			cb_list_add (current_statement->body, sql_node);
	}
  }
#line 13384 "parser.c"
    break;


#line 13388 "parser.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= TOKEN_EOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == TOKEN_EOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 7370 "parser.y"

