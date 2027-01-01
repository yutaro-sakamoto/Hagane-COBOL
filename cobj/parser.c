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
  YYSYMBOL_stop_literal = 969,             /* stop_literal  */
  YYSYMBOL_string_statement = 970,         /* string_statement  */
  YYSYMBOL_971_88 = 971,                   /* $@88  */
  YYSYMBOL_string_item_list = 972,         /* string_item_list  */
  YYSYMBOL_string_item = 973,              /* string_item  */
  YYSYMBOL_opt_with_pointer = 974,         /* opt_with_pointer  */
  YYSYMBOL_end_string = 975,               /* end_string  */
  YYSYMBOL_subtract_statement = 976,       /* subtract_statement  */
  YYSYMBOL_977_89 = 977,                   /* $@89  */
  YYSYMBOL_subtract_body = 978,            /* subtract_body  */
  YYSYMBOL_end_subtract = 979,             /* end_subtract  */
  YYSYMBOL_suppress_statement = 980,       /* suppress_statement  */
  YYSYMBOL__printing = 981,                /* _printing  */
  YYSYMBOL_terminate_statement = 982,      /* terminate_statement  */
  YYSYMBOL_983_90 = 983,                   /* $@90  */
  YYSYMBOL_transform_statement = 984,      /* transform_statement  */
  YYSYMBOL_985_91 = 985,                   /* $@91  */
  YYSYMBOL_unlock_statement = 986,         /* unlock_statement  */
  YYSYMBOL_987_92 = 987,                   /* $@92  */
  YYSYMBOL_opt_record = 988,               /* opt_record  */
  YYSYMBOL_unstring_statement = 989,       /* unstring_statement  */
  YYSYMBOL_990_93 = 990,                   /* $@93  */
  YYSYMBOL_unstring_delimited = 991,       /* unstring_delimited  */
  YYSYMBOL_unstring_delimited_list = 992,  /* unstring_delimited_list  */
  YYSYMBOL_unstring_delimited_item = 993,  /* unstring_delimited_item  */
  YYSYMBOL_unstring_into = 994,            /* unstring_into  */
  YYSYMBOL_unstring_into_item = 995,       /* unstring_into_item  */
  YYSYMBOL_unstring_into_delimiter = 996,  /* unstring_into_delimiter  */
  YYSYMBOL_unstring_into_count = 997,      /* unstring_into_count  */
  YYSYMBOL_unstring_tallying = 998,        /* unstring_tallying  */
  YYSYMBOL_end_unstring = 999,             /* end_unstring  */
  YYSYMBOL_use_statement = 1000,           /* use_statement  */
  YYSYMBOL_use_exception = 1001,           /* use_exception  */
  YYSYMBOL_use_global = 1002,              /* use_global  */
  YYSYMBOL_use_exception_target = 1003,    /* use_exception_target  */
  YYSYMBOL__after = 1004,                  /* _after  */
  YYSYMBOL__standard = 1005,               /* _standard  */
  YYSYMBOL_exception_or_error = 1006,      /* exception_or_error  */
  YYSYMBOL_exception_or_overflow = 1007,   /* exception_or_overflow  */
  YYSYMBOL_not_exception_or_overflow = 1008, /* not_exception_or_overflow  */
  YYSYMBOL__procedure = 1009,              /* _procedure  */
  YYSYMBOL_use_debugging = 1010,           /* use_debugging  */
  YYSYMBOL_use_debugging_target = 1011,    /* use_debugging_target  */
  YYSYMBOL_use_reporting = 1012,           /* use_reporting  */
  YYSYMBOL_write_statement = 1013,         /* write_statement  */
  YYSYMBOL_1014_94 = 1014,                 /* $@94  */
  YYSYMBOL_write_from = 1015,              /* write_from  */
  YYSYMBOL_write_option = 1016,            /* write_option  */
  YYSYMBOL_before_or_after = 1017,         /* before_or_after  */
  YYSYMBOL_write_handler = 1018,           /* write_handler  */
  YYSYMBOL_end_write = 1019,               /* end_write  */
  YYSYMBOL_on_accp_exception = 1020,       /* on_accp_exception  */
  YYSYMBOL_on_disp_exception = 1021,       /* on_disp_exception  */
  YYSYMBOL_opt_on_exception = 1022,        /* opt_on_exception  */
  YYSYMBOL_1023_95 = 1023,                 /* $@95  */
  YYSYMBOL_opt_not_on_exception = 1024,    /* opt_not_on_exception  */
  YYSYMBOL_1025_96 = 1025,                 /* $@96  */
  YYSYMBOL_on_size_error = 1026,           /* on_size_error  */
  YYSYMBOL_opt_on_size_error = 1027,       /* opt_on_size_error  */
  YYSYMBOL_1028_97 = 1028,                 /* $@97  */
  YYSYMBOL_opt_not_on_size_error = 1029,   /* opt_not_on_size_error  */
  YYSYMBOL_1030_98 = 1030,                 /* $@98  */
  YYSYMBOL_on_overflow = 1031,             /* on_overflow  */
  YYSYMBOL_opt_on_overflow = 1032,         /* opt_on_overflow  */
  YYSYMBOL_1033_99 = 1033,                 /* $@99  */
  YYSYMBOL_opt_not_on_overflow = 1034,     /* opt_not_on_overflow  */
  YYSYMBOL_1035_100 = 1035,                /* $@100  */
  YYSYMBOL_at_end = 1036,                  /* at_end  */
  YYSYMBOL_at_end_sentence = 1037,         /* at_end_sentence  */
  YYSYMBOL_1038_101 = 1038,                /* $@101  */
  YYSYMBOL_not_at_end_sentence = 1039,     /* not_at_end_sentence  */
  YYSYMBOL_1040_102 = 1040,                /* $@102  */
  YYSYMBOL_at_eop = 1041,                  /* at_eop  */
  YYSYMBOL_at_eop_sentence = 1042,         /* at_eop_sentence  */
  YYSYMBOL_1043_103 = 1043,                /* $@103  */
  YYSYMBOL_not_at_eop_sentence = 1044,     /* not_at_eop_sentence  */
  YYSYMBOL_1045_104 = 1045,                /* $@104  */
  YYSYMBOL_opt_invalid_key = 1046,         /* opt_invalid_key  */
  YYSYMBOL_invalid_key = 1047,             /* invalid_key  */
  YYSYMBOL_invalid_key_sentence = 1048,    /* invalid_key_sentence  */
  YYSYMBOL_1049_105 = 1049,                /* $@105  */
  YYSYMBOL_not_invalid_key_sentence = 1050, /* not_invalid_key_sentence  */
  YYSYMBOL_1051_106 = 1051,                /* $@106  */
  YYSYMBOL__opt_scroll_lines = 1052,       /* _opt_scroll_lines  */
  YYSYMBOL_condition = 1053,               /* condition  */
  YYSYMBOL_expr = 1054,                    /* expr  */
  YYSYMBOL_partial_expr = 1055,            /* partial_expr  */
  YYSYMBOL_1056_107 = 1056,                /* $@107  */
  YYSYMBOL_expr_tokens = 1057,             /* expr_tokens  */
  YYSYMBOL_expr_token = 1058,              /* expr_token  */
  YYSYMBOL_eq = 1059,                      /* eq  */
  YYSYMBOL_gt = 1060,                      /* gt  */
  YYSYMBOL_lt = 1061,                      /* lt  */
  YYSYMBOL_ge = 1062,                      /* ge  */
  YYSYMBOL_le = 1063,                      /* le  */
  YYSYMBOL_exp_list = 1064,                /* exp_list  */
  YYSYMBOL_e_sep = 1065,                   /* e_sep  */
  YYSYMBOL_exp = 1066,                     /* exp  */
  YYSYMBOL_linage_counter = 1067,          /* linage_counter  */
  YYSYMBOL_arithmetic_x_list = 1068,       /* arithmetic_x_list  */
  YYSYMBOL_arithmetic_x = 1069,            /* arithmetic_x  */
  YYSYMBOL_record_name = 1070,             /* record_name  */
  YYSYMBOL_table_name = 1071,              /* table_name  */
  YYSYMBOL_file_name_list = 1072,          /* file_name_list  */
  YYSYMBOL_file_name = 1073,               /* file_name  */
  YYSYMBOL_mnemonic_name_list = 1074,      /* mnemonic_name_list  */
  YYSYMBOL_mnemonic_name = 1075,           /* mnemonic_name  */
  YYSYMBOL_procedure_name_list = 1076,     /* procedure_name_list  */
  YYSYMBOL_procedure_name = 1077,          /* procedure_name  */
  YYSYMBOL_label = 1078,                   /* label  */
  YYSYMBOL_integer_label = 1079,           /* integer_label  */
  YYSYMBOL_reference_list = 1080,          /* reference_list  */
  YYSYMBOL_reference = 1081,               /* reference  */
  YYSYMBOL_no_reference_list = 1082,       /* no_reference_list  */
  YYSYMBOL_opt_reference = 1083,           /* opt_reference  */
  YYSYMBOL_reference_or_literal = 1084,    /* reference_or_literal  */
  YYSYMBOL_undefined_word = 1085,          /* undefined_word  */
  YYSYMBOL_target_x_list = 1086,           /* target_x_list  */
  YYSYMBOL_target_x = 1087,                /* target_x  */
  YYSYMBOL_x_list = 1088,                  /* x_list  */
  YYSYMBOL_x = 1089,                       /* x  */
  YYSYMBOL_arith_x = 1090,                 /* arith_x  */
  YYSYMBOL_prog_or_entry = 1091,           /* prog_or_entry  */
  YYSYMBOL_alnum_or_id = 1092,             /* alnum_or_id  */
  YYSYMBOL_simple_value = 1093,            /* simple_value  */
  YYSYMBOL_simple_all_value = 1094,        /* simple_all_value  */
  YYSYMBOL_id_or_lit = 1095,               /* id_or_lit  */
  YYSYMBOL_id_or_lit_or_func = 1096,       /* id_or_lit_or_func  */
  YYSYMBOL_num_id_or_lit = 1097,           /* num_id_or_lit  */
  YYSYMBOL_identifier = 1098,              /* identifier  */
  YYSYMBOL_identifier_1 = 1099,            /* identifier_1  */
  YYSYMBOL_qualified_word = 1100,          /* qualified_word  */
  YYSYMBOL_subref = 1101,                  /* subref  */
  YYSYMBOL_refmod = 1102,                  /* refmod  */
  YYSYMBOL_integer = 1103,                 /* integer  */
  YYSYMBOL_literal = 1104,                 /* literal  */
  YYSYMBOL_basic_literal = 1105,           /* basic_literal  */
  YYSYMBOL_basic_value = 1106,             /* basic_value  */
  YYSYMBOL_function = 1107,                /* function  */
  YYSYMBOL_func_refmod = 1108,             /* func_refmod  */
  YYSYMBOL_func_args = 1109,               /* func_args  */
  YYSYMBOL_list_func_args = 1110,          /* list_func_args  */
  YYSYMBOL_trim_args = 1111,               /* trim_args  */
  YYSYMBOL_numvalc_args = 1112,            /* numvalc_args  */
  YYSYMBOL_locale_dt_args = 1113,          /* locale_dt_args  */
  YYSYMBOL_not_const_word = 1114,          /* not_const_word  */
  YYSYMBOL_flag_all = 1115,                /* flag_all  */
  YYSYMBOL_flag_duplicates = 1116,         /* flag_duplicates  */
  YYSYMBOL_flag_initialized = 1117,        /* flag_initialized  */
  YYSYMBOL_flag_next = 1118,               /* flag_next  */
  YYSYMBOL_flag_not = 1119,                /* flag_not  */
  YYSYMBOL_flag_optional = 1120,           /* flag_optional  */
  YYSYMBOL_flag_rounded = 1121,            /* flag_rounded  */
  YYSYMBOL_flag_separate = 1122,           /* flag_separate  */
  YYSYMBOL_in_of = 1123,                   /* in_of  */
  YYSYMBOL_records = 1124,                 /* records  */
  YYSYMBOL_with_dups = 1125,               /* with_dups  */
  YYSYMBOL_coll_sequence = 1126,           /* coll_sequence  */
  YYSYMBOL__advancing = 1127,              /* _advancing  */
  YYSYMBOL__also = 1128,                   /* _also  */
  YYSYMBOL__are = 1129,                    /* _are  */
  YYSYMBOL__area = 1130,                   /* _area  */
  YYSYMBOL__as = 1131,                     /* _as  */
  YYSYMBOL__at = 1132,                     /* _at  */
  YYSYMBOL__binary = 1133,                 /* _binary  */
  YYSYMBOL__by = 1134,                     /* _by  */
  YYSYMBOL__character = 1135,              /* _character  */
  YYSYMBOL__characters = 1136,             /* _characters  */
  YYSYMBOL__contains = 1137,               /* _contains  */
  YYSYMBOL__data = 1138,                   /* _data  */
  YYSYMBOL__file = 1139,                   /* _file  */
  YYSYMBOL__for = 1140,                    /* _for  */
  YYSYMBOL__from = 1141,                   /* _from  */
  YYSYMBOL__in = 1142,                     /* _in  */
  YYSYMBOL__is = 1143,                     /* _is  */
  YYSYMBOL__is_are = 1144,                 /* _is_are  */
  YYSYMBOL__key = 1145,                    /* _key  */
  YYSYMBOL__line_or_lines = 1146,          /* _line_or_lines  */
  YYSYMBOL__lines = 1147,                  /* _lines  */
  YYSYMBOL__literal = 1148,                /* _literal  */
  YYSYMBOL__mode = 1149,                   /* _mode  */
  YYSYMBOL__number = 1150,                 /* _number  */
  YYSYMBOL__of = 1151,                     /* _of  */
  YYSYMBOL__on = 1152,                     /* _on  */
  YYSYMBOL__in_order = 1153,               /* _in_order  */
  YYSYMBOL__other = 1154,                  /* _other  */
  YYSYMBOL__program = 1155,                /* _program  */
  YYSYMBOL__record = 1156,                 /* _record  */
  YYSYMBOL__right = 1157,                  /* _right  */
  YYSYMBOL__set = 1158,                    /* _set  */
  YYSYMBOL__sign = 1159,                   /* _sign  */
  YYSYMBOL__sign_is = 1160,                /* _sign_is  */
  YYSYMBOL__size = 1161,                   /* _size  */
  YYSYMBOL__status = 1162,                 /* _status  */
  YYSYMBOL__tape = 1163,                   /* _tape  */
  YYSYMBOL__than = 1164,                   /* _than  */
  YYSYMBOL__then = 1165,                   /* _then  */
  YYSYMBOL__times = 1166,                  /* _times  */
  YYSYMBOL__to = 1167,                     /* _to  */
  YYSYMBOL__when = 1168,                   /* _when  */
  YYSYMBOL__with = 1169,                   /* _with  */
  YYSYMBOL_exec_sql_statement = 1170       /* exec_sql_statement  */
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
#define YYLAST   5521

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  464
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  707
/* YYNRULES -- Number of rules.  */
#define YYNRULES  1562
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  2300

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
    5888,  5889,  5898,  5898,  5903,  5903,  5912,  5913,  5914,  5918,
    5919,  5920,  5921,  5922,  5923,  5932,  5932,  5941,  5942,  5946,
    5947,  5948,  5952,  5953,  5957,  5958,  5967,  5967,  5973,  5977,
    5981,  5988,  5989,  5998,  6005,  6006,  6014,  6014,  6027,  6027,
    6043,  6043,  6052,  6054,  6055,  6064,  6064,  6074,  6075,  6080,
    6081,  6086,  6093,  6094,  6099,  6106,  6107,  6111,  6112,  6116,
    6117,  6121,  6122,  6131,  6132,  6133,  6137,  6161,  6164,  6172,
    6182,  6187,  6192,  6197,  6204,  6205,  6208,  6209,  6213,  6213,
    6217,  6217,  6221,  6221,  6224,  6225,  6229,  6236,  6237,  6241,
    6253,  6253,  6270,  6271,  6276,  6279,  6283,  6287,  6294,  6295,
    6298,  6299,  6300,  6304,  6305,  6318,  6326,  6333,  6335,  6334,
    6344,  6346,  6345,  6360,  6364,  6366,  6365,  6376,  6378,  6377,
    6394,  6400,  6402,  6401,  6411,  6413,  6412,  6428,  6433,  6438,
    6448,  6447,  6459,  6458,  6474,  6479,  6484,  6494,  6493,  6505,
    6504,  6519,  6520,  6524,  6529,  6534,  6544,  6543,  6555,  6554,
    6571,  6574,  6586,  6593,  6600,  6600,  6610,  6611,  6613,  6614,
    6615,  6616,  6617,  6618,  6620,  6621,  6622,  6623,  6624,  6625,
    6627,  6628,  6630,  6631,  6632,  6635,  6637,  6638,  6639,  6641,
    6642,  6643,  6645,  6646,  6648,  6649,  6650,  6651,  6652,  6654,
    6655,  6656,  6657,  6658,  6659,  6661,  6662,  6663,  6664,  6665,
    6666,  6668,  6669,  6672,  6672,  6672,  6673,  6673,  6674,  6674,
    6675,  6675,  6675,  6676,  6676,  6676,  6681,  6682,  6685,  6686,
    6687,  6691,  6692,  6693,  6694,  6695,  6696,  6697,  6698,  6699,
    6710,  6722,  6737,  6738,  6743,  6749,  6771,  6791,  6795,  6811,
    6825,  6826,  6831,  6837,  6838,  6843,  6852,  6853,  6854,  6858,
    6869,  6870,  6874,  6884,  6885,  6889,  6890,  6894,  6895,  6901,
    6921,  6922,  6926,  6927,  6931,  6932,  6936,  6937,  6938,  6939,
    6940,  6941,  6942,  6943,  6944,  6948,  6949,  6950,  6951,  6952,
    6953,  6954,  6958,  6959,  6963,  6964,  6968,  6969,  6973,  6974,
    6985,  6986,  6990,  6991,  6992,  6996,  6997,  6998,  7006,  7010,
    7011,  7012,  7013,  7017,  7018,  7022,  7032,  7046,  7069,  7081,
    7082,  7092,  7093,  7097,  7098,  7099,  7100,  7101,  7102,  7103,
    7111,  7115,  7119,  7123,  7127,  7131,  7135,  7139,  7143,  7147,
    7151,  7155,  7162,  7163,  7164,  7168,  7169,  7173,  7174,  7179,
    7186,  7193,  7203,  7210,  7220,  7227,  7241,  7251,  7252,  7256,
    7257,  7261,  7262,  7266,  7267,  7268,  7272,  7273,  7277,  7278,
    7282,  7283,  7287,  7288,  7295,  7295,  7296,  7296,  7297,  7297,
    7298,  7298,  7300,  7300,  7301,  7301,  7302,  7302,  7303,  7303,
    7304,  7304,  7305,  7305,  7306,  7306,  7307,  7307,  7308,  7308,
    7309,  7309,  7310,  7310,  7311,  7311,  7312,  7312,  7313,  7313,
    7314,  7314,  7315,  7315,  7316,  7316,  7317,  7317,  7317,  7318,
    7318,  7319,  7319,  7319,  7320,  7320,  7321,  7321,  7322,  7322,
    7323,  7323,  7324,  7324,  7325,  7325,  7326,  7326,  7326,  7327,
    7327,  7328,  7328,  7329,  7329,  7330,  7330,  7331,  7331,  7332,
    7332,  7333,  7333,  7333,  7334,  7334,  7335,  7335,  7336,  7336,
    7337,  7337,  7338,  7338,  7339,  7339,  7340,  7340,  7342,  7342,
    7343,  7343,  7350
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
  "stop_returning", "stop_literal", "string_statement", "$@88",
  "string_item_list", "string_item", "opt_with_pointer", "end_string",
  "subtract_statement", "$@89", "subtract_body", "end_subtract",
  "suppress_statement", "_printing", "terminate_statement", "$@90",
  "transform_statement", "$@91", "unlock_statement", "$@92", "opt_record",
  "unstring_statement", "$@93", "unstring_delimited",
  "unstring_delimited_list", "unstring_delimited_item", "unstring_into",
  "unstring_into_item", "unstring_into_delimiter", "unstring_into_count",
  "unstring_tallying", "end_unstring", "use_statement", "use_exception",
  "use_global", "use_exception_target", "_after", "_standard",
  "exception_or_error", "exception_or_overflow",
  "not_exception_or_overflow", "_procedure", "use_debugging",
  "use_debugging_target", "use_reporting", "write_statement", "$@94",
  "write_from", "write_option", "before_or_after", "write_handler",
  "end_write", "on_accp_exception", "on_disp_exception",
  "opt_on_exception", "$@95", "opt_not_on_exception", "$@96",
  "on_size_error", "opt_on_size_error", "$@97", "opt_not_on_size_error",
  "$@98", "on_overflow", "opt_on_overflow", "$@99", "opt_not_on_overflow",
  "$@100", "at_end", "at_end_sentence", "$@101", "not_at_end_sentence",
  "$@102", "at_eop", "at_eop_sentence", "$@103", "not_at_eop_sentence",
  "$@104", "opt_invalid_key", "invalid_key", "invalid_key_sentence",
  "$@105", "not_invalid_key_sentence", "$@106", "_opt_scroll_lines",
  "condition", "expr", "partial_expr", "$@107", "expr_tokens",
  "expr_token", "eq", "gt", "lt", "ge", "le", "exp_list", "e_sep", "exp",
  "linage_counter", "arithmetic_x_list", "arithmetic_x", "record_name",
  "table_name", "file_name_list", "file_name", "mnemonic_name_list",
  "mnemonic_name", "procedure_name_list", "procedure_name", "label",
  "integer_label", "reference_list", "reference", "no_reference_list",
  "opt_reference", "reference_or_literal", "undefined_word",
  "target_x_list", "target_x", "x_list", "x", "arith_x", "prog_or_entry",
  "alnum_or_id", "simple_value", "simple_all_value", "id_or_lit",
  "id_or_lit_or_func", "num_id_or_lit", "identifier", "identifier_1",
  "qualified_word", "subref", "refmod", "integer", "literal",
  "basic_literal", "basic_value", "function", "func_refmod", "func_args",
  "list_func_args", "trim_args", "numvalc_args", "locale_dt_args",
  "not_const_word", "flag_all", "flag_duplicates", "flag_initialized",
  "flag_next", "flag_not", "flag_optional", "flag_rounded",
  "flag_separate", "in_of", "records", "with_dups", "coll_sequence",
  "_advancing", "_also", "_are", "_area", "_as", "_at", "_binary", "_by",
  "_character", "_characters", "_contains", "_data", "_file", "_for",
  "_from", "_in", "_is", "_is_are", "_key", "_line_or_lines", "_lines",
  "_literal", "_mode", "_number", "_of", "_on", "_in_order", "_other",
  "_program", "_record", "_right", "_set", "_sign", "_sign_is", "_size",
  "_status", "_tape", "_than", "_then", "_times", "_to", "_when", "_with",
  "exec_sql_statement", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-1761)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1561)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
   -1761,   271,   532, -1761,   276,   353,   112, -1761, -1761, -1761,
     522,   522,   348,   348, -1761, -1761,   568, -1761, -1761, -1761,
   -1761,   844,   844,   443,   821,   821,   681,   477, -1761,   871,
     841, -1761, -1761, -1761, -1761,   -76,   656,  1038,   538,   733,
     733, -1761,   641,   216,   648,   671,   766,   676, -1761,   292,
    1018,   842,  1021, -1761,   -65, -1761, -1761,   852, -1761, -1761,
   -1761,   742, -1761, -1761, -1761,   855,   774, -1761,    94, -1761,
      34,   522,   348, -1761, -1761, -1761, -1761,   908, -1761,  1064,
     125,   785,   882,  1011,   811, -1761, -1761,   917,   348, -1761,
   -1761, -1761,   810,   837,   849,   865,   866, -1761, -1761, -1761,
   -1761, -1761,   949,   869,  1115,  1167,   925,   -82, -1761,   -30,
   -1761, -1761, -1761,    51, -1761, -1761,   880,   979,  1105, -1761,
     395,   409, -1761,    74,    74,   900,   887,   892,   821, -1761,
     545,  1169,    39,  1738,  1069, -1761, -1761,   898, -1761,  1076,
    1080,   958,  1086,   962, -1761,   972, -1761, -1761, -1761,  1344,
   -1761, -1761, -1761, -1761, -1761, -1761,   913,  1019,  1050, -1761,
     811, -1761, -1761,   929, -1761, -1761,    96, -1761,  -157,   -72,
     130, -1761, -1761, -1761, -1761,  1012,  1172, -1761,   416, -1761,
     668, -1761, -1761, -1761, -1761,   170,   128, -1761,   -51, -1761,
   -1761, -1761,   927,  -172,  1286,   954,  1172,  1172,   954,  1025,
    1028,  1172,  1172,  1172,  1172,  1172,   954,  1172,  1360,  1172,
   -1761,   934, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761,   954,   949,   125,   975, -1761,
     975,   975, -1761,  1187,   975, -1761,  1341, -1761,  1255,   395,
     409, -1761,   980,  1082,  1088,   409,   990,   397, -1761,   947,
     129, -1761,  1172,  1075,  1158, -1761, -1761,  1340,   733,  1172,
    1220, -1761,   744, -1761, -1761,  1098, -1761,  1172,  1246, -1761,
      49, -1761, -1761, -1761, -1761,  1008,  1221, -1761, -1761,   954,
     954,  1172,  1172, -1761,  1172,   975,  1401,   954,   954,   975,
    1172,   975, -1761,   954,    -7, -1761, -1761, -1761, -1761,   434,
     975, -1761, -1761,   975,  1191,  1065,  1194, -1761,   811, -1761,
     811, -1761, -1761,   409, -1761,  1023,  1121, -1761, -1761, -1761,
   -1761, -1761,   947, -1761, -1761, -1761,   -50,   -31, -1761, -1761,
    1341,  1172,   902,   902,  1172,    -3,  1231,  1172,  1459,  1206,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761,   489,   638,  1172, -1761,  1043,  1030, -1761,   842,  1220,
   -1761, -1761, -1761, -1761,   975, -1761, -1761, -1761, -1761, -1761,
    1172, -1761, -1761,   673,   975,  1252, -1761, -1761, -1761, -1761,
   -1761,   975, -1761, -1761,    56, -1761, -1761,   948, -1761, -1761,
   -1761, -1761,   975, -1761,   975,  1209,   975,   811, -1761,  1190,
     811, -1761, -1761,   409, -1761,  1052, -1761, -1761,  1418, -1761,
    1427, -1761, -1761,  1220,  1081,  1172,  1459,   975,   -61,   -86,
    1220,  1090, -1761,  1172,  1087, -1761,  1087,   -56, -1761, -1761,
   -1761, -1761, -1761,  1220, -1761, -1761, -1761,   439,    16, -1761,
    1267, -1761, -1761, -1761, -1761, -1761, -1761, -1761,   673, -1761,
    1128, -1761, -1761, -1761, -1761, -1761, -1761,  1220, -1761, -1761,
     948, -1761,  1147, -1761,   933, -1761,   975,   975,   975, -1761,
    1220, -1761, -1761, -1761,  1218, -1761, -1761,    93,  1101,  1134,
   -1761, -1761, -1761,   975, -1761, -1761, -1761, -1761, -1761, -1761,
    1304,    48,  1339,  1106, -1761, -1761, -1761,  1172,  1172, -1761,
   -1761,  2691,   348, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,  1047, -1761,
      57, -1761,   673,  1220, -1761, -1761, -1761,  1172,   948, -1761,
    1231,  1234,  1137, -1761,  1186,  1231,  1336,  1172,  1500,   448,
     139,   805, -1761,  1117, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761,  1175, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761,  1172,   975, -1761,  1087, -1761,  1218,
   -1761, -1761,  2423,  1534,  1379,   121, -1761,  1220,    66, -1761,
   -1761, -1761,  1220, -1761, -1761,  1197, -1761,   -28,   -28,  2953,
   -1761,  1116, -1761, -1761, -1761, -1761,  1223,  3578,  1133, -1761,
   -1761,  1047, -1761, -1761,   954, -1761,  1172,  1336, -1761,   507,
   -1761,  1172, -1761,  1172,   751, -1761,  1172, -1761,  1172,  1217,
    1172,  1172, -1761,  1344,   233,  1172,  1142, -1761, -1761, -1761,
    1369, -1761, -1761,   295,   590,   666,   669,   682,  1153, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,  1249, -1761,
   -1761,  1220, -1761, -1761, -1761, -1761,   975,   975,  1382, -1761,
   -1761, -1761,    -8, -1761, -1761, -1761,  1172,  1172,   975, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761,   714,   -36, -1761,
     786, -1761,   289, -1761, -1761, -1761, -1761,    70,  1360, -1761,
      72, -1761, -1761, -1761, -1761,  1489, -1761,  1363, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,  1196, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761,  1137, -1761,  1988, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761,   966, -1761, -1761,
    1296, -1761, -1761, -1761, -1761,   815, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761,  1103, -1761, -1761,   283,  1172, -1761,
   -1761,   102,   133,   975,  1566, -1761, -1761,   -86,  1224, -1761,
     975,   975, -1761,  1319,  1319,  1326, -1761,   975, -1761,    97,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761,  1161, -1761, -1761,  1210, -1761,  1155,  1212, -1761,
   -1761, -1761, -1761,  3181,   289,  1435, -1761,  1589, -1761,  1256,
    1256,   673,  1086,  1086, -1761, -1761,  1154, -1761,   289, -1761,
    1219, -1761, -1761, -1761, -1761, -1761,    35,  1447, -1761, -1761,
    1134,  1220,  1170, -1761,  1173,   975,  4006,  1181,   313,  1386,
    1619, -1761,  4611,   811,  1225,  4634,  4611,  1396,   602,   722,
      54,   975, -1761, -1761,  1497, -1761,    54,   975,   946,   975,
    4027,  4611, -1761,  2176,   811,   975,   811,   975,    79,    80,
     975,   811, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
    4118,  4206, -1761, -1761,   975,   975,   811,   975, -1761,   251,
    1527,   975, -1761, -1761, -1761, -1761, -1761, -1761,  1618, -1761,
   -1761, -1761, -1761, -1761,   975,   -24,   108,    89,  1195, -1761,
    1195, -1761, -1761, -1761, -1761,   100, -1761, -1761, -1761, -1761,
   -1761,   975,  1172,  1465,  1465,   121, -1761, -1761, -1761, -1761,
    1451, -1761,  1220,  1238,  5062,  1182, -1761,   975, -1761, -1761,
    4611,  1407, -1761,  1500, -1761, -1761, -1761,   975,   975,   673,
    1153, -1761,   289,   -86,   -86,  1614,  1360, -1761, -1761, -1761,
    1523,   623,  1086,  1192,   975,  1198,  1199,  1086,   434,  1200,
    1203,  1207,  1208,  1211,  1214,  1216,  1226,  1198,  1525, -1761,
    4318, -1761, -1761, -1761, -1761,  1449, -1761,  1599, -1761, -1761,
   -1761,   313, -1761,  1262, -1761,   434, -1761, -1761,  1235, -1761,
   -1761, -1761,   352,   811,  1541,  1436, -1761,  1328,  1359,   811,
     883,  1550,  1684,   944,  1070,  1553,   558,  1235, -1761, -1761,
      45, -1761, -1761, -1761,  1583, -1761, -1761, -1761,  1086,    54,
   -1761, -1761, -1761, -1761, -1761,  1288, -1761,    85,   975, -1761,
      18, -1761, -1761, -1761, -1761, -1761,  4611, -1761,  1291,  1552,
    1642,   857, -1761,  1293, -1761,  3710,  1558,   693,  1297,  1298,
     200,  1301,   396,  1519, -1761,  1359,  1519,   975,  1559,  1269,
   -1761,   534, -1761, -1761, -1761, -1761, -1761,  1455, -1761,    54,
   -1761,   -94, -1761,    63, -1761, -1761,   358, -1761,  1658,  2242,
   -1761, -1761,   975,  1562,  4403,   975,  1531,   930,  1601, -1761,
    1383,  1337,  1080,  1519,  1103,   100, -1761,  1276, -1761,   975,
     369, -1761, -1761, -1761,  1172,  1598, -1761, -1761, -1761, -1761,
   -1761, -1761,   352, -1761, -1761,   975, -1761,  1220,  1495, -1761,
   -1761, -1761,  1609,  1086,  5062,  5062,  5062,    10,   953, -1761,
   -1761, -1761,  1154, -1761,  5062, -1761, -1761,  1675, -1761, -1761,
   -1761, -1761, -1761,  1361, -1761, -1761,  1304,   -86,  1613, -1761,
   -1761,   534,  1132,  1289,    73,   -32,  5062,  1329,  5062, -1761,
    5062, -1761,  3819,  1287,  5062,  5062,  5062,  5062,  5062,  5062,
    5062,  5062, -1761, -1761, -1761,  4611,  1546, -1761, -1761,  1394,
    1449,  3620,  3263, -1761,  1428,  1502, -1761,   371, -1761, -1761,
   -1761,   597, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761,   427,   811, -1761, -1761,   474,  1573,  1573,  1573,  1573,
   -1761, -1761,  4611,  4611, -1761, -1761,   162,  1605,   825, -1761,
    1302,   602, -1761,   975, -1761,   106, -1761, -1761,   864,  1570,
   -1761,   534,   132, -1761,    18, -1761, -1761, -1761, -1761,    59,
    1343,    54, -1761, -1761,  4611, -1761, -1761, -1761, -1761,  1376,
   -1761, -1761, -1761, -1761,   975,   313, -1761,   879, -1761, -1761,
    1359,   352, -1761,  1537,   604,   598, -1761, -1761,   975,   598,
    1345, -1761,  1154, -1761, -1761,    53,   948, -1761, -1761,  3079,
   -1761,  1705,  1538,  4611,  4611, -1761,  4426,   975, -1761,  1575,
   -1761, -1761,  4611,   534, -1761, -1761, -1761,  1658,  1547,   975,
   -1761,   987,    52,   604, -1761, -1761, -1761,   975, -1761,  1478,
   -1761, -1761, -1761,   114,   975, -1761,   975,  1567,   819,   -31,
   -1761,  1080,   877,  3819,  1306,  1306,   982, -1761, -1761, -1761,
    5062,  5062,  5062,  5062,  5062,  5062,  4865,   953,  4611, -1761,
    1137, -1761,  1304,  1080, -1761, -1761, -1761,  1573, -1761, -1761,
    1312,  1316, -1761,   534,  1573,  1549, -1761, -1761, -1761, -1761,
    1940,  1573,  1498,  1498,  1498,   103,  1532, -1761, -1761,   406,
   -1761,    11,  1000,   975,   969,    31,  1311, -1761,  1154, -1761,
   -1761,   143,  1313,  1062,   640,  1314,  1094,    65,    82,   655,
    1318,  1113,  4529,   423,  4611,    54, -1761,  1439, -1761, -1761,
   -1761, -1761, -1761,  1137, -1761, -1761,  1393, -1761, -1761,  1393,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761,  1389,   313, -1761,   165,   975,   975,   647,
   -1761, -1761, -1761,   417,   894,  1420, -1761, -1761,  1663, -1761,
    1530, -1761,    46,  1366,  1573,  1528, -1761, -1761,  1533, -1761,
   -1761, -1761,  1615,  4529,   440, -1761, -1761, -1761,  3167, -1761,
    1403, -1761, -1761, -1761, -1761, -1761,   162, -1761, -1761, -1761,
    1080, -1761, -1761, -1761,  1137, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761,  1470,  1137, -1761,  1402, -1761,  1755, -1761, -1761,
   -1761,   916, -1761,   534,  1114, -1761,   170,    29,   211,    54,
      54,  4529,   600,  1117,   811,  1668, -1761, -1761,  1799, -1761,
    1628, -1761, -1761, -1761, -1761,  1537, -1761,   975,    83,   427,
     903,  1371,  1685, -1761,  1372,   534,   782, -1761,   406, -1761,
   -1761, -1761,  4611,  1172,   427, -1761, -1761, -1761, -1761,   355,
     975,  4529,   645,  1409,  1804,   975,   575, -1761, -1761, -1761,
    1508,  1510, -1761, -1761,   879,   114, -1761,   354, -1761, -1761,
   -1761, -1761,  1172,  1643, -1761, -1761,  1220, -1761,   975, -1761,
   -1761,  1658, -1761,  1620, -1761,   211,  1336,   211, -1761,  1154,
   -1761, -1761,  1000,   777,   777,  1306,  1306,  1306, -1761,  1125,
   -1761,  1416, -1761,   975, -1761,  1533, -1761, -1761,  1573, -1761,
   -1761, -1761,  1172, -1761, -1761,  1172, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761,   -16, -1761, -1761, -1761,  1940, -1761, -1761,
   -1761,   352,   352,   352, -1761, -1761, -1761, -1761, -1761,  1198,
    1328,  4934, -1761,   975,  1198,  1198,  5062, -1761,  1198,  1198,
    1198,   124,  1198,  1198, -1761, -1761,  1561,  4529, -1761,    54,
   -1761, -1761,   617,   764, -1761, -1761,  3931, -1761,   -85,     4,
   -1761, -1761, -1761, -1761,  1004, -1761,  1492, -1761,  1482, -1761,
   -1761, -1761, -1761, -1761, -1761,  -126,  -126,  -126,  -126,  1172,
   -1761, -1761, -1761, -1761,  1136,  1172, -1761, -1761, -1761, -1761,
      30, -1761,  1366, -1761, -1761, -1761, -1761, -1761, -1761,  4611,
   -1761,  4611,   162, -1761, -1761, -1761,  3167, -1761,   975,  1702,
    1395,   895,  1721,  1397,   184,   534, -1761, -1761,  1784, -1761,
   -1761, -1761, -1761,  1114, -1761,  1661, -1761,  1172,  1554, -1761,
   -1761,  1336,    54, -1761,  4611,   233,   625, -1761, -1761, -1761,
     975,  4611,   803, -1761, -1761, -1761,  1697,  1577, -1761,  1699,
   -1761,  1602, -1761, -1761, -1761, -1761,  1372, -1761, -1761, -1761,
    1582,  1701,  1563,  1548,  1328, -1761,  4611,   184, -1761,  1569,
   -1761,   534, -1761,  1734,  1457, -1761, -1761,  1080, -1761,   915,
    1847, -1761,   985, -1761, -1761, -1761,  1220,  1741,  1639,  1794,
    4854, -1761,  1421, -1761, -1761, -1761,  1172, -1761, -1761, -1761,
    1172, -1761, -1761, -1761, -1761,   250,   250,    22,    22, -1761,
   -1761, -1761, -1761, -1761,  1420, -1761,  1135, -1761, -1761, -1761,
    1000, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761,  1137,  1706,  1137,  1708, -1761, -1761,  4611,
   -1761, -1761, -1761, -1761, -1761,  1736, -1761, -1761, -1761, -1761,
   -1761, -1761,  1573,  1573,  1573,  1573,   250, -1761, -1761,   250,
      22,    22, -1761, -1761, -1761,  4529,  1542,  4529,  1543, -1761,
   -1761, -1761, -1761, -1761,  1730, -1761,   895, -1761,  1767, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761,   184,   879, -1761, -1761,
     879,   -73,   975, -1761,  1172,  4529, -1761, -1761,   936,  3792,
   -1761,  1825,  1636,  1659,   138, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,   975,   813,
   -1761, -1761, -1761,  1737,  1621,   975,  1420,  4529, -1761,  1804,
   -1761,  1339,  1786,  1339,  1563,   364, -1761, -1761,  1743, -1761,
    1622, -1761, -1761, -1761,   393, -1761, -1761,  1172,  1805,  1674,
   -1761,  1005, -1761,  1694,  1009,  1459,  1707,  1460,  1172,  1086,
    1172, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761,  1511, -1761, -1761, -1761,   708, -1761,
   -1761, -1761,  1421, -1761,   975,   289, -1761, -1761, -1761, -1761,
   -1761, -1761,   250, -1761, -1761, -1761, -1761, -1761, -1761,  1137,
   -1761,  1137, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761,  4611, -1761,  4611,
   -1761, -1761, -1761, -1761, -1761,  1853,   879,   879, -1761,  1499,
    1596,   811,   446, -1761, -1761, -1761, -1761,  1560,  4611, -1761,
    1172,   942,  1667, -1761,  1670, -1761, -1761, -1761, -1761, -1761,
   -1761,   975, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761,   975,  1339, -1761,   975,
    1761, -1761, -1761, -1761, -1761, -1761,   811, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761,  1067,  1220,  1172,  1172,  1739, -1761,
    1172, -1761, -1761, -1761, -1761,   121, -1761,  1172, -1761,   975,
     975,   983, -1761,  1626,  1220,   708, -1761, -1761, -1761,   975,
   -1761,  1067, -1761, -1761, -1761, -1761,  1420,  1420, -1761,  4611,
     879, -1761,  4611,  1172,   811,   811,  1604, -1761,   975, -1761,
    1491,   975,  1775, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761,   975, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761,  1220,  1220,  1172, -1761,  1220, -1761,  1220, -1761,
    1328, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,   313,
     811,  1172, -1761, -1761,   975, -1761, -1761, -1761, -1761, -1761,
   -1761,  1220, -1761, -1761, -1761, -1761,   313, -1761, -1761, -1761
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
       2,     0,     0,     1,     0,     0,     0,     4,     6,     7,
      38,    38,     0,     0,     3,     5,     0,     8,    14,    28,
      27,    29,    29,     0,   276,   276,     0,     0,    24,    40,
       0,     9,    15,    30,    26,  1504,     0,   157,     0,   579,
     579,  1505,     0,     0,     0,     0,     0,     0,    39,   278,
       0,    17,     0,    25,    33,    37,    36,  1531,    35,    42,
     159,     0,   161,   288,   289,     0,   340,   281,   583,    18,
      20,    38,     0,    16,    34,  1532,    32,    41,   165,   163,
     249,     0,     0,   478,     0,   586,   584,   601,     0,    19,
      10,    11,     0,     0,     0,     0,     0,    43,    44,    45,
      47,    46,   160,     0,   247,     0,  1496,   258,   162,   251,
     253,   255,   256,   252,   269,   279,     0,     0,   481,  1339,
     282,   343,   290,   591,   591,     0,     0,     0,   276,    23,
      56,    71,    49,    80,  1458,   166,   165,     0,   158,     0,
    1524,     0,  1522,     0,  1497,  1548,   259,   260,   261,  1478,
     250,   254,   268,   270,   283,   341,     0,     0,   484,   287,
       0,   286,   344,  1446,   292,  1487,   591,   588,   594,     0,
     591,   602,   580,    21,    12,     0,  1504,    54,  1531,    55,
    1531,    60,    62,    63,    64,     0,     0,    70,     0,    73,
    1561,    48,     0,  1560,     0,     0,  1504,  1504,     0,     0,
    1539,  1504,  1504,  1504,  1504,  1504,     0,  1504,  1490,  1504,
      79,    81,    83,    85,    86,    87,    89,    88,    90,    91,
      92,    93,    94,    95,  1459,     0,   164,   249,     0,  1525,
       0,     0,  1523,     0,     0,  1549,  1492,  1479,  1498,   280,
     343,   479,     0,     0,   576,   343,   352,   346,   351,     0,
       0,   589,  1504,     0,   599,   592,   593,   603,   579,  1504,
       0,    57,  1531,    59,    61,     0,  1471,  1504,     0,    77,
       0,    72,    74,    52,    50,     0,     0,  1359,   112,     0,
       0,  1504,  1504,  1540,  1504,     0,     0,     0,     0,     0,
    1504,     0,  1491,     0,    99,    82,    84,   167,   248,  1403,
     275,  1350,  1352,   271,     0,     0,     0,  1493,     0,  1499,
       0,   284,   342,   343,   482,     0,     0,   277,   285,   353,
     349,   350,     0,   359,   360,   347,   363,   363,   354,   305,
    1492,  1504,     0,     0,  1504,  1492,  1518,  1504,  1476,     0,
     291,   293,   296,   297,   298,   299,   300,   301,   302,   303,
     304,     0,     0,  1504,   600,     0,     0,   581,    17,     0,
    1408,    69,    58,  1470,     0,    76,    75,    78,    51,    53,
    1504,   101,   102,     0,     0,     0,   153,   152,   103,   104,
     156,     0,   155,   139,  1506,   141,    96,     0,    97,   169,
    1464,  1465,     0,  1351,     0,     0,     0,   262,   263,   266,
     257,  1337,   480,   343,   485,     0,   348,   364,   365,   355,
       0,   365,   357,     0,     0,  1504,  1476,     0,     0,     0,
       0,     0,  1519,  1504,     0,  1477,     0,     0,   294,   295,
     595,   596,   598,     0,   590,   604,   606,     0,     0,    68,
       0,  1417,  1413,  1418,  1416,  1414,  1419,  1415,   145,   146,
     148,   154,   151,   150,  1508,  1507,   142,     0,   111,   110,
     100,   107,  1546,   105,     0,  1404,   273,     0,   274,   264,
       0,   265,  1338,   483,   487,   577,   373,   367,     0,   317,
     337,  1466,  1467,   326,  1353,   321,   320,   319,  1358,  1357,
    1514,  1490,  1502,     0,   575,   338,   339,  1504,  1504,   597,
     606,     0,     0,    13,    66,    67,    65,   117,   131,   127,
     132,   114,   130,   128,   115,   116,   129,   113,   118,   119,
     121,   147,     0,   140,   143,   108,  1547,  1504,    98,   184,
    1518,     0,  1556,   230,     0,  1518,  1509,  1504,  1488,  1509,
     233,     0,   232,  1560,   217,   216,   168,   170,   171,   172,
     173,   174,   175,     0,   176,   177,   229,   178,   179,   180,
     181,   182,   183,   185,  1504,   272,   267,     0,   486,   488,
     489,   578,     0,  1480,     0,  1506,   358,     0,   307,  1354,
    1515,   328,     0,   310,  1503,  1544,   336,     0,     0,     0,
     612,   616,   607,   608,   609,   610,   615,     0,     0,   120,
     123,     0,   149,   144,     0,   106,  1504,  1509,  1557,   192,
     234,  1504,  1510,  1504,     0,  1489,  1504,  1485,  1504,     0,
    1504,  1504,   241,  1478,     0,  1504,     0,   492,   490,   390,
       0,   464,   399,   432,   420,   429,   426,   423,  1558,   400,
     401,   402,   403,   404,   405,   406,   407,   408,  1535,   362,
     433,     0,   409,   396,   410,   411,     0,     0,  1542,   413,
     414,   412,   460,   416,   417,   415,  1504,  1504,   477,   356,
     374,   375,   376,   377,   378,   379,   397,   380,   381,   382,
     383,   384,   385,   386,   387,   388,   389,     0,     0,  1481,
       0,   368,     0,   318,   309,   308,   306,   327,  1490,  1545,
     315,   324,   323,   325,   322,     0,   614,   617,   675,   726,
     735,   741,   748,   772,   777,   795,   788,   796,   797,   803,
     836,   845,   847,   874,   882,   884,  1556,   890,     0,   901,
     922,   924,   960,   962,   966,   674,   972,   985,  1005,  1022,
    1024,  1028,  1035,  1036,  1052,  1072,  1090,     0,  1115,  1126,
    1134,  1136,  1138,  1140,  1145,  1167,  1190,  1562,   611,   623,
     624,   625,   626,   627,   628,   629,   630,   632,   631,   633,
     634,   635,   636,   637,   638,   639,   640,   641,   642,   643,
     644,   645,   646,   647,   648,   649,   650,   651,   652,   653,
     654,   655,   656,   657,   658,   659,   660,   661,   662,   663,
     664,   665,   666,   667,   668,   669,   670,   671,  1163,  1164,
    1165,   672,   673,    22,     0,   122,   109,     0,  1504,   194,
     193,   189,     0,     0,  1484,   233,   228,     0,     0,   231,
       0,     0,   240,  1529,  1529,     0,   242,     0,   213,  1504,
     476,   430,   431,   418,   419,   427,   428,   424,   425,   421,
     422,  1559,     0,  1536,   458,   440,   391,  1399,   474,  1543,
     461,   462,   459,     0,     0,     0,  1398,   393,   395,  1462,
    1462,     0,  1522,  1522,   372,   369,  1409,  1411,   466,   468,
     470,  1483,   329,   330,   331,   332,     0,     0,   311,  1501,
     317,     0,     0,   618,     0,     0,     0,  1254,     0,     0,
     774,   779,     0,     0,     0,     0,     0,     0,  1254,   876,
       0,     0,   886,   891,     0,  1254,     0,     0,     0,     0,
       0,     0,   974,   995,     0,     0,     0,     0,     0,     0,
       0,     0,  1113,  1109,  1114,  1112,  1102,  1110,  1111,  1104,
       0,     0,  1135,  1133,     0,     0,     0,     0,  1168,  1174,
       0,     0,   137,   133,   138,   136,   134,   135,   124,   125,
     202,   203,   201,   200,     0,   187,   188,  1516,   222,   221,
     222,   218,   246,   235,   236,  1449,   239,  1530,   243,   244,
     245,  1355,  1504,   501,   501,  1506,   521,   493,   496,   497,
       0,   463,     0,  1554,     0,  1400,  1401,     0,   398,   465,
       0,     0,   392,  1488,   434,   435,  1410,     0,     0,     0,
    1558,   469,     0,     0,     0,  1482,  1490,   316,   605,   613,
     724,   694,  1522,     0,     0,  1432,  1435,  1522,  1330,     0,
       0,     0,     0,     0,     0,     0,     0,  1432,   733,  1374,
     731,  1364,  1366,  1372,  1373,  1451,   736,     0,  1253,  1275,
    1349,   742,   743,     0,  1345,  1347,  1346,  1393,   750,  1392,
    1394,   776,   773,   778,   791,     0,  1332,  1460,  1533,     0,
    1413,   834,   694,     0,  1366,   843,     0,   750,   853,   852,
    1474,   849,   851,   881,   878,   877,   880,   875,  1522,   883,
    1360,  1362,   885,  1343,   895,  1552,  1252,   903,   923,   503,
       0,   926,   927,   928,   961,  1076,     0,   963,     0,   970,
       0,   973,   996,  1349,   986,   995,   988,     0,   993,     0,
    1346,     0,  1453,  1192,  1335,  1533,  1192,     0,  1050,  1041,
    1336,     0,  1342,  1053,  1054,  1055,  1056,  1057,  1065,  1058,
    1068,     0,  1340,     0,  1073,  1091,  1106,  1105,  1486,     0,
    1117,  1119,     0,  1131,     0,  1137,     0,  1142,  1147,  1175,
       0,  1176,  1524,  1192,     0,  1449,   196,   195,   186,     0,
       0,   220,   219,  1469,  1504,     0,   212,   206,   237,  1450,
    1356,   214,     0,   502,   498,     0,   499,     0,   491,   494,
     441,  1555,   442,  1522,     0,     0,     0,  1318,  1316,  1381,
    1321,  1375,  1379,  1380,     0,  1402,   475,     0,   394,  1463,
     371,   370,  1412,  1537,   471,   335,  1514,     0,   313,   725,
     676,  1483,     0,   703,     0,     0,     0,     0,     0,  1420,
    1437,  1431,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1421,   734,   727,     0,     0,  1365,  1452,   739,
    1451,  1255,     0,   744,   746,     0,   751,   761,  1391,   775,
    1390,   781,   792,   789,   794,   793,  1254,  1333,  1461,  1334,
    1534,  1241,   802,   835,   804,   814,  1207,  1207,  1207,  1207,
     844,   837,     0,     0,   846,  1475,  1254,   872,   859,   855,
     857,  1254,   879,     0,  1361,   888,  1553,   893,   905,     0,
     504,     0,   949,   934,   925,   929,   931,   932,   933,  1080,
       0,     0,   971,   967,     0,   979,   976,   978,   977,   980,
     987,   990,   619,  1254,     0,     0,   997,     0,  1454,  1455,
    1533,     0,  1023,  1007,  1030,  1043,  1051,  1037,     0,  1043,
       0,  1386,  1387,  1066,  1069,     0,     0,  1341,  1064,     0,
    1063,     0,  1093,     0,     0,  1103,     0,     0,  1118,     0,
    1132,  1127,     0,     0,  1143,  1144,  1141,  1486,     0,     0,
    1177,     0,     0,  1030,   126,   206,   204,   197,   198,     0,
     225,   211,  1468,  1449,     0,   495,   500,   506,   516,   363,
     522,  1524,   436,     0,  1326,  1327,     0,  1319,  1320,  1405,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1538,
    1556,   334,  1514,  1524,   312,   699,   690,  1207,   680,   687,
     681,   683,   685,     0,  1207,     0,   679,   686,   693,   692,
       0,  1207,  1520,  1520,  1520,   697,   698,  1383,  1382,     0,
    1371,  1318,  1316,     0,     0,  1318,     0,  1367,  1368,  1369,
    1331,  1318,     0,     0,  1318,     0,     0,  1318,  1318,  1318,
       0,     0,  1214,  1460,     0,     0,   737,     0,  1266,  1267,
    1268,  1301,  1269,  1556,  1305,  1310,  1550,  1276,  1313,  1550,
    1294,  1273,  1283,  1265,  1264,  1302,  1272,  1274,  1284,  1285,
    1286,  1287,  1288,  1303,  1257,  1306,  1308,  1289,  1290,  1291,
    1292,  1293,  1260,  1261,  1262,  1263,  1277,  1300,  1271,  1282,
    1259,  1258,  1270,  1279,  1280,  1281,  1278,  1295,  1296,  1297,
    1298,  1299,  1256,     0,     0,  1348,   757,     0,     0,   764,
     786,   787,   780,   782,     0,  1214,  1246,  1248,   799,  1242,
    1243,  1244,     0,  1561,  1207,     0,  1208,   807,  1210,   808,
     805,   806,     0,  1214,  1460,   867,   869,   868,   862,   864,
     870,   873,   848,   860,   856,   854,  1254,   619,   850,  1363,
    1524,   887,  1344,   619,  1556,   913,   914,   916,   918,   919,
     915,   917,   908,  1556,   904,     0,   950,     0,   952,   951,
     953,   944,   945,     0,     0,   930,  1082,  1526,     0,     0,
     964,  1214,  1460,  1560,     0,   991,   620,   998,   999,  1002,
       0,   994,  1199,  1198,  1001,  1007,  1193,     0,     0,  1241,
       0,     0,     0,  1042,     0,     0,     0,  1067,     0,  1071,
    1070,  1061,     0,  1504,  1241,  1108,  1107,  1120,  1121,  1122,
       0,  1214,  1460,     0,  1447,     0,  1122,  1189,  1179,  1178,
    1184,     0,  1186,  1187,  1194,  1449,   199,     0,   208,   209,
     238,   207,  1504,   508,   519,   520,   518,   524,     0,   450,
     451,  1486,   439,   452,   448,   446,  1509,   444,  1376,  1377,
    1378,  1329,  1317,  1322,  1323,  1324,  1325,  1328,  1406,     0,
     559,   472,   333,     0,   691,  1210,   682,   684,  1207,   688,
     678,   718,  1504,   707,   708,  1504,   719,   709,   710,   713,
     723,   720,   711,     0,   721,   712,   722,   704,   705,   677,
    1521,     0,     0,     0,   695,   696,  1385,  1370,  1384,  1432,
    1460,     0,  1436,     0,  1432,  1432,     0,  1429,  1432,  1432,
    1432,     0,  1432,  1432,  1215,   728,  1217,  1214,   740,     0,
    1304,  1551,  1307,  1309,   747,   745,   752,   753,   594,     0,
     763,   762,  1180,  1181,   767,   765,     0,   785,     0,   790,
     619,   619,   800,   798,  1245,   814,   814,   814,   814,  1504,
     819,   832,   833,   820,     0,  1504,   823,   824,   827,   825,
       0,   826,   816,   817,   809,   815,   619,  1211,  1206,     0,
     838,     0,  1254,  1254,   866,   619,   863,   858,     0,   896,
       0,     0,   920,     0,     0,     0,   946,   948,     0,   940,
     956,   941,   942,   935,   936,   956,  1074,  1504,     0,  1527,
    1081,  1509,   965,   968,     0,     0,   982,   992,   989,   622,
       0,     0,  1009,  1008,  1230,  1232,  1026,  1227,  1228,  1033,
    1031,     0,  1254,  1044,  1254,  1038,  1046,  1059,  1060,  1062,
    1456,  1100,  1221,     0,  1460,  1128,     0,     0,  1448,  1148,
    1149,     0,  1152,  1155,  1159,  1153,  1185,  1524,  1188,  1200,
    1472,   205,     0,   226,   227,   223,     0,     0,   510,     0,
    1541,   443,     0,   437,   453,   449,  1504,   438,   445,  1407,
    1504,   467,   314,  1205,   689,     0,     0,  1250,  1250,   706,
     701,   700,   702,  1425,  1214,  1433,     0,  1445,  1430,  1423,
    1443,  1424,  1426,  1427,  1440,  1441,  1428,  1422,   619,  1218,
    1213,   729,   738,  1556,     0,  1556,     0,   754,   755,     0,
     759,   758,   760,  1182,  1183,   770,   768,   619,   783,   784,
    1247,  1249,  1207,  1207,  1207,  1207,     0,   821,   822,     0,
    1250,  1250,   818,  1209,   619,  1214,  1332,  1214,  1332,   865,
     871,   861,   889,   897,   899,   906,   909,   910,  1494,   921,
     902,   907,   956,  1388,  1389,   956,     0,   939,   937,   938,
     943,  1084,     0,  1528,  1504,  1214,   981,   975,     0,   621,
    1003,     0,     0,  1015,     0,   619,   619,  1027,  1025,  1229,
    1034,  1029,  1032,  1039,   619,  1048,  1047,  1457,     0,     0,
    1101,  1092,  1222,  1124,  1224,     0,  1214,  1214,  1139,  1447,
    1151,  1502,  1157,  1502,  1221,     0,  1237,  1239,  1203,  1201,
    1234,  1235,  1202,  1473,     0,   224,   507,  1504,     0,   512,
     517,  1520,   553,   573,   568,  1476,     0,     0,  1504,  1522,
    1504,   523,   529,   530,   531,   540,   532,   534,   537,   541,
     525,   526,   527,   533,   536,   554,   538,   528,     0,   535,
     539,   457,   454,   455,     0,     0,  1397,   715,  1395,  1396,
     714,   717,     0,   716,   730,  1434,  1216,   619,  1312,  1556,
    1315,  1556,   756,   771,   749,   619,   766,   813,   812,   811,
     810,   829,   828,   831,   830,  1212,   840,     0,   839,     0,
     619,   900,   894,   911,  1495,     0,   955,   947,   956,   958,
       0,     0,  1087,  1083,  1078,   969,   984,     0,     0,  1010,
    1504,  1017,     0,  1011,     0,  1014,  1231,  1233,   619,  1045,
     619,  1094,  1095,  1096,  1097,  1098,  1099,   619,  1125,  1116,
    1225,  1220,  1123,  1130,  1129,  1150,     0,  1502,  1154,     0,
    1161,  1173,  1170,  1172,  1171,  1166,  1169,   619,   619,  1204,
    1191,  1236,  1197,  1196,  1511,     0,  1504,  1504,   514,   552,
    1504,   574,   572,   569,   570,  1506,   562,  1504,  1254,     0,
       0,     0,   555,     0,     0,   560,   563,   566,   456,   447,
     473,  1511,  1219,  1311,  1314,   769,  1214,  1214,   898,     0,
     954,   959,     0,  1504,  1085,     0,     0,  1075,  1077,   983,
       0,     0,  1020,  1018,  1019,  1013,  1012,  1040,  1049,  1223,
     619,  1156,     0,  1160,  1162,  1146,  1238,  1240,  1512,  1513,
    1195,   509,     0,     0,  1504,   505,     0,   561,     0,   558,
    1460,   556,   557,   547,   545,   546,   548,   544,   549,   543,
     542,   567,   565,   564,  1251,   842,   841,   912,   957,     0,
    1088,  1504,  1079,  1254,  1016,  1021,  1006,  1226,  1158,   511,
     513,     0,   551,   550,   571,  1086,     0,  1004,   515,  1089
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
   -1761, -1761, -1761, -1761,  1915, -1761, -1761, -1761,    15, -1761,
   -1761, -1761, -1761, -1761,  1565, -1761, -1761, -1761,  1204, -1761,
   -1761,    44,  1902, -1761, -1761,  1872,   239, -1761, -1761, -1761,
   -1761, -1761,  1735,  1797, -1761, -1761,  1752,   703, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761,  1744, -1761, -1761, -1761, -1761,
    1720, -1761, -1761, -1761, -1761, -1761,  -225,   587, -1761, -1761,
   -1761, -1761,  1419, -1761, -1761,  1333,   772, -1761, -1761, -1761,
   -1761, -1761, -1761,  1490, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761,  1803, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,   565, -1761,
     557,   778, -1761, -1761, -1761, -1761, -1761,   974,    60, -1761,
    1331, -1761, -1761, -1761, -1761, -1761, -1761,   111, -1761, -1761,
    1729, -1761,  1838, -1761, -1761, -1761, -1761,  1551, -1761, -1761,
    1844,   595, -1761, -1761, -1761, -1761,  1722, -1761,  1910,  1800,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,  1073, -1761,
   -1761, -1761,  1378, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761,   723, -1761, -1761, -1761,  1717,
    1645, -1761, -1761,   780, -1761, -1761,  -314, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761,    84,    87,  1107,
      88, -1761,    98, -1761, -1761, -1761,   302,   294, -1761,   382,
   -1761,   310, -1761,   -98,   101, -1761, -1761,   105, -1761,   113,
   -1761, -1761, -1761,  1109, -1761, -1761, -1761,   115, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761,  1424, -1761, -1761, -1761,
    1006, -1761,  -936, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
     -78, -1761, -1761, -1761, -1761, -1761,  -207, -1761, -1761, -1761,
   -1761,   232, -1761, -1761,   159, -1761, -1761, -1761, -1761, -1761,
    1880,  1046, -1761,   248, -1761, -1761, -1761, -1761,  1507, -1761,
   -1761, -1761, -1761, -1761, -1761,  -750, -1761, -1761,   171, -1761,
   -1761, -1761, -1761,   937,   577,   581, -1761, -1761,   301, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761,   968, -1761, -1761, -1761,   943, -1761, -1761,   265,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
    -271, -1761,   231, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761,   734, -1761, -1761,   736, -1761, -1761, -1761,
   -1761,   461,   226, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,    55,
     739, -1761, -1761, -1761, -1761, -1761, -1761, -1761,   728, -1761,
   -1761, -1761,   215, -1761, -1761,   449, -1761, -1761, -1761, -1181,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1299,   919, -1761, -1761,   199, -1761, -1761,   426, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
     670, -1761, -1761, -1761, -1761, -1761, -1761, -1761,   705, -1761,
     186, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761,   910, -1761,   906, -1761, -1761,  1119, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,   901,
     405, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,    23,
   -1761,   407, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
   -1761,  -862, -1761, -1224, -1761, -1761, -1298, -1213, -1304, -1761,
     359, -1761, -1378, -1761, -1761, -1761, -1761,    24, -1761, -1761,
   -1761, -1761,   -81, -1761, -1761,   208, -1761, -1761, -1761, -1761,
      17, -1761,  -494, -1760, -1761, -1761,   516, -1761, -1243, -1300,
    -857, -1242, -1761, -1761, -1761, -1233, -1227, -1221, -1219, -1211,
      90,  -282,  -622,  -344,  -861,  -895,  -661,   932, -1060,   -84,
   -1761, -1126, -1761,  -848, -1761,   806,  -226,  -136, -1761, -1761,
    -759,   663,  -871, -1041,  -662,  -538, -1761, -1761,   435, -1096,
   -1706, -1019,  1166,  -932,   549,  -642,  -192, -1761,  1071,  -223,
    -672,  -474,  -324,  -722,  -909, -1761, -1761, -1761, -1761, -1761,
    1820, -1761, -1118,   824, -1761, -1761, -1761, -1684,  1205,    21,
    1745,   760,  -452, -1761,  1001,  -413,  1461, -1761,  -630, -1761,
   -1094,  1077,  -436,   -53, -1761, -1761,  -731, -1761, -1410,  -175,
    -570,  -529,  -129,  -815, -1761,   553, -1381,  -856, -1092, -1761,
    1251,  2026,  -791, -1761, -1761, -1761, -1761, -1761, -1761, -1761,
     609, -1761, -1761,  -720,  1079,  -130, -1761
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
     517,   518,   519,   814,   958,   520,   959,   215,   383,   384,
     523,   216,   448,   449,   217,   218,   219,   220,   221,   222,
     223,    48,    78,    80,   104,   102,   135,   389,   464,   547,
     548,   967,   821,  1168,  1377,   549,   963,   550,  1383,  1384,
    1658,  1177,   551,   552,   553,   554,   971,  1171,  1885,   555,
     556,   557,   558,   559,   560,   561,   562,   836,   563,   138,
     108,   109,   110,   111,   149,   112,   397,   398,   471,   113,
     114,    31,    66,   154,    84,   239,   159,   120,   160,   121,
     164,   250,   341,   342,   696,   343,  1414,   890,   578,   344,
     487,   345,   702,   346,   347,   697,   882,   883,   884,   885,
     348,   349,   350,    83,   240,   161,   162,   163,   247,   248,
     325,   476,   478,   326,   327,   669,   409,   410,   573,   874,
     328,   572,   670,   671,   672,  1002,   673,   674,   675,   676,
     677,  1672,   678,   993,  1392,  1897,  1673,  1674,  1675,  1676,
    1893,  1677,  2082,  2083,   679,   680,   862,   681,   682,   683,
     576,  1010,   878,   879,  1901,   684,   685,   686,   118,   313,
     158,   403,   244,   474,   568,   569,   570,   839,   987,   988,
    1184,  1185,  1098,   989,  1663,  1888,  2049,  2188,  2255,  1387,
    1666,  1188,  1390,  1890,  2070,  2071,  2270,  2072,  2073,  2074,
    2075,  2261,  2076,  2077,  2078,  2205,  2206,  2195,  2079,  2080,
    2192,   495,   317,   571,    51,   257,   436,    87,   124,   123,
     166,   167,   168,   254,   355,   126,   357,   500,   501,   592,
     593,   594,   595,   596,   894,  1605,  1606,  1839,   597,   759,
     760,   895,  1020,  1223,  1435,  1436,  1431,  1717,  1718,  1220,
     761,   896,  1038,  1246,  1244,   762,   897,  1046,  1466,   763,
     898,  1051,  1052,  1524,   764,   899,  1257,  1526,  1756,  1757,
    1758,  1529,  1764,  1947,  1945,  2105,  2104,   765,   900,  1062,
     766,   901,  1063,  1532,  1533,   767,   902,  1064,  1263,  1266,
     768,   769,   770,   903,  1773,   771,   904,   772,   905,  1071,
    1544,  1792,  1793,  1274,   773,   906,  1075,  1281,   774,   907,
     775,   908,  1080,  1081,  1287,  1288,  1289,  1567,  1565,  1805,
    1290,  1558,  1559,  1804,  1562,   776,   909,  1087,   777,   910,
     778,   911,   779,  1093,  1571,   780,   913,   781,   915,  1573,
    1974,  2120,  2122,   782,   916,  1298,  1582,  1812,  1976,  1977,
    1978,  1980,   783,   917,   784,   918,  1100,  1304,  1305,  1306,
    1594,  1823,  1824,  1307,  1591,  1592,  1593,  1817,  1308,  1987,
    2222,   785,   919,   786,   920,  1107,   787,   921,  1109,  1313,
     788,   922,  1111,  1319,  1604,  1997,   789,   923,  1114,  1322,
    1838,  1115,  1116,  1117,  1608,  1609,   790,   924,  1618,  2003,
    2141,  2232,  2286,   791,   925,   792,   926,  2008,   793,   927,
    1619,  2011,   794,   795,   928,  1128,  2148,  1339,  1621,  2014,
    1855,  1856,  2150,  1337,   796,   929,  1133,  1134,  1135,  1136,
    1351,  1137,  1138,  1139,  1140,   797,   930,  1104,  1991,  1309,
    2228,  1596,  1826,  2132,  2227,   798,   931,  1352,  1634,  2018,
    2021,   799,  1146,  1147,  1355,   939,   800,   940,  1149,  1150,
    1862,  2159,   801,   941,  1153,  1361,   802,   943,   803,   944,
     804,   945,   805,   946,  1366,   806,   947,  1368,  1869,  1870,
    1646,  1872,  2032,  2168,  2034,  2245,   807,   808,   949,  2175,
    1161,  1371,  1650,  1765,  1946,  1877,   809,  1652,   810,   811,
     951,  1332,  1879,  2129,  2038,  2180,  1694,  1547,  1548,  1796,
    1798,  1964,  1745,  1746,  1928,  1930,  2097,  2023,  2024,  2157,
    2161,  2240,  1846,  1847,  2005,  1848,  2006,  2039,  2040,  2177,
    2041,  2178,  1538,  1539,  1540,  1770,  1541,  1771,  2091,  1095,
    1096,  1048,  1049,  1251,  1252,  1497,  1498,  1499,  1500,  1501,
    1197,  1400,  1442,  1039,  1065,  1267,  1123,  1129,   400,   401,
    1141,  1142,  1295,  1118,  1054,  1055,   300,   301,   483,  1181,
     490,   278,  1089,  1090,  1040,  1067,  1200,  1439,  1727,  1825,
    1982,  1073,  1119,  2087,  1042,   866,   857,   995,   996,  2089,
    1043,   876,   877,  1044,  1229,  1231,  1446,  1460,  1455,  1452,
     249,  1871,  1178,  1249,  1330,  2019,   225,  1269,  1004,   392,
     417,  1179,   267,  2044,  1802,   426,   238,   690,  1224,   619,
     169,   616,   293,   308,  2125,   145,   310,   891,   585,    43,
     457,   613,  2250,   581,  1169,   423,  1721,   233,   230,  1830,
     978,   185,  1271,   854,  1410,   284,   688,   700,   527,   236,
    1752,  1297,  1192,   609,   852,  1545,   812
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
     122,   260,   194,   482,   303,   692,   912,  1066,  1155,  1272,
     620,   621,   564,   412,   856,  1347,  1007,  1008,   875,  1517,
     880,   279,   280,  1607,   950,  1518,   285,   286,   287,   288,
     289,  1519,   291,  1520,   294,  1340,   302,   361,   302,   302,
    1047,  1521,   302,  1259,  1560,  1097,  1914,  1376,  1294,   450,
    1053,  1082,  1722,  1723,  1356,   583,  1294,    22,  1143,  1088,
    1088,  1651,  1285,   194,  1549,  1550,  1551,   886,   973,  1088,
    1372,   165,   504,   105,   600,   351,   122,   352,   818,   454,
    1397,  1397,   307,  1013,   359,    89,  1088, -1524,  1127,   386,
    1940,  1088,   364,   302,  -190,   304,  1429,   302,   306,   302,
     881,  1397,  1294,  1614,   292,  1907,   373,   374,   302,   375,
    1301,   302,    14,  1695,   497,   381,    92,  1437, -1482,  2042,
    1695,   407,   694,   165,   450,  1415,  1699,  1695,  1242,   432,
     329,   186,   127,  1719,  2130,  1397,   438,   268,    41,  1432,
     407,  1586,  1775, -1560,   454,   165, -1560,   105,    85,   376,
     488,  1960,  1397,   380,  1132,   382,   414,  1769,   982,   419,
     421,  2028,   424,  1385,   393,   968,  1225,   393,   466,  1432,
     468,  1232,   302,    88, -1524,  1800,   330,  1060,   433,   165,
    2026,  1173,   302,  1555,  1348,   983,   984,   869,  1587,   302,
     479,   331,   999,   871,  1938,   440,  1103,   491,   602,    52,
     465,  1060,   302,  1053,   302,  1585,   880,  1166,   701,  1844,
     499,    41,  -190,  1397,   165,   252,   860,  1598,   485,   965,
    1570,   106,  1173,  1833,   399,   484,  -191,   302,   439,  1828,
    1131,   332,  1293,   265,   524,   525,  1173,   146,   451,  1669,
     481,   565,   833,  1072, -1560,   453,  1102,   566,   493,  1386,
      18, -1486,   889,   255,  1215,  1216, -1560,    55, -1486,  1159,
     366,   253,   888,  1865,  1334,  1660,  1126,  1643,  1345,   190,
     455,     3,  1203,  1644,   302,   302,   302,   413,  1438,  1154,
    2128, -1504,   420,   489,   274,   367,  1160,   252,  1050,    54,
    1163,   579,   147,   148,  1132,     4, -1504,   969,   871,  1668,
     603,  1373,   574,   605,  1294,  1588,  1433,    41, -1500,  1346,
      91,    41,  1616,   399,  1829,  1543,   472, -1504,   623,   486,
     107,  1693,   587,   588,  1560,  1167,  1670,  1698,  1132,  1941,
     393,  1794,   393,   253,  1333,   455,  2142,  1393,   861,   229,
    1214,    56,  1050,    41,  -191,     5,  1845,  1924,   333,  1302,
    1066,  1776,   604, -1509,   693,  1589,   299,   612,  1041,   698,
     334,  2131,   614,   256,   269,  1210,  1211,  1041,  1076,  1931,
    1398,  1398,  1198,   302,  1434,   870,   106,   970,  2143,   441,
     -31,  2234,  1108,  1110,  1462,  1217,   498,   695,  1066,   626,
     985,  1398,   408,  1060,  1695,   703,   703,   687,  2144, -1486,
    1904,  1411,  1151,  1041,  1434,   271,   960,   966,  1908,  1535,
     299,   411,  1303,   624,   299,  1187,  1778,   358,  -190,  1066,
     442, -1486,  1553,     5,  1748,  1398,   150,   443,   855,   393,
    1880,   817,  1759, -1504,  1082,   277,   822,  -587,   823,  1942,
    1600,   827,  1398,   828,  1014,   830,   831,  1572,   335,   336,
     837,   582,    89,  1601,  1961, -1486,  1626,   601,  1412,   505,
      63,   337,  1207,   338, -1486,   858,  1349,  1066,  1399,  1729,
   -1486,  -585,  1203,  1203,  1203,   107,  1174,  1611,  1808, -1482,
     190,   177,  1203,  1286,   441,   617,   360,  1350,  1777, -1438,
   -1486,   863,   864,   834,   299,   299,   299,  1818,   277,   444,
    1175,  1641,  1247,  1398,  1203,   299,  1203,   152,  1203, -1486,
    1449,   190,  1203,  1203,  1203,  1203,  1203,  1203,  1203,  1203,
    1202,   299,   299,  1739,  1653,   442,   190,   299,    86,  1857,
    2171, -1486,   443,   266,  1247,  1925,  2094,  1881,    55,  1615,
    1740,  1175,  -210,  1590,  1836,  1353,   598,  1006,   299,  1050,
    -191,   835,  -587,   986,  2015,  1175,   299,  1176,  1527,  1294,
    1560,   618,   445,    63,   339, -1486,  1556,   887,  1310,  1066,
    1557,  2172,  1394,  1395,  1396,  2145,  2294,  1892,   502,  2173,
    1218, -1509,  1407,  1440,    19,   340,  -585,  2116,  1258,  2118,
    1447,   446,   309,  1401,  1402,  1403,  1404,  1692,  1405,   961,
   -1486, -1444, -1399,  1747,   444,  1882,  1444,  1282, -1531,  1379,
    -732,  1151,  1451,  1453,  1454,  1456,  1247,  2135,  1459,  1461,
      32,  2166,    56,  2169, -1446, -1446,   299,  1801,   881,   360,
     819,   302,   447,  2225,   390,   302,  -345,  -345,   302,   302,
    1536,  1132,  1726,   964,  1990,   302,    64,   962,  2163,  2164,
    1199,  1569,  2174,  1221,  1328, -1560,   428,  1342,   496,   994,
      20,   175,  1759,   841,   990,  2093,   612,   445,  1017,   430,
    2190,  1680,    16,  1883,   820,  1884,  1755,   429,  1203,  1203,
    1203,  1203,  1203,  1203,  1203,  1212,  2182,   972,    23, -1482,
    1691,   489,   299,  1537,   975,   976,   446,    65,  2086,  1354,
    1329,   981,  1910,  1911,  1912,  1622,  1056,  1463,  1932,  1622,
    1397,   391,  1528,   842,  1522,     4,  1380,  2113,  2114,  1985,
    1202,  1202,  1202,   174, -1482,  1397,    75,  1105,  1832,   441,
    1202,  1120,    12,  1124,  2226,  1124,  1130,   447,  1105,  2107,
    2108,  2109,  2110, -1560,  1552,  1554, -1498,  1342,   431,    64,
       5,  1678,  1202,  1750,  1202,   299,  1202,  2242,  1448,  1124,
    1202,  1202,  1202,  1202,  1202,  1202,  1202,  1202,  1283,  1190,
     442,  1268,   302,  1933,   176,  2030,  1602,   443,  1682,  1683,
    1684,  1685,  1686,  1687,  1689,  2035,  2152,  1834,  1268,   302,
     175,  1294,  2153,  1121,   299,   871,   190,  1728,  2154,   627,
    2155,  2126,  1766,  1222,  2127,  1206,   119,  1182,  2156,    13,
    1762,  1631, -1484,  2092,  2092,  1635,  1636,  1807,  1638,  1068,
    1913,   302,   302,  1809,  1642,  1918,  1919,  1342,  1165,  1921,
    1922,  1923,  1866,  1926,  1927,   299,   872, -1560,  2275,  2276,
    1122,  2086,  1125,     5, -1560,  1180,   246,  1145,   299,   444,
    1199,  1199,  1199,   320,  1810,    75, -1482, -1560,  -345,  1056,
    1199,   281,  1157,  1813, -1560, -1560,  2092,  2092,   441,   290,
    1690,    26,   261,  1574,   360, -1560,  1575,   489,   489,  1576,
    1577,   867,  1199,   264,  1199, -1560,  1199,  1612,   297,  1342,
    1199,  1199,  1199,  1199,  1199,  1199,  1199,  1199,  2259,    29,
    1542,  1934,   868,   176,  1966,  1669,  1968,  1575, -1531,   442,
    1576,  1577,   445,   175,  1613,  1543,   443,    33,  2183,  1679,
    1935,  1530, -1498,    30, -1482,  1586,  1202,  1202,  1202,  1202,
    1202,  1202,  1202,    34,   529,  1130,  1763,   530,  1965,  1066,
    1967,   446,   371,   372,   360,   195,  1970,  2220,  1268,  1342,
     378,   379,   531,   533,    36,   871,   385,   388,   843,   196,
     197,    38,   532,   312,  1388,   264,  2203,  1299,   318,  1473,
    1474,  1066,  1587,  1995,  2090,  2176,   299,  1378,    75,  1261,
    2295,   441,   447,  2297,   534,  1121,  1728,   177,   444,   175,
     309,   198,  1670,  1268,    49,  2013,   265,  2299,  1475,  1381,
    1398, -1560,  2002,   948,  1476,  2027,  1078,  2204,   844,  1203,
    1079,   873,    44,  1531,  1203,  1398,   190,   299,  1083,  1084,
    1950,  1951,   442,  1315,  2111,   302,   176,  2112,  1023,   443,
     199,   200,  1085,   201,   845,  1478,   402,   847,   190,  1479,
      50,   360,   202, -1560,  1025,   190,  1963,   456,  1936,  1233,
     849,   445,  1664,  1665,    75,  1971,  1199,  1199,  1199,  1199,
    1199,  1199,  1199, -1560,  1316,   622,   190,   119,  1844,  2036,
     824,  2224,  1317,  2263,  2264,  1667,  1255,   825,  1086,  1671,
     446,   489,  2151,   606,   846,   203,   204,   848,   611,  1588,
    1401,  1402,  1403,  1404,  1859,  1405,   205,    53, -1442,  2265,
     850,   444,   176,  1056,    59,  1401,  1402,  1403,  1404,  1916,
    1405,  -949,  2184, -1439,  1920,   542,  1323,  1578,  1579,  1342,
    1342,   447,    61,  1819,   263,  1849,   473,    60,  1536,  1324,
    1026,  1534,    62,  1056,  1767,   533,  1580,  1581,    68,  1589,
    1861,   441,  1984,  1850,  1827,  1318,  1648,  1896,  1578,  1579,
    1649,  1342,  -949,     5,  1768,  1536,    72,  1416,  1417,  -949,
    2211,   932,    75,  1851,   445,  2280,   534,  1580,  1581,  1733,
    1820,   206,  1736,   535,   323,   324,  2136,  1741,  2096,  2037,
    1056,  1537,   442,    93,  1029,  1656,  1629,  1030,   472,   443,
    1630,   302,   302,   446,   536,  1984,  2137,  2106,    79,  1418,
     362,  1419,   933,  2200,  1620,  1845,    10,    45,  1537,   934,
      10,    81,   251,  2098,  2115,  2100,   251,   865,    82,   537,
    1031,   415,  2216,   416,  2217,   538,   458,   139,   459,  1403,
    1404,  -949,  1405,   103,   447,  1420,  1421,  1422,   116,   140,
   -1560,   115,   508,  1620,   190,    94,    46,  1659,  1659,  1364,
     117,  1365,   539,   119,    47,  2146,  2147,  1202,   125,   540,
     141,   444,  1202,  1286,  2149,  1563,   129,   816,   142,  1943,
    1493,  1944,   541,  1495,  1496,  1720,  2189,  2266,  2267,  2193,
    2194,   935,  1423,   509,  1424,    95,   207,    96,  1032,  1957,
     510,  1958,  1425,   130,  -949,  2284,   266,   542,   952,   543,
    2248,  2249,  1994,  2001,  1883,   131,  1884,   544,   134,   441,
   -1391, -1391, -1391, -1391,  1984,   936,  1441,  -215,  2268,  2269,
    1445,   132,   133,  -949,   445,   136,   208,  1590,  1457,  1458,
     144,   137,  1056,  1033,  1034,   156,   155,  1821,   545,   953,
     157,  1342,   171,   172,   937,   143,   954,  2212,   173,  1342,
     442,   186,   224,   446,   227,  2215,   228,   443,  -949,  1035,
     229,   231,   512,   232,  -949,   234,  1426,   235,   237,   241,
    2218,  1276,  1277,  1278,  1279,   242,   209,  1036,   246,  2213,
    1132,  2214,   243,   273,   259,  1037,    41,  1199,   299,   546,
     295,   507,  1199,   276,   447,   283,   277,  1342,  2237,  1779,
    2238,  2102,  1780,  1401,  1402,  1403,  1404,  2239,  1405,   282,
    1781,  1782,  1783,  2210,   938,  1406,   292,   299,   955,  1401,
    1402,  1403,  1404,   305,  1405,   513,   307,  2246,  2247,   444,
     309,  1731,  1401,  1402,  1403,  1404,   314,  1405,   315,   316,
    1681,   354,  1022,  1889,  1021,   871,   319,   353,  1059,   356,
    1401,  1402,  1403,  1404,  1074,  1405,   360,   365,  1860,  1091,
    1092,   363,   508,   302,   368,  1091,  1099,  1101,  1023,   377,
     369,   394,  1059,  1835,   396,   395,   302,   405,  1091,   404,
     422,   956,   425,   427,  1025,   434,   435,  1886,   452,   467,
    2287,   470,   445,  1099,  1156,   516,  1158, -1390, -1390, -1390,
   -1390,   302,  -366,   509,  1952,  1953,  1954,  1955,   475,  1863,
     510,   477,  1401,  1402,  1403,  1404,  1863,  1405,  1023,  1659,
    1735,   446,   511,   480,  1784,  1822,   492,  1905,   522,   494,
    1906,   526,  1891,  1427,  1025,   567,   575,   577,   580,   584,
     608,   302,  1785,  1201,  1401,  1402,  1403,  1404,   586,  1405,
     610,   957,  1738,   607,   612,   615,   299,  1902,   190,   625,
    1786,   689,   447,  1401,  1402,  1403,  1404,   691,  1405,   699,
    1026,  1743,   706,  1227,  1428,  1401,  1402,  1403,  1404,   707,
    1405,   829,   512,  1899,   838,  1401,  1402,  1403,  1404,   813,
    1405,   851,  1264,  2095,   840,   853,   859,  1917,   892,   893,
    2230,  -801,   942,   617,  1956,   974,   977,   980,  1787,   991,
    1959,  1260,   997,   992,   994,  1000,  1001,  1009,  1003,  1012,
    1026,  1015,  1057,  1045,  1029,  2257,  1018,  1030,  1061,  1019,
    1069,   441,  1077,  1094,  1162,  1164,  1170,  1183,  1091,  1189,
    1191,  1204,  2196,  1208,   881,   513,  1091,  1300,   514,   515,
    1219,  1226,  1992,  1243,  1248,  1250,  1788,  1228,  1230,  1234,
    1031,  1027,  1235,  2046,  1059,  1254,  1236,  1237,  1028,  1256,
    1238,  1262,   442,  1239,  1029,  1240,  1268,  1030,  1270,   443,
    1341,  2277,  1273,  1292,  2278,  1241,  1280,  1296,  1091,  1312,
    1022,  1314,  1091,   871,  1311, -1393,  1321,  1325,  1327,  1331,
    1326,  1359,  1336,  1132,  1300,  1338,  1998,   165,  1360,  1789,
    1031,  1363,  2004,  1367,  1221,   516,  1369,  1370, -1517,  1790,
    1382,  2084,   323,  1391,  1408,  2085,  1409,  1413,  1032,  1450,
    1430,  1260,  1443,  1464,  1099,  1465,  1546,  1523,  1050,  1561,
    1566,  1584,  1603,  1201,  1201,  1201,  1599,  1617,  1625,   195,
   -1482,   444,   472,  1201,  1632,  1640,  1633,  1645,  1657,  1696,
    1662,  1405,  1697,   196,   197,  1433,  1023,  1700,  1720,  1732,
    1341,  1734,  1737,  1033,  1034,  1201,  1742,  1201,  1032,  1201,
    1749,  1791,  1025,  1201,  1201,  1201,  1201,  1201,  1201,  1201,
    1201,  1751,  1754,  1744,  1772,   198,  1537,  1795,  1797,  1035,
     302,  1811,  1799,  1803,  1815,  1814,  1837,  1840,  1841,  1852,
    1854,  1853,  1867,  1868,   445,  1876,  1887,  1036,  1878,  2134,
    1900,  1948,  1671,  1033,  1034,  1037,  1949,  1973,   299,  1929,
    1975,  1979,  1981,  1986,   199,   200,  1989,   201,  2007,  1993,
    1845,  2010,  2012,   446,  2017,  2020,   202,  2031,  2025,  1035,
    1341,  2033,  2022,  2029,  2043,  2207,  2133,  2047,  2209,  2048,
    1091,  2050,  2099,  2081,  2101,  2103,  2121,  1036,  1026,  2124,
    2117,  2119,  2185,  1610,  2138,  1037,  2139,  2140,   299,   441,
    1260,  2167,  2158,  2199,   447,  2201,  2037,  1623,  2160,   203,
     204,  2179,   302,  1265,  1091,  2187,  2186,  2191,  2198,  2197,
     205,  2059,  2219,  2223,  2229,  2221,  1639,  2235,  2244,  1027,
    2236,  2281,  1341,  2254,  2283,  2285,  1028, -1482,  1647,  2271,
     442,    15,  1029,   437,    28,  1030,    74,   443,   275,   193,
     262,   296,   272,  1627,   815,  1300,  1374,   599,   521,   226,
    1655,  1661,  2045,  1375,  1172,   826,  1996,   151,   469,  1201,
    1201,  1201,  1201,  1201,  1201,  1201,   298,   153,  1031,    67,
     245,   311,  2251,  1016,   321,  2231,   704,   406,  1389,  1895,
     998,  1701,  1341,  1702,  2062,   206,  1703,  2063,  2064,  1898,
    1831,  2272,  2207,  1894,  2208, -1482,  1704,  1011,  2065,   914,
    1186,  2066,  1730,   628,  -892,  2067,  2202,  -892,  2273,   444,
    -892,  -892,  -892,  2068,   170,  2069,  1939,   589,   302,  1275,
    1999,  2252,  2253,  1725,  1091,  2256,  1724,   302,  1909,  1253,
    1284,  1937,  2258,  1962,  1564,  1568,  1032,  1806,  1969,  2289,
    2290,  2123,  1595,  2292,  1320,  2293,  2282,  1583,  1988,  2000,
    1816,  1842,  2016,  1654,  1624,  1344,  -892,  1343,  2279,  1144,
    1358,  1874,  2165,  1875,  1903,  2009,  1774,  2181,  2170,  1335,
    2233,  1525,   445,  1858,  2262,  1058,  1205,   322,  2298,  1597,
    -892,  1033,  1034,   393,  1467,  1005,  1760,  1761,   418,  2291,
    1209,  1291,  2274,    76,   832,   979,  -892,  1056,  1753,  1213,
     207,   446,   472,     0,     0,     0,     0,  1035,     0,     0,
       0,     0,     0,     0,  1056,     0,  2296,     0,     0,     0,
       0,     0,     0,     0,     0,  1036,  1705,     0,     0,     0,
       0,  1706,     0,  1037,     0,     0,   299,     0,     0,     0,
     208,     0,   447,     0,  1707,     0,     0,     0,     0,     0,
     472,     0,  1341,  1341,  -892,  -892,     0,     0,  1091,  1091,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1843,     0,     0,     0,
       0,     0,  -892,  -892,  1341,     0,     0,     0,     0,  -892,
     209,     0,  1708,  -892,     0,     0,     0,     0,     0,  1864,
       0,     0,     0,     0,  1873,  1873,   472,     0,     0,     0,
       0,     0,  -892,     0,     0,     0,     0,     0,     0,     0,
    -892,     0,     0,  -892,  -892,     0,     0,     0,     0,     0,
    -892,     0,     0,     0,  -892,     0,  -892,     0,     0,  -892,
    1709,  -892,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  -892,  -892,     0,     0,  1022,     0,
    -892,   871,     0,     0,  1710,     0,     0,     0,  1023,     0,
    -892,     0,  -892,     0,     0,     0,     0,  -892,     0,     0,
    1260,  1260,  1260,     0,  1025,     0,     0,     0,  1711,     0,
    1201,     0,     0,  1712,     0,  1201,     0,     0,     0,     0,
    -892,     0,     0,  1713,     0,     0,     0,  1714,  1091,     0,
       0,     0,     0,  -892,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1023,     0,     0,     0,     0,     0,
    -892,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1025,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1112,  1148,  1715,     0,  1972,     0,     0,
    1026,     0,     0,  1983,  1341,  1716,  -892,     0,     0,     0,
       0,     0,  1341,     0,     0,  -892,  -892,     0,     0,     0,
       0,  1091,     0,     0,     0,     0,     0,     0,     0,  1610,
       0,     0,     0,     0,     0,  -892,     0,     0,     0,     0,
       0,  -892,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1113,     0,  1029,     0,  1983,  1030,     0,  -892,
    1341,     0,     0,  -361,   629,     0,  1026,  -892,     0,     0,
    -892,     0,     0,     0,     0,     0,  -892,   441,  -892,  -892,
       0,     0,     0,  -892,   630,  -892,     0,  -892,  -892,  -892,
    1031,     0,  1357,     0,  2088,  2088,     0,   631,     0,     0,
     632,   633,   634,   635,   636,   637,   638,  1027,     0,     0,
       0,     0,     0,     0,  1028,     0,     0,     0,   442,     0,
    1029,     0,     0,  1030,     0,   443,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   639,     0,   640,
     641,   642,   643,   644,   645,  2088,     0,     0,  2088,     0,
       0,     0,     0,     0,     0,     0,  1031,     0,  1032,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1983,     0,     0,     0,     0,
       0,   646,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   444,  -361,     0,
       0,     0,  -361,  1033,  1034,     0,     0,  1099,     0,     0,
       0,     0,     0, -1560,  2162,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1032,     0,     0,     0,     0,  1035,
   -1504,  -361,     0,  2088,     0,     0,     0,     0,     0, -1000,
       0,     0,     0,     0,     0,     0,  -361,  1036,     0,     0,
       0, -1504, -1000,     0,     0,  1037,     0,   190,   299,     0,
     445,     0,     0,     0,   647,     0,     0,     0,     0,  1033,
    1034,     0,     0,     0,     0,     0,     0,    41,     0,     0,
     648,  2088,     0,     0,     0,     0, -1541,     0,     0,   446,
    -361,  -361,     0,     0,     0,  1035,     0,     0,  -361,   649,
       0,     0,  -361,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1036,     0,     0,   650,     0,     0,     0,
       0,  1037,     0,     0,   299,     0,     0,     0,     0,     0,
     447,  -582,   590,     0,  -622,     0,  -622,     0,     0,   651,
    1300,  -622,     0,     0,     0,     0,     0,     0,     0,  -622,
       0,     0,     0,     0,   652,  2241,     0,     0,  2243,     0,
       0,   653,     0,   654,     0,     0,     0,     0,     0,     0,
    -361,     0,     0,     0,  -361,     0,   655,     0,     0,     0,
       0,     0,  -622,  -622,     0,     0,   656,     0,  2260,     0,
    -622,     0,     0,   657,     0,  -361,     0,     0,     0,     0,
       0,     0,  -622,     0,     0,     0,  -622,     0,     0,     0,
       0,     0,     0,     0,  -361,     0,     0,  -361,  -622,     0,
    1099,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     658,  2288,   659,   660,   661,     0,     0,     0,     0,     0,
       0,     0,  -622,     0,     0,     0,     0,     0,     0,  -622,
    -622,     0,     0,     0,     0,     0,   662,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  -582,     0,     0,     0,
    -582,     0,     0,  1300, -1541,     0,     0,     0,     0,     0,
    -622,     0,   663,   664,   665,     0,     0,     0,     0,     0,
       0,     0,  -622,     0,     0,   666,  -622,     0,   667,   668,
       0,     0,     0,     0,     0,     0,     0,  -361,     0,     0,
    -622,     0,  -361,     0,  -582,     0,     0,  -622,     0,  -361,
    -622,  -622,     0,     0,     0,     0,     0,     0,  -622,     0,
       0,     0,     0,     0,     0,  -622,     0,  -622,     0,     0,
    -622,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  -622,     0,     0,
       0,  -622,     0,  -622,     0,     0,     0,     0,     0,     0,
    -622,     0,     0,     0,   590,     0,  -622,     0,  -622,     0,
       0,     0,     0,  -622,     0,     0,     0,     0,     0,     0,
       0,  -622,     0,  -622,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  -622,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  -582,     0,  -622,  -622,     0,     0,     0,  -622,
       0,     0,  -622,     0,     0,     0,     0,     0,  -622,     0,
       0,     0,     0,     0,  -622,     0,     0,     0,  -622,     0,
       0,  -622,     0,     0,     0,     0,  -622,     0,  -622,     0,
    -622,     0,     0,     0,     0,     0,  -622,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  -622,     0,     0,     0,
       0,     0,     0,     0,  -622,  -622,     0,     0,     0,     0,
       0,  -622,  -622,     0,  -622,     0,  -622,  -622,     0,   705,
    -622,     0,  -622,     0,     0,  1022,     0,  -622,   871,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  -622,  -622,     0,     0,     0,     0,  -622,     0,
       0,     0,     0,  -622,  -622,     0,     0,     0,  -622,     0,
       0,     0,     0,     0,  -622,     0,     0,     0,     0,     0,
       0,     0,  -622,   591,     0,     0,  -622,     0,     0,  -622,
    -622,     0,  -622,  -622,     0,     0,     0,  -622,     0,     0,
    -622,     0,     0,     0,     0,     0,     0,  -622,     0,  -622,
       0,  1023,  -622,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0, -1474,     0,     0, -1474,  1025,     0, -1474,
   -1474, -1474,     0,     0,  1285,     0,     0,     0, -1474,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  -622,
       0,     0,     0,  -622,     0,  -622,     0,     0,     0,     0,
       0,     0,  -622,     0,     0,     0,     0,     0,   632,   633,
     634,   635,   636,   637,     0, -1474,     0,     0,  1628,     0,
       0,     0,     0,     0,     0,  -622,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0, -1474,
    -622,     0,     0,     0,     0,   639,     0,   640,   641,   642,
     643,   644,   645,  1026,     0, -1474,     0,     0,     0,  1022,
       0,  -622,   871,     0,   441,  1502,  1503,  1504,     0,     0,
    -622,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  -622,     0,     0,     0,     0,  -622,   646,
    -622,     0,     0,     0,  1027,     0,     0,     0,  -622,     0,
       0,  1028,     0,     0,     0,   442,     0,  1029,  -622,     0,
    1030,  1505,   443, -1474, -1474,     0,     0,  -622,     0,     0,
       0,     0,     0,     0,     0,     0,  -622,     0,  -622,  -622,
       0,     0,  -622,     0,  -622,  1023,     0,     0,     0,  -622,
       0, -1474, -1474,  1031,     0,     0,     0,     0, -1474,     0,
       0,  1025, -1474,     0,     0,  -622,     0,     0,     0,     0,
    -622,     0,     0,     0,     0,  -622,     0,     0,     0,     0,
       0, -1474,   647,     0,     0,     0,  -622,     0,     0, -1474,
       0,     0, -1474, -1474,   444,   591,     0,     0,  -622, -1474,
       0,     0,  -622, -1474,     0, -1474,     0,     0, -1474,  -622,
   -1474,     0,     0,     0,     0,     0,     0,     0,     0,  1473,
    1474,  1032,     0, -1474, -1474,     0,     0,     0,     0, -1474,
       0,     0,     0,     0,   650,     0,     0,     0,     0, -1474,
       0, -1474,     0,     0,     0,     0, -1474,  1026,  1475,     0,
       0,     0,     0,     0,  1476,     0,     0,   445,   441,     0,
       0,     0,     0,     0,     0,     0,  1033,  1034,     0, -1474,
       0,     0,   652,     0,     0,     0,     0,  1506,     0,     0,
       0,   654, -1474,  1629,     0,  1478,   446,  1630,  1027,  1479,
       0,     0,  1035,     0,   655,  1028,     0,     0,     0,   442,
       0,  1029,     0,     0,  1030,     0,   443,     0,     0, -1474,
    1036,     0,     0,     0,     0,     0,     0,     0,  1037,  1507,
    1508,   299,     0,     0,     0,  1509,     0,   447,     0,     0,
       0,     0,     0,     0,     0,  1510,     0,  1031,     0,     0,
       0,     0,  1511,     0,     0, -1474,     0,     0,     0,     0,
     659,   660,   661,     0, -1474, -1474,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1512,     0,     0,     0,     0,
       0, -1474,     0,     0, -1474, -1474,     0,     0,   444,     0,
   -1474,   708,     0,   709,     0,     0,     0,     0,   710,     0,
       0,     0,     0,     0,     0,     0,   711,     0, -1474,     0,
     663,   664,   665,     0,     0,  1032, -1474,     0,     0, -1474,
       0,     0,     0,     0,     0, -1474,     0, -1474, -1474,     0,
       0,     0, -1474,     0, -1474,     0, -1474, -1474, -1474,   712,
     713,     0,  1468,  1469,  1470,     0,     0,   714,     0,     0,
    1471,   445,     0,     0,     0,     0,     0,     0,     0,   715,
    1033,  1034,     0,   716,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   717,     0,     0,     0,     0,
     446,     0,     0,     0,     0,     0,  1035,     0,  1472,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   718,
       0,     0,     0,     0,  1036,     0,   719,   720,     0,     0,
       0,     0,  1037,     0,     0,   299,     0,     0,     0,     0,
       0,   447,     0,  1513,  1514,     0,     0,     0,  1515,     0,
    1493,     0,  1516,  1495,  1496,     0,     0,   721,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   722,
       0,     0,     0,   723,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   724,     0,     0,
       0,     0,     0,     0,   725,     0,     0,   726,   727,     0,
       0,     0,     0,     0,     0,   728,  1473,  1474,     0,     0,
       0,     0,   729,     0,   730,     0,     0,   731,     0,     0,
       0,     0,  1023,     0,     0,   708,     0,   709,     0,     0,
       0,     0,   710,     0,     0,  1475,     0,     0,  1025,     0,
     711,  1476,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   732,     0,     0,     0,   733,     0,
     734,     0,     0,     0,  1477,     0,     0,   735,     0,     0,
       0,     0,  1478,   712,   713,     0,  1479,     0,     0,     0,
       0,   714,     0,     0,     0,     0,     0,     0,     0,     0,
     736,     0,     0,   715,     0,     0,     0,   716,     0,     0,
       0,     0,     0,     0,     0,   737,  1480,  1481,     0,   717,
       0,     0,  1482,     0,     0,     0,     0,  1112,     0,     0,
       0,     0,  1483,     0,  1026,     0,   738,     0,     0,  1484,
       0,  1023,     0,   718,  1485,   739,     0,     0,     0,     0,
     719,   720,     0,     0,     0,     0,     0,  1025,   740,     0,
       0,     0,  1486,   741,     0,   742,     0,     0,     0,     0,
       0,     0,     0,   743,     0,     0,     0,  -757,     0,     0,
    -757,   721,     0,   744,     0,     0,  1057,     0,  1029,     0,
       0,  1030,   745,   722,     0,     0,     0,   723,     0,     0,
       0,   746,     0,   747,   748,     0,     0,   749,     0,   750,
       0,   724,     0,     0,   751,     0,     0,     0,   725,     0,
     165,   726,   727,     0,  1031,     0,     0,     0,     0,   728,
     752,     0,     0,     0,     0,   753,   729,     0,   730,     0,
     754,   731,     0,  1026,     0,     0,     0,     0,     0,     0,
       0,   755,  1022,  -757,   441,   871,     0, -1486,     0,     0,
       0,     0,     0,   756,     0,     0,     0,   757,     0,  -757,
       0,     0,     0,  1022,   758,     0,   871,     0,   732,     0,
       0,     0,   733,     0,   734,     0,     0,     0,     0,     0,
       0,   735,  1032,     0,     0,   442,     0,  1029,     0,     0,
    1030,     0,   443,     0,     0,     0,     0,     0,  1487,     0,
    1488,  1489,  1490,  1491,   736,  1492,     0,  1493,  1494,     0,
    1495,  1496,     0,     0,     0,     0,     0,     0,  1023,   737,
       0,     0,     0,  1031,     0,     0,     0,  1033,  1034,     0,
    1024,     0,     0,     0,  1025,     0,     0, -1560,     0,  1023,
     738,     0,     0,     0,     0,  -757,     0,     0,     0,   739,
       0,  1106,     0,  1035,  1022,  1025,  -757,   871,     0,     0,
       0,     0,   740, -1000,   444,     0,     0,   741,     0,   742,
       0,  1036,     0,     0,     0,     0, -1000,   743,     0,  1037,
       0,   190,   299,     0,     0,     0,  -757,   744,     0,     0,
       0,  1032,     0,  -757,     0,     0,   745,  -757,     0,  -757,
       0,     0,  -757,     0,  -757,   746,     0,   747,   748,     0,
       0,   749,     0,   750,     0,     0,     0,     0,   751,     0,
    1026,     0,     0,     0,     0,     0,     0,   445,     0,     0,
    1023,   441,     0,     0,   752,  -757,  1033,  1034,     0,   753,
    -757,  1026,  1022,     0,   754,   871,  1025,     0,     0,     0,
       0,     0,   441,     0,     0,   755,   446,     0,     0,     0,
    1148,  1027,  1035,     0,     0,     0,     0,   756,  1028,     0,
       0,   757,   442,     0,  1029,     0,  -757,  1030,     0,   443,
    1036,     0,  1027,     0,     0,     0, -1486,     0,  1037,  1028,
       0,   299,     0,   442,     0,  1029,     0,   447,  1030,     0,
     443,     0,     0,  -757,     0,     0,     0,     0,     0,     0,
    1031,     0,     0,     0,     0,     0,     0,     0,  1023,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1152,  1031,  1026,  -757,  1025,     0,     0,     0,     0,  -757,
       0,     0,     0,   441,     0,     0,     0,     0,  -757,  -757,
       0,   444,     0,     0,  1022,     0,     0,   871,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  -757,     0,
       0,     0,   444,  1027,  -757,     0,     0,     0,  1032,  -757,
    1028,     0,     0,     0,   442,     0,  1029,     0,     0,  1030,
       0,   443,  -757,     0,     0,     0, -1486,     0,     0,  1032,
    -757,     0,     0,  -757,     0,     0,     0,     0,     0,  -757,
       0,     0,     0,     0,   445,     0,     0,     0,     0,     0,
    1026,     0,  1031,  1033,  1034,     0,     0,     0,     0,     0,
    1023,   441,     0,     0,     0,   445,     0,     0,     0,  1022,
       0,     0,   871,   446,  1033,  1034,  1025,     0,     0,  1035,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1027,  1022,   444,   446,   871,     0,  1036,  1028,     0,
    1035,     0,   442,     0,  1029,  1037,     0,  1030,   299,   443,
       0,     0,     0,     0,   447,     0,     0,     0,  1036,     0,
    1032,     0,     0,     0,     0,     0,  1037,     0,     0,   299,
       0,     0,     0,     0,     0,   447,     0,     0,     0,     0,
    1031,     0,     0,     0,     0,  1023,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   445,     0,     0,     0,
       0,  1025,  1026,     0,     0,  1033,  1034,     0,  1023,     0,
       0,     0,     0,   441,     0,     0,     0,     0,     0,     0,
       0,   444,     0,     0,  1025,   446,     0,     0,     0,     0,
       0,  1035,     0,     0,     0,  1022,     0,     0,   871,     0,
       0,     0,     0,  1027,     0,     0,     0,     0,  1032,  1036,
    1028,     0,     0,     0,   442,     0,  1029,  1037,     0,  1030,
     299,   443,     0,     0,     0,     0,   447,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1362,   445,     0,     0,  1026,     0,     0,
       0,     0,  1031,  1033,  1034,     0,     0,     0,   441,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1026,  1023,     0,   446,     0,     0,     0,  1022,     0,  1035,
     871,   441,     0,     0,     0,     0,     0,  1025,  1027,     0,
       0,     0,     0,   444,     0,  1028,     0,  1036,     0,   442,
    1022,  1029,     0,   871,  1030,  1037,   443,     0,   299,     0,
       0,  1027,     0,     0,   447,     0,     0,     0,  1028,     0,
    1032,     0,   442,     0,  1029,     0,     0,  1030,     0,   443,
       0,     0,     0,     0,     0,     0,     0,  1031,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1023,     0,     0,   445,     0,     0,     0,
    1031,     0,     0,     0,     0,  1033,  1034,     0,     0,  1025,
       0,     0,     0,  1026,     0,     0,  1023,     0,   444,     0,
       0,  1245,     0,     0,   441,   446,     0,     0,     0,     0,
       0,  1035,  1025,     0,     0,     0,     0,     0,     0,     0,
       0,   444,     0,     0,     0,  1032,     0,     0,     0,  1036,
       0,     0,     0,     0,  1027,     0,     0,  1037,     0,     0,
     299,  1028,     0,     0,     0,   442,   447,  1029,  1032,     0,
    1030,     0,   443,     0,     0,     0,     0,     0,     0,     0,
       0,   445,     0,     0,     0,     0,     0,     0,     0,     0,
    1033,  1034,     0,     0,     0,  1026,     0,     0,  1637,     0,
       0,     0,     0,  1031,   445,     0,   441,     0,     0,     0,
     446,     0,     0,  1033,  1034,     0,  1035,     0,  1026,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   441,
       0,     0,     0,   446,  1036,     0,  1027,     0,     0,  1035,
       0,     0,  1037,  1028,   444,   299,     0,   442,     0,  1029,
       0,   447,  1030,     0,   443,     0,     0,  1036,     0,  1027,
       0,     0,     0,     0,     0,  1037,  1028,     0,   299,     0,
    1070,  1032,  1029,     0,   447,  1030,     0,   443,     0,     0,
       0,     0,     0,     0,     0,  1031,     0,     0,     0,     0,
       0,   632,   633,   634,   635,   636,   637,   638,     0,     0,
       0,     0,  1744,     0,     0,     0,     0,   445,  1031,     0,
       0,     0,     0,     0,     0,     0,  1033,  1034,     0,     0,
    2051,  2052,     0,     0,     0,     0,   444,     0,   639,     0,
     640,   641,   642,   643,   644,   645,   446,     0,     0,     0,
       0,     0,  1035,     0,     0,     0,     0,  1023,     0,   444,
       0,     0,     0,  1032,     0,     0,     0,     0,     0,     0,
    1036,     0,     0,  1025,     0,     0,     0,     0,  1037,     0,
       0,   299,   646,     0,     0,     0,  1032,   447,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   445,
       0,     0,     0,     0,     0,     0,     0,     0,  1033,  1034,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   445,     0,     0,     0,  1023,     0,   446,     0,
       0,  1033,  1034,     0,  1035,     0,     0,     0,     0,     0,
       0,     0,  1025,     0,     0,     0,     0,     0,     0,     0,
       0,   446,  1036,     0,     0,     0,  2053,  1035,     0,  1026,
    1037,     0,     0,   299,     0,   647,     0,     0,     0,   447,
     441,     0,     0,     0,     0,  1036,     0,     0,     0,     0,
       0,   648,     0,  1037,     0,     0,   299,     0,     0,     0,
       0,     0,   447,     0,     0,     0,     0,  2054,  2055,     0,
    1193,     0,     0,     0,     0,     0,     0,  1028,     0,     0,
       0,   442,     0,  1029,     0,     0,  1030,   650,   443,     0,
       0,     0,  2056,     0,     0,     0,     0,     0,  1026,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   441,
     651,     0,     0,     0,     0,     0,     0,     0,     0,  1031,
       0,     0,     0,     0,  1023,   652,     0,     0,     0,     0,
       0,     0,   653,     0,   654,     0,     0,  2057,     0,  1193,
    1025,     0,     0,     0,     0,     0,  1028,   655,     0,     0,
     442,     0,  1029,     0,     0,  1030,     0,   443,     0,     0,
     444,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1032,  1031,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   658,     0,   659,   660,   661,     0,     0,     0,     0,
    2058,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   445,  2059,     0,  1026,     0,     0,   444,
       0,     0,  1033,  1034,     0,     0,     0,   441,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2060,     0,
       0,     0,   446,   663,   664,   665,  1032,     0,  1035,     0,
       0,     0,     0,     0,     0,     0,   666,  1193,     0,   667,
     668,     0,     0,     0,  1028,     0,  1036,     0,   442,     0,
    1029,     0,     0,  1030,  1037,   443,     0,   299,     0,     0,
    2061,     0,   445,   447,     0,  1194,  1195,     0,     0,     0,
       0,  1033,  1034,  1688,  1196,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1031,     0,     0,     0,
       0,   446,     0,     0,     0,     0,     0,  1035,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1036,     0,     0,     0,     0,
       0,     0,     0,  1037,     0,     0,   299,   444,     0,     0,
       0,     0,   447,     0,  1194,  1195,     0,     0,     0,     0,
       0,     0,  1915,  1196,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1032,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     445,     0,     0,     0,     0,     0,     0,     0,     0,  1033,
    1034,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   446,
       0,     0,     0,     0,     0,  1035,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1036,     0,     0,     0,     0,     0,     0,
       0,  1037,     0,     0,   299,     0,     0,     0,     0,     0,
     447,     0,  1194,  1195,     0,     0,     0,     0,     0,     0,
       0,  1196
};

static const yytype_int16 yycheck[] =
{
      84,   176,   132,   416,   230,   575,   726,   902,   944,  1069,
     539,   540,   464,   327,   656,  1141,   872,   873,   690,  1252,
     692,   196,   197,  1323,   755,  1252,   201,   202,   203,   204,
     205,  1252,   207,  1252,   209,  1131,   228,   260,   230,   231,
     897,  1252,   234,  1062,  1286,   916,  1730,  1165,  1089,   373,
     898,   908,  1433,  1434,  1148,   491,  1097,    13,   929,     6,
       6,     9,    17,   193,  1277,  1278,  1279,   697,   827,     6,
    1162,    49,    56,    22,    17,   250,   160,   252,   607,    23,
      70,    70,    85,    48,   259,    70,     6,    28,     9,    96,
      86,     6,   267,   285,   118,   231,  1222,   289,   234,   291,
      30,    70,  1143,  1327,    56,   121,   281,   282,   300,   284,
      92,   303,     0,  1417,   170,   290,    72,   149,    48,  1879,
    1424,   171,    56,    49,   448,  1221,  1424,  1431,  1037,   352,
       1,   182,    88,  1431,   207,    70,   359,     9,   214,    66,
     171,     9,    96,   269,    23,    49,   107,    22,    54,   285,
     236,   121,    70,   289,   248,   291,   331,  1535,    61,   334,
     335,  1867,   337,  1182,   300,    32,  1022,   303,   394,    66,
     396,  1027,   364,   139,   115,  1553,    47,   899,   353,    49,
    1864,   122,   374,    21,   121,    88,    89,   223,    56,   381,
     413,    62,   864,     9,   279,   370,   918,   420,   522,    40,
     392,   923,   394,  1051,   396,  1301,   878,   118,   236,   126,
     433,   214,   236,    70,    49,   372,   224,  1309,   279,   117,
     114,   251,   122,  1601,   308,   417,   118,   419,   364,   200,
     150,   102,  1088,    63,   457,   460,   122,   319,   374,    28,
     415,   467,     9,   905,   174,   381,   918,   470,   423,  1185,
      11,    86,   180,   325,  1013,  1014,   171,   322,   236,     8,
     211,   418,   698,  1641,  1126,  1383,   927,  1363,  1139,   441,
     214,     0,   994,  1367,   466,   467,   468,   330,   310,   941,
    1986,   188,   335,   419,   456,   236,    35,   372,   236,    73,
     951,   483,   374,   375,   248,   183,   167,   164,     9,  1391,
     523,  1163,   477,   528,  1345,   173,   233,   214,   236,   403,
      71,   214,  1331,   397,   285,   441,   400,   188,   541,   380,
     350,  1413,   497,   498,  1566,   236,   115,  1423,   248,   325,
     466,  1544,   468,   418,  1125,   214,   198,  1193,   346,   280,
    1012,   406,   236,   214,   236,   311,   263,   223,   219,   331,
    1245,   305,   527,   214,   577,   223,   442,   218,   896,   582,
     231,   434,   537,   435,   236,  1007,  1008,   905,   906,  1747,
     360,   360,   994,   565,   301,   411,   251,   244,   240,   195,
     456,  2141,   920,   921,  1245,  1015,   442,   321,  1283,   564,
     293,   360,   442,  1115,  1698,   587,   588,   572,   260,   325,
    1698,  1216,   940,   941,   301,   456,   123,   305,   424,  1266,
     442,   442,   394,   543,   442,   985,  1542,   258,   442,  1314,
     236,   325,  1283,   311,  1465,   360,   456,   243,   651,   565,
    1654,   606,  1526,   436,  1291,   442,   611,   341,   613,   435,
    1311,   616,   360,   618,   409,   620,   621,  1295,   319,   320,
     625,   403,   437,  1314,   424,   325,   403,   400,  1217,   443,
     168,   332,  1000,   334,   442,   657,   403,  1362,   458,   458,
     448,   341,  1194,  1195,  1196,   350,   376,  1325,  1570,   409,
     441,   442,  1204,   438,   195,    37,   236,   424,   442,   458,
     325,   666,   667,   260,   442,   442,   442,  1593,   442,   315,
     441,  1362,  1040,   360,  1226,   442,  1228,   456,  1230,   435,
    1232,   441,  1234,  1235,  1236,  1237,  1238,  1239,  1240,  1241,
     994,   442,   442,   458,  1372,   236,   441,   442,   434,  1625,
     166,   435,   243,   363,  1072,   411,  1914,  1655,   322,  1330,
     458,   441,   442,   411,  1604,   187,   502,   871,   442,   236,
     442,   318,   456,   456,  1854,   441,   442,   457,   187,  1600,
    1802,   113,   378,   168,   435,   435,   404,   697,  1106,  1464,
     408,   207,  1194,  1195,  1196,   437,  2260,  1671,   139,   215,
    1016,   442,  1204,  1225,   236,   456,   456,  1965,   236,  1967,
    1232,   407,   175,   450,   451,   452,   453,  1412,   455,   316,
     435,   458,   402,  1464,   315,   251,  1228,    49,    63,   240,
     187,  1149,  1234,  1235,  1236,  1237,  1154,  1995,  1240,  1241,
      25,  2031,   406,  2033,   227,   228,   442,   187,    30,   236,
     123,   823,   448,   187,   200,   827,   227,   228,   830,   831,
     213,   248,   236,   818,  1825,   837,   354,   364,  2026,  2027,
     994,  1293,   288,    30,   258,   300,   167,  1131,   426,   459,
     312,   245,  1756,   368,   839,  1908,   218,   378,   891,    31,
    2051,  1393,   150,   319,   167,   321,  1524,   188,  1400,  1401,
    1402,  1403,  1404,  1405,  1406,  1009,   293,   823,   120,    66,
    1410,   827,   442,   266,   830,   831,   407,   405,   448,   341,
     304,   837,  1721,  1722,  1723,  1335,   898,  1245,  1749,  1339,
      70,   277,   341,   418,  1252,   183,   347,  1960,  1961,  1815,
    1194,  1195,  1196,   128,   126,    70,   310,   919,  1599,   195,
    1204,   923,   456,   925,   288,   927,   928,   448,   930,  1952,
    1953,  1954,  1955,   269,  1282,  1283,   329,  1221,   110,   354,
     311,  1393,  1226,  1473,  1228,   442,  1230,  2167,  1232,   951,
    1234,  1235,  1236,  1237,  1238,  1239,  1240,  1241,   210,   992,
     236,   348,   964,   156,   358,  1871,  1314,   243,  1400,  1401,
    1402,  1403,  1404,  1405,  1406,  1877,  2019,   187,   348,   981,
     245,  1832,  2019,   923,   442,     9,   441,  1439,  2019,   567,
    2019,  1982,  1533,   180,  1985,   997,   442,   982,  2019,   456,
     163,  1349,   364,  1907,  1908,  1353,  1354,  1567,  1356,   903,
    1729,  1013,  1014,  1573,  1362,  1734,  1735,  1301,   964,  1738,
    1739,  1740,   187,  1742,  1743,   442,    50,   240,  2216,  2217,
     924,   448,   926,   311,   240,   981,   449,   931,   442,   315,
    1194,  1195,  1196,   456,  1574,   310,   233,   260,   449,  1051,
    1204,   198,   946,  1583,   260,   240,  1960,  1961,   195,   206,
    1408,    27,   456,     9,   236,   300,    12,  1013,  1014,    15,
      16,   167,  1226,   180,  1228,   260,  1230,     8,   225,  1363,
    1234,  1235,  1236,  1237,  1238,  1239,  1240,  1241,  2198,   456,
     426,   284,   188,   358,  1799,    28,  1801,    12,   363,   236,
      15,    16,   378,   245,    35,   441,   243,   236,  2044,  1393,
     156,   324,   107,   102,   301,     9,  1400,  1401,  1402,  1403,
    1404,  1405,  1406,   456,     1,  1127,   289,     4,  1799,  1834,
    1801,   407,   279,   280,   236,    11,  1803,  2128,   348,  1423,
     287,   288,    19,   202,    83,     9,   293,   294,   368,    25,
      26,   120,    29,   240,  1187,   262,   258,  1097,   245,   156,
     157,  1866,    56,  1834,  1906,  2035,   442,  1169,   310,  1063,
    2279,   195,   448,  2283,   233,  1115,  1628,   442,   315,   245,
     175,    57,   115,   348,   456,  1852,    63,  2296,   185,  1174,
     360,   198,   199,   188,   191,  1866,   404,   299,   418,  1731,
     408,   225,   356,   416,  1736,   360,   441,   442,   296,   297,
    1770,  1771,   236,   166,  1956,  1217,   358,  1959,    82,   243,
      96,    97,   310,    99,   368,   222,   313,   368,   441,   226,
     307,   236,   108,   240,    98,   441,  1796,   384,   284,  1028,
     368,   378,   233,   234,   310,  1805,  1400,  1401,  1402,  1403,
    1404,  1405,  1406,   260,   207,   260,   441,   442,   126,   154,
     319,  2131,   215,    90,    91,  1389,  1055,   326,   356,   202,
     407,  1217,  2018,   530,   418,   151,   152,   418,   535,   173,
     450,   451,   452,   453,  1632,   455,   162,   456,   458,   116,
     418,   315,   358,  1295,   456,   450,   451,   452,   453,  1731,
     455,   195,  2044,   458,  1736,   364,   423,   253,   254,  1593,
    1594,   448,   356,     9,   456,  1619,   403,   456,   213,   436,
     184,  1261,   456,  1325,   240,   202,   272,   273,   120,   223,
    1634,   195,  1814,   240,  1596,   288,   159,  1676,   253,   254,
     163,  1625,   236,   311,   260,   213,   135,    25,    26,   243,
    2092,   195,   310,   260,   378,  2225,   233,   272,   273,  1451,
      56,   237,  1454,   240,   227,   228,   240,  1459,  1928,   264,
    1372,   266,   236,   275,   238,  1377,   404,   241,  1272,   243,
     408,  1383,  1384,   407,   261,  1867,   260,  1947,   456,    67,
     456,    69,   236,  2059,  1334,   263,     2,   169,   266,   243,
       6,   356,   166,  1933,  1964,  1935,   170,   668,   444,   286,
     274,   319,  2117,   321,  2119,   292,   278,    60,   280,   452,
     453,   315,   455,   169,   448,   103,   104,   105,   356,    72,
     437,   456,   195,  1373,   441,   337,   208,  1383,  1384,   319,
     239,   321,   319,   442,   216,  2005,  2006,  1731,   341,   326,
      93,   315,  1736,   438,  2014,   440,   456,   604,   101,   265,
     457,   267,   339,   460,   461,   270,   271,   294,   295,   270,
     271,   315,   150,   236,   152,   377,   352,   379,   342,   153,
     243,   155,   160,   456,   378,  2231,   363,   364,   195,   366,
     233,   234,  1831,  1841,   319,   456,   321,   374,   359,   195,
     427,   428,   429,   430,  1986,   349,  1226,   384,   335,   336,
    1230,   456,   456,   407,   378,   456,   392,   411,  1238,  1239,
     405,   216,  1524,   387,   388,   356,   456,   223,   405,   236,
     235,  1815,   442,   456,   378,   178,   243,  2097,   456,  1823,
     236,   182,   283,   407,   456,  2105,   280,   243,   442,   413,
     280,   403,   315,   277,   448,   403,   234,   395,    24,   456,
    2120,   427,   428,   429,   430,   356,   442,   431,   449,  2099,
     248,  2101,   332,   456,   372,   439,   214,  1731,   442,   456,
     456,   124,  1736,   107,   448,   367,   442,  1871,  2148,    33,
    2150,  1939,    36,   450,   451,   452,   453,  2157,   455,   384,
      44,    45,    46,  2085,   448,   462,    56,   442,   315,   450,
     451,   452,   453,   236,   455,   378,    85,  2177,  2178,   315,
     175,   462,   450,   451,   452,   453,   456,   455,   356,   351,
     458,   283,     6,  1666,   895,     9,   456,   372,   899,   109,
     450,   451,   452,   453,   905,   455,   236,   211,  1633,   910,
     911,   363,   195,  1655,   456,   916,   917,   918,    82,    68,
     249,   280,   923,  1603,   280,   410,  1668,   356,   929,   456,
     249,   378,    23,   277,    98,   442,   456,  1662,   236,   280,
    2240,   301,   378,   944,   945,   448,   947,   427,   428,   429,
     430,  1693,    84,   236,  1775,  1776,  1777,  1778,   456,  1639,
     243,    84,   450,   451,   452,   453,  1646,   455,    82,  1655,
     458,   407,   255,   442,   158,   411,   436,  1702,   400,   442,
    1705,   384,  1668,   401,    98,   317,   435,   403,   234,   200,
     403,  1733,   176,   994,   450,   451,   452,   453,   442,   455,
     364,   448,   458,   319,   218,    55,   442,  1693,   441,   384,
     194,    27,   448,   450,   451,   452,   453,   188,   455,   372,
     184,   458,   456,  1024,   442,   450,   451,   452,   453,   356,
     455,   364,   315,   458,   442,   450,   451,   452,   453,   456,
     455,   438,   156,   458,   225,   346,   214,  1733,   109,   236,
    2138,   405,   306,    37,  1779,   381,   287,   281,   242,   448,
    1785,  1062,   400,   403,   459,   180,    27,   463,   362,   400,
     184,   174,   236,   442,   238,  2195,   456,   241,     9,   456,
     405,   195,   236,   136,   107,    17,   441,   172,  1089,   188,
     402,   459,  2055,   236,    30,   378,  1097,  1098,   381,   382,
     127,   459,  1827,   128,   205,    56,   290,   459,   459,   459,
     274,   225,   459,  1886,  1115,   403,   459,   459,   232,   434,
     459,   130,   236,   459,   238,   459,   348,   241,   319,   243,
    1131,  2219,   132,   100,  2222,   459,   133,   399,  1139,   137,
       6,    49,  1143,     9,   403,   402,   138,   400,   397,   180,
     402,  1152,   143,   248,  1155,   436,  1836,    49,   146,   343,
     274,   180,  1842,   112,    30,   448,   333,   380,   442,   353,
     122,  1896,   227,   114,    49,  1900,   365,   114,   342,   442,
     441,  1182,   403,   187,  1185,   341,   163,   309,   236,   134,
     438,   171,   366,  1194,  1195,  1196,   403,   210,   403,    11,
      66,   315,  1836,  1204,    49,   180,   218,   210,   280,   447,
     193,   455,   446,    25,    26,   233,    82,   218,   270,   458,
    1221,   458,   458,   387,   388,  1226,   458,  1228,   342,  1230,
     341,   415,    98,  1234,  1235,  1236,  1237,  1238,  1239,  1240,
    1241,   398,   403,   373,   131,    57,   266,   269,   265,   413,
    1992,   331,   187,   400,    49,   403,   138,     8,   180,   438,
     438,   126,   403,     9,   378,   307,   173,   431,   308,  1994,
     404,   329,   202,   387,   388,   439,   344,   125,   442,   268,
     435,   110,   435,    49,    96,    97,   175,    99,   141,   285,
     263,   142,   240,   407,   262,   144,   108,   113,   300,   413,
    1301,   394,   289,   284,     7,  2078,  1992,   116,  2084,   220,
    1311,    67,   156,   442,   156,   129,   136,   431,   184,   102,
     328,   328,  2047,  1324,    49,   439,   240,   218,   442,   195,
    1331,    95,   145,  2058,   448,  2060,   264,  1338,   267,   151,
     152,   148,  2084,   457,  1345,   221,    91,   203,   438,   192,
     162,   390,    49,   307,   344,   406,  1357,   240,   147,   225,
     240,   307,  1363,   174,   423,   140,   232,   233,  1369,   293,
     236,     6,   238,   358,    22,   241,    54,   243,   193,   132,
     178,   211,   188,  1346,   601,  1386,  1164,   518,   448,   136,
    1375,  1384,  1882,  1165,   970,   614,  1835,   109,   397,  1400,
    1401,  1402,  1403,  1404,  1405,  1406,   227,   113,   274,    49,
     160,   239,  2185,   890,   247,  2140,   588,   322,  1188,  1675,
     863,    31,  1423,    33,  1890,   237,    36,  1890,  1890,  1677,
    1598,  2204,  2205,  1673,  2082,   301,    46,   878,  1890,     1,
     984,  1890,  1443,   569,     6,  1890,  2074,     9,  2205,   315,
      12,    13,    14,  1890,   124,  1890,  1758,   500,  2200,  1072,
    1839,  2186,  2187,  1436,  1465,  2190,  1435,  2209,  1717,  1051,
    1077,  1756,  2197,  1792,  1288,  1291,   342,  1566,  1802,  2252,
    2253,  1976,  1304,  2256,  1115,  2258,  2228,  1298,  1823,  1840,
    1591,  1615,  1856,  1373,  1339,  1139,    58,  1137,  2223,   930,
    1149,  1646,  2029,  1646,  1695,  1847,  1540,  2040,  2034,  1127,
    2141,  1255,   378,  1628,  2200,   899,   995,   247,  2291,  1309,
      82,   387,   388,  2209,  1250,   870,  1527,  1528,   333,  2254,
    1003,  1080,  2211,    57,   623,   834,    98,  2279,  1479,  1010,
     352,   407,  2176,    -1,    -1,    -1,    -1,   413,    -1,    -1,
      -1,    -1,    -1,    -1,  2296,    -1,  2281,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   431,   176,    -1,    -1,    -1,
      -1,   181,    -1,   439,    -1,    -1,   442,    -1,    -1,    -1,
     392,    -1,   448,    -1,   194,    -1,    -1,    -1,    -1,    -1,
    2224,    -1,  1593,  1594,   156,   157,    -1,    -1,  1599,  1600,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1617,    -1,    -1,    -1,
      -1,    -1,   184,   185,  1625,    -1,    -1,    -1,    -1,   191,
     442,    -1,   242,   195,    -1,    -1,    -1,    -1,    -1,  1640,
      -1,    -1,    -1,    -1,  1645,  1646,  2280,    -1,    -1,    -1,
      -1,    -1,   214,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     222,    -1,    -1,   225,   226,    -1,    -1,    -1,    -1,    -1,
     232,    -1,    -1,    -1,   236,    -1,   238,    -1,    -1,   241,
     290,   243,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   256,   257,    -1,    -1,     6,    -1,
     262,     9,    -1,    -1,   314,    -1,    -1,    -1,    82,    -1,
     272,    -1,   274,    -1,    -1,    -1,    -1,   279,    -1,    -1,
    1721,  1722,  1723,    -1,    98,    -1,    -1,    -1,   338,    -1,
    1731,    -1,    -1,   343,    -1,  1736,    -1,    -1,    -1,    -1,
     302,    -1,    -1,   353,    -1,    -1,    -1,   357,  1749,    -1,
      -1,    -1,    -1,   315,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    82,    -1,    -1,    -1,    -1,    -1,
     342,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      98,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   177,   112,   415,    -1,  1808,    -1,    -1,
     184,    -1,    -1,  1814,  1815,   425,   378,    -1,    -1,    -1,
      -1,    -1,  1823,    -1,    -1,   387,   388,    -1,    -1,    -1,
      -1,  1832,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1840,
      -1,    -1,    -1,    -1,    -1,   407,    -1,    -1,    -1,    -1,
      -1,   413,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   236,    -1,   238,    -1,  1867,   241,    -1,   431,
    1871,    -1,    -1,     0,     1,    -1,   184,   439,    -1,    -1,
     442,    -1,    -1,    -1,    -1,    -1,   448,   195,   450,   451,
      -1,    -1,    -1,   455,    21,   457,    -1,   459,   460,   461,
     274,    -1,   210,    -1,  1905,  1906,    -1,    34,    -1,    -1,
      37,    38,    39,    40,    41,    42,    43,   225,    -1,    -1,
      -1,    -1,    -1,    -1,   232,    -1,    -1,    -1,   236,    -1,
     238,    -1,    -1,   241,    -1,   243,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    74,    -1,    76,
      77,    78,    79,    80,    81,  1956,    -1,    -1,  1959,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   274,    -1,   342,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1986,    -1,    -1,    -1,    -1,
      -1,   118,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   315,   135,    -1,
      -1,    -1,   139,   387,   388,    -1,    -1,  2018,    -1,    -1,
      -1,    -1,    -1,   397,  2025,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   342,    -1,    -1,    -1,    -1,   413,
     167,   168,    -1,  2044,    -1,    -1,    -1,    -1,    -1,   423,
      -1,    -1,    -1,    -1,    -1,    -1,   183,   431,    -1,    -1,
      -1,   188,   436,    -1,    -1,   439,    -1,   441,   442,    -1,
     378,    -1,    -1,    -1,   201,    -1,    -1,    -1,    -1,   387,
     388,    -1,    -1,    -1,    -1,    -1,    -1,   214,    -1,    -1,
     217,  2092,    -1,    -1,    -1,    -1,   223,    -1,    -1,   407,
     227,   228,    -1,    -1,    -1,   413,    -1,    -1,   235,   236,
      -1,    -1,   239,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   431,    -1,    -1,   253,    -1,    -1,    -1,
      -1,   439,    -1,    -1,   442,    -1,    -1,    -1,    -1,    -1,
     448,     0,     1,    -1,     3,    -1,     5,    -1,    -1,   276,
    2151,    10,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    18,
      -1,    -1,    -1,    -1,   291,  2166,    -1,    -1,  2169,    -1,
      -1,   298,    -1,   300,    -1,    -1,    -1,    -1,    -1,    -1,
     307,    -1,    -1,    -1,   311,    -1,   313,    -1,    -1,    -1,
      -1,    -1,    51,    52,    -1,    -1,   323,    -1,  2199,    -1,
      59,    -1,    -1,   330,    -1,   332,    -1,    -1,    -1,    -1,
      -1,    -1,    71,    -1,    -1,    -1,    75,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   351,    -1,    -1,   354,    87,    -1,
    2231,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     367,  2242,   369,   370,   371,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   111,    -1,    -1,    -1,    -1,    -1,    -1,   118,
     119,    -1,    -1,    -1,    -1,    -1,   393,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   135,    -1,    -1,    -1,
     139,    -1,    -1,  2284,   411,    -1,    -1,    -1,    -1,    -1,
     149,    -1,   419,   420,   421,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   161,    -1,    -1,   432,   165,    -1,   435,   436,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   444,    -1,    -1,
     179,    -1,   449,    -1,   183,    -1,    -1,   186,    -1,   456,
     189,   190,    -1,    -1,    -1,    -1,    -1,    -1,   197,    -1,
      -1,    -1,    -1,    -1,    -1,   204,    -1,   206,    -1,    -1,
     209,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   246,    -1,    -1,
      -1,   250,    -1,   252,    -1,    -1,    -1,    -1,    -1,    -1,
     259,    -1,    -1,    -1,     1,    -1,     3,    -1,     5,    -1,
      -1,    -1,    -1,    10,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    18,    -1,   282,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   297,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   311,    -1,    51,    52,    -1,    -1,    -1,   318,
      -1,    -1,    59,    -1,    -1,    -1,    -1,    -1,   327,    -1,
      -1,    -1,    -1,    -1,    71,    -1,    -1,    -1,    75,    -1,
      -1,   340,    -1,    -1,    -1,    -1,   345,    -1,   347,    -1,
      87,    -1,    -1,    -1,    -1,    -1,   355,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   365,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   111,   374,    -1,    -1,    -1,    -1,
      -1,   118,   119,    -1,   383,    -1,   385,   386,    -1,   126,
     389,    -1,   391,    -1,    -1,     6,    -1,   396,     9,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   149,   412,    -1,    -1,    -1,    -1,   417,    -1,
      -1,    -1,    -1,   422,   161,    -1,    -1,    -1,   165,    -1,
      -1,    -1,    -1,    -1,   433,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   179,   442,    -1,    -1,   445,    -1,    -1,   186,
     449,    -1,   189,   190,    -1,    -1,    -1,   456,    -1,    -1,
     197,    -1,    -1,    -1,    -1,    -1,    -1,   204,    -1,   206,
      -1,    82,   209,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     6,    -1,    -1,     9,    98,    -1,    12,
      13,    14,    -1,    -1,    17,    -1,    -1,    -1,    21,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   246,
      -1,    -1,    -1,   250,    -1,   252,    -1,    -1,    -1,    -1,
      -1,    -1,   259,    -1,    -1,    -1,    -1,    -1,    37,    38,
      39,    40,    41,    42,    -1,    58,    -1,    -1,   149,    -1,
      -1,    -1,    -1,    -1,    -1,   282,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    82,
     297,    -1,    -1,    -1,    -1,    74,    -1,    76,    77,    78,
      79,    80,    81,   184,    -1,    98,    -1,    -1,    -1,     6,
      -1,   318,     9,    -1,   195,    12,    13,    14,    -1,    -1,
     327,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   340,    -1,    -1,    -1,    -1,   345,   118,
     347,    -1,    -1,    -1,   225,    -1,    -1,    -1,   355,    -1,
      -1,   232,    -1,    -1,    -1,   236,    -1,   238,   365,    -1,
     241,    58,   243,   156,   157,    -1,    -1,   374,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   383,    -1,   385,   386,
      -1,    -1,   389,    -1,   391,    82,    -1,    -1,    -1,   396,
      -1,   184,   185,   274,    -1,    -1,    -1,    -1,   191,    -1,
      -1,    98,   195,    -1,    -1,   412,    -1,    -1,    -1,    -1,
     417,    -1,    -1,    -1,    -1,   422,    -1,    -1,    -1,    -1,
      -1,   214,   201,    -1,    -1,    -1,   433,    -1,    -1,   222,
      -1,    -1,   225,   226,   315,   442,    -1,    -1,   445,   232,
      -1,    -1,   449,   236,    -1,   238,    -1,    -1,   241,   456,
     243,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   156,
     157,   342,    -1,   256,   257,    -1,    -1,    -1,    -1,   262,
      -1,    -1,    -1,    -1,   253,    -1,    -1,    -1,    -1,   272,
      -1,   274,    -1,    -1,    -1,    -1,   279,   184,   185,    -1,
      -1,    -1,    -1,    -1,   191,    -1,    -1,   378,   195,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   387,   388,    -1,   302,
      -1,    -1,   291,    -1,    -1,    -1,    -1,   214,    -1,    -1,
      -1,   300,   315,   404,    -1,   222,   407,   408,   225,   226,
      -1,    -1,   413,    -1,   313,   232,    -1,    -1,    -1,   236,
      -1,   238,    -1,    -1,   241,    -1,   243,    -1,    -1,   342,
     431,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   439,   256,
     257,   442,    -1,    -1,    -1,   262,    -1,   448,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   272,    -1,   274,    -1,    -1,
      -1,    -1,   279,    -1,    -1,   378,    -1,    -1,    -1,    -1,
     369,   370,   371,    -1,   387,   388,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   302,    -1,    -1,    -1,    -1,
      -1,   404,    -1,    -1,   407,   408,    -1,    -1,   315,    -1,
     413,     3,    -1,     5,    -1,    -1,    -1,    -1,    10,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    18,    -1,   431,    -1,
     419,   420,   421,    -1,    -1,   342,   439,    -1,    -1,   442,
      -1,    -1,    -1,    -1,    -1,   448,    -1,   450,   451,    -1,
      -1,    -1,   455,    -1,   457,    -1,   459,   460,   461,    51,
      52,    -1,    12,    13,    14,    -1,    -1,    59,    -1,    -1,
      20,   378,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    71,
     387,   388,    -1,    75,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    87,    -1,    -1,    -1,    -1,
     407,    -1,    -1,    -1,    -1,    -1,   413,    -1,    58,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   111,
      -1,    -1,    -1,    -1,   431,    -1,   118,   119,    -1,    -1,
      -1,    -1,   439,    -1,    -1,   442,    -1,    -1,    -1,    -1,
      -1,   448,    -1,   450,   451,    -1,    -1,    -1,   455,    -1,
     457,    -1,   459,   460,   461,    -1,    -1,   149,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   161,
      -1,    -1,    -1,   165,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   179,    -1,    -1,
      -1,    -1,    -1,    -1,   186,    -1,    -1,   189,   190,    -1,
      -1,    -1,    -1,    -1,    -1,   197,   156,   157,    -1,    -1,
      -1,    -1,   204,    -1,   206,    -1,    -1,   209,    -1,    -1,
      -1,    -1,    82,    -1,    -1,     3,    -1,     5,    -1,    -1,
      -1,    -1,    10,    -1,    -1,   185,    -1,    -1,    98,    -1,
      18,   191,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   246,    -1,    -1,    -1,   250,    -1,
     252,    -1,    -1,    -1,   214,    -1,    -1,   259,    -1,    -1,
      -1,    -1,   222,    51,    52,    -1,   226,    -1,    -1,    -1,
      -1,    59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     282,    -1,    -1,    71,    -1,    -1,    -1,    75,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   297,   256,   257,    -1,    87,
      -1,    -1,   262,    -1,    -1,    -1,    -1,   177,    -1,    -1,
      -1,    -1,   272,    -1,   184,    -1,   318,    -1,    -1,   279,
      -1,    82,    -1,   111,   284,   327,    -1,    -1,    -1,    -1,
     118,   119,    -1,    -1,    -1,    -1,    -1,    98,   340,    -1,
      -1,    -1,   302,   345,    -1,   347,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   355,    -1,    -1,    -1,     6,    -1,    -1,
       9,   149,    -1,   365,    -1,    -1,   236,    -1,   238,    -1,
      -1,   241,   374,   161,    -1,    -1,    -1,   165,    -1,    -1,
      -1,   383,    -1,   385,   386,    -1,    -1,   389,    -1,   391,
      -1,   179,    -1,    -1,   396,    -1,    -1,    -1,   186,    -1,
      49,   189,   190,    -1,   274,    -1,    -1,    -1,    -1,   197,
     412,    -1,    -1,    -1,    -1,   417,   204,    -1,   206,    -1,
     422,   209,    -1,   184,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   433,     6,    82,   195,     9,    -1,    86,    -1,    -1,
      -1,    -1,    -1,   445,    -1,    -1,    -1,   449,    -1,    98,
      -1,    -1,    -1,     6,   456,    -1,     9,    -1,   246,    -1,
      -1,    -1,   250,    -1,   252,    -1,    -1,    -1,    -1,    -1,
      -1,   259,   342,    -1,    -1,   236,    -1,   238,    -1,    -1,
     241,    -1,   243,    -1,    -1,    -1,    -1,    -1,   448,    -1,
     450,   451,   452,   453,   282,   455,    -1,   457,   458,    -1,
     460,   461,    -1,    -1,    -1,    -1,    -1,    -1,    82,   297,
      -1,    -1,    -1,   274,    -1,    -1,    -1,   387,   388,    -1,
      94,    -1,    -1,    -1,    98,    -1,    -1,   397,    -1,    82,
     318,    -1,    -1,    -1,    -1,   184,    -1,    -1,    -1,   327,
      -1,    94,    -1,   413,     6,    98,   195,     9,    -1,    -1,
      -1,    -1,   340,   423,   315,    -1,    -1,   345,    -1,   347,
      -1,   431,    -1,    -1,    -1,    -1,   436,   355,    -1,   439,
      -1,   441,   442,    -1,    -1,    -1,   225,   365,    -1,    -1,
      -1,   342,    -1,   232,    -1,    -1,   374,   236,    -1,   238,
      -1,    -1,   241,    -1,   243,   383,    -1,   385,   386,    -1,
      -1,   389,    -1,   391,    -1,    -1,    -1,    -1,   396,    -1,
     184,    -1,    -1,    -1,    -1,    -1,    -1,   378,    -1,    -1,
      82,   195,    -1,    -1,   412,   274,   387,   388,    -1,   417,
     279,   184,     6,    -1,   422,     9,    98,    -1,    -1,    -1,
      -1,    -1,   195,    -1,    -1,   433,   407,    -1,    -1,    -1,
     112,   225,   413,    -1,    -1,    -1,    -1,   445,   232,    -1,
      -1,   449,   236,    -1,   238,    -1,   315,   241,    -1,   243,
     431,    -1,   225,    -1,    -1,    -1,   325,    -1,   439,   232,
      -1,   442,    -1,   236,    -1,   238,    -1,   448,   241,    -1,
     243,    -1,    -1,   342,    -1,    -1,    -1,    -1,    -1,    -1,
     274,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    82,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      94,   274,   184,   372,    98,    -1,    -1,    -1,    -1,   378,
      -1,    -1,    -1,   195,    -1,    -1,    -1,    -1,   387,   388,
      -1,   315,    -1,    -1,     6,    -1,    -1,     9,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   407,    -1,
      -1,    -1,   315,   225,   413,    -1,    -1,    -1,   342,   418,
     232,    -1,    -1,    -1,   236,    -1,   238,    -1,    -1,   241,
      -1,   243,   431,    -1,    -1,    -1,   435,    -1,    -1,   342,
     439,    -1,    -1,   442,    -1,    -1,    -1,    -1,    -1,   448,
      -1,    -1,    -1,    -1,   378,    -1,    -1,    -1,    -1,    -1,
     184,    -1,   274,   387,   388,    -1,    -1,    -1,    -1,    -1,
      82,   195,    -1,    -1,    -1,   378,    -1,    -1,    -1,     6,
      -1,    -1,     9,   407,   387,   388,    98,    -1,    -1,   413,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   225,     6,   315,   407,     9,    -1,   431,   232,    -1,
     413,    -1,   236,    -1,   238,   439,    -1,   241,   442,   243,
      -1,    -1,    -1,    -1,   448,    -1,    -1,    -1,   431,    -1,
     342,    -1,    -1,    -1,    -1,    -1,   439,    -1,    -1,   442,
      -1,    -1,    -1,    -1,    -1,   448,    -1,    -1,    -1,    -1,
     274,    -1,    -1,    -1,    -1,    82,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   378,    -1,    -1,    -1,
      -1,    98,   184,    -1,    -1,   387,   388,    -1,    82,    -1,
      -1,    -1,    -1,   195,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   315,    -1,    -1,    98,   407,    -1,    -1,    -1,    -1,
      -1,   413,    -1,    -1,    -1,     6,    -1,    -1,     9,    -1,
      -1,    -1,    -1,   225,    -1,    -1,    -1,    -1,   342,   431,
     232,    -1,    -1,    -1,   236,    -1,   238,   439,    -1,   241,
     442,   243,    -1,    -1,    -1,    -1,   448,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   180,   378,    -1,    -1,   184,    -1,    -1,
      -1,    -1,   274,   387,   388,    -1,    -1,    -1,   195,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     184,    82,    -1,   407,    -1,    -1,    -1,     6,    -1,   413,
       9,   195,    -1,    -1,    -1,    -1,    -1,    98,   225,    -1,
      -1,    -1,    -1,   315,    -1,   232,    -1,   431,    -1,   236,
       6,   238,    -1,     9,   241,   439,   243,    -1,   442,    -1,
      -1,   225,    -1,    -1,   448,    -1,    -1,    -1,   232,    -1,
     342,    -1,   236,    -1,   238,    -1,    -1,   241,    -1,   243,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   274,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    82,    -1,    -1,   378,    -1,    -1,    -1,
     274,    -1,    -1,    -1,    -1,   387,   388,    -1,    -1,    98,
      -1,    -1,    -1,   184,    -1,    -1,    82,    -1,   315,    -1,
      -1,   403,    -1,    -1,   195,   407,    -1,    -1,    -1,    -1,
      -1,   413,    98,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   315,    -1,    -1,    -1,   342,    -1,    -1,    -1,   431,
      -1,    -1,    -1,    -1,   225,    -1,    -1,   439,    -1,    -1,
     442,   232,    -1,    -1,    -1,   236,   448,   238,   342,    -1,
     241,    -1,   243,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   378,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     387,   388,    -1,    -1,    -1,   184,    -1,    -1,   372,    -1,
      -1,    -1,    -1,   274,   378,    -1,   195,    -1,    -1,    -1,
     407,    -1,    -1,   387,   388,    -1,   413,    -1,   184,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   195,
      -1,    -1,    -1,   407,   431,    -1,   225,    -1,    -1,   413,
      -1,    -1,   439,   232,   315,   442,    -1,   236,    -1,   238,
      -1,   448,   241,    -1,   243,    -1,    -1,   431,    -1,   225,
      -1,    -1,    -1,    -1,    -1,   439,   232,    -1,   442,    -1,
     236,   342,   238,    -1,   448,   241,    -1,   243,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   274,    -1,    -1,    -1,    -1,
      -1,    37,    38,    39,    40,    41,    42,    43,    -1,    -1,
      -1,    -1,   373,    -1,    -1,    -1,    -1,   378,   274,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   387,   388,    -1,    -1,
      66,    67,    -1,    -1,    -1,    -1,   315,    -1,    74,    -1,
      76,    77,    78,    79,    80,    81,   407,    -1,    -1,    -1,
      -1,    -1,   413,    -1,    -1,    -1,    -1,    82,    -1,   315,
      -1,    -1,    -1,   342,    -1,    -1,    -1,    -1,    -1,    -1,
     431,    -1,    -1,    98,    -1,    -1,    -1,    -1,   439,    -1,
      -1,   442,   118,    -1,    -1,    -1,   342,   448,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   378,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   387,   388,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   378,    -1,    -1,    -1,    82,    -1,   407,    -1,
      -1,   387,   388,    -1,   413,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    98,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   407,   431,    -1,    -1,    -1,   192,   413,    -1,   184,
     439,    -1,    -1,   442,    -1,   201,    -1,    -1,    -1,   448,
     195,    -1,    -1,    -1,    -1,   431,    -1,    -1,    -1,    -1,
      -1,   217,    -1,   439,    -1,    -1,   442,    -1,    -1,    -1,
      -1,    -1,   448,    -1,    -1,    -1,    -1,   233,   234,    -1,
     225,    -1,    -1,    -1,    -1,    -1,    -1,   232,    -1,    -1,
      -1,   236,    -1,   238,    -1,    -1,   241,   253,   243,    -1,
      -1,    -1,   258,    -1,    -1,    -1,    -1,    -1,   184,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   195,
     276,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   274,
      -1,    -1,    -1,    -1,    82,   291,    -1,    -1,    -1,    -1,
      -1,    -1,   298,    -1,   300,    -1,    -1,   303,    -1,   225,
      98,    -1,    -1,    -1,    -1,    -1,   232,   313,    -1,    -1,
     236,    -1,   238,    -1,    -1,   241,    -1,   243,    -1,    -1,
     315,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   342,   274,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   367,    -1,   369,   370,   371,    -1,    -1,    -1,    -1,
     376,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   378,   390,    -1,   184,    -1,    -1,   315,
      -1,    -1,   387,   388,    -1,    -1,    -1,   195,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   414,    -1,
      -1,    -1,   407,   419,   420,   421,   342,    -1,   413,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   432,   225,    -1,   435,
     436,    -1,    -1,    -1,   232,    -1,   431,    -1,   236,    -1,
     238,    -1,    -1,   241,   439,   243,    -1,   442,    -1,    -1,
     456,    -1,   378,   448,    -1,   450,   451,    -1,    -1,    -1,
      -1,   387,   388,   458,   459,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   274,    -1,    -1,    -1,
      -1,   407,    -1,    -1,    -1,    -1,    -1,   413,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   431,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   439,    -1,    -1,   442,   315,    -1,    -1,
      -1,    -1,   448,    -1,   450,   451,    -1,    -1,    -1,    -1,
      -1,    -1,   458,   459,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   342,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     378,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   387,
     388,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   407,
      -1,    -1,    -1,    -1,    -1,   413,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   431,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   439,    -1,    -1,   442,    -1,    -1,    -1,    -1,    -1,
     448,    -1,   450,   451,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   459
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int16 yystos[] =
{
       0,   465,   466,     0,   183,   311,   467,   468,   469,   475,
     482,   484,   456,   456,     0,   468,   150,   490,   490,   236,
     312,   485,   485,   120,   470,   476,    27,   486,   486,   456,
     102,   595,   595,   236,   456,   483,    83,   491,   120,   471,
     477,   214,   487,  1143,   356,   169,   208,   216,   545,   456,
     307,   728,   728,   456,    73,   322,   406,   488,   489,   456,
     456,   356,   456,   168,   354,   405,   596,   602,   120,   472,
     478,   482,   135,   481,   489,   310,  1155,   492,   546,   456,
     547,   356,   444,   627,   598,    54,   434,   731,   139,   472,
     479,   490,   485,   275,   337,   377,   379,   493,   494,   498,
     506,   511,   549,   169,   548,    22,   251,   350,   584,   585,
     586,   587,   589,   593,   594,   456,   356,   239,   682,   442,
     601,   603,  1073,   733,   732,   341,   739,   485,   473,   456,
     456,   456,   456,   456,   359,   550,   456,   216,   583,    60,
      72,    93,   101,   178,   405,  1139,   319,   374,   375,   588,
     456,   586,   456,   594,   597,   456,   356,   235,   684,   600,
     602,   629,   630,   631,   604,    49,   734,   735,   736,  1134,
     734,   442,   456,   456,   595,   245,   358,   442,   497,   499,
     500,   501,   502,   504,   505,  1155,   182,   507,   508,   509,
     441,   495,   496,   497,  1169,    11,    25,    26,    57,    96,
      97,    99,   108,   151,   152,   162,   237,   352,   392,   442,
     512,   513,   514,   515,   522,   531,   535,   538,   539,   540,
     541,   542,   543,   544,   283,  1120,   549,   456,   280,   280,
    1152,   403,   277,  1151,   403,   395,  1163,    24,  1130,   599,
     628,   456,   356,   332,   686,   603,   449,   632,   633,  1114,
     605,   735,   372,   418,   737,   325,   435,   729,   474,   372,
    1143,   456,   500,   456,   501,    63,   363,  1126,     9,   236,
     510,   456,   509,   456,   456,   496,   107,   442,  1085,  1143,
    1143,  1085,   384,   367,  1159,  1143,  1143,  1143,  1143,  1143,
    1085,  1143,    56,  1136,  1143,   456,   514,  1085,   584,   442,
    1080,  1081,  1100,  1080,  1081,   236,  1081,    85,  1137,   175,
    1140,   600,   629,   683,   456,   356,   351,   726,   629,   456,
     456,   633,  1114,   227,   228,   634,   637,   638,   644,     1,
      47,    62,   102,   219,   231,   319,   320,   332,   334,   435,
     456,   606,   607,   609,   613,   615,   617,   618,   624,   625,
     626,  1143,  1143,   372,   283,   738,   109,   740,   728,  1143,
     236,  1103,   456,   363,  1143,   211,   211,   236,   456,   249,
     523,  1085,  1085,  1143,  1143,  1143,  1081,    68,  1085,  1085,
    1081,  1143,  1081,   532,   533,  1085,    96,   517,  1085,   551,
     200,   277,  1123,  1081,   280,   410,   280,   590,   591,  1073,
    1072,  1073,   629,   685,   456,   356,   634,   171,   442,   640,
     641,   442,   640,  1137,  1143,   319,   321,  1124,  1124,  1143,
    1137,  1143,   249,  1149,  1143,    23,  1129,   277,   167,   188,
      31,   110,  1103,  1143,   442,   456,   730,   478,  1103,  1081,
    1143,   195,   236,   243,   315,   378,   407,   448,   536,   537,
    1106,  1081,   236,  1081,    23,   214,  1085,  1144,   278,   280,
     519,   520,   521,   516,   552,  1100,  1080,   280,  1080,   591,
     301,   592,  1073,   629,   687,   456,   635,    84,   636,  1103,
     442,  1143,  1129,  1082,  1100,   279,   380,   614,   236,  1081,
    1084,  1103,   436,  1143,   442,   725,   725,   170,   442,  1103,
     741,   742,   139,   480,    56,   443,   503,   124,   195,   236,
     243,   255,   315,   378,   381,   382,   448,   524,   525,   526,
     529,   537,   400,   534,  1103,   520,   384,  1162,   518,     1,
       4,    19,    29,   202,   233,   240,   261,   286,   292,   319,
     326,   339,   364,   366,   374,   405,   456,   553,   554,   559,
     561,   566,   567,   568,   569,   573,   574,   575,   576,   577,
     578,   579,   580,   582,  1126,  1080,  1103,   317,   688,   689,
     690,   727,   645,   642,  1143,   435,   674,   403,   612,  1100,
     234,  1147,   403,  1136,   200,  1142,   442,  1143,  1143,   742,
       1,   442,   743,   744,   745,   746,   747,   752,   485,   526,
      17,   400,  1106,  1103,  1143,   520,  1149,   319,   403,  1167,
     364,  1149,   218,  1145,  1143,    55,  1135,    37,   113,  1133,
    1145,  1145,   260,  1103,  1169,   384,  1143,   725,   690,     1,
      21,    34,    37,    38,    39,    40,    41,    42,    43,    74,
      76,    77,    78,    79,    80,    81,   118,   201,   217,   236,
     253,   276,   291,   298,   300,   313,   323,   330,   367,   369,
     370,   371,   393,   419,   420,   421,   432,   435,   436,   639,
     646,   647,   648,   650,   651,   652,   653,   654,   656,   668,
     669,   671,   672,   673,   679,   680,   681,  1143,  1160,    27,
    1131,   188,  1144,  1103,    56,   321,   608,   619,  1103,   372,
    1161,   236,   616,  1100,   616,   126,   456,   356,     3,     5,
      10,    18,    51,    52,    59,    71,    75,    87,   111,   118,
     119,   149,   161,   165,   179,   186,   189,   190,   197,   204,
     206,   209,   246,   250,   252,   259,   282,   297,   318,   327,
     340,   345,   347,   355,   365,   374,   383,   385,   386,   389,
     391,   396,   412,   417,   422,   433,   445,   449,   456,   753,
     754,   764,   769,   773,   778,   791,   794,   799,   804,   805,
     806,   809,   811,   818,   822,   824,   839,   842,   844,   846,
     849,   851,   857,   866,   868,   885,   887,   890,   894,   900,
     910,   917,   919,   922,   926,   927,   938,   949,   959,   965,
     970,   976,   980,   982,   984,   986,   989,  1000,  1001,  1010,
    1012,  1013,  1170,   456,   527,   529,  1085,  1143,  1145,   123,
     167,   556,  1143,  1143,   319,   326,   574,  1143,  1143,   364,
    1143,  1143,  1130,     9,   260,   318,   581,  1143,   442,   691,
     225,   368,   418,   368,   418,   368,   418,   368,   418,   368,
     418,   438,  1168,   346,  1157,  1103,  1099,  1100,  1100,   214,
     224,   346,   670,  1143,  1143,  1098,  1099,   167,   188,   223,
     411,     9,    50,   225,   643,  1104,  1105,  1106,   676,   677,
    1104,    30,   620,   621,   622,   623,  1132,  1169,  1136,   180,
     611,  1141,   109,   236,   748,   755,   765,   770,   774,   779,
     792,   795,   800,   807,   810,   812,   819,   823,   825,   840,
     843,   845,  1167,   850,     1,   852,   858,   867,   869,   886,
     888,   891,   895,   901,   911,   918,   920,   923,   928,   939,
     950,   960,   195,   236,   243,   315,   349,   378,   448,   969,
     971,   977,   306,   981,   983,   985,   987,   990,   188,  1002,
    1140,  1014,   195,   236,   243,   315,   378,   448,   528,   530,
     123,   316,   364,   560,  1143,   117,   305,   555,    32,   164,
     244,   570,  1081,  1084,   381,  1081,  1081,   287,  1154,  1154,
     281,  1081,    61,    88,    89,   293,   456,   692,   693,   697,
    1143,   448,   403,   657,   459,  1101,  1102,   400,   653,  1104,
     180,    27,   649,   362,  1122,  1122,  1106,  1151,  1151,   463,
     675,   677,   400,    48,   409,   174,   612,  1103,   456,   456,
     756,  1098,     6,    82,    94,    98,   184,   225,   232,   238,
     241,   274,   342,   387,   388,   413,   431,   439,   766,  1067,
    1088,  1089,  1098,  1104,  1107,   442,   771,  1054,  1055,  1056,
     236,   775,   776,  1077,  1078,  1079,  1100,   236,  1096,  1098,
    1107,     9,   793,   796,   801,  1068,  1069,  1089,  1073,   405,
     236,   813,  1088,  1095,  1098,   820,  1089,   236,   404,   408,
     826,   827,  1054,   296,   297,   310,   356,   841,     6,  1086,
    1087,  1098,  1098,   847,   136,  1053,  1054,  1086,   696,  1098,
     870,  1098,  1104,  1107,   951,  1100,    94,   889,  1089,   892,
    1089,   896,   177,   236,   902,   905,   906,   907,  1077,  1096,
    1100,  1169,  1073,  1070,  1100,  1073,  1070,     9,   929,  1071,
    1100,   150,   248,   940,   941,   942,   943,   945,   946,   947,
     948,  1074,  1075,  1086,   951,  1073,   966,   967,   112,   972,
     973,  1089,    94,   978,  1088,   696,  1098,  1073,  1098,     8,
      35,  1004,   107,  1070,    17,  1081,   118,   236,   557,  1148,
     441,   571,   571,   122,   376,   441,   457,   565,  1116,  1125,
    1081,  1083,  1143,   172,   694,   695,   694,  1144,   705,   188,
    1103,   402,  1166,   225,   450,   451,   459,  1064,  1066,  1067,
    1090,  1098,  1105,  1107,   459,  1102,  1100,  1089,   236,  1135,
    1099,  1099,  1106,  1168,  1104,  1084,  1084,  1132,  1136,   127,
     763,    30,   180,   757,  1132,  1151,   459,  1098,   459,  1108,
     459,  1109,  1151,  1123,   459,   459,   459,   459,   459,   459,
     459,   459,  1108,   128,   768,   403,   767,  1089,   205,  1117,
      56,  1057,  1058,   776,   403,  1123,   434,   780,   236,  1095,
    1098,  1073,   130,   802,   156,   457,   803,  1069,   348,  1121,
     319,  1156,  1072,   132,   817,   757,   427,   428,   429,   430,
     133,   821,    49,   210,   780,    17,   438,   828,   829,   830,
     834,  1128,   100,  1151,  1087,  1076,   399,  1165,   859,  1169,
    1098,    92,   331,   394,   871,   872,   873,   877,   882,   953,
    1089,   403,   137,   893,    49,   166,   207,   215,   288,   897,
     906,   138,   903,   423,   436,   400,   402,   397,   258,   304,
    1118,   180,  1015,  1156,  1015,  1071,   143,   937,   436,   931,
    1093,  1098,  1105,   946,   948,  1086,   403,  1075,   121,   403,
     424,   944,   961,   187,   341,   968,  1134,   210,   973,  1098,
     146,   979,   180,   180,   319,   321,   988,   112,   991,   333,
     380,  1005,  1152,  1015,   530,   565,  1116,   558,  1100,   240,
     347,  1143,   122,   562,   563,  1095,   696,   703,  1103,   637,
     706,   114,   658,  1151,  1066,  1066,  1066,    70,   360,   458,
    1065,   450,   451,   452,   453,   455,   462,  1066,    49,   365,
    1158,  1147,  1084,   114,   610,  1093,    25,    26,    67,    69,
     103,   104,   105,   150,   152,   160,   234,   401,   442,  1075,
     441,   760,    66,   233,   301,   758,   759,   149,   310,  1091,
    1099,  1064,  1066,   403,  1066,  1064,  1110,  1099,  1105,  1107,
     442,  1066,  1113,  1066,  1066,  1112,  1066,  1064,  1064,  1066,
    1111,  1066,  1068,  1089,   187,   341,   772,  1117,    12,    13,
      14,    20,    58,   156,   157,   185,   191,   214,   222,   226,
     256,   257,   262,   272,   279,   284,   302,   448,   450,   451,
     452,   453,   455,   457,   458,   460,   461,  1059,  1060,  1061,
    1062,  1063,    12,    13,    14,    58,   214,   256,   257,   262,
     272,   279,   302,   450,   451,   455,   459,  1059,  1060,  1061,
    1062,  1063,  1089,   309,   777,  1079,   781,   187,   341,   785,
     324,   416,   797,   798,  1169,  1054,   213,   266,  1046,  1047,
    1048,  1050,   426,   441,   814,  1169,   163,  1021,  1022,  1021,
    1021,  1021,  1089,  1068,  1089,    21,   404,   408,   835,   836,
    1055,   134,   838,   440,   830,   832,   438,   831,   827,  1099,
     114,   848,  1077,   853,     9,    12,    15,    16,   253,   254,
     272,   273,   860,   864,   171,  1093,     9,    56,   173,   223,
     411,   878,   879,   880,   874,   872,   955,  1125,  1152,   403,
    1086,  1068,  1089,   366,   898,   749,   750,  1053,   908,   909,
    1098,  1077,     8,    35,  1017,  1156,  1095,   210,   912,   924,
    1169,   932,  1132,  1098,   932,   403,   403,   521,   149,   404,
     408,  1089,    49,   218,   962,  1089,  1089,   372,  1089,  1098,
     180,  1068,  1089,  1093,  1134,   210,   994,  1098,   159,   163,
    1006,     9,  1011,  1077,   924,   562,  1100,   280,   564,  1081,
    1116,   564,   193,   698,   233,   234,   704,   640,  1152,    28,
     115,   202,   655,   660,   661,   662,   663,   665,  1099,  1105,
    1107,   458,  1066,  1066,  1066,  1066,  1066,  1066,   458,  1066,
    1089,  1167,  1147,  1152,  1020,  1022,   447,   446,  1093,  1020,
     218,    31,    33,    36,    46,   176,   181,   194,   242,   290,
     314,   338,   343,   353,   357,   415,   425,   761,   762,  1020,
     270,  1150,  1150,  1150,   759,   758,   236,  1092,  1099,   458,
    1098,   462,   458,  1065,   458,   458,  1065,   458,   458,   458,
     458,  1065,   458,   458,   373,  1026,  1027,  1068,  1087,   341,
    1167,   398,  1164,  1164,   403,  1077,   782,   783,   784,  1134,
    1098,  1098,   163,   289,   786,  1007,  1140,   240,   260,  1026,
    1049,  1051,   131,   808,  1050,    96,   305,   442,  1075,    33,
      36,    44,    45,    46,   158,   176,   194,   242,   290,   343,
     353,   415,   815,   816,  1021,   269,  1023,   265,  1024,   187,
    1026,   187,  1128,   400,   837,   833,   835,   749,  1152,   749,
    1167,   331,   861,  1167,   403,    49,   879,   881,  1093,     9,
      56,   223,   411,   875,   876,  1093,   956,  1126,   200,   285,
    1153,   663,  1086,  1026,   187,  1169,  1072,   138,   904,   751,
       8,   180,   912,  1098,   126,   263,  1036,  1037,  1039,  1046,
     240,   260,   438,   126,   438,   934,   935,  1093,  1092,  1089,
    1143,  1046,   974,  1169,  1098,  1026,   187,   403,     9,   992,
     993,  1115,   995,  1098,   974,   995,   307,  1009,   308,  1016,
    1017,  1116,   251,   319,   321,   572,  1143,   173,   699,  1103,
     707,  1081,  1134,   664,   665,   661,  1145,   659,   660,   458,
     404,   678,  1081,  1024,  1020,  1143,  1143,   121,   424,   762,
    1095,  1095,  1095,  1108,  1121,   458,  1066,  1081,  1108,  1108,
    1066,  1108,  1108,  1108,   223,   411,  1108,  1108,  1028,   268,
    1029,  1026,  1087,   156,   284,   156,   284,   783,   279,   737,
      86,   325,   435,   265,   267,   788,  1008,   787,   329,   344,
     749,   749,   814,   814,   814,   814,  1143,   153,   155,  1143,
     121,   424,   816,   749,  1025,  1068,  1069,  1068,  1069,   836,
    1054,   749,  1098,   125,   854,   435,   862,   863,   864,   110,
     865,   435,  1094,  1098,  1104,  1093,    49,   883,   876,   175,
     883,   952,  1143,   285,  1145,  1068,   581,   899,  1169,   752,
     909,  1089,   199,   913,  1169,  1038,  1040,   141,   921,  1039,
     142,   925,   240,  1054,   933,  1053,   934,   262,   963,  1119,
     144,   964,   289,  1031,  1032,   300,  1121,  1068,  1094,   284,
    1093,   113,   996,   394,   998,  1152,   154,   264,  1018,  1041,
    1042,  1044,  1047,     7,  1127,   572,  1103,   116,   220,   700,
      67,    66,    67,   192,   233,   234,   258,   303,   376,   390,
     414,   456,   651,   652,   654,   656,   668,   671,   673,   681,
     708,   709,   711,   712,   713,   714,   716,   717,   718,   722,
     723,   442,   666,   667,  1143,  1143,   448,  1097,  1098,  1103,
    1097,  1052,  1134,  1052,  1026,   458,   749,  1030,  1167,   156,
    1167,   156,  1089,   129,   790,   789,   749,  1021,  1021,  1021,
    1021,  1097,  1097,  1052,  1052,   749,  1026,   328,  1026,   328,
     855,   136,   856,   863,   102,  1138,   883,   883,  1094,  1017,
     207,   434,   957,  1081,  1143,  1026,   240,   260,    49,   240,
     218,   914,   198,   240,   260,   437,   749,   749,   930,   749,
     936,   696,  1059,  1060,  1061,  1062,  1063,  1033,   145,   975,
     267,  1034,  1098,  1026,  1026,   993,  1142,    95,   997,  1142,
    1031,   166,   207,   215,   288,  1003,  1072,  1043,  1045,   148,
    1019,  1044,   293,  1075,  1097,  1143,    91,   221,   701,   271,
    1150,   203,   724,   270,   271,   721,  1129,   192,   438,  1143,
    1151,  1143,   714,   258,   299,   719,   720,  1103,   667,  1080,
    1104,  1097,   749,  1167,  1167,   749,  1069,  1069,   749,    49,
     883,   406,   884,   307,  1072,   187,   288,   958,   954,   344,
    1089,  1143,   915,  1036,  1047,   240,   240,   749,   749,   749,
    1035,  1098,  1142,  1098,   147,   999,   749,   749,   233,   234,
    1146,  1103,  1143,  1143,   174,   702,  1143,  1144,  1143,  1053,
    1098,   715,  1081,    90,    91,   116,   294,   295,   335,   336,
     710,   293,  1103,   720,  1146,  1026,  1026,  1089,  1089,  1143,
    1072,   307,  1100,   423,   696,   140,   916,   749,  1098,  1103,
    1103,  1143,  1103,  1103,  1121,   905,  1143,  1053,  1103,   905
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
     964,   964,   966,   965,   967,   965,   968,   968,   968,   969,
     969,   969,   969,   969,   969,   971,   970,   972,   972,   973,
     973,   973,   974,   974,   975,   975,   977,   976,   978,   978,
     978,   979,   979,   980,   981,   981,   983,   982,   985,   984,
     987,   986,   988,   988,   988,   990,   989,   991,   991,   992,
     992,   993,   994,   994,   995,   996,   996,   997,   997,   998,
     998,   999,   999,  1000,  1000,  1000,  1001,  1002,  1002,  1003,
    1003,  1003,  1003,  1003,  1004,  1004,  1005,  1005,  1006,  1006,
    1007,  1007,  1008,  1008,  1009,  1009,  1010,  1011,  1011,  1012,
    1014,  1013,  1015,  1015,  1016,  1016,  1016,  1016,  1017,  1017,
    1018,  1018,  1018,  1019,  1019,  1020,  1021,  1022,  1023,  1022,
    1024,  1025,  1024,  1026,  1027,  1028,  1027,  1029,  1030,  1029,
    1031,  1032,  1033,  1032,  1034,  1035,  1034,  1036,  1036,  1036,
    1038,  1037,  1040,  1039,  1041,  1041,  1041,  1043,  1042,  1045,
    1044,  1046,  1046,  1047,  1047,  1047,  1049,  1048,  1051,  1050,
    1052,  1052,  1053,  1054,  1056,  1055,  1057,  1057,  1057,  1057,
    1057,  1057,  1057,  1057,  1057,  1057,  1057,  1057,  1057,  1057,
    1057,  1057,  1057,  1057,  1057,  1058,  1058,  1058,  1058,  1058,
    1058,  1058,  1058,  1058,  1058,  1058,  1058,  1058,  1058,  1058,
    1058,  1058,  1058,  1058,  1058,  1058,  1058,  1058,  1058,  1058,
    1058,  1058,  1058,  1059,  1059,  1059,  1060,  1060,  1061,  1061,
    1062,  1062,  1062,  1063,  1063,  1063,  1064,  1064,  1065,  1065,
    1065,  1066,  1066,  1066,  1066,  1066,  1066,  1066,  1066,  1066,
    1067,  1067,  1068,  1068,  1069,  1070,  1071,  1072,  1072,  1073,
    1074,  1074,  1075,  1076,  1076,  1077,  1078,  1078,  1078,  1079,
    1080,  1080,  1081,  1082,  1082,  1083,  1083,  1084,  1084,  1085,
    1086,  1086,  1087,  1087,  1088,  1088,  1089,  1089,  1089,  1089,
    1089,  1089,  1089,  1089,  1089,  1090,  1090,  1090,  1090,  1090,
    1090,  1090,  1091,  1091,  1092,  1092,  1093,  1093,  1094,  1094,
    1095,  1095,  1096,  1096,  1096,  1097,  1097,  1097,  1098,  1099,
    1099,  1099,  1099,  1100,  1100,  1101,  1102,  1102,  1103,  1104,
    1104,  1105,  1105,  1106,  1106,  1106,  1106,  1106,  1106,  1106,
    1107,  1107,  1107,  1107,  1107,  1107,  1107,  1107,  1107,  1107,
    1107,  1107,  1108,  1108,  1108,  1109,  1109,  1110,  1110,  1111,
    1111,  1111,  1112,  1112,  1113,  1113,  1114,  1115,  1115,  1116,
    1116,  1117,  1117,  1118,  1118,  1118,  1119,  1119,  1120,  1120,
    1121,  1121,  1122,  1122,  1123,  1123,  1124,  1124,  1125,  1125,
    1126,  1126,  1127,  1127,  1128,  1128,  1129,  1129,  1130,  1130,
    1131,  1131,  1132,  1132,  1133,  1133,  1134,  1134,  1135,  1135,
    1136,  1136,  1137,  1137,  1138,  1138,  1139,  1139,  1140,  1140,
    1141,  1141,  1142,  1142,  1143,  1143,  1144,  1144,  1144,  1145,
    1145,  1146,  1146,  1146,  1147,  1147,  1148,  1148,  1149,  1149,
    1150,  1150,  1151,  1151,  1152,  1152,  1153,  1153,  1153,  1154,
    1154,  1155,  1155,  1156,  1156,  1157,  1157,  1158,  1158,  1159,
    1159,  1160,  1160,  1160,  1161,  1161,  1162,  1162,  1163,  1163,
    1164,  1164,  1165,  1165,  1166,  1166,  1167,  1167,  1168,  1168,
    1169,  1169,  1170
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
       0,     1,     0,     4,     0,     3,     0,     2,     2,     1,
       1,     1,     1,     1,     1,     0,     8,     1,     2,     1,
       3,     3,     0,     3,     0,     1,     0,     4,     4,     6,
       6,     0,     1,     2,     0,     1,     0,     3,     0,     7,
       0,     4,     0,     1,     1,     0,     9,     0,     3,     1,
       3,     2,     2,     2,     3,     0,     3,     0,     3,     0,
       3,     0,     1,     1,     1,     1,     8,     0,     1,     1,
       1,     1,     1,     1,     0,     1,     0,     1,     1,     1,
       1,     1,     1,     1,     0,     1,     5,     1,     2,     5,
       0,     8,     0,     2,     0,     4,     3,     3,     1,     1,
       0,     1,     1,     0,     1,     2,     2,     0,     0,     3,
       0,     0,     3,     2,     0,     0,     3,     0,     0,     3,
       2,     0,     0,     3,     0,     0,     3,     1,     1,     2,
       0,     3,     0,     3,     1,     1,     2,     0,     3,     0,
       3,     0,     1,     1,     1,     2,     0,     3,     0,     3,
       0,     3,     1,     1,     0,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     0,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     1,     2,     1,     1,     2,     1,     2,
       1,     5,     4,     1,     5,     4,     1,     3,     0,     1,
       1,     1,     3,     3,     3,     3,     2,     2,     3,     3,
       1,     3,     1,     2,     2,     1,     1,     1,     2,     1,
       1,     2,     1,     0,     2,     1,     1,     1,     3,     1,
       1,     2,     1,     1,     2,     0,     1,     1,     1,     1,
       1,     2,     1,     3,     1,     2,     1,     3,     3,     3,
       4,     3,     1,     1,     1,     1,     3,     3,     3,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       2,     2,     3,     1,     3,     3,     4,     5,     1,     1,
       2,     1,     3,     1,     1,     1,     1,     1,     1,     1,
       2,     2,     5,     5,     5,     5,     5,     5,     5,     4,
       5,     2,     0,     4,     5,     0,     3,     0,     1,     1,
       3,     3,     1,     3,     1,     3,     0,     0,     1,     0,
       1,     0,     1,     0,     1,     1,     0,     1,     0,     1,
       0,     1,     0,     2,     1,     1,     2,     2,     2,     1,
       2,     1,     0,     1,     0,     1,     0,     1,     0,     1,
       0,     1,     0,     1,     0,     1,     0,     1,     0,     1,
       0,     1,     0,     1,     0,     1,     0,     1,     0,     1,
       0,     1,     0,     1,     0,     1,     0,     1,     1,     0,
       1,     0,     1,     1,     0,     1,     0,     1,     0,     1,
       0,     1,     0,     1,     0,     1,     0,     1,     2,     0,
       1,     0,     1,     0,     1,     0,     1,     0,     1,     0,
       1,     0,     1,     2,     0,     1,     0,     1,     0,     1,
       0,     1,     0,     1,     0,     1,     0,     1,     0,     1,
       0,     1,     1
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
#line 5231 "parser.c"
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
#line 5253 "parser.c"
    break;

  case 8: /* $@2: %empty  */
#line 830 "parser.y"
                        { cb_validate_program_environment (current_program); }
#line 5259 "parser.c"
    break;

  case 9: /* $@3: %empty  */
#line 831 "parser.y"
                        { cb_validate_program_data (current_program); }
#line 5265 "parser.c"
    break;

  case 10: /* program_definition: identification_division environment_division $@2 data_division $@3 procedure_division nested_prog end_program  */
#line 834 "parser.y"
              {
	cb_tree file = current_program->file_list;
	for(; file; file = CB_CHAIN(file)) {
		cb_validate_indexed_file_key(CB_FILE(CB_VALUE(file)));
	}
  }
#line 5276 "parser.c"
    break;

  case 11: /* $@4: %empty  */
#line 844 "parser.y"
                        { cb_validate_program_environment (current_program); }
#line 5282 "parser.c"
    break;

  case 12: /* $@5: %empty  */
#line 845 "parser.y"
                        { cb_validate_program_data (current_program); }
#line 5288 "parser.c"
    break;

  case 13: /* program_mandatory: identification_division environment_division $@4 data_division $@5 procedure_division nested_prog end_mandatory  */
#line 848 "parser.y"
                {
	cb_tree file = current_program->file_list;
	for(; file; file = CB_CHAIN(file)) {
		cb_validate_indexed_file_key(CB_FILE(CB_VALUE(file)));
	}
  }
#line 5299 "parser.c"
    break;

  case 14: /* $@6: %empty  */
#line 858 "parser.y"
                        { cb_validate_program_environment (current_program); }
#line 5305 "parser.c"
    break;

  case 15: /* $@7: %empty  */
#line 859 "parser.y"
                        { cb_validate_program_data (current_program); }
#line 5311 "parser.c"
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
#line 5340 "parser.c"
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
#line 5367 "parser.c"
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
#line 5394 "parser.c"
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
#line 5440 "parser.c"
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
#line 5485 "parser.c"
    break;

  case 29: /* as_literal: %empty  */
#line 1050 "parser.y"
                                { yyval = NULL; }
#line 5491 "parser.c"
    break;

  case 30: /* as_literal: AS "Literal"  */
#line 1051 "parser.y"
                                { yyval = yyvsp[0]; }
#line 5497 "parser.c"
    break;

  case 33: /* program_type_clause: COMMON  */
#line 1060 "parser.y"
  {
	if (!current_program->nested_level) {
		cb_error_id (CB_DIAG_COMMON_OUTSIDE_NESTED, _("COMMON may only be used in a nested program"));
	}
	current_program->flag_common = 1;
  }
#line 5508 "parser.c"
    break;

  case 34: /* program_type_clause: COMMON _init_or_recurs  */
#line 1067 "parser.y"
  {
	if (!current_program->nested_level) {
		cb_error_id (CB_DIAG_COMMON_OUTSIDE_NESTED, _("COMMON may only be used in a nested program"));
	}
	current_program->flag_common = 1;
  }
#line 5519 "parser.c"
    break;

  case 36: /* _init_or_recurs: "INITIAL"  */
#line 1078 "parser.y"
  {
	current_program->flag_initial = 1;
  }
#line 5527 "parser.c"
    break;

  case 37: /* _init_or_recurs: RECURSIVE  */
#line 1082 "parser.y"
  {
	current_program->flag_recursive = 1;
	current_program->flag_initial = 1;
  }
#line 5536 "parser.c"
    break;

  case 41: /* configuration_section: CONFIGURATION SECTION '.' configuration_list  */
#line 1107 "parser.y"
  {
	if (current_program->nested_level) {
		cb_error_id (CB_DIAG_NESTED_PROGRAM_RESTRICTION, _("CONFIGURATION SECTION not allowed in nested programs"));
	}
  }
#line 5546 "parser.c"
    break;

  case 53: /* with_debugging_mode: _with DEBUGGING MODE  */
#line 1142 "parser.y"
  {
	cb_verify (cb_debugging_line, "DEBUGGING MODE");
  }
#line 5554 "parser.c"
    break;

  case 54: /* computer_name: "Identifier"  */
#line 1148 "parser.y"
       { }
#line 5560 "parser.c"
    break;

  case 65: /* object_computer_memory: MEMORY SIZE _is integer object_char_or_word  */
#line 1179 "parser.y"
  {
	cb_verify (cb_memory_size_clause, "MEMORY SIZE");
  }
#line 5568 "parser.c"
    break;

  case 68: /* object_computer_sequence: _program coll_sequence _is reference  */
#line 1191 "parser.y"
  {
	current_program->collating_sequence = yyvsp[0];
  }
#line 5576 "parser.c"
    break;

  case 69: /* object_computer_segment: "SEGMENT-LIMIT" _is integer  */
#line 1198 "parser.y"
  {
	/* Ignore */
  }
#line 5584 "parser.c"
    break;

  case 75: /* repository_name: FUNCTION repository_literal_list INTRINSIC  */
#line 1223 "parser.y"
  {
	current_program->function_spec_list = yyvsp[-1];
  }
#line 5592 "parser.c"
    break;

  case 76: /* repository_name: FUNCTION ALL INTRINSIC  */
#line 1227 "parser.y"
  {
	functions_are_all = 1;
  }
#line 5600 "parser.c"
    break;

  case 77: /* repository_literal_list: "Literal"  */
#line 1233 "parser.y"
                        { yyval = cb_list_init (yyvsp[0]); }
#line 5606 "parser.c"
    break;

  case 78: /* repository_literal_list: repository_literal_list "Literal"  */
#line 1235 "parser.y"
                        { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 5612 "parser.c"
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
#line 5626 "parser.c"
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
#line 5640 "parser.c"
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
#line 5652 "parser.c"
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
#line 5670 "parser.c"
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
#line 5688 "parser.c"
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
#line 5706 "parser.c"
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
#line 5724 "parser.c"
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
#line 5736 "parser.c"
    break;

  case 110: /* on_or_off: ON  */
#line 1384 "parser.y"
                                { yyval = cb_int1; }
#line 5742 "parser.c"
    break;

  case 111: /* on_or_off: OFF  */
#line 1385 "parser.y"
                                { yyval = cb_int0; }
#line 5748 "parser.c"
    break;

  case 112: /* $@11: %empty  */
#line 1393 "parser.y"
  {
	save_tree_1 = yyvsp[0];
  }
#line 5756 "parser.c"
    break;

  case 113: /* alphabet_name_clause: ALPHABET undefined_word $@11 _is alphabet_definition  */
#line 1397 "parser.y"
  {
	current_program->alphabet_name_list =
		cb_list_add (current_program->alphabet_name_list, yyvsp[0]);
  }
#line 5765 "parser.c"
    break;

  case 114: /* alphabet_definition: NATIVE  */
#line 1404 "parser.y"
                { yyval = cb_build_alphabet_name (save_tree_1, CB_ALPHABET_NATIVE); }
#line 5771 "parser.c"
    break;

  case 115: /* alphabet_definition: "STANDARD-1"  */
#line 1405 "parser.y"
                { yyval = cb_build_alphabet_name (save_tree_1, CB_ALPHABET_STANDARD_1); }
#line 5777 "parser.c"
    break;

  case 116: /* alphabet_definition: "STANDARD-2"  */
#line 1406 "parser.y"
                { yyval = cb_build_alphabet_name (save_tree_1, CB_ALPHABET_STANDARD_2); }
#line 5783 "parser.c"
    break;

  case 117: /* alphabet_definition: EBCDIC  */
#line 1407 "parser.y"
                { yyval = cb_build_alphabet_name (save_tree_1, CB_ALPHABET_EBCDIC); }
#line 5789 "parser.c"
    break;

  case 118: /* alphabet_definition: alphabet_literal_list  */
#line 1409 "parser.y"
  {
	yyval = cb_build_alphabet_name (save_tree_1, CB_ALPHABET_CUSTOM);
	CB_ALPHABET_NAME (yyval)->custom_list = yyvsp[0];
  }
#line 5798 "parser.c"
    break;

  case 119: /* alphabet_literal_list: alphabet_literal  */
#line 1416 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 5804 "parser.c"
    break;

  case 120: /* alphabet_literal_list: alphabet_literal_list alphabet_literal  */
#line 1418 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 5810 "parser.c"
    break;

  case 121: /* alphabet_literal: alphabet_lits  */
#line 1422 "parser.y"
                                        { yyval = yyvsp[0]; }
#line 5816 "parser.c"
    break;

  case 122: /* alphabet_literal: alphabet_lits THRU alphabet_lits  */
#line 1423 "parser.y"
                                        { yyval = cb_build_pair (yyvsp[-2], yyvsp[0]); }
#line 5822 "parser.c"
    break;

  case 123: /* @12: %empty  */
#line 1425 "parser.y"
  {
	yyval = cb_list_init (yyvsp[-1]);
	save_tree_2 = yyval;
  }
#line 5831 "parser.c"
    break;

  case 124: /* alphabet_literal: alphabet_lits ALSO @12 alphabet_also_sequence  */
#line 1430 "parser.y"
  {
	yyval = yyvsp[-1];
  }
#line 5839 "parser.c"
    break;

  case 127: /* alphabet_lits: "Literal"  */
#line 1441 "parser.y"
                                { yyval = yyvsp[0]; }
#line 5845 "parser.c"
    break;

  case 128: /* alphabet_lits: SPACE  */
#line 1442 "parser.y"
                                { yyval = cb_space; }
#line 5851 "parser.c"
    break;

  case 129: /* alphabet_lits: ZERO  */
#line 1443 "parser.y"
                                { yyval = cb_zero; }
#line 5857 "parser.c"
    break;

  case 130: /* alphabet_lits: QUOTE  */
#line 1444 "parser.y"
                                { yyval = cb_quote; }
#line 5863 "parser.c"
    break;

  case 131: /* alphabet_lits: "HIGH-VALUE"  */
#line 1445 "parser.y"
                                { yyval = cb_norm_high; }
#line 5869 "parser.c"
    break;

  case 132: /* alphabet_lits: "LOW-VALUE"  */
#line 1446 "parser.y"
                                { yyval = cb_norm_low; }
#line 5875 "parser.c"
    break;

  case 133: /* alphabet_also_literal: "Literal"  */
#line 1450 "parser.y"
                                { cb_list_add (save_tree_2, yyvsp[0]); }
#line 5881 "parser.c"
    break;

  case 134: /* alphabet_also_literal: SPACE  */
#line 1451 "parser.y"
                                { cb_list_add (save_tree_2, cb_space); }
#line 5887 "parser.c"
    break;

  case 135: /* alphabet_also_literal: ZERO  */
#line 1452 "parser.y"
                                { cb_list_add (save_tree_2, cb_zero); }
#line 5893 "parser.c"
    break;

  case 136: /* alphabet_also_literal: QUOTE  */
#line 1453 "parser.y"
                                { cb_list_add (save_tree_2, cb_quote); }
#line 5899 "parser.c"
    break;

  case 137: /* alphabet_also_literal: "HIGH-VALUE"  */
#line 1454 "parser.y"
                                { cb_list_add (save_tree_2, cb_norm_high); }
#line 5905 "parser.c"
    break;

  case 138: /* alphabet_also_literal: "LOW-VALUE"  */
#line 1455 "parser.y"
                                { cb_list_add (save_tree_2, cb_norm_low); }
#line 5911 "parser.c"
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
#line 5923 "parser.c"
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
#line 5936 "parser.c"
    break;

  case 141: /* char_list: undefined_word  */
#line 1485 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 5942 "parser.c"
    break;

  case 142: /* char_list: char_list undefined_word  */
#line 1486 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 5948 "parser.c"
    break;

  case 143: /* integer_list: integer  */
#line 1490 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 5954 "parser.c"
    break;

  case 144: /* integer_list: integer_list integer  */
#line 1491 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 5960 "parser.c"
    break;

  case 145: /* class_name_clause: CLASS undefined_word _is class_item_list  */
#line 1499 "parser.y"
  {
	current_program->class_name_list =
			cb_list_add (current_program->class_name_list,
			cb_build_class_name (yyvsp[-2], yyvsp[0]));
  }
#line 5970 "parser.c"
    break;

  case 146: /* class_item_list: class_item  */
#line 1507 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 5976 "parser.c"
    break;

  case 147: /* class_item_list: class_item_list class_item  */
#line 1508 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 5982 "parser.c"
    break;

  case 148: /* class_item: basic_value  */
#line 1512 "parser.y"
                                { yyval = yyvsp[0]; }
#line 5988 "parser.c"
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
#line 6001 "parser.c"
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
#line 6015 "parser.c"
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
#line 6080 "parser.c"
    break;

  case 152: /* decimal_point_clause: "DECIMAL-POINT" _is COMMA  */
#line 1610 "parser.y"
  {
	current_program->decimal_point = ',';
	current_program->numeric_separator = '.';
  }
#line 6089 "parser.c"
    break;

  case 153: /* cursor_clause: CURSOR _is reference  */
#line 1620 "parser.y"
                                { current_program->cursor_pos = yyvsp[0]; }
#line 6095 "parser.c"
    break;

  case 154: /* crt_status_clause: CRT STATUS _is reference  */
#line 1627 "parser.y"
                                { current_program->crt_status = yyvsp[0]; }
#line 6101 "parser.c"
    break;

  case 155: /* screen_control: "SCREEN-CONTROL" _is reference  */
#line 1634 "parser.y"
                                {  PENDING ("SCREEN CONTROL"); }
#line 6107 "parser.c"
    break;

  case 156: /* event_status: "EVENT-STATUS" _is reference  */
#line 1640 "parser.y"
                                {  PENDING ("EVENT STATUS"); }
#line 6113 "parser.c"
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
#line 6126 "parser.c"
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
#line 6139 "parser.c"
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
#line 6158 "parser.c"
    break;

  case 168: /* file_control_entry: SELECT flag_optional undefined_word $@15 select_clause_sequence '.'  */
#line 1701 "parser.y"
  {
	validate_file (current_file, yyvsp[-3]);
  }
#line 6166 "parser.c"
    break;

  case 186: /* assign_clause: ASSIGN _to _ext_clause _device assignment_name  */
#line 1733 "parser.y"
  {
	current_file->assign = cb_build_assignment_name (current_file, yyvsp[0]);
  }
#line 6174 "parser.c"
    break;

  case 187: /* assign_clause: ASSIGN _to _ext_clause DISK  */
#line 1737 "parser.y"
  {
	current_file->fileid_assign = 1;
	current_file->assign = cb_build_assignment_name (current_file, cb_build_reference ("DISK"));
  }
#line 6183 "parser.c"
    break;

  case 188: /* assign_clause: ASSIGN _to _ext_clause PRINTER  */
#line 1742 "parser.y"
  {
	current_file->fileid_assign = 1;
	current_file->assign = cb_build_assignment_name (current_file, cb_build_reference ("PRINTER"));
  }
#line 6192 "parser.c"
    break;

  case 191: /* _device: PRINTER  */
#line 1750 "parser.y"
                { current_file->organization = COB_ORG_LINE_SEQUENTIAL; }
#line 6198 "parser.c"
    break;

  case 193: /* _ext_clause: EXTERNAL  */
#line 1755 "parser.y"
  {
	current_file->external_assign = 1;
  }
#line 6206 "parser.c"
    break;

  case 194: /* _ext_clause: DYNAMIC  */
#line 1759 "parser.y"
  {
	current_file->external_assign = 0;
  }
#line 6214 "parser.c"
    break;

  case 196: /* assignment_name: DISPLAY  */
#line 1767 "parser.y"
  {
	const char	*s;

	s = "$#@DUMMY@#$";
	yyval = cb_build_alphanumeric_literal ((unsigned char *)s, strlen (s));
  }
#line 6225 "parser.c"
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
#line 6246 "parser.c"
    break;

  case 198: /* assignment_device_name_list: qualified_word  */
#line 1793 "parser.y"
                                                { yyval = cb_list_init (yyvsp[0]); }
#line 6252 "parser.c"
    break;

  case 199: /* assignment_device_name_list: assignment_device_name_list qualified_word  */
#line 1794 "parser.y"
                                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 6258 "parser.c"
    break;

  case 201: /* access_mode: SEQUENTIAL  */
#line 1804 "parser.y"
                        { current_file->access_mode = COB_ACCESS_SEQUENTIAL; }
#line 6264 "parser.c"
    break;

  case 202: /* access_mode: DYNAMIC  */
#line 1805 "parser.y"
                        { current_file->access_mode = COB_ACCESS_DYNAMIC; }
#line 6270 "parser.c"
    break;

  case 203: /* access_mode: RANDOM  */
#line 1806 "parser.y"
                        { current_file->access_mode = COB_ACCESS_RANDOM; }
#line 6276 "parser.c"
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
#line 6300 "parser.c"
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
#line 6344 "parser.c"
    break;

  case 206: /* $@16: %empty  */
#line 1876 "parser.y"
  {
	key_component_list = NULL;
  }
#line 6352 "parser.c"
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
#line 6369 "parser.c"
    break;

  case 210: /* key_is_eq: %empty  */
#line 1900 "parser.y"
                { yyval = NULL; }
#line 6375 "parser.c"
    break;

  case 211: /* key_is_eq: SOURCE _is  */
#line 1901 "parser.y"
                { yyval = cb_int1; }
#line 6381 "parser.c"
    break;

  case 212: /* key_is_eq: '='  */
#line 1902 "parser.y"
                { yyval = cb_int('='); }
#line 6387 "parser.c"
    break;

  case 213: /* collating_sequence_clause: coll_sequence _is "Identifier"  */
#line 1909 "parser.y"
  {
	PENDING ("COLLATING SEQUENCE");
  }
#line 6395 "parser.c"
    break;

  case 214: /* file_status_clause: file_or_sort STATUS _is reference opt_reference  */
#line 1919 "parser.y"
  {
	current_file->file_status = yyvsp[-1];
	if (yyvsp[0]) {
		PENDING ("2nd FILE STATUS");
	}
  }
#line 6406 "parser.c"
    break;

  case 219: /* lock_mode: MANUAL lock_with  */
#line 1940 "parser.y"
                        { current_file->lock_mode = COB_LOCK_MANUAL; }
#line 6412 "parser.c"
    break;

  case 220: /* lock_mode: AUTOMATIC lock_with  */
#line 1941 "parser.y"
                        { current_file->lock_mode = COB_LOCK_AUTOMATIC; }
#line 6418 "parser.c"
    break;

  case 221: /* lock_mode: EXCLUSIVE  */
#line 1942 "parser.y"
                        { current_file->lock_mode = COB_LOCK_EXCLUSIVE; }
#line 6424 "parser.c"
    break;

  case 224: /* lock_with: WITH LOCK ON MULTIPLE lock_records  */
#line 1948 "parser.y"
  {
	current_file->lock_mode |= COB_LOCK_MULTIPLE;
  }
#line 6432 "parser.c"
    break;

  case 225: /* lock_with: WITH ROLLBACK  */
#line 1951 "parser.y"
                                { PENDING ("WITH ROLLBACK"); }
#line 6438 "parser.c"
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
#line 6451 "parser.c"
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
#line 6464 "parser.c"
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
#line 6477 "parser.c"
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
#line 6490 "parser.c"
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
#line 6503 "parser.c"
    break;

  case 235: /* padding_character_clause: PADDING _character _is reference_or_literal  */
#line 2019 "parser.y"
  {
	cb_verify (cb_padding_character_clause, "PADDING CHARACTER");
  }
#line 6511 "parser.c"
    break;

  case 236: /* record_delimiter_clause: RECORD DELIMITER _is "STANDARD-1"  */
#line 2028 "parser.y"
                                        { /* ignored */ }
#line 6517 "parser.c"
    break;

  case 237: /* record_key_clause: RECORD _key _is reference flag_duplicates  */
#line 2036 "parser.y"
  {

	if(yyvsp[0] == cb_int1) {
		cb_error_id (CB_DIAG_UNSUPPORTED_FEATURE, _("Record keys with duplicates are not yet supported"));
	}

	current_file->key = yyvsp[-1];
  }
#line 6530 "parser.c"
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
#line 6566 "parser.c"
    break;

  case 239: /* relative_key_clause: RELATIVE _key _is reference  */
#line 2082 "parser.y"
                                { current_file->key = yyvsp[0]; }
#line 6572 "parser.c"
    break;

  case 240: /* reserve_clause: RESERVE integer _area  */
#line 2089 "parser.y"
                                { /* ignored */ }
#line 6578 "parser.c"
    break;

  case 241: /* reserve_clause: RESERVE NO  */
#line 2090 "parser.y"
                                { /* ignored */ }
#line 6584 "parser.c"
    break;

  case 242: /* sharing_clause: SHARING _with sharing_option  */
#line 2097 "parser.y"
                                { current_file->sharing = yyvsp[0]; }
#line 6590 "parser.c"
    break;

  case 243: /* sharing_option: ALL _other  */
#line 2101 "parser.y"
                                { yyval = NULL; PENDING ("SHARING ALL OTHER"); }
#line 6596 "parser.c"
    break;

  case 244: /* sharing_option: NO _other  */
#line 2102 "parser.y"
                                { yyval = cb_int1; }
#line 6602 "parser.c"
    break;

  case 245: /* sharing_option: READ ONLY  */
#line 2103 "parser.y"
                                { yyval = cb_int0; }
#line 6608 "parser.c"
    break;

  case 246: /* nominal_key_clause: NOMINAL _key _is reference  */
#line 2109 "parser.y"
                                { PENDING ("NOMINAL KEY"); }
#line 6614 "parser.c"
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
#line 6640 "parser.c"
    break;

  case 258: /* same_option: %empty  */
#line 2164 "parser.y"
                                { yyval = cb_int0; }
#line 6646 "parser.c"
    break;

  case 259: /* same_option: RECORD  */
#line 2165 "parser.y"
                                { yyval = cb_int1; }
#line 6652 "parser.c"
    break;

  case 260: /* same_option: SORT  */
#line 2166 "parser.y"
                                { yyval = cb_int2; }
#line 6658 "parser.c"
    break;

  case 261: /* same_option: "SORT-MERGE"  */
#line 2167 "parser.y"
                                { yyval = cb_int2; }
#line 6664 "parser.c"
    break;

  case 262: /* multiple_file_tape_clause: MULTIPLE _file _tape _contains multiple_file_list  */
#line 2174 "parser.y"
  {
	cb_verify (cb_multiple_file_tape_clause, "MULTIPLE FILE TAPE");
  }
#line 6672 "parser.c"
    break;

  case 265: /* multiple_file: file_name multiple_file_position  */
#line 2185 "parser.y"
                                   { }
#line 6678 "parser.c"
    break;

  case 271: /* apply_clause: APPLY "COMMITMENT-CONTROL" _on reference_list  */
#line 2202 "parser.y"
  {
	PENDING ("APPLY COMMITMENT-CONTROL");
  }
#line 6686 "parser.c"
    break;

  case 272: /* apply_clause: APPLY "CYL-OVERFLOW" _of "Literal" TRACKS ON reference_list  */
#line 2206 "parser.y"
  {
	PENDING ("APPLY CYL-OVERFLOW");
  }
#line 6694 "parser.c"
    break;

  case 273: /* apply_clause: APPLY "CORE-INDEX" TO reference ON reference_list  */
#line 2210 "parser.y"
  {
	PENDING ("APPLY CORE-INDEX");
  }
#line 6702 "parser.c"
    break;

  case 274: /* apply_clause: APPLY "FORMS-OVERLAY" TO reference ON reference_list  */
#line 2214 "parser.y"
  {
	PENDING ("APPLY FORMS-OVERLAY");
  }
#line 6710 "parser.c"
    break;

  case 275: /* apply_clause: APPLY "CLOSE-NOFEED" ON reference_list  */
#line 2218 "parser.y"
  {
	PENDING ("APPLY CLOSE-NOFEED");
  }
#line 6718 "parser.c"
    break;

  case 279: /* $@17: %empty  */
#line 2243 "parser.y"
                                { current_storage = CB_STORAGE_FILE; }
#line 6724 "parser.c"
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
#line 6738 "parser.c"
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
#line 6750 "parser.c"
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
#line 6762 "parser.c"
    break;

  case 288: /* file_type: FD  */
#line 2288 "parser.y"
                               { yyval = cb_int0; }
#line 6768 "parser.c"
    break;

  case 289: /* file_type: SD  */
#line 2289 "parser.y"
                               { yyval = cb_int1; }
#line 6774 "parser.c"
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
#line 6789 "parser.c"
    break;

  case 291: /* file_description_entry: file_name @19 file_description_clause_sequence '.'  */
#line 2310 "parser.y"
  {
	/* Shut up bison */
	dummy_tree = yyvsp[-2];
  }
#line 6798 "parser.c"
    break;

  case 294: /* file_description_clause: _is EXTERNAL  */
#line 2322 "parser.y"
  {
	if (current_file->global) {
		cb_error_id (CB_DIAG_CONFLICTING_CLAUSES, _("File cannot have both EXTERNAL and GLOBAL clauses"));
	}
	current_file->external = 1;
  }
#line 6809 "parser.c"
    break;

  case 295: /* file_description_clause: _is GLOBAL  */
#line 2329 "parser.y"
  {
	if (current_file->external) {
		cb_error_id (CB_DIAG_CONFLICTING_CLAUSES, _("File cannot have both EXTERNAL and GLOBAL clauses"));
	}
	current_file->global = 1;
  }
#line 6820 "parser.c"
    break;

  case 306: /* block_contains_clause: BLOCK _contains integer opt_to_integer _records_or_characters  */
#line 2352 "parser.y"
  { /* ignored */ }
#line 6826 "parser.c"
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
#line 6842 "parser.c"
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
#line 6871 "parser.c"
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
#line 6896 "parser.c"
    break;

  case 314: /* record_depending: DEPENDING _on reference  */
#line 2424 "parser.y"
  {
	current_file->record_depending = yyvsp[0];
  }
#line 6904 "parser.c"
    break;

  case 315: /* opt_from_integer: %empty  */
#line 2430 "parser.y"
                                { yyval = NULL; }
#line 6910 "parser.c"
    break;

  case 316: /* opt_from_integer: _from integer  */
#line 2431 "parser.y"
                                { yyval = yyvsp[0]; }
#line 6916 "parser.c"
    break;

  case 317: /* opt_to_integer: %empty  */
#line 2435 "parser.y"
                                { yyval = NULL; }
#line 6922 "parser.c"
    break;

  case 318: /* opt_to_integer: TO integer  */
#line 2436 "parser.y"
                                { yyval = yyvsp[0]; }
#line 6928 "parser.c"
    break;

  case 319: /* label_records_clause: LABEL records label_option  */
#line 2444 "parser.y"
  {
	cb_verify (cb_label_records_clause, "LABEL RECORDS");
  }
#line 6936 "parser.c"
    break;

  case 322: /* value_of_clause: VALUE OF "Identifier" _is valueof_name  */
#line 2459 "parser.y"
  {
	cb_verify (cb_value_of_clause, "VALUE OF");
  }
#line 6944 "parser.c"
    break;

  case 323: /* value_of_clause: VALUE OF "FILE-ID" _is valueof_name  */
#line 2463 "parser.y"
  {
	if (!current_file->assign) {
		current_file->assign = cb_build_assignment_name (current_file, yyvsp[0]);
	}
  }
#line 6954 "parser.c"
    break;

  case 326: /* data_records_clause: DATA records no_reference_list  */
#line 2479 "parser.y"
  {
	cb_verify (cb_data_records_clause, "DATA RECORDS");
  }
#line 6962 "parser.c"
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
#line 6981 "parser.c"
    break;

  case 333: /* linage_footing: _with FOOTING _at reference_or_literal _lines  */
#line 2518 "parser.y"
  {
	current_file->latfoot = yyvsp[-1];
  }
#line 6989 "parser.c"
    break;

  case 334: /* linage_top: _at TOP reference_or_literal _lines  */
#line 2525 "parser.y"
  {
	current_file->lattop = yyvsp[-1];
  }
#line 6997 "parser.c"
    break;

  case 335: /* linage_bottom: _at BOTTOM reference_or_literal  */
#line 2532 "parser.y"
  {
	current_file->latbot = yyvsp[0];
  }
#line 7005 "parser.c"
    break;

  case 336: /* recording_mode_clause: RECORDING _mode _is "Identifier"  */
#line 2541 "parser.y"
                                { /* ignore */ }
#line 7011 "parser.c"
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
#line 7028 "parser.c"
    break;

  case 338: /* report_clause: REPORT _is report_name  */
#line 2567 "parser.y"
  {
	cb_warning_id (CB_DIAG_UNSUPPORTED_FEATURE, _("file descriptor REPORT IS"));
  }
#line 7036 "parser.c"
    break;

  case 339: /* report_clause: REPORTS _are report_name  */
#line 2571 "parser.y"
  {
	cb_warning_id (CB_DIAG_UNSUPPORTED_FEATURE, _("file descriptor REPORTS ARE"));
  }
#line 7044 "parser.c"
    break;

  case 341: /* $@20: %empty  */
#line 2582 "parser.y"
                                { current_storage = CB_STORAGE_WORKING; }
#line 7050 "parser.c"
    break;

  case 342: /* working_storage_section: "WORKING-STORAGE" SECTION '.' $@20 record_description_list  */
#line 2584 "parser.y"
  {
	if (yyvsp[0]) {
		current_program->working_storage =
			cb_field_add (current_program->working_storage, CB_FIELD (yyvsp[0]));
	}
  }
#line 7061 "parser.c"
    break;

  case 343: /* record_description_list: %empty  */
#line 2593 "parser.y"
                                { yyval = NULL; }
#line 7067 "parser.c"
    break;

  case 344: /* record_description_list: record_description_list_1  */
#line 2594 "parser.y"
                                { yyval = yyvsp[0]; }
#line 7073 "parser.c"
    break;

  case 345: /* $@21: %empty  */
#line 2598 "parser.y"
  {
	current_field = NULL;
	description_field = NULL;
	cb_clear_real_field ();
  }
#line 7083 "parser.c"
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
#line 7096 "parser.c"
    break;

  case 352: /* exec_sql_data_statement: "EXEC SQL statement"  */
#line 2625 "parser.y"
  {
	/* DATA DIVISION に渡ってきた EXEC SQL。INCLUDE SQLCA や DECLARE SECTION は
	   前処理 (pplex) 側で消費されるため通常ここには来ないが、その他の EXEC SQL
	   が来た場合に備えて受け取り (実行コードは生成しない)。 */
	(void) CB_LITERAL (yyvsp[0])->data;
  }
#line 7107 "parser.c"
    break;

  case 353: /* exec_sql_data_statement: "EXEC SQL statement" '.'  */
#line 2632 "parser.y"
  {
	(void) CB_LITERAL (yyvsp[-1])->data;
  }
#line 7115 "parser.c"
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
#line 7131 "parser.c"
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
#line 7148 "parser.c"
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
#line 7164 "parser.c"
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
#line 7179 "parser.c"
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
#line 7201 "parser.c"
    break;

  case 363: /* entry_name: %empty  */
#line 2725 "parser.y"
  {
	yyval = cb_build_filler ();
	qualifier = NULL;
	non_const_word = 0;
  }
#line 7211 "parser.c"
    break;

  case 364: /* entry_name: FILLER  */
#line 2731 "parser.y"
  {
	yyval = cb_build_filler ();
	qualifier = NULL;
	non_const_word = 0;
  }
#line 7221 "parser.c"
    break;

  case 365: /* entry_name: "Identifier"  */
#line 2737 "parser.y"
  {
	yyval = yyvsp[0];
	qualifier = yyvsp[0];
	non_const_word = 0;
  }
#line 7231 "parser.c"
    break;

  case 366: /* const_name: "Identifier"  */
#line 2746 "parser.y"
  {
	yyval = yyvsp[0];
	qualifier = yyvsp[0];
	non_const_word = 0;
  }
#line 7241 "parser.c"
    break;

  case 368: /* const_global: _is GLOBAL  */
#line 2755 "parser.y"
  {
	current_field->flag_is_global = 1;
	cb_error_id (CB_DIAG_UNSUPPORTED_FEATURE, _("CONSTANT with GLOBAL clause is not yet supported"));
  }
#line 7250 "parser.c"
    break;

  case 369: /* lit_or_length: literal  */
#line 2762 "parser.y"
                                { yyval = yyvsp[0]; }
#line 7256 "parser.c"
    break;

  case 370: /* lit_or_length: LENGTH _of identifier_1  */
#line 2763 "parser.y"
                                { yyval = cb_build_const_length (yyvsp[0]); }
#line 7262 "parser.c"
    break;

  case 371: /* lit_or_length: "BYTE-LENGTH" _of identifier_1  */
#line 2764 "parser.y"
                                { yyval = cb_build_const_length (yyvsp[0]); }
#line 7268 "parser.c"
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
#line 7288 "parser.c"
    break;

  case 373: /* data_description_clause_sequence: %empty  */
#line 2788 "parser.y"
  {
	/* required to check redefines */
	yyval = NULL;
  }
#line 7297 "parser.c"
    break;

  case 374: /* data_description_clause_sequence: data_description_clause_sequence data_description_clause  */
#line 2794 "parser.y"
  {
	/* required to check redefines */
	yyval = cb_true;
  }
#line 7306 "parser.c"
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
#line 7326 "parser.c"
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
#line 7349 "parser.c"
    break;

  case 393: /* as_extname: %empty  */
#line 2867 "parser.y"
                                { current_field->ename = NULL; }
#line 7355 "parser.c"
    break;

  case 394: /* as_extname: AS "Literal"  */
#line 2869 "parser.y"
 {
	struct cb_field *x;

	x = CB_FIELD(cb_build_field (cb_build_reference ((char *)(CB_LITERAL (yyvsp[0])->data))));
	current_field->ename = x->name;
 }
#line 7366 "parser.c"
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
#line 7384 "parser.c"
    break;

  case 396: /* picture_clause: PICTURE  */
#line 2900 "parser.y"
                                { current_field->pic = CB_PICTURE (yyvsp[0]); }
#line 7390 "parser.c"
    break;

  case 399: /* usage: BINARY  */
#line 2912 "parser.y"
                                { current_field->usage = CB_USAGE_BINARY; }
#line 7396 "parser.c"
    break;

  case 400: /* usage: COMP  */
#line 2913 "parser.y"
                                { current_field->usage = CB_USAGE_BINARY; }
#line 7402 "parser.c"
    break;

  case 401: /* usage: "COMP-1"  */
#line 2915 "parser.y"
{
	current_field->usage = CB_USAGE_FLOAT; 
	cb_error_id (CB_DIAG_UNSUPPORTED_FEATURE, _("COMP-1 not implemented"));
}
#line 7411 "parser.c"
    break;

  case 402: /* usage: "COMP-2"  */
#line 2920 "parser.y"
{ 
	current_field->usage = CB_USAGE_DOUBLE; 
	cb_error_id (CB_DIAG_UNSUPPORTED_FEATURE, _("COMP-2 not implemented"));
}
#line 7420 "parser.c"
    break;

  case 403: /* usage: "COMP-3"  */
#line 2924 "parser.y"
                                { current_field->usage = CB_USAGE_PACKED; }
#line 7426 "parser.c"
    break;

  case 404: /* usage: "COMP-4"  */
#line 2925 "parser.y"
                                { current_field->usage = CB_USAGE_BINARY; }
#line 7432 "parser.c"
    break;

  case 405: /* usage: "COMP-5"  */
#line 2926 "parser.y"
                                { current_field->usage = CB_USAGE_COMP_5; }
#line 7438 "parser.c"
    break;

  case 406: /* usage: "COMP-X"  */
#line 2927 "parser.y"
                                { current_field->usage = CB_USAGE_COMP_X; }
#line 7444 "parser.c"
    break;

  case 407: /* usage: DISPLAY  */
#line 2928 "parser.y"
                                { current_field->usage = CB_USAGE_DISPLAY; }
#line 7450 "parser.c"
    break;

  case 408: /* usage: INDEX  */
#line 2929 "parser.y"
                                { current_field->usage = CB_USAGE_INDEX; }
#line 7456 "parser.c"
    break;

  case 409: /* usage: "PACKED-DECIMAL"  */
#line 2930 "parser.y"
                                { current_field->usage = CB_USAGE_PACKED; }
#line 7462 "parser.c"
    break;

  case 410: /* usage: POINTER  */
#line 2932 "parser.y"
  {
	current_field->usage = CB_USAGE_POINTER;
	current_field->flag_is_pointer = 1;
  }
#line 7471 "parser.c"
    break;

  case 411: /* usage: "PROGRAM-POINTER"  */
#line 2937 "parser.y"
  {
	current_field->usage = CB_USAGE_PROGRAM_POINTER;
	current_field->flag_is_pointer = 1;
  }
#line 7480 "parser.c"
    break;

  case 412: /* usage: "SIGNED-SHORT"  */
#line 2941 "parser.y"
                                { current_field->usage = CB_USAGE_SIGNED_SHORT; }
#line 7486 "parser.c"
    break;

  case 413: /* usage: "SIGNED-INT"  */
#line 2942 "parser.y"
                                { current_field->usage = CB_USAGE_SIGNED_INT; }
#line 7492 "parser.c"
    break;

  case 414: /* usage: "SIGNED-LONG"  */
#line 2943 "parser.y"
                                { current_field->usage = CB_USAGE_SIGNED_LONG; }
#line 7498 "parser.c"
    break;

  case 415: /* usage: "UNSIGNED-SHORT"  */
#line 2944 "parser.y"
                                { current_field->usage = CB_USAGE_UNSIGNED_SHORT; }
#line 7504 "parser.c"
    break;

  case 416: /* usage: "UNSIGNED-INT"  */
#line 2945 "parser.y"
                                { current_field->usage = CB_USAGE_UNSIGNED_INT; }
#line 7510 "parser.c"
    break;

  case 417: /* usage: "UNSIGNED-LONG"  */
#line 2946 "parser.y"
                                { current_field->usage = CB_USAGE_UNSIGNED_LONG; }
#line 7516 "parser.c"
    break;

  case 418: /* usage: "BINARY-CHAR" SIGNED  */
#line 2947 "parser.y"
                                { current_field->usage = CB_USAGE_SIGNED_CHAR; }
#line 7522 "parser.c"
    break;

  case 419: /* usage: "BINARY-CHAR" UNSIGNED  */
#line 2948 "parser.y"
                                { current_field->usage = CB_USAGE_UNSIGNED_CHAR; }
#line 7528 "parser.c"
    break;

  case 420: /* usage: "BINARY-CHAR"  */
#line 2949 "parser.y"
                                { current_field->usage = CB_USAGE_SIGNED_CHAR; }
#line 7534 "parser.c"
    break;

  case 421: /* usage: "BINARY-SHORT" SIGNED  */
#line 2950 "parser.y"
                                { current_field->usage = CB_USAGE_SIGNED_SHORT; }
#line 7540 "parser.c"
    break;

  case 422: /* usage: "BINARY-SHORT" UNSIGNED  */
#line 2951 "parser.y"
                                { current_field->usage = CB_USAGE_UNSIGNED_SHORT; }
#line 7546 "parser.c"
    break;

  case 423: /* usage: "BINARY-SHORT"  */
#line 2952 "parser.y"
                                { current_field->usage = CB_USAGE_SIGNED_SHORT; }
#line 7552 "parser.c"
    break;

  case 424: /* usage: "BINARY-LONG" SIGNED  */
#line 2953 "parser.y"
                                { current_field->usage = CB_USAGE_SIGNED_INT; }
#line 7558 "parser.c"
    break;

  case 425: /* usage: "BINARY-LONG" UNSIGNED  */
#line 2954 "parser.y"
                                { current_field->usage = CB_USAGE_UNSIGNED_INT; }
#line 7564 "parser.c"
    break;

  case 426: /* usage: "BINARY-LONG"  */
#line 2955 "parser.y"
                                { current_field->usage = CB_USAGE_SIGNED_INT; }
#line 7570 "parser.c"
    break;

  case 427: /* usage: "BINARY-DOUBLE" SIGNED  */
#line 2956 "parser.y"
                                { current_field->usage = CB_USAGE_SIGNED_LONG; }
#line 7576 "parser.c"
    break;

  case 428: /* usage: "BINARY-DOUBLE" UNSIGNED  */
#line 2957 "parser.y"
                                { current_field->usage = CB_USAGE_UNSIGNED_LONG; }
#line 7582 "parser.c"
    break;

  case 429: /* usage: "BINARY-DOUBLE"  */
#line 2958 "parser.y"
                                { current_field->usage = CB_USAGE_SIGNED_LONG; }
#line 7588 "parser.c"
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
#line 7600 "parser.c"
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
#line 7612 "parser.c"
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
#line 7624 "parser.c"
    break;

  case 433: /* usage: NATIONAL  */
#line 2983 "parser.y"
                                { PENDING ("USAGE NATIONAL");}
#line 7630 "parser.c"
    break;

  case 434: /* sign_clause: _sign_is LEADING flag_separate  */
#line 2991 "parser.y"
  {
	current_field->flag_sign_separate = CB_INTEGER (yyvsp[0])->val;
	current_field->flag_sign_leading  = 1;
  }
#line 7639 "parser.c"
    break;

  case 435: /* sign_clause: _sign_is TRAILING flag_separate  */
#line 2996 "parser.y"
  {
	current_field->flag_sign_separate = CB_INTEGER (yyvsp[0])->val;
	current_field->flag_sign_leading  = 0;
  }
#line 7648 "parser.c"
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
#line 7665 "parser.c"
    break;

  case 440: /* occurs_to_integer: %empty  */
#line 3028 "parser.y"
                                { yyval = NULL; }
#line 7671 "parser.c"
    break;

  case 441: /* occurs_to_integer: TO integer  */
#line 3029 "parser.y"
                                { yyval = yyvsp[0]; }
#line 7677 "parser.c"
    break;

  case 443: /* occurs_depending: DEPENDING _on reference  */
#line 3034 "parser.y"
  {
	current_field->occurs_depending = yyvsp[0];
  }
#line 7685 "parser.c"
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
#line 7710 "parser.c"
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
#line 7727 "parser.c"
    break;

  case 448: /* occurs_key_list: occurs_key  */
#line 3082 "parser.y"
                                { yyval = yyvsp[0]; }
#line 7733 "parser.c"
    break;

  case 449: /* occurs_key_list: occurs_key_list occurs_key  */
#line 3083 "parser.y"
                                { yyval = cb_list_append (yyvsp[-1], yyvsp[0]); }
#line 7739 "parser.c"
    break;

  case 450: /* ascending_or_descending: ASCENDING  */
#line 3087 "parser.y"
                                { yyval = cb_int_flag (COB_ASCENDING, CB_INT_FLAG_SORT_DIR); }
#line 7745 "parser.c"
    break;

  case 451: /* ascending_or_descending: DESCENDING  */
#line 3088 "parser.y"
                                { yyval = cb_int_flag (COB_DESCENDING, CB_INT_FLAG_SORT_DIR); }
#line 7751 "parser.c"
    break;

  case 454: /* occurs_indexed: INDEXED _by occurs_index_list  */
#line 3095 "parser.y"
  {
	current_field->index_list = yyvsp[0];
  }
#line 7759 "parser.c"
    break;

  case 455: /* occurs_index_list: occurs_index  */
#line 3101 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 7765 "parser.c"
    break;

  case 456: /* occurs_index_list: occurs_index_list occurs_index  */
#line 3103 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 7771 "parser.c"
    break;

  case 457: /* occurs_index: "Identifier"  */
#line 3108 "parser.y"
  {
	yyval = cb_build_index (yyvsp[0], cb_int1, 1, current_field);
  }
#line 7779 "parser.c"
    break;

  case 458: /* justified_clause: JUSTIFIED _right  */
#line 3117 "parser.y"
                                { current_field->flag_justified = 1; }
#line 7785 "parser.c"
    break;

  case 459: /* synchronized_clause: SYNCHRONIZED left_or_right  */
#line 3124 "parser.y"
                                { current_field->flag_synchronized = 1; }
#line 7791 "parser.c"
    break;

  case 463: /* blank_clause: BLANK _when ZERO  */
#line 3136 "parser.y"
                                { current_field->flag_blank_zero = 1; }
#line 7797 "parser.c"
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
#line 7821 "parser.c"
    break;

  case 465: /* value_clause: VALUE _is literal  */
#line 3168 "parser.y"
                                { current_field->values = cb_list_init (yyvsp[0]); }
#line 7827 "parser.c"
    break;

  case 466: /* $@24: %empty  */
#line 3172 "parser.y"
                                { current_field->values = yyvsp[0]; }
#line 7833 "parser.c"
    break;

  case 468: /* value_item_list: value_item  */
#line 3177 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 7839 "parser.c"
    break;

  case 469: /* value_item_list: value_item_list value_item  */
#line 3178 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 7845 "parser.c"
    break;

  case 470: /* value_item: literal  */
#line 3182 "parser.y"
                                { yyval = yyvsp[0]; }
#line 7851 "parser.c"
    break;

  case 471: /* value_item: literal THRU literal  */
#line 3183 "parser.y"
                                { yyval = cb_build_pair (yyvsp[-2], yyvsp[0]); }
#line 7857 "parser.c"
    break;

  case 473: /* false_is: "FALSE" _is literal  */
#line 3188 "parser.y"
  {
	if (current_field->level != 88) {
		cb_error_id (CB_DIAG_LEVEL_CLAUSE_NOT_ALLOWED, _("FALSE clause only allowed for 88 level"));
	}
	current_field->false_88 = cb_list_init (yyvsp[0]);
  }
#line 7868 "parser.c"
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
#line 7884 "parser.c"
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
#line 7903 "parser.c"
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
#line 7915 "parser.c"
    break;

  case 477: /* varying_clause: VARYING  */
#line 3246 "parser.y"
  {
	current_field->flag_varying = 1;
  }
#line 7923 "parser.c"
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
#line 7935 "parser.c"
    break;

  case 480: /* local_storage_section: "LOCAL-STORAGE" SECTION '.' $@25 record_description_list  */
#line 3265 "parser.y"
  {
	if (yyvsp[0]) {
		current_program->local_storage = CB_FIELD (yyvsp[0]);
	}
  }
#line 7945 "parser.c"
    break;

  case 482: /* $@26: %empty  */
#line 3278 "parser.y"
                                { current_storage = CB_STORAGE_LINKAGE; }
#line 7951 "parser.c"
    break;

  case 483: /* linkage_section: LINKAGE SECTION '.' $@26 record_description_list  */
#line 3280 "parser.y"
  {
	if (yyvsp[0]) {
		current_program->linkage_storage = CB_FIELD (yyvsp[0]);
	}
  }
#line 7961 "parser.c"
    break;

  case 485: /* $@27: %empty  */
#line 3293 "parser.y"
  {
	cb_error_id (CB_DIAG_UNSUPPORTED_FEATURE, _("REPORT SECTION not supported"));
	current_storage = CB_STORAGE_REPORT;
  }
#line 7970 "parser.c"
    break;

  case 492: /* report_description_options: %empty  */
#line 3326 "parser.y"
  {
	cb_warning_id (CB_DIAG_UNSUPPORTED_FEATURE, _("Report description using defaults"));
  }
#line 7978 "parser.c"
    break;

  case 494: /* report_description_option: _is GLOBAL  */
#line 3334 "parser.y"
  {
	cb_error_id (CB_DIAG_CONFLICTING_CLAUSES, _("GLOBAL is not allowed with RD"));
  }
#line 7986 "parser.c"
    break;

  case 503: /* identifier_list: identifier  */
#line 3357 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 7992 "parser.c"
    break;

  case 504: /* identifier_list: identifier_list identifier  */
#line 3358 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 7998 "parser.c"
    break;

  case 526: /* report_group_option: type_clause  */
#line 3414 "parser.y"
              { cb_warning_id (CB_DIAG_UNSUPPORTED_FEATURE, _("looking for Report line TYPE")); }
#line 8004 "parser.c"
    break;

  case 577: /* $@28: %empty  */
#line 3519 "parser.y"
                                { current_storage = CB_STORAGE_SCREEN; }
#line 8010 "parser.c"
    break;

  case 578: /* screen_section: SCREEN SECTION '.' $@28  */
#line 3520 "parser.y"
  {
	cb_error_id (CB_DIAG_UNSUPPORTED_FEATURE, _("SCREEN SECTION is not supported"));
  }
#line 8018 "parser.c"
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
#line 8036 "parser.c"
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
#line 8050 "parser.c"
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
#line 8069 "parser.c"
    break;

  case 583: /* procedure_using_chaining: %empty  */
#line 3572 "parser.y"
                                { yyval = NULL; }
#line 8075 "parser.c"
    break;

  case 584: /* $@31: %empty  */
#line 3574 "parser.y"
  {
	call_mode = CB_CALL_BY_REFERENCE;
	size_mode = CB_SIZE_4;
  }
#line 8084 "parser.c"
    break;

  case 585: /* procedure_using_chaining: USING $@31 procedure_param_list  */
#line 3578 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8090 "parser.c"
    break;

  case 586: /* $@32: %empty  */
#line 3580 "parser.y"
  {
	call_mode = CB_CALL_BY_REFERENCE;
	current_program->flag_chained = 1;
  }
#line 8099 "parser.c"
    break;

  case 587: /* procedure_using_chaining: CHAINING $@32 procedure_param_list  */
#line 3584 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8105 "parser.c"
    break;

  case 588: /* procedure_param_list: procedure_param  */
#line 3588 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8111 "parser.c"
    break;

  case 589: /* procedure_param_list: procedure_param_list procedure_param  */
#line 3590 "parser.y"
                                { yyval = cb_list_append (yyvsp[-1], yyvsp[0]); }
#line 8117 "parser.c"
    break;

  case 590: /* procedure_param: procedure_type size_optional procedure_optional "Identifier"  */
#line 3595 "parser.y"
  {
	yyval = cb_build_pair (cb_int (call_mode), cb_build_identifier (yyvsp[0]));
	CB_SIZES (yyval) = size_mode;
  }
#line 8126 "parser.c"
    break;

  case 592: /* procedure_type: _by REFERENCE  */
#line 3604 "parser.y"
  {
	call_mode = CB_CALL_BY_REFERENCE;
  }
#line 8134 "parser.c"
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
#line 8146 "parser.c"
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
#line 8158 "parser.c"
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
#line 8170 "parser.c"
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
#line 8203 "parser.c"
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
#line 8236 "parser.c"
    break;

  case 600: /* procedure_optional: OPTIONAL  */
#line 3698 "parser.y"
  {
	if (call_mode != CB_CALL_BY_REFERENCE) {
		cb_error_id (CB_DIAG_INVALID_PARAMETER_MODE, _("OPTIONAL only allowed for BY REFERENCE items"));
	}
  }
#line 8246 "parser.c"
    break;

  case 601: /* procedure_returning: %empty  */
#line 3707 "parser.y"
  {
	if (current_program->prog_type == CB_FUNCTION_TYPE) {
		cb_error_id (CB_DIAG_RETURNING_REQUIRED, _("RETURNING clause is required for a FUNCTION"));
	}
  }
#line 8256 "parser.c"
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
#line 8269 "parser.c"
    break;

  case 604: /* $@33: %empty  */
#line 3724 "parser.y"
                        { in_declaratives = 1; }
#line 8275 "parser.c"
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
#line 8297 "parser.c"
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
#line 8317 "parser.c"
    break;

  case 612: /* procedure: error  */
#line 3776 "parser.y"
  {
	check_unreached = 0;
  }
#line 8325 "parser.c"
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
#line 8358 "parser.c"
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
#line 8396 "parser.c"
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
#line 8409 "parser.c"
    break;

  case 616: /* section_name: "Identifier"  */
#line 3868 "parser.y"
                                { yyval = cb_build_section_name (yyvsp[0], 0); }
#line 8415 "parser.c"
    break;

  case 617: /* opt_segment: %empty  */
#line 3872 "parser.y"
                                { yyval = NULL; }
#line 8421 "parser.c"
    break;

  case 618: /* opt_segment: "Literal"  */
#line 3873 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8427 "parser.c"
    break;

  case 619: /* @34: %empty  */
#line 3882 "parser.y"
  {
	yyval = current_program->exec_list;
	current_program->exec_list = NULL;
  }
#line 8436 "parser.c"
    break;

  case 620: /* @35: %empty  */
#line 3886 "parser.y"
  {
	yyval = CB_TREE (current_statement);
	current_statement = NULL;
  }
#line 8445 "parser.c"
    break;

  case 621: /* statement_list: @34 @35 statements  */
#line 3891 "parser.y"
  {
	yyval = cb_list_reverse (current_program->exec_list);
	current_program->exec_list = yyvsp[-2];
	current_statement = CB_STATEMENT (yyvsp[-1]);
  }
#line 8455 "parser.c"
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
#line 8480 "parser.c"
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
#line 8498 "parser.c"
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
#line 8510 "parser.c"
    break;

  case 677: /* accept_body: identifier opt_at_line_column opt_accp_attr on_accp_exception  */
#line 4010 "parser.y"
  {
	cb_emit_accept (yyvsp[-3], yyvsp[-2], fgc, bgc, scroll, dispattrs);
  }
#line 8518 "parser.c"
    break;

  case 678: /* accept_body: identifier FROM ESCAPE KEY  */
#line 4014 "parser.y"
  {
	PENDING ("ACCEPT .. FROM ESCAPE KEY");
  }
#line 8526 "parser.c"
    break;

  case 679: /* accept_body: identifier FROM LINES  */
#line 4018 "parser.y"
  {
	cb_emit_accept_line_or_col (yyvsp[-2], 0);
  }
#line 8534 "parser.c"
    break;

  case 680: /* accept_body: identifier FROM COLUMNS  */
#line 4022 "parser.y"
  {
	cb_emit_accept_line_or_col (yyvsp[-2], 1);
  }
#line 8542 "parser.c"
    break;

  case 681: /* accept_body: identifier FROM DATE  */
#line 4026 "parser.y"
  {
	cb_emit_accept_date (yyvsp[-2]);
  }
#line 8550 "parser.c"
    break;

  case 682: /* accept_body: identifier FROM DATE YYYYMMDD  */
#line 4030 "parser.y"
  {
	cb_emit_accept_date_yyyymmdd (yyvsp[-3]);
  }
#line 8558 "parser.c"
    break;

  case 683: /* accept_body: identifier FROM DAY  */
#line 4034 "parser.y"
  {
	cb_emit_accept_day (yyvsp[-2]);
  }
#line 8566 "parser.c"
    break;

  case 684: /* accept_body: identifier FROM DAY YYYYDDD  */
#line 4038 "parser.y"
  {
	cb_emit_accept_day_yyyyddd (yyvsp[-3]);
  }
#line 8574 "parser.c"
    break;

  case 685: /* accept_body: identifier FROM "DAY-OF-WEEK"  */
#line 4042 "parser.y"
  {
	cb_emit_accept_day_of_week (yyvsp[-2]);
  }
#line 8582 "parser.c"
    break;

  case 686: /* accept_body: identifier FROM TIME  */
#line 4046 "parser.y"
  {
	cb_emit_accept_time (yyvsp[-2]);
  }
#line 8590 "parser.c"
    break;

  case 687: /* accept_body: identifier FROM "COMMAND-LINE"  */
#line 4050 "parser.y"
  {
	cb_emit_accept_command_line (yyvsp[-2]);
  }
#line 8598 "parser.c"
    break;

  case 688: /* accept_body: identifier FROM "ENVIRONMENT-VALUE" on_accp_exception  */
#line 4054 "parser.y"
  {
	cb_emit_accept_environment (yyvsp[-3]);
  }
#line 8606 "parser.c"
    break;

  case 689: /* accept_body: identifier FROM ENVIRONMENT simple_value on_accp_exception  */
#line 4058 "parser.y"
  { 
	cb_emit_get_environment (yyvsp[-1], yyvsp[-4]);
  }
#line 8614 "parser.c"
    break;

  case 690: /* accept_body: identifier FROM "ARGUMENT-NUMBER"  */
#line 4062 "parser.y"
  {
	cb_emit_accept_arg_number (yyvsp[-2]);
  }
#line 8622 "parser.c"
    break;

  case 691: /* accept_body: identifier FROM "ARGUMENT-VALUE" on_accp_exception  */
#line 4066 "parser.y"
  {
	cb_emit_accept_arg_value (yyvsp[-3]);
  }
#line 8630 "parser.c"
    break;

  case 692: /* accept_body: identifier FROM mnemonic_name  */
#line 4070 "parser.y"
  {
	cb_emit_accept_mnemonic (yyvsp[-2], yyvsp[0]);
  }
#line 8638 "parser.c"
    break;

  case 693: /* accept_body: identifier FROM "Identifier"  */
#line 4074 "parser.y"
  {
	cb_emit_accept_name (yyvsp[-2], yyvsp[0]);
  }
#line 8646 "parser.c"
    break;

  case 694: /* opt_at_line_column: %empty  */
#line 4080 "parser.y"
                                { yyval = NULL; }
#line 8652 "parser.c"
    break;

  case 695: /* opt_at_line_column: _at line_number column_number  */
#line 4081 "parser.y"
                                { yyval = cb_build_pair (yyvsp[-1], yyvsp[0]); }
#line 8658 "parser.c"
    break;

  case 696: /* opt_at_line_column: _at column_number line_number  */
#line 4082 "parser.y"
                                { yyval = cb_build_pair (yyvsp[0], yyvsp[-1]); }
#line 8664 "parser.c"
    break;

  case 697: /* opt_at_line_column: _at line_number  */
#line 4083 "parser.y"
                                { yyval = cb_build_pair (yyvsp[0], NULL); }
#line 8670 "parser.c"
    break;

  case 698: /* opt_at_line_column: _at column_number  */
#line 4084 "parser.y"
                                { yyval = cb_build_pair (NULL, yyvsp[0]); }
#line 8676 "parser.c"
    break;

  case 699: /* opt_at_line_column: AT simple_value  */
#line 4085 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8682 "parser.c"
    break;

  case 700: /* line_number: LINE _number id_or_lit  */
#line 4089 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8688 "parser.c"
    break;

  case 701: /* column_number: COLUMN _number id_or_lit  */
#line 4093 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8694 "parser.c"
    break;

  case 702: /* column_number: POSITION _number id_or_lit  */
#line 4094 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8700 "parser.c"
    break;

  case 707: /* accp_attr: BELL  */
#line 4107 "parser.y"
                { dispattrs |= COB_SCREEN_BELL; }
#line 8706 "parser.c"
    break;

  case 708: /* accp_attr: BLINK  */
#line 4108 "parser.y"
                { dispattrs |= COB_SCREEN_BLINK; }
#line 8712 "parser.c"
    break;

  case 709: /* accp_attr: HIGHLIGHT  */
#line 4109 "parser.y"
                { dispattrs |= COB_SCREEN_HIGHLIGHT; }
#line 8718 "parser.c"
    break;

  case 710: /* accp_attr: LOWLIGHT  */
#line 4110 "parser.y"
                { dispattrs |= COB_SCREEN_LOWLIGHT; }
#line 8724 "parser.c"
    break;

  case 711: /* accp_attr: "REVERSE-VIDEO"  */
#line 4111 "parser.y"
                { dispattrs |= COB_SCREEN_REVERSE; }
#line 8730 "parser.c"
    break;

  case 712: /* accp_attr: UNDERLINE  */
#line 4112 "parser.y"
                { dispattrs |= COB_SCREEN_UNDERLINE; }
#line 8736 "parser.c"
    break;

  case 713: /* accp_attr: OVERLINE  */
#line 4113 "parser.y"
                { dispattrs |= COB_SCREEN_OVERLINE; }
#line 8742 "parser.c"
    break;

  case 714: /* accp_attr: "FOREGROUND-COLOR" _is num_id_or_lit  */
#line 4115 "parser.y"
  {
	fgc = yyvsp[0];
  }
#line 8750 "parser.c"
    break;

  case 715: /* accp_attr: "BACKGROUND-COLOR" _is num_id_or_lit  */
#line 4119 "parser.y"
  {
	bgc = yyvsp[0];
  }
#line 8758 "parser.c"
    break;

  case 716: /* accp_attr: SCROLL UP _opt_scroll_lines  */
#line 4123 "parser.y"
  {
	scroll = yyvsp[0];
  }
#line 8766 "parser.c"
    break;

  case 717: /* accp_attr: SCROLL DOWN _opt_scroll_lines  */
#line 4127 "parser.y"
  {
	dispattrs |= COB_SCREEN_SCROLL_DOWN;
	scroll = yyvsp[0];
  }
#line 8775 "parser.c"
    break;

  case 718: /* accp_attr: AUTO  */
#line 4131 "parser.y"
                { dispattrs |= COB_SCREEN_AUTO; }
#line 8781 "parser.c"
    break;

  case 719: /* accp_attr: FULL  */
#line 4132 "parser.y"
                { dispattrs |= COB_SCREEN_FULL; }
#line 8787 "parser.c"
    break;

  case 720: /* accp_attr: REQUIRED  */
#line 4133 "parser.y"
                { dispattrs |= COB_SCREEN_REQUIRED; }
#line 8793 "parser.c"
    break;

  case 721: /* accp_attr: SECURE  */
#line 4134 "parser.y"
                { dispattrs |= COB_SCREEN_SECURE; }
#line 8799 "parser.c"
    break;

  case 722: /* accp_attr: UPDATE  */
#line 4135 "parser.y"
                { dispattrs |= COB_SCREEN_UPDATE; }
#line 8805 "parser.c"
    break;

  case 723: /* accp_attr: PROMPT  */
#line 4136 "parser.y"
                { dispattrs |= COB_SCREEN_PROMPT; }
#line 8811 "parser.c"
    break;

  case 724: /* end_accept: %empty  */
#line 4140 "parser.y"
                                { terminator_warning (TERM_ACCEPT); }
#line 8817 "parser.c"
    break;

  case 725: /* end_accept: "END-ACCEPT"  */
#line 4141 "parser.y"
                                { terminator_clear (TERM_ACCEPT); }
#line 8823 "parser.c"
    break;

  case 726: /* $@37: %empty  */
#line 4150 "parser.y"
                                { BEGIN_STATEMENT ("ADD", TERM_ADD); }
#line 8829 "parser.c"
    break;

  case 728: /* add_body: x_list TO arithmetic_x_list on_size_error  */
#line 4157 "parser.y"
  {
	cb_emit_arithmetic (yyvsp[-1], '+', cb_build_binary_list (yyvsp[-3], '+'));
  }
#line 8837 "parser.c"
    break;

  case 729: /* add_body: x_list add_to GIVING arithmetic_x_list on_size_error  */
#line 4161 "parser.y"
  {
	cb_emit_arithmetic (yyvsp[-1], 0, cb_build_binary_list (yyvsp[-4], '+'));
  }
#line 8845 "parser.c"
    break;

  case 730: /* add_body: CORRESPONDING identifier TO identifier flag_rounded on_size_error  */
#line 4165 "parser.y"
  {
	cb_emit_corresponding (cb_build_add, yyvsp[-2], yyvsp[-4], yyvsp[-1]);
  }
#line 8853 "parser.c"
    break;

  case 732: /* add_to: TO x  */
#line 4171 "parser.y"
                                { cb_list_add (yyvsp[-2], yyvsp[0]); }
#line 8859 "parser.c"
    break;

  case 733: /* end_add: %empty  */
#line 4175 "parser.y"
                                { terminator_warning (TERM_ADD); }
#line 8865 "parser.c"
    break;

  case 734: /* end_add: "END-ADD"  */
#line 4176 "parser.y"
                                { terminator_clear (TERM_ADD); }
#line 8871 "parser.c"
    break;

  case 735: /* $@38: %empty  */
#line 4185 "parser.y"
                                { BEGIN_STATEMENT ("ALLOCATE", 0); }
#line 8877 "parser.c"
    break;

  case 737: /* allocate_body: "Identifier" flag_initialized allocate_returning  */
#line 4191 "parser.y"
  {
	cb_emit_allocate (yyvsp[-2], yyvsp[0], NULL, yyvsp[-1]);
  }
#line 8885 "parser.c"
    break;

  case 738: /* allocate_body: expr CHARACTERS flag_initialized RETURNING target_x  */
#line 4195 "parser.y"
  {
	cb_emit_allocate (NULL, yyvsp[0], yyvsp[-4], yyvsp[-2]);
  }
#line 8893 "parser.c"
    break;

  case 739: /* allocate_returning: %empty  */
#line 4201 "parser.y"
                                { yyval = NULL; }
#line 8899 "parser.c"
    break;

  case 740: /* allocate_returning: RETURNING target_x  */
#line 4202 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8905 "parser.c"
    break;

  case 741: /* $@39: %empty  */
#line 4211 "parser.y"
                                { BEGIN_STATEMENT ("ALTER", 0); }
#line 8911 "parser.c"
    break;

  case 745: /* alter_option: procedure_name TO _proceed_to procedure_name  */
#line 4222 "parser.y"
  {
	cb_emit_alter (yyvsp[-3], yyvsp[0]);
  }
#line 8919 "parser.c"
    break;

  case 748: /* $@40: %empty  */
#line 4235 "parser.y"
                                { BEGIN_STATEMENT ("CALL", TERM_CALL); }
#line 8925 "parser.c"
    break;

  case 749: /* call_statement: CALL $@40 id_or_lit_or_func call_using call_returning call_on_exception call_not_on_exception end_call  */
#line 4239 "parser.y"
  {
	cb_emit_call (yyvsp[-5], yyvsp[-4], yyvsp[-3], yyvsp[-2], yyvsp[-1]);
  }
#line 8933 "parser.c"
    break;

  case 750: /* call_using: %empty  */
#line 4245 "parser.y"
                                { yyval = NULL; }
#line 8939 "parser.c"
    break;

  case 751: /* $@41: %empty  */
#line 4247 "parser.y"
  {
	call_mode = CB_CALL_BY_REFERENCE;
	size_mode = CB_SIZE_4;
  }
#line 8948 "parser.c"
    break;

  case 752: /* call_using: USING $@41 call_param_list  */
#line 4251 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8954 "parser.c"
    break;

  case 753: /* call_param_list: call_param  */
#line 4255 "parser.y"
                                { yyval = yyvsp[0]; }
#line 8960 "parser.c"
    break;

  case 754: /* call_param_list: call_param_list call_param  */
#line 4257 "parser.y"
                                { yyval = cb_list_append (yyvsp[-1], yyvsp[0]); }
#line 8966 "parser.c"
    break;

  case 755: /* call_param: call_type OMITTED  */
#line 4262 "parser.y"
  {
	if (call_mode != CB_CALL_BY_REFERENCE) {
		cb_error_id (CB_DIAG_INVALID_PARAMETER_MODE, _("OMITTED only allowed with BY REFERENCE"));
	}
	yyval = cb_build_pair (cb_int (call_mode), cb_null);
  }
#line 8977 "parser.c"
    break;

  case 756: /* call_param: call_type size_optional x  */
#line 4269 "parser.y"
  {
	yyval = cb_build_pair (cb_int (call_mode), yyvsp[0]);
	CB_SIZES (yyval) = size_mode;
  }
#line 8986 "parser.c"
    break;

  case 758: /* call_type: _by REFERENCE  */
#line 4278 "parser.y"
  {
	call_mode = CB_CALL_BY_REFERENCE;
  }
#line 8994 "parser.c"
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
#line 9006 "parser.c"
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
#line 9018 "parser.c"
    break;

  case 761: /* call_returning: %empty  */
#line 4300 "parser.y"
                                { yyval = NULL; }
#line 9024 "parser.c"
    break;

  case 762: /* call_returning: RETURNING identifier  */
#line 4301 "parser.y"
                                { yyval = yyvsp[0]; }
#line 9030 "parser.c"
    break;

  case 763: /* call_returning: GIVING identifier  */
#line 4302 "parser.y"
                                { yyval = yyvsp[0]; }
#line 9036 "parser.c"
    break;

  case 764: /* call_on_exception: %empty  */
#line 4307 "parser.y"
  {
	yyval = NULL;
  }
#line 9044 "parser.c"
    break;

  case 765: /* $@42: %empty  */
#line 4311 "parser.y"
  {
	check_unreached = 0;
  }
#line 9052 "parser.c"
    break;

  case 766: /* call_on_exception: exception_or_overflow $@42 statement_list  */
#line 4315 "parser.y"
  {
	yyval = yyvsp[0];
  }
#line 9060 "parser.c"
    break;

  case 767: /* call_not_on_exception: %empty  */
#line 4322 "parser.y"
  {
	yyval = NULL;
  }
#line 9068 "parser.c"
    break;

  case 768: /* $@43: %empty  */
#line 4326 "parser.y"
  {
	check_unreached = 0;
  }
#line 9076 "parser.c"
    break;

  case 769: /* call_not_on_exception: not_exception_or_overflow $@43 statement_list  */
#line 4330 "parser.y"
  {
	yyval = yyvsp[0];
  }
#line 9084 "parser.c"
    break;

  case 770: /* end_call: %empty  */
#line 4336 "parser.y"
                                { terminator_warning (TERM_CALL); }
#line 9090 "parser.c"
    break;

  case 771: /* end_call: "END-CALL"  */
#line 4337 "parser.y"
                                { terminator_clear (TERM_CALL); }
#line 9096 "parser.c"
    break;

  case 772: /* $@44: %empty  */
#line 4346 "parser.y"
                                { BEGIN_STATEMENT ("CANCEL", 0); }
#line 9102 "parser.c"
    break;

  case 775: /* cancel_list: cancel_list id_or_lit  */
#line 4352 "parser.y"
  {
	cb_emit_cancel (yyvsp[0]);
  }
#line 9110 "parser.c"
    break;

  case 776: /* cancel_list: ALL  */
#line 4356 "parser.y"
  {
	cb_emit_cancel_all ();
  }
#line 9118 "parser.c"
    break;

  case 777: /* $@45: %empty  */
#line 4367 "parser.y"
                                { BEGIN_STATEMENT ("CLOSE", 0); }
#line 9124 "parser.c"
    break;

  case 780: /* close_list: close_list file_name close_option  */
#line 4374 "parser.y"
  {
	BEGIN_IMPLICIT_STATEMENT (yyvsp[-1]);
	if (yyvsp[-1] != cb_error_node) {
		cb_emit_close (yyvsp[-1], yyvsp[0]);
	}
  }
#line 9135 "parser.c"
    break;

  case 781: /* close_option: %empty  */
#line 4383 "parser.y"
                                { yyval = cb_int_flag (COB_CLOSE_NORMAL, CB_INT_FLAG_CLOSE); }
#line 9141 "parser.c"
    break;

  case 782: /* close_option: reel_or_unit  */
#line 4384 "parser.y"
                                { yyval = cb_int_flag (COB_CLOSE_UNIT, CB_INT_FLAG_CLOSE); }
#line 9147 "parser.c"
    break;

  case 783: /* close_option: reel_or_unit _for REMOVAL  */
#line 4385 "parser.y"
                                { yyval = cb_int_flag (COB_CLOSE_UNIT_REMOVAL, CB_INT_FLAG_CLOSE); }
#line 9153 "parser.c"
    break;

  case 784: /* close_option: _with NO REWIND  */
#line 4386 "parser.y"
                                { yyval = cb_int_flag (COB_CLOSE_NO_REWIND, CB_INT_FLAG_CLOSE); }
#line 9159 "parser.c"
    break;

  case 785: /* close_option: _with LOCK  */
#line 4387 "parser.y"
                                { yyval = cb_int_flag (COB_CLOSE_LOCK, CB_INT_FLAG_CLOSE); }
#line 9165 "parser.c"
    break;

  case 788: /* $@46: %empty  */
#line 4398 "parser.y"
                                { BEGIN_STATEMENT ("COMPUTE", TERM_COMPUTE); }
#line 9171 "parser.c"
    break;

  case 790: /* compute_body: arithmetic_x_list comp_equal expr on_size_error  */
#line 4405 "parser.y"
  {
	cb_emit_arithmetic (yyvsp[-3], 0, yyvsp[-1]);
  }
#line 9179 "parser.c"
    break;

  case 791: /* end_compute: %empty  */
#line 4411 "parser.y"
                                { terminator_warning (TERM_COMPUTE); }
#line 9185 "parser.c"
    break;

  case 792: /* end_compute: "END-COMPUTE"  */
#line 4412 "parser.y"
                                { terminator_clear (TERM_COMPUTE); }
#line 9191 "parser.c"
    break;

  case 795: /* commit_statement: COMMIT  */
#line 4423 "parser.y"
  {
	BEGIN_STATEMENT ("COMMIT", 0);
	cb_emit_commit ();
  }
#line 9200 "parser.c"
    break;

  case 796: /* continue_statement: CONTINUE  */
#line 4436 "parser.y"
  {
	BEGIN_STATEMENT ("CONTINUE", 0);
	cb_emit_continue ();
  }
#line 9209 "parser.c"
    break;

  case 797: /* $@47: %empty  */
#line 4448 "parser.y"
                                { BEGIN_STATEMENT ("DELETE", TERM_DELETE); }
#line 9215 "parser.c"
    break;

  case 798: /* delete_statement: DELETE $@47 file_name _record opt_invalid_key end_delete  */
#line 4451 "parser.y"
  {
	if (yyvsp[-3] != cb_error_node) {
		cb_emit_delete (yyvsp[-3]);
	}
  }
#line 9225 "parser.c"
    break;

  case 799: /* end_delete: %empty  */
#line 4459 "parser.y"
                                { terminator_warning (TERM_DELETE); }
#line 9231 "parser.c"
    break;

  case 800: /* end_delete: "END-DELETE"  */
#line 4460 "parser.y"
                                { terminator_clear (TERM_DELETE); }
#line 9237 "parser.c"
    break;

  case 801: /* $@48: %empty  */
#line 4469 "parser.y"
                                  { BEGIN_STATEMENT ("DELETE-FILE", 0); }
#line 9243 "parser.c"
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
#line 9257 "parser.c"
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
#line 9269 "parser.c"
    break;

  case 805: /* display_body: id_or_lit "UPON ENVIRONMENT-NAME" on_disp_exception  */
#line 4502 "parser.y"
  {
	cb_emit_env_name (yyvsp[-2]);
  }
#line 9277 "parser.c"
    break;

  case 806: /* display_body: id_or_lit "UPON ENVIRONMENT-VALUE" on_disp_exception  */
#line 4506 "parser.y"
  {
	cb_emit_env_value (yyvsp[-2]);
  }
#line 9285 "parser.c"
    break;

  case 807: /* display_body: id_or_lit "UPON ARGUMENT-NUMBER" on_disp_exception  */
#line 4510 "parser.y"
  {
	cb_emit_arg_number (yyvsp[-2]);
  }
#line 9293 "parser.c"
    break;

  case 808: /* display_body: id_or_lit "UPON COMMAND-LINE" on_disp_exception  */
#line 4514 "parser.y"
  {
	cb_emit_command_line (yyvsp[-2]);
  }
#line 9301 "parser.c"
    break;

  case 809: /* display_body: x_list opt_at_line_column with_clause on_disp_exception  */
#line 4518 "parser.y"
  {
	cb_emit_display (yyvsp[-3], cb_int0, yyvsp[-1], yyvsp[-2], fgc, bgc, scroll, dispattrs);
  }
#line 9309 "parser.c"
    break;

  case 810: /* display_body: x_list opt_at_line_column UPON mnemonic_name with_clause on_disp_exception  */
#line 4522 "parser.y"
  {
	cb_emit_display_mnemonic (yyvsp[-5], yyvsp[-2], yyvsp[-1], yyvsp[-4], fgc, bgc, scroll, dispattrs);
  }
#line 9317 "parser.c"
    break;

  case 811: /* display_body: x_list opt_at_line_column UPON "Identifier" with_clause on_disp_exception  */
#line 4526 "parser.y"
  {
	cb_tree word = cb_build_display_upon_direct (yyvsp[-2]);
	cb_emit_display (yyvsp[-5], word, yyvsp[-1], yyvsp[-4], fgc, bgc, scroll, dispattrs);
  }
#line 9326 "parser.c"
    break;

  case 812: /* display_body: x_list opt_at_line_column UPON PRINTER with_clause on_disp_exception  */
#line 4531 "parser.y"
  {
	cb_emit_display (yyvsp[-5], cb_int0, yyvsp[-1], yyvsp[-4], fgc, bgc, scroll, dispattrs);
  }
#line 9334 "parser.c"
    break;

  case 813: /* display_body: x_list opt_at_line_column UPON CRT with_clause on_disp_exception  */
#line 4535 "parser.y"
  {
	cb_emit_display (yyvsp[-5], cb_int0, yyvsp[-1], yyvsp[-4], fgc, bgc, scroll, dispattrs);
  }
#line 9342 "parser.c"
    break;

  case 814: /* with_clause: %empty  */
#line 4541 "parser.y"
                                { yyval = cb_int1; }
#line 9348 "parser.c"
    break;

  case 815: /* with_clause: _with "NO ADVANCING"  */
#line 4542 "parser.y"
                                { yyval = cb_int0; }
#line 9354 "parser.c"
    break;

  case 816: /* with_clause: WITH disp_attrs  */
#line 4543 "parser.y"
                                { yyval = cb_int1; }
#line 9360 "parser.c"
    break;

  case 819: /* disp_attr: BELL  */
#line 4553 "parser.y"
                { dispattrs |= COB_SCREEN_BELL; }
#line 9366 "parser.c"
    break;

  case 820: /* disp_attr: BLINK  */
#line 4554 "parser.y"
                { dispattrs |= COB_SCREEN_BLINK; }
#line 9372 "parser.c"
    break;

  case 821: /* disp_attr: ERASE EOL  */
#line 4555 "parser.y"
                { dispattrs |= COB_SCREEN_ERASE_EOL; }
#line 9378 "parser.c"
    break;

  case 822: /* disp_attr: ERASE EOS  */
#line 4556 "parser.y"
                { dispattrs |= COB_SCREEN_ERASE_EOS; }
#line 9384 "parser.c"
    break;

  case 823: /* disp_attr: HIGHLIGHT  */
#line 4557 "parser.y"
                { dispattrs |= COB_SCREEN_HIGHLIGHT; }
#line 9390 "parser.c"
    break;

  case 824: /* disp_attr: LOWLIGHT  */
#line 4558 "parser.y"
                { dispattrs |= COB_SCREEN_LOWLIGHT; }
#line 9396 "parser.c"
    break;

  case 825: /* disp_attr: "REVERSE-VIDEO"  */
#line 4559 "parser.y"
                { dispattrs |= COB_SCREEN_REVERSE; }
#line 9402 "parser.c"
    break;

  case 826: /* disp_attr: UNDERLINE  */
#line 4560 "parser.y"
                { dispattrs |= COB_SCREEN_UNDERLINE; }
#line 9408 "parser.c"
    break;

  case 827: /* disp_attr: OVERLINE  */
#line 4561 "parser.y"
                { dispattrs |= COB_SCREEN_OVERLINE; }
#line 9414 "parser.c"
    break;

  case 828: /* disp_attr: "FOREGROUND-COLOR" _is num_id_or_lit  */
#line 4563 "parser.y"
  {
	fgc = yyvsp[0];
  }
#line 9422 "parser.c"
    break;

  case 829: /* disp_attr: "BACKGROUND-COLOR" _is num_id_or_lit  */
#line 4567 "parser.y"
  {
	bgc = yyvsp[0];
  }
#line 9430 "parser.c"
    break;

  case 830: /* disp_attr: SCROLL UP _opt_scroll_lines  */
#line 4571 "parser.y"
  {
	scroll = yyvsp[0];
  }
#line 9438 "parser.c"
    break;

  case 831: /* disp_attr: SCROLL DOWN _opt_scroll_lines  */
#line 4575 "parser.y"
  {
	dispattrs |= COB_SCREEN_SCROLL_DOWN;
	scroll = yyvsp[0];
  }
#line 9447 "parser.c"
    break;

  case 832: /* disp_attr: "BLANK-LINE"  */
#line 4579 "parser.y"
                { dispattrs |= COB_SCREEN_BLANK_LINE; }
#line 9453 "parser.c"
    break;

  case 833: /* disp_attr: "BLANK-SCREEN"  */
#line 4580 "parser.y"
                { dispattrs |= COB_SCREEN_BLANK_SCREEN; }
#line 9459 "parser.c"
    break;

  case 834: /* end_display: %empty  */
#line 4584 "parser.y"
                                { terminator_warning (TERM_DISPLAY); }
#line 9465 "parser.c"
    break;

  case 835: /* end_display: "END-DISPLAY"  */
#line 4585 "parser.y"
                                { terminator_clear (TERM_DISPLAY); }
#line 9471 "parser.c"
    break;

  case 836: /* $@50: %empty  */
#line 4594 "parser.y"
                                { BEGIN_STATEMENT ("DIVIDE", TERM_DIVIDE); }
#line 9477 "parser.c"
    break;

  case 838: /* divide_body: x INTO arithmetic_x_list on_size_error  */
#line 4601 "parser.y"
  {
	cb_emit_arithmetic (yyvsp[-1], '/', yyvsp[-3]);
  }
#line 9485 "parser.c"
    break;

  case 839: /* divide_body: x INTO x GIVING arithmetic_x_list on_size_error  */
#line 4605 "parser.y"
  {
	cb_emit_arithmetic (yyvsp[-1], 0, cb_build_binary_op (yyvsp[-3], '/', yyvsp[-5]));
  }
#line 9493 "parser.c"
    break;

  case 840: /* divide_body: x BY x GIVING arithmetic_x_list on_size_error  */
#line 4609 "parser.y"
  {
	cb_emit_arithmetic (yyvsp[-1], 0, cb_build_binary_op (yyvsp[-5], '/', yyvsp[-3]));
  }
#line 9501 "parser.c"
    break;

  case 841: /* divide_body: x INTO x GIVING arithmetic_x REMAINDER arithmetic_x on_size_error  */
#line 4613 "parser.y"
  {
	cb_emit_divide (yyvsp[-5], yyvsp[-7], yyvsp[-3], yyvsp[-1]);
  }
#line 9509 "parser.c"
    break;

  case 842: /* divide_body: x BY x GIVING arithmetic_x REMAINDER arithmetic_x on_size_error  */
#line 4617 "parser.y"
  {
	cb_emit_divide (yyvsp[-7], yyvsp[-5], yyvsp[-3], yyvsp[-1]);
  }
#line 9517 "parser.c"
    break;

  case 843: /* end_divide: %empty  */
#line 4623 "parser.y"
                                { terminator_warning (TERM_DIVIDE); }
#line 9523 "parser.c"
    break;

  case 844: /* end_divide: "END-DIVIDE"  */
#line 4624 "parser.y"
                                { terminator_clear (TERM_DIVIDE); }
#line 9529 "parser.c"
    break;

  case 845: /* $@51: %empty  */
#line 4633 "parser.y"
                                { BEGIN_STATEMENT ("ENTRY", 0); }
#line 9535 "parser.c"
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
#line 9551 "parser.c"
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
#line 9565 "parser.c"
    break;

  case 848: /* evaluate_statement: EVALUATE $@52 evaluate_subject_list evaluate_condition_list end_evaluate  */
#line 4666 "parser.y"
  {
	cb_emit_evaluate (yyvsp[-2], yyvsp[-1]);
	eval_level--;
  }
#line 9574 "parser.c"
    break;

  case 849: /* evaluate_subject_list: evaluate_subject  */
#line 4673 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 9580 "parser.c"
    break;

  case 850: /* evaluate_subject_list: evaluate_subject_list _also evaluate_subject  */
#line 4676 "parser.y"
  {
 	if (!cb_allow_missing_also_clause_in_evaluate && yyvsp[-1] != cb_int1) {
 		cb_error_id  (CB_DIAG_INVALID_EXPRESSION, _("Invalid expression"));
 	}
 	yyval = cb_list_add (yyvsp[-2], yyvsp[0]);
  }
#line 9591 "parser.c"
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
#line 9604 "parser.c"
    break;

  case 852: /* evaluate_subject: "TRUE"  */
#line 4695 "parser.y"
  {
	yyval = cb_true;
	eval_check[eval_level][eval_inc++] = 2;
  }
#line 9613 "parser.c"
    break;

  case 853: /* evaluate_subject: "FALSE"  */
#line 4700 "parser.y"
  {
	yyval = cb_false;
	eval_check[eval_level][eval_inc++] = 3;
  }
#line 9622 "parser.c"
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
#line 9652 "parser.c"
    break;

  case 855: /* evaluate_case_list: evaluate_case  */
#line 4736 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 9658 "parser.c"
    break;

  case 856: /* evaluate_case_list: evaluate_case_list evaluate_case  */
#line 4738 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 9664 "parser.c"
    break;

  case 857: /* $@53: %empty  */
#line 4743 "parser.y"
  {
	check_unreached = 0;
  }
#line 9672 "parser.c"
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
#line 9684 "parser.c"
    break;

  case 859: /* evaluate_other: %empty  */
#line 4758 "parser.y"
  {
	yyval = NULL;
  }
#line 9692 "parser.c"
    break;

  case 860: /* $@54: %empty  */
#line 4762 "parser.y"
  {
	check_unreached = 0;
  }
#line 9700 "parser.c"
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
#line 9712 "parser.c"
    break;

  case 862: /* evaluate_when_list: WHEN evaluate_object_list  */
#line 4776 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 9718 "parser.c"
    break;

  case 863: /* evaluate_when_list: evaluate_when_list WHEN evaluate_object_list  */
#line 4778 "parser.y"
                                { yyval = cb_list_add (yyvsp[-2], yyvsp[0]); }
#line 9724 "parser.c"
    break;

  case 864: /* evaluate_object_list: evaluate_object  */
#line 4782 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 9730 "parser.c"
    break;

  case 865: /* evaluate_object_list: evaluate_object_list _also evaluate_object  */
#line 4785 "parser.y"
  {
 	if (!cb_allow_missing_also_clause_in_evaluate && yyvsp[-1] != cb_int1) {
 		cb_error_id  (CB_DIAG_INVALID_EXPRESSION, _("Invalid expression"));
 	}
 	yyval = cb_list_add (yyvsp[-2], yyvsp[0]);
  }
#line 9741 "parser.c"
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
#line 9774 "parser.c"
    break;

  case 867: /* evaluate_object: ANY  */
#line 4823 "parser.y"
                                { yyval = cb_any; eval_inc2++; }
#line 9780 "parser.c"
    break;

  case 868: /* evaluate_object: "TRUE"  */
#line 4824 "parser.y"
                                { yyval = cb_true; eval_inc2++; }
#line 9786 "parser.c"
    break;

  case 869: /* evaluate_object: "FALSE"  */
#line 4825 "parser.y"
                                { yyval = cb_false; eval_inc2++; }
#line 9792 "parser.c"
    break;

  case 870: /* opt_evaluate_thru_expr: %empty  */
#line 4828 "parser.y"
                                { yyval = NULL; }
#line 9798 "parser.c"
    break;

  case 871: /* opt_evaluate_thru_expr: THRU expr  */
#line 4829 "parser.y"
                                { yyval = yyvsp[0]; }
#line 9804 "parser.c"
    break;

  case 872: /* end_evaluate: %empty  */
#line 4833 "parser.y"
                                { terminator_warning (TERM_EVALUATE); }
#line 9810 "parser.c"
    break;

  case 873: /* end_evaluate: "END-EVALUATE"  */
#line 4834 "parser.y"
                                { terminator_clear (TERM_EVALUATE); }
#line 9816 "parser.c"
    break;

  case 874: /* $@55: %empty  */
#line 4843 "parser.y"
                                { BEGIN_STATEMENT ("EXIT", 0); }
#line 9822 "parser.c"
    break;

  case 876: /* exit_body: %empty  */
#line 4848 "parser.y"
                                { /* nothing */ }
#line 9828 "parser.c"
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
#line 9840 "parser.c"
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
#line 9852 "parser.c"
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
#line 9864 "parser.c"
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
		cb_emit_exit_goto (current_section->exit_label_ref);
	}
  }
#line 9886 "parser.c"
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
		cb_emit_exit_goto (current_paragraph->exit_label_ref);
	}
  }
#line 9908 "parser.c"
    break;

  case 882: /* $@56: %empty  */
#line 4916 "parser.y"
                                { BEGIN_STATEMENT ("FREE", 0); }
#line 9914 "parser.c"
    break;

  case 883: /* free_statement: FREE $@56 target_x_list  */
#line 4918 "parser.y"
  {
	cb_emit_free (yyvsp[0]);
  }
#line 9922 "parser.c"
    break;

  case 884: /* $@57: %empty  */
#line 4929 "parser.y"
                                { BEGIN_STATEMENT ("GENERATE", 0); }
#line 9928 "parser.c"
    break;

  case 885: /* generate_statement: GENERATE $@57 identifier  */
#line 4931 "parser.y"
  {
	PENDING("GENERATE");
  }
#line 9936 "parser.c"
    break;

  case 886: /* $@58: %empty  */
#line 4942 "parser.y"
                                { BEGIN_STATEMENT ("GO TO", 0); }
#line 9942 "parser.c"
    break;

  case 887: /* goto_statement: GO _to $@58 procedure_name_list goto_depending  */
#line 4944 "parser.y"
  {
	cb_emit_goto (yyvsp[-1], yyvsp[0]);
  }
#line 9950 "parser.c"
    break;

  case 888: /* goto_depending: %empty  */
#line 4951 "parser.y"
  {
	check_unreached = 1;
	yyval = NULL;
  }
#line 9959 "parser.c"
    break;

  case 889: /* goto_depending: DEPENDING _on identifier  */
#line 4956 "parser.y"
  {
	check_unreached = 0;
	yyval = yyvsp[0];
  }
#line 9968 "parser.c"
    break;

  case 890: /* $@59: %empty  */
#line 4968 "parser.y"
                                { BEGIN_STATEMENT ("GOBACK", 0); }
#line 9974 "parser.c"
    break;

  case 891: /* goback_statement: GOBACK $@59  */
#line 4969 "parser.y"
  {
	check_unreached = 1;
	cb_emit_exit (1);
  }
#line 9983 "parser.c"
    break;

  case 892: /* $@60: %empty  */
#line 4981 "parser.y"
                                { BEGIN_STATEMENT ("IF", TERM_IF); }
#line 9989 "parser.c"
    break;

  case 893: /* $@61: %empty  */
#line 4983 "parser.y"
  {
	check_unreached = 0;
  }
#line 9997 "parser.c"
    break;

  case 894: /* if_statement: IF $@60 condition _then $@61 statement_list if_else_sentence end_if  */
#line 4988 "parser.y"
  {
	if (!cb_allow_empty_imperative_statement && yyvsp[-2] == NULL) {
		cb_error_id (CB_DIAG_SYNTAX_ERROR, _("syntax error"));
	}
	cb_emit_if (yyvsp[-5], yyvsp[-2], yyvsp[-1]);
  }
#line 10008 "parser.c"
    break;

  case 896: /* if_else_sentence: %empty  */
#line 4999 "parser.y"
  {
	yyval = NULL;
  }
#line 10016 "parser.c"
    break;

  case 897: /* $@62: %empty  */
#line 5003 "parser.y"
  {
	check_unreached = 0;
  }
#line 10024 "parser.c"
    break;

  case 898: /* if_else_sentence: ELSE $@62 statement_list  */
#line 5007 "parser.y"
  {
	if (!cb_allow_empty_imperative_statement && yyvsp[0] == NULL) {
		cb_error_id (CB_DIAG_SYNTAX_ERROR, _("syntax error"));
	}
	yyval = yyvsp[0];
  }
#line 10035 "parser.c"
    break;

  case 899: /* end_if: %empty  */
#line 5016 "parser.y"
                                { terminator_warning (TERM_IF); }
#line 10041 "parser.c"
    break;

  case 900: /* end_if: "END-IF"  */
#line 5017 "parser.y"
                                { terminator_clear (TERM_IF); }
#line 10047 "parser.c"
    break;

  case 901: /* $@63: %empty  */
#line 5026 "parser.y"
                                { BEGIN_STATEMENT ("INITIALIZE", 0); }
#line 10053 "parser.c"
    break;

  case 902: /* initialize_statement: INITIALIZE $@63 target_x_list initialize_filler initialize_value initialize_replacing initialize_default  */
#line 5028 "parser.y"
  {
	cb_emit_initialize (yyvsp[-4], yyvsp[-3], yyvsp[-2], yyvsp[-1], yyvsp[0]);
  }
#line 10061 "parser.c"
    break;

  case 903: /* initialize_filler: %empty  */
#line 5034 "parser.y"
                                { yyval = NULL; }
#line 10067 "parser.c"
    break;

  case 904: /* initialize_filler: _with FILLER  */
#line 5035 "parser.y"
                                { yyval = cb_true; }
#line 10073 "parser.c"
    break;

  case 905: /* initialize_value: %empty  */
#line 5039 "parser.y"
                                { yyval = NULL; }
#line 10079 "parser.c"
    break;

  case 906: /* initialize_value: ALL _to VALUE  */
#line 5040 "parser.y"
                                { yyval = cb_true; }
#line 10085 "parser.c"
    break;

  case 907: /* initialize_value: initialize_category _to VALUE  */
#line 5041 "parser.y"
                                { yyval = yyvsp[-2]; }
#line 10091 "parser.c"
    break;

  case 908: /* initialize_replacing: %empty  */
#line 5045 "parser.y"
                                { yyval = NULL; }
#line 10097 "parser.c"
    break;

  case 909: /* initialize_replacing: REPLACING initialize_replacing_list  */
#line 5047 "parser.y"
                                { yyval = yyvsp[0]; }
#line 10103 "parser.c"
    break;

  case 910: /* initialize_replacing_list: initialize_replacing_item  */
#line 5051 "parser.y"
                                { yyval = yyvsp[0]; }
#line 10109 "parser.c"
    break;

  case 911: /* initialize_replacing_list: initialize_replacing_list initialize_replacing_item  */
#line 5053 "parser.y"
                                { yyval = cb_list_append (yyvsp[-1], yyvsp[0]); }
#line 10115 "parser.c"
    break;

  case 912: /* initialize_replacing_item: initialize_category _data BY x  */
#line 5057 "parser.y"
                                 { yyval = cb_build_pair (yyvsp[-3], yyvsp[0]); }
#line 10121 "parser.c"
    break;

  case 913: /* initialize_category: ALPHABETIC  */
#line 5061 "parser.y"
                        { yyval = cb_int (CB_CATEGORY_ALPHABETIC); }
#line 10127 "parser.c"
    break;

  case 914: /* initialize_category: ALPHANUMERIC  */
#line 5062 "parser.y"
                        { yyval = cb_int (CB_CATEGORY_ALPHANUMERIC); }
#line 10133 "parser.c"
    break;

  case 915: /* initialize_category: NUMERIC  */
#line 5063 "parser.y"
                        { yyval = cb_int (CB_CATEGORY_NUMERIC); }
#line 10139 "parser.c"
    break;

  case 916: /* initialize_category: "ALPHANUMERIC-EDITED"  */
#line 5064 "parser.y"
                        { yyval = cb_int (CB_CATEGORY_ALPHANUMERIC_EDITED); }
#line 10145 "parser.c"
    break;

  case 917: /* initialize_category: "NUMERIC-EDITED"  */
#line 5065 "parser.y"
                        { yyval = cb_int (CB_CATEGORY_NUMERIC_EDITED); }
#line 10151 "parser.c"
    break;

  case 918: /* initialize_category: NATIONAL  */
#line 5066 "parser.y"
                        { yyval = cb_int (CB_CATEGORY_NATIONAL); }
#line 10157 "parser.c"
    break;

  case 919: /* initialize_category: "NATIONAL-EDITED"  */
#line 5067 "parser.y"
                        { yyval = cb_int (CB_CATEGORY_NATIONAL_EDITED); }
#line 10163 "parser.c"
    break;

  case 920: /* initialize_default: %empty  */
#line 5071 "parser.y"
                                { yyval = NULL; }
#line 10169 "parser.c"
    break;

  case 921: /* initialize_default: DEFAULT  */
#line 5072 "parser.y"
                                { yyval = cb_true; }
#line 10175 "parser.c"
    break;

  case 922: /* $@64: %empty  */
#line 5081 "parser.y"
                                { BEGIN_STATEMENT ("INITIATE", 0); }
#line 10181 "parser.c"
    break;

  case 923: /* initiate_statement: INITIATE $@64 identifier_list  */
#line 5083 "parser.y"
  {
	PENDING("INITIATE");
  }
#line 10189 "parser.c"
    break;

  case 924: /* $@65: %empty  */
#line 5094 "parser.y"
  {
	BEGIN_STATEMENT ("INSPECT", 0);
	sending_id = 0;
	inspect_keyword = 0;
  }
#line 10199 "parser.c"
    break;

  case 926: /* send_identifier: identifier  */
#line 5103 "parser.y"
                                { save_tree_1 = yyvsp[0]; sending_id = 0; }
#line 10205 "parser.c"
    break;

  case 927: /* send_identifier: literal  */
#line 5104 "parser.y"
                                { save_tree_1 = yyvsp[0]; sending_id = 1; }
#line 10211 "parser.c"
    break;

  case 928: /* send_identifier: function  */
#line 5105 "parser.y"
                                { save_tree_1 = yyvsp[0]; sending_id = 1; }
#line 10217 "parser.c"
    break;

  case 931: /* inspect_item: inspect_tallying  */
#line 5114 "parser.y"
                                { cb_emit_inspect (save_tree_1, yyvsp[0], cb_int0, 0); }
#line 10223 "parser.c"
    break;

  case 932: /* inspect_item: inspect_replacing  */
#line 5115 "parser.y"
                                { cb_emit_inspect (save_tree_1, yyvsp[0], cb_int1, 1); }
#line 10229 "parser.c"
    break;

  case 933: /* inspect_item: inspect_converting  */
#line 5116 "parser.y"
                                { cb_emit_inspect (save_tree_1, yyvsp[0], cb_int0, 2); }
#line 10235 "parser.c"
    break;

  case 934: /* $@66: %empty  */
#line 5122 "parser.y"
                                { cb_init_tarrying (); }
#line 10241 "parser.c"
    break;

  case 935: /* inspect_tallying: TALLYING $@66 tallying_list  */
#line 5123 "parser.y"
                                { yyval = yyvsp[0]; }
#line 10247 "parser.c"
    break;

  case 936: /* tallying_list: tallying_item  */
#line 5127 "parser.y"
                                { yyval = yyvsp[0]; }
#line 10253 "parser.c"
    break;

  case 937: /* tallying_list: tallying_list tallying_item  */
#line 5128 "parser.y"
                                { yyval = cb_list_append (yyvsp[-1], yyvsp[0]); }
#line 10259 "parser.c"
    break;

  case 938: /* tallying_item: simple_value FOR  */
#line 5132 "parser.y"
                                { yyval = cb_build_tarrying_data (yyvsp[-1]); }
#line 10265 "parser.c"
    break;

  case 939: /* tallying_item: CHARACTERS inspect_region  */
#line 5133 "parser.y"
                                { yyval = cb_build_tarrying_characters (yyvsp[0]); }
#line 10271 "parser.c"
    break;

  case 940: /* tallying_item: ALL  */
#line 5134 "parser.y"
                                { yyval = cb_build_tarrying_all (); }
#line 10277 "parser.c"
    break;

  case 941: /* tallying_item: LEADING  */
#line 5135 "parser.y"
                                { yyval = cb_build_tarrying_leading (); }
#line 10283 "parser.c"
    break;

  case 942: /* tallying_item: TRAILING  */
#line 5136 "parser.y"
                                { yyval = cb_build_tarrying_trailing (); }
#line 10289 "parser.c"
    break;

  case 943: /* tallying_item: simple_value inspect_region  */
#line 5137 "parser.y"
                                { yyval = cb_build_tarrying_value (yyvsp[-1], yyvsp[0]); }
#line 10295 "parser.c"
    break;

  case 944: /* inspect_replacing: REPLACING replacing_list  */
#line 5143 "parser.y"
                                { yyval = yyvsp[0]; inspect_keyword = 0; }
#line 10301 "parser.c"
    break;

  case 945: /* replacing_list: replacing_item  */
#line 5147 "parser.y"
                                { yyval = yyvsp[0]; }
#line 10307 "parser.c"
    break;

  case 946: /* replacing_list: replacing_list replacing_item  */
#line 5148 "parser.y"
                                { yyval = cb_list_append (yyvsp[-1], yyvsp[0]); }
#line 10313 "parser.c"
    break;

  case 947: /* replacing_item: CHARACTERS BY simple_value inspect_region  */
#line 5153 "parser.y"
  {
	yyval = cb_build_replacing_characters (yyvsp[-1], yyvsp[0], save_tree_1);
	inspect_keyword = 0;
  }
#line 10322 "parser.c"
    break;

  case 948: /* replacing_item: rep_keyword replacing_region  */
#line 5157 "parser.y"
                                        { yyval = yyvsp[0]; }
#line 10328 "parser.c"
    break;

  case 949: /* rep_keyword: %empty  */
#line 5161 "parser.y"
                                { /* Nothing */ }
#line 10334 "parser.c"
    break;

  case 950: /* rep_keyword: ALL  */
#line 5162 "parser.y"
                                { inspect_keyword = 1; }
#line 10340 "parser.c"
    break;

  case 951: /* rep_keyword: LEADING  */
#line 5163 "parser.y"
                                { inspect_keyword = 2; }
#line 10346 "parser.c"
    break;

  case 952: /* rep_keyword: FIRST  */
#line 5164 "parser.y"
                                { inspect_keyword = 3; }
#line 10352 "parser.c"
    break;

  case 953: /* rep_keyword: TRAILING  */
#line 5165 "parser.y"
                                { inspect_keyword = 4; }
#line 10358 "parser.c"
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
#line 10383 "parser.c"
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
#line 10395 "parser.c"
    break;

  case 956: /* inspect_region: %empty  */
#line 5208 "parser.y"
                                { yyval = cb_build_inspect_region_start (); }
#line 10401 "parser.c"
    break;

  case 957: /* inspect_region: inspect_region before_or_after _initial x  */
#line 5210 "parser.y"
                                { yyval = cb_build_inspect_region (yyvsp[-3], yyvsp[-2], yyvsp[0]); }
#line 10407 "parser.c"
    break;

  case 960: /* $@67: %empty  */
#line 5221 "parser.y"
                                { BEGIN_STATEMENT ("MERGE", 0); }
#line 10413 "parser.c"
    break;

  case 962: /* $@68: %empty  */
#line 5231 "parser.y"
                                { BEGIN_STATEMENT ("MOVE", 0); }
#line 10419 "parser.c"
    break;

  case 964: /* move_body: x TO target_x_list  */
#line 5237 "parser.y"
  {
	cb_emit_move (yyvsp[-2], yyvsp[0]);
  }
#line 10427 "parser.c"
    break;

  case 965: /* move_body: CORRESPONDING x TO target_x_list  */
#line 5241 "parser.y"
  {
	cb_emit_move_corresponding (yyvsp[-2], yyvsp[0]);
  }
#line 10435 "parser.c"
    break;

  case 966: /* $@69: %empty  */
#line 5252 "parser.y"
                                { BEGIN_STATEMENT ("MULTIPLY", TERM_MULTIPLY); }
#line 10441 "parser.c"
    break;

  case 968: /* multiply_body: x BY arithmetic_x_list on_size_error  */
#line 5259 "parser.y"
  {
	cb_emit_arithmetic (yyvsp[-1], '*', yyvsp[-3]);
  }
#line 10449 "parser.c"
    break;

  case 969: /* multiply_body: x BY x GIVING arithmetic_x_list on_size_error  */
#line 5263 "parser.y"
  {
	cb_emit_arithmetic (yyvsp[-1], 0, cb_build_binary_op (yyvsp[-5], '*', yyvsp[-3]));
  }
#line 10457 "parser.c"
    break;

  case 970: /* end_multiply: %empty  */
#line 5269 "parser.y"
                                { terminator_warning (TERM_MULTIPLY); }
#line 10463 "parser.c"
    break;

  case 971: /* end_multiply: "END-MULTIPLY"  */
#line 5270 "parser.y"
                                { terminator_clear (TERM_MULTIPLY); }
#line 10469 "parser.c"
    break;

  case 972: /* $@70: %empty  */
#line 5279 "parser.y"
                                { BEGIN_STATEMENT ("OPEN", 0); }
#line 10475 "parser.c"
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
#line 10489 "parser.c"
    break;

  case 976: /* open_mode: INPUT  */
#line 5298 "parser.y"
                                { yyval = cb_int_flag (COB_OPEN_INPUT, CB_INT_FLAG_OPEN); }
#line 10495 "parser.c"
    break;

  case 977: /* open_mode: OUTPUT  */
#line 5299 "parser.y"
                                { yyval = cb_int_flag (COB_OPEN_OUTPUT, CB_INT_FLAG_OPEN); }
#line 10501 "parser.c"
    break;

  case 978: /* open_mode: "I-O"  */
#line 5300 "parser.y"
                                { yyval = cb_int_flag (COB_OPEN_I_O, CB_INT_FLAG_OPEN); }
#line 10507 "parser.c"
    break;

  case 979: /* open_mode: EXTEND  */
#line 5301 "parser.y"
                                { yyval = cb_int_flag (COB_OPEN_EXTEND, CB_INT_FLAG_OPEN); }
#line 10513 "parser.c"
    break;

  case 980: /* open_sharing: %empty  */
#line 5305 "parser.y"
                                { yyval = NULL; }
#line 10519 "parser.c"
    break;

  case 981: /* open_sharing: SHARING _with sharing_option  */
#line 5306 "parser.y"
                                { yyval = yyvsp[0]; }
#line 10525 "parser.c"
    break;

  case 982: /* open_option: %empty  */
#line 5310 "parser.y"
                                { yyval = NULL; }
#line 10531 "parser.c"
    break;

  case 983: /* open_option: _with NO REWIND  */
#line 5311 "parser.y"
                                { yyval = NULL; }
#line 10537 "parser.c"
    break;

  case 984: /* open_option: _with LOCK  */
#line 5312 "parser.y"
                                { PENDING ("OPEN ... WITH LOCK"); }
#line 10543 "parser.c"
    break;

  case 985: /* $@71: %empty  */
#line 5324 "parser.y"
                                { BEGIN_STATEMENT ("PERFORM", TERM_PERFORM); }
#line 10549 "parser.c"
    break;

  case 987: /* perform_body: perform_procedure perform_option  */
#line 5330 "parser.y"
  {
	cb_emit_perform (yyvsp[0], yyvsp[-1]);
  }
#line 10557 "parser.c"
    break;

  case 988: /* $@72: %empty  */
#line 5334 "parser.y"
  {
	perform_stack = cb_cons (yyvsp[0], perform_stack);
	check_unreached = 0;
  }
#line 10566 "parser.c"
    break;

  case 989: /* perform_body: perform_option $@72 statement_list end_perform  */
#line 5339 "parser.y"
  {
	perform_stack = CB_CHAIN (perform_stack);
	cb_emit_perform (yyvsp[-3], yyvsp[-1]);
  }
#line 10575 "parser.c"
    break;

  case 990: /* perform_body: perform_option "END-PERFORM"  */
#line 5344 "parser.y"
  {
	cb_emit_perform (yyvsp[-1], NULL);
  }
#line 10583 "parser.c"
    break;

  case 991: /* end_perform: %empty  */
#line 5350 "parser.y"
                                { terminator_error (); }
#line 10589 "parser.c"
    break;

  case 992: /* end_perform: "END-PERFORM"  */
#line 5351 "parser.y"
                                { terminator_clear (TERM_PERFORM); }
#line 10595 "parser.c"
    break;

  case 993: /* perform_procedure: procedure_name  */
#line 5356 "parser.y"
  {
	CB_REFERENCE (yyvsp[0])->length = cb_true; /* return from $1 */
	yyval = cb_build_pair (yyvsp[0], yyvsp[0]);
  }
#line 10604 "parser.c"
    break;

  case 994: /* perform_procedure: procedure_name THRU procedure_name  */
#line 5361 "parser.y"
  {
	CB_REFERENCE (yyvsp[0])->length = cb_true; /* return from $3 */
	yyval = cb_build_pair (yyvsp[-2], yyvsp[0]);
  }
#line 10613 "parser.c"
    break;

  case 995: /* perform_option: %empty  */
#line 5369 "parser.y"
  {
	yyval = cb_build_perform_once (NULL);
  }
#line 10621 "parser.c"
    break;

  case 996: /* perform_option: FOREVER  */
#line 5373 "parser.y"
  {
	yyval = cb_build_perform_forever (NULL);
  }
#line 10629 "parser.c"
    break;

  case 997: /* perform_option: id_or_lit_or_func TIMES  */
#line 5377 "parser.y"
  {
	yyval = cb_build_perform_times (yyvsp[-1]);
	current_program->loop_counter++;
  }
#line 10638 "parser.c"
    break;

  case 998: /* perform_option: perform_test UNTIL condition  */
#line 5382 "parser.y"
  {
	cb_tree varying;

	varying = cb_list_init (cb_build_perform_varying (NULL, NULL, NULL, yyvsp[0]));
	yyval = cb_build_perform_until (yyvsp[-2], varying);
  }
#line 10649 "parser.c"
    break;

  case 999: /* perform_option: perform_test VARYING perform_varying_list  */
#line 5389 "parser.y"
  {
	yyval = cb_build_perform_until (yyvsp[-2], yyvsp[0]);
  }
#line 10657 "parser.c"
    break;

  case 1000: /* perform_test: %empty  */
#line 5395 "parser.y"
                                { yyval = CB_BEFORE; }
#line 10663 "parser.c"
    break;

  case 1001: /* perform_test: _with TEST before_or_after  */
#line 5396 "parser.y"
                                { yyval = yyvsp[0]; }
#line 10669 "parser.c"
    break;

  case 1002: /* perform_varying_list: perform_varying  */
#line 5400 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 10675 "parser.c"
    break;

  case 1003: /* perform_varying_list: perform_varying_list AFTER perform_varying  */
#line 5402 "parser.y"
                                { yyval = cb_list_add (yyvsp[-2], yyvsp[0]); }
#line 10681 "parser.c"
    break;

  case 1004: /* perform_varying: identifier FROM x BY x UNTIL condition  */
#line 5407 "parser.y"
  {
	yyval = cb_build_perform_varying (yyvsp[-6], yyvsp[-4], yyvsp[-2], yyvsp[0]);
  }
#line 10689 "parser.c"
    break;

  case 1005: /* $@73: %empty  */
#line 5418 "parser.y"
                                { BEGIN_STATEMENT ("READ", TERM_READ); }
#line 10695 "parser.c"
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
#line 10721 "parser.c"
    break;

  case 1007: /* read_into: %empty  */
#line 5445 "parser.y"
                                { yyval = NULL; }
#line 10727 "parser.c"
    break;

  case 1008: /* read_into: INTO identifier  */
#line 5446 "parser.y"
                                { yyval = yyvsp[0]; }
#line 10733 "parser.c"
    break;

  case 1009: /* with_lock: %empty  */
#line 5450 "parser.y"
                                { yyval = NULL; }
#line 10739 "parser.c"
    break;

  case 1010: /* with_lock: IGNORING LOCK  */
#line 5452 "parser.y"
  {
	yyval = cb_int3;
  }
#line 10747 "parser.c"
    break;

  case 1011: /* with_lock: _with LOCK  */
#line 5456 "parser.y"
  {
	yyval = cb_int1;
  }
#line 10755 "parser.c"
    break;

  case 1012: /* with_lock: _with NO LOCK  */
#line 5460 "parser.y"
  {
	yyval = cb_int2;
  }
#line 10763 "parser.c"
    break;

  case 1013: /* with_lock: _with IGNORE LOCK  */
#line 5464 "parser.y"
  {
	yyval = cb_int3;
  }
#line 10771 "parser.c"
    break;

  case 1014: /* with_lock: _with WAIT  */
#line 5468 "parser.y"
  {
	yyval = cb_int4;
  }
#line 10779 "parser.c"
    break;

  case 1015: /* read_key: %empty  */
#line 5474 "parser.y"
                                { yyval = NULL; }
#line 10785 "parser.c"
    break;

  case 1016: /* read_key: KEY _is identifier_list  */
#line 5476 "parser.y"
  {
	yyval = yyvsp[0];
  }
#line 10793 "parser.c"
    break;

  case 1020: /* end_read: %empty  */
#line 5487 "parser.y"
                                { terminator_warning (TERM_READ); }
#line 10799 "parser.c"
    break;

  case 1021: /* end_read: "END-READ"  */
#line 5488 "parser.y"
                                { terminator_clear (TERM_READ); }
#line 10805 "parser.c"
    break;

  case 1022: /* $@74: %empty  */
#line 5497 "parser.y"
                                { BEGIN_STATEMENT ("RELEASE", 0); }
#line 10811 "parser.c"
    break;

  case 1023: /* release_statement: RELEASE $@74 record_name write_from  */
#line 5499 "parser.y"
  {
	if (yyvsp[-1] != cb_error_node) {
		cb_emit_release (yyvsp[-1], yyvsp[0]);
	}
  }
#line 10821 "parser.c"
    break;

  case 1024: /* $@75: %empty  */
#line 5512 "parser.y"
                                { BEGIN_STATEMENT ("RETURN", TERM_RETURN); }
#line 10827 "parser.c"
    break;

  case 1025: /* return_statement: RETURN $@75 file_name _record read_into at_end end_return  */
#line 5515 "parser.y"
  {
	if (yyvsp[-4] != cb_error_node) {
		cb_emit_return (yyvsp[-4], yyvsp[-2]);
	}
  }
#line 10837 "parser.c"
    break;

  case 1026: /* end_return: %empty  */
#line 5523 "parser.y"
                                { terminator_warning (TERM_RETURN); }
#line 10843 "parser.c"
    break;

  case 1027: /* end_return: "END-RETURN"  */
#line 5524 "parser.y"
                                { terminator_clear (TERM_RETURN); }
#line 10849 "parser.c"
    break;

  case 1028: /* $@76: %empty  */
#line 5533 "parser.y"
                                { BEGIN_STATEMENT ("REWRITE", TERM_REWRITE); }
#line 10855 "parser.c"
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
#line 10871 "parser.c"
    break;

  case 1030: /* write_lock: %empty  */
#line 5550 "parser.y"
                                { yyval = NULL; }
#line 10877 "parser.c"
    break;

  case 1031: /* write_lock: _with LOCK  */
#line 5552 "parser.y"
  {
	yyval = cb_int1;
  }
#line 10885 "parser.c"
    break;

  case 1032: /* write_lock: _with NO LOCK  */
#line 5556 "parser.y"
  {
	yyval = cb_int2;
  }
#line 10893 "parser.c"
    break;

  case 1033: /* end_rewrite: %empty  */
#line 5562 "parser.y"
                                { terminator_warning (TERM_REWRITE); }
#line 10899 "parser.c"
    break;

  case 1034: /* end_rewrite: "END-REWRITE"  */
#line 5563 "parser.y"
                                { terminator_clear (TERM_REWRITE); }
#line 10905 "parser.c"
    break;

  case 1035: /* rollback_statement: ROLLBACK  */
#line 5573 "parser.y"
  {
	BEGIN_STATEMENT ("ROLLBACK", 0);
	cb_emit_rollback ();
  }
#line 10914 "parser.c"
    break;

  case 1036: /* $@77: %empty  */
#line 5585 "parser.y"
                                { BEGIN_STATEMENT ("SEARCH", TERM_SEARCH); }
#line 10920 "parser.c"
    break;

  case 1038: /* search_body: table_name search_varying search_at_end search_whens  */
#line 5592 "parser.y"
  {
	cb_emit_search (yyvsp[-3], yyvsp[-2], yyvsp[-1], yyvsp[0]);
  }
#line 10928 "parser.c"
    break;

  case 1039: /* $@78: %empty  */
#line 5596 "parser.y"
  {
	check_unreached = 0;
  }
#line 10936 "parser.c"
    break;

  case 1040: /* search_body: ALL table_name search_at_end WHEN expr $@78 statement_list  */
#line 5600 "parser.y"
  {
	cb_emit_search_all (yyvsp[-5], yyvsp[-4], yyvsp[-2], yyvsp[0]);
  }
#line 10944 "parser.c"
    break;

  case 1041: /* search_varying: %empty  */
#line 5606 "parser.y"
                                { yyval = NULL; }
#line 10950 "parser.c"
    break;

  case 1042: /* search_varying: VARYING identifier  */
#line 5607 "parser.y"
                                { yyval = yyvsp[0]; }
#line 10956 "parser.c"
    break;

  case 1043: /* search_at_end: %empty  */
#line 5611 "parser.y"
                                { yyval = NULL; }
#line 10962 "parser.c"
    break;

  case 1044: /* $@79: %empty  */
#line 5613 "parser.y"
  {
	check_unreached = 0;
  }
#line 10970 "parser.c"
    break;

  case 1045: /* search_at_end: _at END $@79 statement_list  */
#line 5617 "parser.y"
  {
	yyval = yyvsp[0];
  }
#line 10978 "parser.c"
    break;

  case 1046: /* search_whens: search_when  */
#line 5623 "parser.y"
                                { yyval = yyvsp[0]; }
#line 10984 "parser.c"
    break;

  case 1047: /* search_whens: search_when search_whens  */
#line 5624 "parser.y"
                                { yyval = yyvsp[-1]; CB_IF (yyvsp[-1])->stmt2 = yyvsp[0]; }
#line 10990 "parser.c"
    break;

  case 1048: /* $@80: %empty  */
#line 5629 "parser.y"
  {
	check_unreached = 0;
  }
#line 10998 "parser.c"
    break;

  case 1049: /* search_when: WHEN condition $@80 statement_list  */
#line 5633 "parser.y"
  {
	yyval = cb_build_if (yyvsp[-2], yyvsp[0], NULL);
  }
#line 11006 "parser.c"
    break;

  case 1050: /* end_search: %empty  */
#line 5639 "parser.y"
                                { terminator_warning (TERM_SEARCH); }
#line 11012 "parser.c"
    break;

  case 1051: /* end_search: "END-SEARCH"  */
#line 5640 "parser.y"
                                { terminator_clear (TERM_SEARCH); }
#line 11018 "parser.c"
    break;

  case 1052: /* $@81: %empty  */
#line 5649 "parser.y"
                                { BEGIN_STATEMENT ("SET", 0); }
#line 11024 "parser.c"
    break;

  case 1059: /* set_environment: ENVIRONMENT simple_value TO simple_value  */
#line 5665 "parser.y"
  {
	cb_emit_setenv (yyvsp[-2], yyvsp[0]);
  }
#line 11032 "parser.c"
    break;

  case 1060: /* set_to: target_x_list TO ENTRY alnum_or_id  */
#line 5674 "parser.y"
  {
	cb_emit_set_to (yyvsp[-3], cb_build_ppointer (yyvsp[0]));
  }
#line 11040 "parser.c"
    break;

  case 1061: /* set_to: target_x_list TO x  */
#line 5678 "parser.y"
  {
	cb_emit_set_to (yyvsp[-2], yyvsp[0]);
  }
#line 11048 "parser.c"
    break;

  case 1062: /* set_up_down: target_x_list up_or_down BY x  */
#line 5687 "parser.y"
  {
	cb_emit_set_up_down (yyvsp[-3], yyvsp[-2], yyvsp[0]);
  }
#line 11056 "parser.c"
    break;

  case 1063: /* up_or_down: UP  */
#line 5693 "parser.y"
                                { yyval = cb_int0; }
#line 11062 "parser.c"
    break;

  case 1064: /* up_or_down: DOWN  */
#line 5694 "parser.y"
                                { yyval = cb_int1; }
#line 11068 "parser.c"
    break;

  case 1067: /* set_to_on_off: mnemonic_name_list TO on_or_off  */
#line 5706 "parser.y"
  {
	cb_emit_set_on_off (yyvsp[-2], yyvsp[0]);
  }
#line 11076 "parser.c"
    break;

  case 1070: /* set_to_true_false: target_x_list TO "TRUE"  */
#line 5720 "parser.y"
  {
	cb_emit_set_true (yyvsp[-2]);
  }
#line 11084 "parser.c"
    break;

  case 1071: /* set_to_true_false: target_x_list TO "FALSE"  */
#line 5724 "parser.y"
  {
	cb_emit_set_false (yyvsp[-2]);
  }
#line 11092 "parser.c"
    break;

  case 1072: /* $@82: %empty  */
#line 5735 "parser.y"
                                { BEGIN_STATEMENT ("SORT", 0); }
#line 11098 "parser.c"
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
#line 11111 "parser.c"
    break;

  case 1075: /* sort_body: qualified_word sort_key_list sort_duplicates sort_collating $@83 sort_input sort_output  */
#line 5750 "parser.y"
  {
	cb_emit_sort_finish (yyvsp[-6]);
  }
#line 11119 "parser.c"
    break;

  case 1076: /* sort_key_list: %empty  */
#line 5757 "parser.y"
  {
	yyval = NULL;
  }
#line 11127 "parser.c"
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
#line 11148 "parser.c"
    break;

  case 1078: /* opt_key_list: %empty  */
#line 5781 "parser.y"
                                { yyval = NULL; }
#line 11154 "parser.c"
    break;

  case 1079: /* opt_key_list: opt_key_list qualified_word  */
#line 5782 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 11160 "parser.c"
    break;

  case 1081: /* sort_duplicates: with_dups _in_order  */
#line 5786 "parser.y"
                                { /* nothing */ }
#line 11166 "parser.c"
    break;

  case 1082: /* sort_collating: %empty  */
#line 5790 "parser.y"
                                        { yyval = cb_null; }
#line 11172 "parser.c"
    break;

  case 1083: /* sort_collating: coll_sequence _is reference  */
#line 5791 "parser.y"
                                        { yyval = cb_ref (yyvsp[0]); }
#line 11178 "parser.c"
    break;

  case 1084: /* sort_input: %empty  */
#line 5796 "parser.y"
  {
	if (CB_FILE_P (cb_ref (save_tree_1))) {
		cb_error_id (CB_DIAG_INVALID_SORT, _("File sort requires USING or INPUT PROCEDURE"));
	}
  }
#line 11188 "parser.c"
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
#line 11200 "parser.c"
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
#line 11212 "parser.c"
    break;

  case 1087: /* sort_output: %empty  */
#line 5821 "parser.y"
  {
	if (CB_FILE_P (cb_ref (save_tree_1))) {
		cb_error_id (CB_DIAG_INVALID_SORT, _("File sort requires GIVING or OUTPUT PROCEDURE"));
	}
  }
#line 11222 "parser.c"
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
#line 11234 "parser.c"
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
#line 11246 "parser.c"
    break;

  case 1090: /* $@84: %empty  */
#line 5850 "parser.y"
                                { BEGIN_STATEMENT ("START", TERM_START); }
#line 11252 "parser.c"
    break;

  case 1091: /* @85: %empty  */
#line 5851 "parser.y"
                                { yyval = cb_int_flag (COB_EQ, CB_INT_FLAG_START); }
#line 11258 "parser.c"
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
#line 11277 "parser.c"
    break;

  case 1093: /* start_key: %empty  */
#line 5871 "parser.y"
                                { yyval = NULL; }
#line 11283 "parser.c"
    break;

  case 1094: /* start_key: KEY _is start_op identifier_list  */
#line 5873 "parser.y"
  {
	yyvsp[-4] = yyvsp[-1];
	yyval = yyvsp[0];
  }
#line 11292 "parser.c"
    break;

  case 1095: /* start_op: flag_not eq  */
#line 5880 "parser.y"
                        { yyval = cb_int_flag ((yyvsp[-1] == cb_int1) ? COB_NE : COB_EQ, CB_INT_FLAG_START); }
#line 11298 "parser.c"
    break;

  case 1096: /* start_op: flag_not gt  */
#line 5881 "parser.y"
                        { yyval = cb_int_flag ((yyvsp[-1] == cb_int1) ? COB_LE : COB_GT, CB_INT_FLAG_START); }
#line 11304 "parser.c"
    break;

  case 1097: /* start_op: flag_not lt  */
#line 5882 "parser.y"
                        { yyval = cb_int_flag ((yyvsp[-1] == cb_int1) ? COB_GE : COB_LT, CB_INT_FLAG_START); }
#line 11310 "parser.c"
    break;

  case 1098: /* start_op: flag_not ge  */
#line 5883 "parser.y"
                        { yyval = cb_int_flag ((yyvsp[-1] == cb_int1) ? COB_LT : COB_GE, CB_INT_FLAG_START); }
#line 11316 "parser.c"
    break;

  case 1099: /* start_op: flag_not le  */
#line 5884 "parser.y"
                        { yyval = cb_int_flag ((yyvsp[-1] == cb_int1) ? COB_GT : COB_LE, CB_INT_FLAG_START); }
#line 11322 "parser.c"
    break;

  case 1100: /* end_start: %empty  */
#line 5888 "parser.y"
                                { terminator_warning (TERM_START); }
#line 11328 "parser.c"
    break;

  case 1101: /* end_start: "END-START"  */
#line 5889 "parser.y"
                                { terminator_clear (TERM_START); }
#line 11334 "parser.c"
    break;

  case 1102: /* $@86: %empty  */
#line 5898 "parser.y"
                                { BEGIN_STATEMENT ("STOP", 0); }
#line 11340 "parser.c"
    break;

  case 1103: /* stop_statement: STOP RUN $@86 stop_returning  */
#line 5900 "parser.y"
  {
	cb_emit_stop_run (yyvsp[0]);
  }
#line 11348 "parser.c"
    break;

  case 1104: /* $@87: %empty  */
#line 5903 "parser.y"
                                { BEGIN_STATEMENT ("STOP", 0); }
#line 11354 "parser.c"
    break;

  case 1105: /* stop_statement: STOP stop_literal $@87  */
#line 5904 "parser.y"
  {
	if (cb_verify (cb_stop_literal_statement, "STOP literal")) {
		cb_emit_stop_literal (yyvsp[-1]);
	}
  }
#line 11364 "parser.c"
    break;

  case 1106: /* stop_returning: %empty  */
#line 5912 "parser.y"
                        { yyval = current_program->cb_return_code; }
#line 11370 "parser.c"
    break;

  case 1107: /* stop_returning: RETURNING x  */
#line 5913 "parser.y"
                        { yyval = yyvsp[0]; }
#line 11376 "parser.c"
    break;

  case 1108: /* stop_returning: GIVING x  */
#line 5914 "parser.y"
                        { yyval = yyvsp[0]; }
#line 11382 "parser.c"
    break;

  case 1109: /* stop_literal: "Literal"  */
#line 5918 "parser.y"
                        { yyval = yyvsp[0]; }
#line 11388 "parser.c"
    break;

  case 1110: /* stop_literal: SPACE  */
#line 5919 "parser.y"
                        { yyval = cb_space; }
#line 11394 "parser.c"
    break;

  case 1111: /* stop_literal: ZERO  */
#line 5920 "parser.y"
                        { yyval = cb_zero; }
#line 11400 "parser.c"
    break;

  case 1112: /* stop_literal: QUOTE  */
#line 5921 "parser.y"
                        { yyval = cb_quote; }
#line 11406 "parser.c"
    break;

  case 1113: /* stop_literal: "HIGH-VALUE"  */
#line 5922 "parser.y"
                        { yyval = cb_high; }
#line 11412 "parser.c"
    break;

  case 1114: /* stop_literal: "LOW-VALUE"  */
#line 5923 "parser.y"
                        { yyval = cb_low; }
#line 11418 "parser.c"
    break;

  case 1115: /* $@88: %empty  */
#line 5932 "parser.y"
                                { BEGIN_STATEMENT ("STRING", TERM_STRING); }
#line 11424 "parser.c"
    break;

  case 1116: /* string_statement: STRING $@88 string_item_list INTO identifier opt_with_pointer on_overflow end_string  */
#line 5935 "parser.y"
  {
	cb_emit_string (yyvsp[-5], yyvsp[-3], yyvsp[-2]);
  }
#line 11432 "parser.c"
    break;

  case 1117: /* string_item_list: string_item  */
#line 5941 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 11438 "parser.c"
    break;

  case 1118: /* string_item_list: string_item_list string_item  */
#line 5942 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 11444 "parser.c"
    break;

  case 1119: /* string_item: x  */
#line 5946 "parser.y"
                                { yyval = yyvsp[0]; }
#line 11450 "parser.c"
    break;

  case 1120: /* string_item: DELIMITED _by SIZE  */
#line 5947 "parser.y"
                                { yyval = cb_build_pair (cb_int0, NULL); }
#line 11456 "parser.c"
    break;

  case 1121: /* string_item: DELIMITED _by x  */
#line 5948 "parser.y"
                                { yyval = cb_build_pair (yyvsp[0], NULL); }
#line 11462 "parser.c"
    break;

  case 1122: /* opt_with_pointer: %empty  */
#line 5952 "parser.y"
                                { yyval = cb_int0; }
#line 11468 "parser.c"
    break;

  case 1123: /* opt_with_pointer: _with POINTER identifier  */
#line 5953 "parser.y"
                                { yyval = yyvsp[0]; }
#line 11474 "parser.c"
    break;

  case 1124: /* end_string: %empty  */
#line 5957 "parser.y"
                                { terminator_warning (TERM_STRING); }
#line 11480 "parser.c"
    break;

  case 1125: /* end_string: "END-STRING"  */
#line 5958 "parser.y"
                                { terminator_clear (TERM_STRING); }
#line 11486 "parser.c"
    break;

  case 1126: /* $@89: %empty  */
#line 5967 "parser.y"
                                { BEGIN_STATEMENT ("SUBTRACT", TERM_SUBTRACT); }
#line 11492 "parser.c"
    break;

  case 1128: /* subtract_body: x_list FROM arithmetic_x_list on_size_error  */
#line 5974 "parser.y"
  {
	cb_emit_arithmetic (yyvsp[-1], '-', cb_build_binary_list (yyvsp[-3], '+'));
  }
#line 11500 "parser.c"
    break;

  case 1129: /* subtract_body: x_list FROM x GIVING arithmetic_x_list on_size_error  */
#line 5978 "parser.y"
  {
	cb_emit_arithmetic (yyvsp[-1], 0, cb_build_binary_list (cb_cons (yyvsp[-3], yyvsp[-5]), '-'));
  }
#line 11508 "parser.c"
    break;

  case 1130: /* subtract_body: CORRESPONDING identifier FROM identifier flag_rounded on_size_error  */
#line 5982 "parser.y"
  {
	cb_emit_corresponding (cb_build_sub, yyvsp[-2], yyvsp[-4], yyvsp[-1]);
  }
#line 11516 "parser.c"
    break;

  case 1131: /* end_subtract: %empty  */
#line 5988 "parser.y"
                                { terminator_warning (TERM_SUBTRACT); }
#line 11522 "parser.c"
    break;

  case 1132: /* end_subtract: "END-SUBTRACT"  */
#line 5989 "parser.y"
                                { terminator_clear (TERM_SUBTRACT); }
#line 11528 "parser.c"
    break;

  case 1133: /* suppress_statement: SUPPRESS _printing  */
#line 5999 "parser.y"
  {
	BEGIN_STATEMENT ("SUPPRESS", 0);
	PENDING("SUPPRESS");
  }
#line 11537 "parser.c"
    break;

  case 1136: /* $@90: %empty  */
#line 6014 "parser.y"
                                { BEGIN_STATEMENT ("TERMINATE", 0); }
#line 11543 "parser.c"
    break;

  case 1137: /* terminate_statement: TERMINATE $@90 identifier_list  */
#line 6016 "parser.y"
  {
	PENDING("TERMINATE");
  }
#line 11551 "parser.c"
    break;

  case 1138: /* $@91: %empty  */
#line 6027 "parser.y"
                                { BEGIN_STATEMENT ("TRANSFORM", 0); }
#line 11557 "parser.c"
    break;

  case 1139: /* transform_statement: TRANSFORM $@91 identifier FROM simple_value TO simple_all_value  */
#line 6029 "parser.y"
  {
	cb_tree		x;

	x = cb_build_converting (yyvsp[-2], yyvsp[0], cb_build_inspect_region_start ());
	cb_emit_inspect (yyvsp[-4], x, cb_int0, 2);
  }
#line 11568 "parser.c"
    break;

  case 1140: /* $@92: %empty  */
#line 6043 "parser.y"
                                { BEGIN_STATEMENT ("UNLOCK", 0); }
#line 11574 "parser.c"
    break;

  case 1141: /* unlock_statement: UNLOCK $@92 file_name opt_record  */
#line 6045 "parser.y"
  {
	if (yyvsp[-1] != cb_error_node) {
		cb_emit_unlock (yyvsp[-1]);
	}
  }
#line 11584 "parser.c"
    break;

  case 1145: /* $@93: %empty  */
#line 6064 "parser.y"
                                { BEGIN_STATEMENT ("UNSTRING", TERM_UNSTRING); }
#line 11590 "parser.c"
    break;

  case 1146: /* unstring_statement: UNSTRING $@93 identifier unstring_delimited unstring_into opt_with_pointer unstring_tallying on_overflow end_unstring  */
#line 6068 "parser.y"
  {
	cb_emit_unstring (yyvsp[-6], yyvsp[-5], yyvsp[-4], yyvsp[-3], yyvsp[-2]);
  }
#line 11598 "parser.c"
    break;

  case 1147: /* unstring_delimited: %empty  */
#line 6074 "parser.y"
                                { yyval = NULL; }
#line 11604 "parser.c"
    break;

  case 1148: /* unstring_delimited: DELIMITED _by unstring_delimited_list  */
#line 6076 "parser.y"
                                { yyval = yyvsp[0]; }
#line 11610 "parser.c"
    break;

  case 1149: /* unstring_delimited_list: unstring_delimited_item  */
#line 6080 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 11616 "parser.c"
    break;

  case 1150: /* unstring_delimited_list: unstring_delimited_list OR unstring_delimited_item  */
#line 6082 "parser.y"
                                { yyval = cb_list_add (yyvsp[-2], yyvsp[0]); }
#line 11622 "parser.c"
    break;

  case 1151: /* unstring_delimited_item: flag_all simple_value  */
#line 6087 "parser.y"
  {
	yyval = cb_build_unstring_delimited (yyvsp[-1], yyvsp[0]);
  }
#line 11630 "parser.c"
    break;

  case 1152: /* unstring_into: INTO unstring_into_item  */
#line 6093 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 11636 "parser.c"
    break;

  case 1153: /* unstring_into: unstring_into unstring_into_item  */
#line 6095 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 11642 "parser.c"
    break;

  case 1154: /* unstring_into_item: identifier unstring_into_delimiter unstring_into_count  */
#line 6100 "parser.y"
  {
	yyval = cb_build_unstring_into (yyvsp[-2], yyvsp[-1], yyvsp[0]);
  }
#line 11650 "parser.c"
    break;

  case 1155: /* unstring_into_delimiter: %empty  */
#line 6106 "parser.y"
                                { yyval = NULL; }
#line 11656 "parser.c"
    break;

  case 1156: /* unstring_into_delimiter: DELIMITER _in identifier  */
#line 6107 "parser.y"
                                { yyval = yyvsp[0]; }
#line 11662 "parser.c"
    break;

  case 1157: /* unstring_into_count: %empty  */
#line 6111 "parser.y"
                                { yyval = NULL; }
#line 11668 "parser.c"
    break;

  case 1158: /* unstring_into_count: COUNT _in identifier  */
#line 6112 "parser.y"
                                { yyval = yyvsp[0]; }
#line 11674 "parser.c"
    break;

  case 1159: /* unstring_tallying: %empty  */
#line 6116 "parser.y"
                                { yyval = NULL; }
#line 11680 "parser.c"
    break;

  case 1160: /* unstring_tallying: TALLYING _in identifier  */
#line 6117 "parser.y"
                                { yyval = yyvsp[0]; }
#line 11686 "parser.c"
    break;

  case 1161: /* end_unstring: %empty  */
#line 6121 "parser.y"
                                { terminator_warning (TERM_UNSTRING); }
#line 11692 "parser.c"
    break;

  case 1162: /* end_unstring: "END-UNSTRING"  */
#line 6122 "parser.y"
                                { terminator_clear (TERM_UNSTRING); }
#line 11698 "parser.c"
    break;

  case 1166: /* use_exception: USE use_global _after _standard exception_or_error _procedure _on use_exception_target  */
#line 6140 "parser.y"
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
#line 11720 "parser.c"
    break;

  case 1167: /* use_global: %empty  */
#line 6161 "parser.y"
  {
	use_global_ind = 0;
  }
#line 11728 "parser.c"
    break;

  case 1168: /* use_global: GLOBAL  */
#line 6165 "parser.y"
  {
	use_global_ind = 1;
	current_program->flag_global_use = 1;
  }
#line 11737 "parser.c"
    break;

  case 1169: /* use_exception_target: file_name_list  */
#line 6173 "parser.y"
  {
	cb_tree		l;

	for (l = yyvsp[0]; l; l = CB_CHAIN (l)) {
		if (CB_VALUE (l) != cb_error_node) {
			setup_use_file (CB_FILE (cb_ref (CB_VALUE (l))));
		}
	}
  }
#line 11751 "parser.c"
    break;

  case 1170: /* use_exception_target: INPUT  */
#line 6183 "parser.y"
  {
	current_program->global_handler[COB_OPEN_INPUT].handler_label = current_section;
	current_program->global_handler[COB_OPEN_INPUT].handler_prog = current_program;
  }
#line 11760 "parser.c"
    break;

  case 1171: /* use_exception_target: OUTPUT  */
#line 6188 "parser.y"
  {
	current_program->global_handler[COB_OPEN_OUTPUT].handler_label = current_section;
	current_program->global_handler[COB_OPEN_OUTPUT].handler_prog = current_program;
  }
#line 11769 "parser.c"
    break;

  case 1172: /* use_exception_target: "I-O"  */
#line 6193 "parser.y"
  {
	current_program->global_handler[COB_OPEN_I_O].handler_label = current_section;
	current_program->global_handler[COB_OPEN_I_O].handler_prog = current_program;
  }
#line 11778 "parser.c"
    break;

  case 1173: /* use_exception_target: EXTEND  */
#line 6198 "parser.y"
  {
	current_program->global_handler[COB_OPEN_EXTEND].handler_label = current_section;
	current_program->global_handler[COB_OPEN_EXTEND].handler_prog = current_program;
  }
#line 11787 "parser.c"
    break;

  case 1186: /* use_debugging: USE _for DEBUGGING _on use_debugging_target  */
#line 6230 "parser.y"
  {
	PENDING ("USE FOR DEBUGGING");
  }
#line 11795 "parser.c"
    break;

  case 1189: /* use_reporting: USE use_global BEFORE REPORTING identifier  */
#line 6242 "parser.y"
  {
	PENDING ("USE BEFORE REPORTING");
  }
#line 11803 "parser.c"
    break;

  case 1190: /* $@94: %empty  */
#line 6253 "parser.y"
                                { BEGIN_STATEMENT ("WRITE", TERM_WRITE); }
#line 11809 "parser.c"
    break;

  case 1191: /* write_statement: WRITE $@94 record_name write_from write_lock write_option write_handler end_write  */
#line 6256 "parser.y"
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
#line 11825 "parser.c"
    break;

  case 1192: /* write_from: %empty  */
#line 6270 "parser.y"
                                { yyval = NULL; }
#line 11831 "parser.c"
    break;

  case 1193: /* write_from: FROM id_or_lit  */
#line 6271 "parser.y"
                                { yyval = yyvsp[0]; }
#line 11837 "parser.c"
    break;

  case 1194: /* write_option: %empty  */
#line 6276 "parser.y"
  {
	yyval = cb_int0;
  }
#line 11845 "parser.c"
    break;

  case 1195: /* write_option: before_or_after _advancing num_id_or_lit _line_or_lines  */
#line 6280 "parser.y"
  {
	yyval = cb_build_write_advancing_lines (yyvsp[-3], yyvsp[-1]);
  }
#line 11853 "parser.c"
    break;

  case 1196: /* write_option: before_or_after _advancing mnemonic_name  */
#line 6284 "parser.y"
  {
	yyval = cb_build_write_advancing_mnemonic (yyvsp[-2], yyvsp[0]);
  }
#line 11861 "parser.c"
    break;

  case 1197: /* write_option: before_or_after _advancing PAGE  */
#line 6288 "parser.y"
  {
	yyval = cb_build_write_advancing_page (yyvsp[-2]);
  }
#line 11869 "parser.c"
    break;

  case 1198: /* before_or_after: BEFORE  */
#line 6294 "parser.y"
                                { yyval = CB_BEFORE; }
#line 11875 "parser.c"
    break;

  case 1199: /* before_or_after: AFTER  */
#line 6295 "parser.y"
                                { yyval = CB_AFTER; }
#line 11881 "parser.c"
    break;

  case 1203: /* end_write: %empty  */
#line 6304 "parser.y"
                                { terminator_warning (TERM_WRITE); }
#line 11887 "parser.c"
    break;

  case 1204: /* end_write: "END-WRITE"  */
#line 6305 "parser.y"
                                { terminator_clear (TERM_WRITE); }
#line 11893 "parser.c"
    break;

  case 1205: /* on_accp_exception: opt_on_exception opt_not_on_exception  */
#line 6320 "parser.y"
  {
	current_statement->handler_id = COB_EC_IMP_ACCEPT;
  }
#line 11901 "parser.c"
    break;

  case 1206: /* on_disp_exception: opt_on_exception opt_not_on_exception  */
#line 6328 "parser.y"
  {
	current_statement->handler_id = COB_EC_IMP_DISPLAY;
  }
#line 11909 "parser.c"
    break;

  case 1208: /* $@95: %empty  */
#line 6335 "parser.y"
  {
	check_unreached = 0;
  }
#line 11917 "parser.c"
    break;

  case 1209: /* opt_on_exception: EXCEPTION $@95 statement_list  */
#line 6339 "parser.y"
  {
	current_statement->handler1 = yyvsp[0];
  }
#line 11925 "parser.c"
    break;

  case 1211: /* $@96: %empty  */
#line 6346 "parser.y"
  {
	check_unreached = 0;
  }
#line 11933 "parser.c"
    break;

  case 1212: /* opt_not_on_exception: "NOT EXCEPTION" $@96 statement_list  */
#line 6350 "parser.y"
  {
	current_statement->handler2 = yyvsp[0];
  }
#line 11941 "parser.c"
    break;

  case 1215: /* $@97: %empty  */
#line 6366 "parser.y"
  {
	check_unreached = 0;
	current_statement->handler_id = COB_EC_SIZE;
  }
#line 11950 "parser.c"
    break;

  case 1216: /* opt_on_size_error: "SIZE ERROR" $@97 statement_list  */
#line 6371 "parser.y"
  {
	current_statement->handler1 = yyvsp[0];
  }
#line 11958 "parser.c"
    break;

  case 1218: /* $@98: %empty  */
#line 6378 "parser.y"
  {
	check_unreached = 0;
	current_statement->handler_id = COB_EC_SIZE;
  }
#line 11967 "parser.c"
    break;

  case 1219: /* opt_not_on_size_error: "NOT SIZE ERROR" $@98 statement_list  */
#line 6383 "parser.y"
  {
	current_statement->handler2 = yyvsp[0];
  }
#line 11975 "parser.c"
    break;

  case 1220: /* on_overflow: opt_on_overflow opt_not_on_overflow  */
#line 6395 "parser.y"
  {
	current_statement->handler_id = COB_EC_OVERFLOW;
  }
#line 11983 "parser.c"
    break;

  case 1222: /* $@99: %empty  */
#line 6402 "parser.y"
  {
	check_unreached = 0;
  }
#line 11991 "parser.c"
    break;

  case 1223: /* opt_on_overflow: OVERFLOW $@99 statement_list  */
#line 6406 "parser.y"
  {
	current_statement->handler1 = yyvsp[0];
  }
#line 11999 "parser.c"
    break;

  case 1225: /* $@100: %empty  */
#line 6413 "parser.y"
  {
	check_unreached = 0;
  }
#line 12007 "parser.c"
    break;

  case 1226: /* opt_not_on_overflow: "NOT OVERFLOW" $@100 statement_list  */
#line 6417 "parser.y"
  {
	current_statement->handler2 = yyvsp[0];
  }
#line 12015 "parser.c"
    break;

  case 1227: /* at_end: at_end_sentence  */
#line 6429 "parser.y"
  {
	current_statement->handler_id = COB_EC_I_O_AT_END;
	current_statement->handler1 = yyvsp[0];
  }
#line 12024 "parser.c"
    break;

  case 1228: /* at_end: not_at_end_sentence  */
#line 6434 "parser.y"
  {
	current_statement->handler_id = COB_EC_I_O_AT_END;
	current_statement->handler2 = yyvsp[0];
  }
#line 12033 "parser.c"
    break;

  case 1229: /* at_end: at_end_sentence not_at_end_sentence  */
#line 6439 "parser.y"
  {
	current_statement->handler_id = COB_EC_I_O_AT_END;
	current_statement->handler1 = yyvsp[-1];
	current_statement->handler2 = yyvsp[0];
  }
#line 12043 "parser.c"
    break;

  case 1230: /* $@101: %empty  */
#line 6448 "parser.y"
  {
	check_unreached = 0;
  }
#line 12051 "parser.c"
    break;

  case 1231: /* at_end_sentence: END $@101 statement_list  */
#line 6452 "parser.y"
  {
	yyval = yyvsp[0];
  }
#line 12059 "parser.c"
    break;

  case 1232: /* $@102: %empty  */
#line 6459 "parser.y"
  {
	check_unreached = 0;
  }
#line 12067 "parser.c"
    break;

  case 1233: /* not_at_end_sentence: "NOT END" $@102 statement_list  */
#line 6463 "parser.y"
  {
	yyval = yyvsp[0];
  }
#line 12075 "parser.c"
    break;

  case 1234: /* at_eop: at_eop_sentence  */
#line 6475 "parser.y"
  {
	current_statement->handler_id = COB_EC_I_O_EOP;
	current_statement->handler1 = yyvsp[0];
  }
#line 12084 "parser.c"
    break;

  case 1235: /* at_eop: not_at_eop_sentence  */
#line 6480 "parser.y"
  {
	current_statement->handler_id = COB_EC_I_O_EOP;
	current_statement->handler2 = yyvsp[0];
  }
#line 12093 "parser.c"
    break;

  case 1236: /* at_eop: at_eop_sentence not_at_eop_sentence  */
#line 6485 "parser.y"
  {
	current_statement->handler_id = COB_EC_I_O_EOP;
	current_statement->handler1 = yyvsp[-1];
	current_statement->handler2 = yyvsp[0];
  }
#line 12103 "parser.c"
    break;

  case 1237: /* $@103: %empty  */
#line 6494 "parser.y"
  {
	check_unreached = 0;
  }
#line 12111 "parser.c"
    break;

  case 1238: /* at_eop_sentence: EOP $@103 statement_list  */
#line 6498 "parser.y"
  {
	yyval = yyvsp[0];
  }
#line 12119 "parser.c"
    break;

  case 1239: /* $@104: %empty  */
#line 6505 "parser.y"
  {
	check_unreached = 0;
  }
#line 12127 "parser.c"
    break;

  case 1240: /* not_at_eop_sentence: "NOT EOP" $@104 statement_list  */
#line 6509 "parser.y"
  {
	yyval = yyvsp[0];
  }
#line 12135 "parser.c"
    break;

  case 1243: /* invalid_key: invalid_key_sentence  */
#line 6525 "parser.y"
  {
	current_statement->handler_id = COB_EC_I_O_INVALID_KEY;
	current_statement->handler1 = yyvsp[0];
  }
#line 12144 "parser.c"
    break;

  case 1244: /* invalid_key: not_invalid_key_sentence  */
#line 6530 "parser.y"
  {
	current_statement->handler_id = COB_EC_I_O_INVALID_KEY;
	current_statement->handler2 = yyvsp[0];
  }
#line 12153 "parser.c"
    break;

  case 1245: /* invalid_key: invalid_key_sentence not_invalid_key_sentence  */
#line 6535 "parser.y"
  {
	current_statement->handler_id = COB_EC_I_O_INVALID_KEY;
	current_statement->handler1 = yyvsp[-1];
	current_statement->handler2 = yyvsp[0];
  }
#line 12163 "parser.c"
    break;

  case 1246: /* $@105: %empty  */
#line 6544 "parser.y"
  {
	check_unreached = 0;
  }
#line 12171 "parser.c"
    break;

  case 1247: /* invalid_key_sentence: "INVALID KEY" $@105 statement_list  */
#line 6548 "parser.y"
  {
	yyval = yyvsp[0];
  }
#line 12179 "parser.c"
    break;

  case 1248: /* $@106: %empty  */
#line 6555 "parser.y"
  {
	check_unreached = 0;
  }
#line 12187 "parser.c"
    break;

  case 1249: /* not_invalid_key_sentence: "NOT INVALID KEY" $@106 statement_list  */
#line 6559 "parser.y"
  {
	yyval = yyvsp[0];
  }
#line 12195 "parser.c"
    break;

  case 1250: /* _opt_scroll_lines: %empty  */
#line 6571 "parser.y"
  {
	yyval = cb_one;
  }
#line 12203 "parser.c"
    break;

  case 1251: /* _opt_scroll_lines: _by num_id_or_lit _line_or_lines  */
#line 6575 "parser.y"
  {
	yyval = yyvsp[-1];
  }
#line 12211 "parser.c"
    break;

  case 1252: /* condition: expr  */
#line 6587 "parser.y"
  {
	yyval = cb_build_cond (yyvsp[0]);
  }
#line 12219 "parser.c"
    break;

  case 1253: /* expr: partial_expr  */
#line 6594 "parser.y"
  {
	yyval = cb_build_expr (yyvsp[0]);
  }
#line 12227 "parser.c"
    break;

  case 1254: /* $@107: %empty  */
#line 6600 "parser.y"
  {
	current_expr = NULL;
  }
#line 12235 "parser.c"
    break;

  case 1255: /* partial_expr: $@107 expr_tokens  */
#line 6604 "parser.y"
  {
	yyval = cb_list_reverse (current_expr);
  }
#line 12243 "parser.c"
    break;

  case 1256: /* expr_tokens: expr_token x  */
#line 6610 "parser.y"
                        { push_expr ('x', yyvsp[0]); }
#line 12249 "parser.c"
    break;

  case 1257: /* expr_tokens: expr_tokens ')'  */
#line 6611 "parser.y"
                        { push_expr (')', NULL); }
#line 12255 "parser.c"
    break;

  case 1258: /* expr_tokens: expr_token OMITTED  */
#line 6613 "parser.y"
                                { push_expr ('O', NULL); }
#line 12261 "parser.c"
    break;

  case 1259: /* expr_tokens: expr_token NUMERIC  */
#line 6614 "parser.y"
                                { push_expr ('9', NULL); }
#line 12267 "parser.c"
    break;

  case 1260: /* expr_tokens: expr_token ALPHABETIC  */
#line 6615 "parser.y"
                                { push_expr ('A', NULL); }
#line 12273 "parser.c"
    break;

  case 1261: /* expr_tokens: expr_token "ALPHABETIC-LOWER"  */
#line 6616 "parser.y"
                                { push_expr ('L', NULL); }
#line 12279 "parser.c"
    break;

  case 1262: /* expr_tokens: expr_token "ALPHABETIC-UPPER"  */
#line 6617 "parser.y"
                                { push_expr ('U', NULL); }
#line 12285 "parser.c"
    break;

  case 1263: /* expr_tokens: expr_token CLASS_NAME  */
#line 6618 "parser.y"
                                { push_expr ('x', yyvsp[0]); }
#line 12291 "parser.c"
    break;

  case 1264: /* expr_tokens: expr_tokens OMITTED  */
#line 6620 "parser.y"
                                        { push_expr ('O', NULL); }
#line 12297 "parser.c"
    break;

  case 1265: /* expr_tokens: expr_tokens NUMERIC  */
#line 6621 "parser.y"
                                        { push_expr ('9', NULL); }
#line 12303 "parser.c"
    break;

  case 1266: /* expr_tokens: expr_tokens ALPHABETIC  */
#line 6622 "parser.y"
                                        { push_expr ('A', NULL); }
#line 12309 "parser.c"
    break;

  case 1267: /* expr_tokens: expr_tokens "ALPHABETIC-LOWER"  */
#line 6623 "parser.y"
                                        { push_expr ('L', NULL); }
#line 12315 "parser.c"
    break;

  case 1268: /* expr_tokens: expr_tokens "ALPHABETIC-UPPER"  */
#line 6624 "parser.y"
                                        { push_expr ('U', NULL); }
#line 12321 "parser.c"
    break;

  case 1269: /* expr_tokens: expr_tokens CLASS_NAME  */
#line 6625 "parser.y"
                                        { push_expr ('x', yyvsp[0]); }
#line 12327 "parser.c"
    break;

  case 1270: /* expr_tokens: expr_token POSITIVE  */
#line 6627 "parser.y"
                        { push_expr ('P', NULL); }
#line 12333 "parser.c"
    break;

  case 1271: /* expr_tokens: expr_token NEGATIVE  */
#line 6628 "parser.y"
                        { push_expr ('N', NULL); }
#line 12339 "parser.c"
    break;

  case 1272: /* expr_tokens: expr_tokens POSITIVE  */
#line 6630 "parser.y"
                        { push_expr ('P', NULL); }
#line 12345 "parser.c"
    break;

  case 1273: /* expr_tokens: expr_tokens NEGATIVE  */
#line 6631 "parser.y"
                        { push_expr ('N', NULL); }
#line 12351 "parser.c"
    break;

  case 1274: /* expr_tokens: expr_tokens ZERO  */
#line 6632 "parser.y"
                        { push_expr ('x', cb_zero); }
#line 12357 "parser.c"
    break;

  case 1278: /* expr_token: expr_token '('  */
#line 6639 "parser.y"
                        { push_expr ('(', NULL); }
#line 12363 "parser.c"
    break;

  case 1279: /* expr_token: expr_token '+'  */
#line 6641 "parser.y"
                        { push_expr ('+', NULL); }
#line 12369 "parser.c"
    break;

  case 1280: /* expr_token: expr_token '-'  */
#line 6642 "parser.y"
                        { push_expr ('-', NULL); }
#line 12375 "parser.c"
    break;

  case 1281: /* expr_token: expr_token '^'  */
#line 6643 "parser.y"
                        { push_expr ('^', NULL); }
#line 12381 "parser.c"
    break;

  case 1282: /* expr_token: expr_token NOT  */
#line 6645 "parser.y"
                        { push_expr ('!', NULL); }
#line 12387 "parser.c"
    break;

  case 1283: /* expr_token: expr_tokens NOT  */
#line 6646 "parser.y"
                        { push_expr ('!', NULL); }
#line 12393 "parser.c"
    break;

  case 1284: /* expr_token: expr_tokens '+'  */
#line 6648 "parser.y"
                        { push_expr ('+', NULL); }
#line 12399 "parser.c"
    break;

  case 1285: /* expr_token: expr_tokens '-'  */
#line 6649 "parser.y"
                        { push_expr ('-', NULL); }
#line 12405 "parser.c"
    break;

  case 1286: /* expr_token: expr_tokens '*'  */
#line 6650 "parser.y"
                        { push_expr ('*', NULL); }
#line 12411 "parser.c"
    break;

  case 1287: /* expr_token: expr_tokens '/'  */
#line 6651 "parser.y"
                        { push_expr ('/', NULL); }
#line 12417 "parser.c"
    break;

  case 1288: /* expr_token: expr_tokens '^'  */
#line 6652 "parser.y"
                        { push_expr ('^', NULL); }
#line 12423 "parser.c"
    break;

  case 1289: /* expr_token: expr_tokens eq  */
#line 6654 "parser.y"
                        { push_expr ('=', NULL); }
#line 12429 "parser.c"
    break;

  case 1290: /* expr_token: expr_tokens gt  */
#line 6655 "parser.y"
                        { push_expr ('>', NULL); }
#line 12435 "parser.c"
    break;

  case 1291: /* expr_token: expr_tokens lt  */
#line 6656 "parser.y"
                        { push_expr ('<', NULL); }
#line 12441 "parser.c"
    break;

  case 1292: /* expr_token: expr_tokens ge  */
#line 6657 "parser.y"
                        { push_expr (']', NULL); }
#line 12447 "parser.c"
    break;

  case 1293: /* expr_token: expr_tokens le  */
#line 6658 "parser.y"
                        { push_expr ('[', NULL); }
#line 12453 "parser.c"
    break;

  case 1294: /* expr_token: expr_tokens NE  */
#line 6659 "parser.y"
                        { push_expr ('~', NULL); }
#line 12459 "parser.c"
    break;

  case 1295: /* expr_token: expr_token eq  */
#line 6661 "parser.y"
                        { push_expr ('=', NULL); }
#line 12465 "parser.c"
    break;

  case 1296: /* expr_token: expr_token gt  */
#line 6662 "parser.y"
                        { push_expr ('>', NULL); }
#line 12471 "parser.c"
    break;

  case 1297: /* expr_token: expr_token lt  */
#line 6663 "parser.y"
                        { push_expr ('<', NULL); }
#line 12477 "parser.c"
    break;

  case 1298: /* expr_token: expr_token ge  */
#line 6664 "parser.y"
                        { push_expr (']', NULL); }
#line 12483 "parser.c"
    break;

  case 1299: /* expr_token: expr_token le  */
#line 6665 "parser.y"
                        { push_expr ('[', NULL); }
#line 12489 "parser.c"
    break;

  case 1300: /* expr_token: expr_token NE  */
#line 6666 "parser.y"
                        { push_expr ('~', NULL); }
#line 12495 "parser.c"
    break;

  case 1301: /* expr_token: expr_tokens AND  */
#line 6668 "parser.y"
                        { push_expr ('&', NULL); }
#line 12501 "parser.c"
    break;

  case 1302: /* expr_token: expr_tokens OR  */
#line 6669 "parser.y"
                        { push_expr ('|', NULL); }
#line 12507 "parser.c"
    break;

  case 1316: /* exp_list: exp  */
#line 6681 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 12513 "parser.c"
    break;

  case 1317: /* exp_list: exp_list e_sep exp  */
#line 6682 "parser.y"
                                { yyval = cb_list_add (yyvsp[-2], yyvsp[0]); }
#line 12519 "parser.c"
    break;

  case 1321: /* exp: arith_x  */
#line 6691 "parser.y"
                                { yyval = yyvsp[0]; }
#line 12525 "parser.c"
    break;

  case 1322: /* exp: exp '+' exp  */
#line 6692 "parser.y"
                                { yyval = cb_build_binary_op (yyvsp[-2], '+', yyvsp[0]); }
#line 12531 "parser.c"
    break;

  case 1323: /* exp: exp '-' exp  */
#line 6693 "parser.y"
                                { yyval = cb_build_binary_op (yyvsp[-2], '-', yyvsp[0]); }
#line 12537 "parser.c"
    break;

  case 1324: /* exp: exp '*' exp  */
#line 6694 "parser.y"
                                { yyval = cb_build_binary_op (yyvsp[-2], '*', yyvsp[0]); }
#line 12543 "parser.c"
    break;

  case 1325: /* exp: exp '/' exp  */
#line 6695 "parser.y"
                                { yyval = cb_build_binary_op (yyvsp[-2], '/', yyvsp[0]); }
#line 12549 "parser.c"
    break;

  case 1326: /* exp: '+' exp  */
#line 6696 "parser.y"
                                { yyval = yyvsp[0]; }
#line 12555 "parser.c"
    break;

  case 1327: /* exp: '-' exp  */
#line 6697 "parser.y"
                                { yyval = cb_build_binary_op (cb_zero, '-', yyvsp[0]); }
#line 12561 "parser.c"
    break;

  case 1328: /* exp: exp '^' exp  */
#line 6698 "parser.y"
                                { yyval = cb_build_binary_op (yyvsp[-2], '^', yyvsp[0]); }
#line 12567 "parser.c"
    break;

  case 1329: /* exp: '(' exp ')'  */
#line 6699 "parser.y"
                                { yyval = yyvsp[-1]; }
#line 12573 "parser.c"
    break;

  case 1330: /* linage_counter: "LINAGE-COUNTER"  */
#line 6711 "parser.y"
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
#line 12589 "parser.c"
    break;

  case 1331: /* linage_counter: "LINAGE-COUNTER" in_of "Identifier"  */
#line 6723 "parser.y"
  {
	if (CB_FILE_P (cb_ref (yyvsp[0]))) {
		yyval = CB_FILE (cb_ref (yyvsp[0]))->linage_ctr;
	} else {
		cb_error_x_id (CB_DIAG_WRONG_NAME_KIND, yyvsp[0], _("'%s' is not a file name"), CB_NAME (yyvsp[0]));
		yyval = cb_error_node;
	}
  }
#line 12602 "parser.c"
    break;

  case 1332: /* arithmetic_x_list: arithmetic_x  */
#line 6737 "parser.y"
                                { yyval = yyvsp[0]; }
#line 12608 "parser.c"
    break;

  case 1333: /* arithmetic_x_list: arithmetic_x_list arithmetic_x  */
#line 6739 "parser.y"
                                { yyval = cb_list_append (yyvsp[-1], yyvsp[0]); }
#line 12614 "parser.c"
    break;

  case 1334: /* arithmetic_x: x flag_rounded  */
#line 6743 "parser.y"
                                { yyval = cb_build_pair (yyvsp[0], yyvsp[-1]); }
#line 12620 "parser.c"
    break;

  case 1335: /* record_name: qualified_word  */
#line 6750 "parser.y"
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
#line 12641 "parser.c"
    break;

  case 1336: /* table_name: qualified_word  */
#line 6772 "parser.y"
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
#line 12660 "parser.c"
    break;

  case 1337: /* file_name_list: file_name  */
#line 6792 "parser.y"
  {
	yyval = cb_list_init (yyvsp[0]);
  }
#line 12668 "parser.c"
    break;

  case 1338: /* file_name_list: file_name_list file_name  */
#line 6796 "parser.y"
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
#line 12685 "parser.c"
    break;

  case 1339: /* file_name: "Identifier"  */
#line 6812 "parser.y"
  {
	if (CB_FILE_P (cb_ref (yyvsp[0]))) {
		yyval = yyvsp[0];
	} else {
		cb_error_x_id (CB_DIAG_WRONG_NAME_KIND, yyvsp[0], _("'%s' is not a file name"), CB_NAME (yyvsp[0]));
		yyval = cb_error_node;
	}
  }
#line 12698 "parser.c"
    break;

  case 1340: /* mnemonic_name_list: mnemonic_name  */
#line 6825 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 12704 "parser.c"
    break;

  case 1341: /* mnemonic_name_list: mnemonic_name_list mnemonic_name  */
#line 6827 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 12710 "parser.c"
    break;

  case 1342: /* mnemonic_name: "MNEMONIC NAME"  */
#line 6831 "parser.y"
                                { yyval = yyvsp[0]; }
#line 12716 "parser.c"
    break;

  case 1343: /* procedure_name_list: %empty  */
#line 6837 "parser.y"
                                { yyval = NULL; }
#line 12722 "parser.c"
    break;

  case 1344: /* procedure_name_list: procedure_name_list procedure_name  */
#line 6839 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 12728 "parser.c"
    break;

  case 1345: /* procedure_name: label  */
#line 6844 "parser.y"
  {
	yyval = yyvsp[0];
	CB_REFERENCE (yyval)->offset = CB_TREE (current_section);
	current_program->label_list = cb_cons (yyval, current_program->label_list);
  }
#line 12738 "parser.c"
    break;

  case 1349: /* integer_label: "Literal"  */
#line 6859 "parser.y"
  {
	yyval = cb_build_reference ((char *)(CB_LITERAL (yyvsp[0])->data));
	yyval->source_file = yyvsp[0]->source_file;
	yyval->source_line = yyvsp[0]->source_line;
  }
#line 12748 "parser.c"
    break;

  case 1350: /* reference_list: reference  */
#line 6869 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 12754 "parser.c"
    break;

  case 1351: /* reference_list: reference_list reference  */
#line 6870 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 12760 "parser.c"
    break;

  case 1352: /* reference: qualified_word  */
#line 6875 "parser.y"
  {
	yyval = yyvsp[0];
	current_program->reference_list = cb_cons (yyval, current_program->reference_list);
  }
#line 12769 "parser.c"
    break;

  case 1353: /* no_reference_list: qualified_word  */
#line 6884 "parser.y"
                                        { yyval = cb_list_init (yyvsp[0]); }
#line 12775 "parser.c"
    break;

  case 1354: /* no_reference_list: no_reference_list qualified_word  */
#line 6885 "parser.y"
                                        { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 12781 "parser.c"
    break;

  case 1355: /* opt_reference: %empty  */
#line 6889 "parser.y"
                                { yyval = NULL; }
#line 12787 "parser.c"
    break;

  case 1356: /* opt_reference: reference  */
#line 6890 "parser.y"
                                { yyval = yyvsp[0]; }
#line 12793 "parser.c"
    break;

  case 1359: /* undefined_word: "Identifier"  */
#line 6902 "parser.y"
  {
	yyval = yyvsp[0];
	if (CB_REFERENCE (yyval)->word->count > 0) {
		redefinition_error (yyval);
		yyval = cb_error_node;
	}
  }
#line 12805 "parser.c"
    break;

  case 1360: /* target_x_list: target_x  */
#line 6921 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 12811 "parser.c"
    break;

  case 1361: /* target_x_list: target_x_list target_x  */
#line 6922 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 12817 "parser.c"
    break;

  case 1363: /* target_x: ADDRESS _of identifier_1  */
#line 6927 "parser.y"
                                { yyval = cb_build_address (yyvsp[0]); }
#line 12823 "parser.c"
    break;

  case 1364: /* x_list: x  */
#line 6931 "parser.y"
                                { yyval = cb_list_init (yyvsp[0]); }
#line 12829 "parser.c"
    break;

  case 1365: /* x_list: x_list x  */
#line 6932 "parser.y"
                                { yyval = cb_list_add (yyvsp[-1], yyvsp[0]); }
#line 12835 "parser.c"
    break;

  case 1367: /* x: LENGTH _of identifier_1  */
#line 6937 "parser.y"
                                                { yyval = cb_build_length (yyvsp[0]); }
#line 12841 "parser.c"
    break;

  case 1368: /* x: LENGTH _of basic_literal  */
#line 6938 "parser.y"
                                                { yyval = cb_build_length (yyvsp[0]); }
#line 12847 "parser.c"
    break;

  case 1369: /* x: LENGTH _of function  */
#line 6939 "parser.y"
                                                { yyval = cb_build_length (yyvsp[0]); }
#line 12853 "parser.c"
    break;

  case 1370: /* x: ADDRESS _of prog_or_entry alnum_or_id  */
#line 6940 "parser.y"
                                                { yyval = cb_build_ppointer (yyvsp[0]); }
#line 12859 "parser.c"
    break;

  case 1371: /* x: ADDRESS _of identifier_1  */
#line 6941 "parser.y"
                                                { yyval = cb_build_address (yyvsp[0]); }
#line 12865 "parser.c"
    break;

  case 1376: /* arith_x: LENGTH _of identifier_1  */
#line 6949 "parser.y"
                                                { yyval = cb_build_length (yyvsp[0]); }
#line 12871 "parser.c"
    break;

  case 1377: /* arith_x: LENGTH _of basic_literal  */
#line 6950 "parser.y"
                                                { yyval = cb_build_length (yyvsp[0]); }
#line 12877 "parser.c"
    break;

  case 1378: /* arith_x: LENGTH _of function  */
#line 6951 "parser.y"
                                                { yyval = cb_build_length (yyvsp[0]); }
#line 12883 "parser.c"
    break;

  case 1384: /* alnum_or_id: identifier_1  */
#line 6963 "parser.y"
                        { yyval = yyvsp[0]; }
#line 12889 "parser.c"
    break;

  case 1385: /* alnum_or_id: "Literal"  */
#line 6964 "parser.y"
                        { yyval = yyvsp[0]; }
#line 12895 "parser.c"
    break;

  case 1397: /* num_id_or_lit: ZERO  */
#line 6998 "parser.y"
                                { yyval = cb_zero; }
#line 12901 "parser.c"
    break;

  case 1398: /* identifier: identifier_1  */
#line 7006 "parser.y"
                                { yyval = cb_build_identifier (yyvsp[0]); }
#line 12907 "parser.c"
    break;

  case 1399: /* identifier_1: qualified_word  */
#line 7010 "parser.y"
                                { yyval = yyvsp[0]; }
#line 12913 "parser.c"
    break;

  case 1400: /* identifier_1: qualified_word subref  */
#line 7011 "parser.y"
                                { yyval = yyvsp[-1]; }
#line 12919 "parser.c"
    break;

  case 1401: /* identifier_1: qualified_word refmod  */
#line 7012 "parser.y"
                                { yyval = yyvsp[-1]; }
#line 12925 "parser.c"
    break;

  case 1402: /* identifier_1: qualified_word subref refmod  */
#line 7013 "parser.y"
                                { yyval = yyvsp[-2]; }
#line 12931 "parser.c"
    break;

  case 1403: /* qualified_word: "Identifier"  */
#line 7017 "parser.y"
                                { yyval = yyvsp[0]; }
#line 12937 "parser.c"
    break;

  case 1404: /* qualified_word: "Identifier" in_of qualified_word  */
#line 7018 "parser.y"
                                { yyval = yyvsp[-2]; CB_REFERENCE (yyvsp[-2])->chain = yyvsp[0]; }
#line 12943 "parser.c"
    break;

  case 1405: /* subref: '(' exp_list ')'  */
#line 7023 "parser.y"
  {
	if (cb_ref (yyvsp[-3]) != cb_error_node) {
		yyval = yyvsp[-3];
		CB_REFERENCE (yyvsp[-3])->subs = cb_list_reverse (yyvsp[-1]);
	}
  }
#line 12954 "parser.c"
    break;

  case 1406: /* refmod: '(' exp ':' ')'  */
#line 7033 "parser.y"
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
#line 12972 "parser.c"
    break;

  case 1407: /* refmod: '(' exp ':' exp ')'  */
#line 7047 "parser.y"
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
#line 12992 "parser.c"
    break;

  case 1408: /* integer: "Literal"  */
#line 7070 "parser.y"
  {
	if (cb_tree_category (yyvsp[0]) != CB_CATEGORY_NUMERIC) {
		cb_error_id (CB_DIAG_INTEGER_EXPECTED, _("Integer value expected"));
	} else if (CB_LITERAL (yyvsp[0])->sign < 0 || CB_LITERAL (yyvsp[0])->scale) {
		cb_error_id (CB_DIAG_INTEGER_EXPECTED, _("Integer value expected"));
	}
	yyval = yyvsp[0];
  }
#line 13005 "parser.c"
    break;

  case 1409: /* literal: basic_literal  */
#line 7081 "parser.y"
                                { yyval = yyvsp[0]; }
#line 13011 "parser.c"
    break;

  case 1410: /* literal: ALL basic_value  */
#line 7083 "parser.y"
  {
	yyval = yyvsp[0];
	if (CB_LITERAL_P (yyvsp[0])) {
		CB_LITERAL (yyvsp[0])->all = 1;
	}
  }
#line 13022 "parser.c"
    break;

  case 1411: /* basic_literal: basic_value  */
#line 7092 "parser.y"
                                { yyval = yyvsp[0]; }
#line 13028 "parser.c"
    break;

  case 1412: /* basic_literal: basic_literal '&' basic_value  */
#line 7093 "parser.y"
                                { yyval = cb_concat_literals (yyvsp[-2], yyvsp[0]); }
#line 13034 "parser.c"
    break;

  case 1413: /* basic_value: "Literal"  */
#line 7097 "parser.y"
                                { yyval = yyvsp[0]; }
#line 13040 "parser.c"
    break;

  case 1414: /* basic_value: SPACE  */
#line 7098 "parser.y"
                                { yyval = cb_space; }
#line 13046 "parser.c"
    break;

  case 1415: /* basic_value: ZERO  */
#line 7099 "parser.y"
                                { yyval = cb_zero; }
#line 13052 "parser.c"
    break;

  case 1416: /* basic_value: QUOTE  */
#line 7100 "parser.y"
                                { yyval = cb_quote; }
#line 13058 "parser.c"
    break;

  case 1417: /* basic_value: "HIGH-VALUE"  */
#line 7101 "parser.y"
                                { yyval = cb_high; }
#line 13064 "parser.c"
    break;

  case 1418: /* basic_value: "LOW-VALUE"  */
#line 7102 "parser.y"
                                { yyval = cb_low; }
#line 13070 "parser.c"
    break;

  case 1419: /* basic_value: "NULL"  */
#line 7103 "parser.y"
                                { yyval = cb_null; }
#line 13076 "parser.c"
    break;

  case 1420: /* function: "FUNCTION CURRENT-DATE" func_refmod  */
#line 7112 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-1], NULL, yyvsp[0]);
  }
#line 13084 "parser.c"
    break;

  case 1421: /* function: "FUNCTION WHEN-COMPILED" func_refmod  */
#line 7116 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-1], NULL, yyvsp[0]);
  }
#line 13092 "parser.c"
    break;

  case 1422: /* function: "FUNCTION UPPER-CASE" '(' exp ')' func_refmod  */
#line 7120 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-4], cb_list_init (yyvsp[-2]), yyvsp[0]);
  }
#line 13100 "parser.c"
    break;

  case 1423: /* function: "FUNCTION LOWER-CASE" '(' exp ')' func_refmod  */
#line 7124 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-4], cb_list_init (yyvsp[-2]), yyvsp[0]);
  }
#line 13108 "parser.c"
    break;

  case 1424: /* function: "FUNCTION REVERSE" '(' exp ')' func_refmod  */
#line 7128 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-4], cb_list_init (yyvsp[-2]), yyvsp[0]);
  }
#line 13116 "parser.c"
    break;

  case 1425: /* function: "FUNCTION CONCATENATE" '(' exp_list ')' func_refmod  */
#line 7132 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-4], yyvsp[-2], yyvsp[0]);
  }
#line 13124 "parser.c"
    break;

  case 1426: /* function: "FUNCTION SUBSTITUTE" '(' exp_list ')' func_refmod  */
#line 7136 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-4], yyvsp[-2], yyvsp[0]);
  }
#line 13132 "parser.c"
    break;

  case 1427: /* function: "FUNCTION SUBSTITUTE-CASE" '(' exp_list ')' func_refmod  */
#line 7140 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-4], yyvsp[-2], yyvsp[0]);
  }
#line 13140 "parser.c"
    break;

  case 1428: /* function: "FUNCTION TRIM" '(' trim_args ')' func_refmod  */
#line 7144 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-4], yyvsp[-2], yyvsp[0]);
  }
#line 13148 "parser.c"
    break;

  case 1429: /* function: "FUNCTION NUMVALC" '(' numvalc_args ')'  */
#line 7148 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-3], yyvsp[-1], NULL);
  }
#line 13156 "parser.c"
    break;

  case 1430: /* function: "FUNCTION LOCALE" '(' locale_dt_args ')' func_refmod  */
#line 7152 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-4], yyvsp[-2], yyvsp[0]);
  }
#line 13164 "parser.c"
    break;

  case 1431: /* function: "FUNCTION" func_args  */
#line 7156 "parser.y"
  {
	yyval = cb_build_intrinsic (yyvsp[-1], yyvsp[0], NULL);
  }
#line 13172 "parser.c"
    break;

  case 1432: /* func_refmod: %empty  */
#line 7162 "parser.y"
                                { yyval = NULL; }
#line 13178 "parser.c"
    break;

  case 1433: /* func_refmod: '(' exp ':' ')'  */
#line 7163 "parser.y"
                                { yyval = cb_build_pair (yyvsp[-2], NULL); }
#line 13184 "parser.c"
    break;

  case 1434: /* func_refmod: '(' exp ':' exp ')'  */
#line 7164 "parser.y"
                                { yyval = cb_build_pair (yyvsp[-3], yyvsp[-1]); }
#line 13190 "parser.c"
    break;

  case 1435: /* func_args: %empty  */
#line 7168 "parser.y"
                                { yyval = NULL; }
#line 13196 "parser.c"
    break;

  case 1436: /* func_args: '(' list_func_args ')'  */
#line 7169 "parser.y"
                                { yyval = yyvsp[-1]; }
#line 13202 "parser.c"
    break;

  case 1437: /* list_func_args: %empty  */
#line 7173 "parser.y"
                                { yyval = NULL; }
#line 13208 "parser.c"
    break;

  case 1438: /* list_func_args: exp_list  */
#line 7174 "parser.y"
                                { yyval = yyvsp[0]; }
#line 13214 "parser.c"
    break;

  case 1439: /* trim_args: exp  */
#line 7180 "parser.y"
  {
	cb_tree	x;

	x = cb_list_init (yyvsp[0]);
	yyval = cb_list_add (x, cb_int0);
  }
#line 13225 "parser.c"
    break;

  case 1440: /* trim_args: exp e_sep LEADING  */
#line 7187 "parser.y"
  {
	cb_tree	x;

	x = cb_list_init (yyvsp[-2]);
	yyval = cb_list_add (x, cb_int1);
  }
#line 13236 "parser.c"
    break;

  case 1441: /* trim_args: exp e_sep TRAILING  */
#line 7194 "parser.y"
  {
	cb_tree	x;

	x = cb_list_init (yyvsp[-2]);
	yyval = cb_list_add (x, cb_int2);
  }
#line 13247 "parser.c"
    break;

  case 1442: /* numvalc_args: exp  */
#line 7204 "parser.y"
  {
	cb_tree	x;

	x = cb_list_init (yyvsp[0]);
	yyval = cb_list_add (x, cb_null);
  }
#line 13258 "parser.c"
    break;

  case 1443: /* numvalc_args: exp e_sep exp  */
#line 7211 "parser.y"
  {
	cb_tree	x;

	x = cb_list_init (yyvsp[-2]);
	yyval = cb_list_add (x, yyvsp[0]);
  }
#line 13269 "parser.c"
    break;

  case 1444: /* locale_dt_args: exp  */
#line 7221 "parser.y"
  {
	cb_tree	x;

	x = cb_list_init (yyvsp[0]);
	yyval = cb_list_add (x, cb_null);
  }
#line 13280 "parser.c"
    break;

  case 1445: /* locale_dt_args: exp e_sep reference  */
#line 7228 "parser.y"
  {
	cb_tree	x;

	x = cb_list_init (yyvsp[-2]);
	yyval = cb_list_add (x, cb_ref (yyvsp[0]));
  }
#line 13291 "parser.c"
    break;

  case 1446: /* not_const_word: %empty  */
#line 7241 "parser.y"
  {
	non_const_word = 1;
  }
#line 13299 "parser.c"
    break;

  case 1447: /* flag_all: %empty  */
#line 7251 "parser.y"
                                { yyval = cb_int0; }
#line 13305 "parser.c"
    break;

  case 1448: /* flag_all: ALL  */
#line 7252 "parser.y"
                                { yyval = cb_int1; }
#line 13311 "parser.c"
    break;

  case 1449: /* flag_duplicates: %empty  */
#line 7256 "parser.y"
                                { yyval = cb_int0; }
#line 13317 "parser.c"
    break;

  case 1450: /* flag_duplicates: with_dups  */
#line 7257 "parser.y"
                                { yyval = cb_int1; }
#line 13323 "parser.c"
    break;

  case 1451: /* flag_initialized: %empty  */
#line 7261 "parser.y"
                                { yyval = NULL; }
#line 13329 "parser.c"
    break;

  case 1452: /* flag_initialized: INITIALIZED  */
#line 7262 "parser.y"
                                { yyval = cb_int1; }
#line 13335 "parser.c"
    break;

  case 1453: /* flag_next: %empty  */
#line 7266 "parser.y"
                                { yyval = cb_int0; }
#line 13341 "parser.c"
    break;

  case 1454: /* flag_next: NEXT  */
#line 7267 "parser.y"
                                { yyval = cb_int1; }
#line 13347 "parser.c"
    break;

  case 1455: /* flag_next: PREVIOUS  */
#line 7268 "parser.y"
                                { yyval = cb_int2; }
#line 13353 "parser.c"
    break;

  case 1456: /* flag_not: %empty  */
#line 7272 "parser.y"
                                { yyval = cb_int0; }
#line 13359 "parser.c"
    break;

  case 1457: /* flag_not: NOT  */
#line 7273 "parser.y"
                                { yyval = cb_int1; }
#line 13365 "parser.c"
    break;

  case 1458: /* flag_optional: %empty  */
#line 7277 "parser.y"
                                { yyval = cb_int0; }
#line 13371 "parser.c"
    break;

  case 1459: /* flag_optional: OPTIONAL  */
#line 7278 "parser.y"
                                { yyval = cb_int1; }
#line 13377 "parser.c"
    break;

  case 1460: /* flag_rounded: %empty  */
#line 7282 "parser.y"
                                { yyval = cb_int0; }
#line 13383 "parser.c"
    break;

  case 1461: /* flag_rounded: ROUNDED  */
#line 7283 "parser.y"
                                { yyval = cb_int1; }
#line 13389 "parser.c"
    break;

  case 1462: /* flag_separate: %empty  */
#line 7287 "parser.y"
                                { yyval = cb_int0; }
#line 13395 "parser.c"
    break;

  case 1463: /* flag_separate: SEPARATE _character  */
#line 7288 "parser.y"
                                { yyval = cb_int1; }
#line 13401 "parser.c"
    break;

  case 1475: /* _also: ALSO  */
#line 7301 "parser.y"
                       { yyval = cb_int1; }
#line 13407 "parser.c"
    break;

  case 1504: /* _is: %empty  */
#line 7316 "parser.y"
                { yyval = NULL; }
#line 13413 "parser.c"
    break;

  case 1505: /* _is: IS  */
#line 7316 "parser.y"
                                    { yyval = cb_int1; }
#line 13419 "parser.c"
    break;

  case 1516: /* _literal: %empty  */
#line 7321 "parser.y"
                { yyval = NULL; }
#line 13425 "parser.c"
    break;

  case 1517: /* _literal: "Literal"  */
#line 7321 "parser.y"
                                         { yyval = yyvsp[0]; }
#line 13431 "parser.c"
    break;

  case 1562: /* exec_sql_statement: "EXEC SQL statement"  */
#line 7351 "parser.y"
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
#line 13463 "parser.c"
    break;


#line 13467 "parser.c"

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

#line 7381 "parser.y"

