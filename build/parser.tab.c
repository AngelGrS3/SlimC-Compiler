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
#line 1 "src/parser.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int yylex(void);
void yyerror(const char *mensaje);
extern FILE *yyin;

/* campos de la tabla de simbolos:
   nombre   : identificador del simbolo
   firma    : tipos de parametros codificados ("ii", "id", etc.), solo funciones
   ambito   : -1 global; indice de la funcion duena si es local
   tipo     : token INT o DOUBLE (0 si invalido)
   funcion  : 1 si es funcion, 0 si es variable o constante
   es_const : 1 si viene de const o #define */
static struct {
    char nombre[64], firma[33];
    int  ambito, tipo, funcion, es_const;
} tabla[256];

static int n          = 0;  /* siguiente slot libre */
static int actual     = -1; /* ambito activo (-1 = global) */
static int errores_sem = 0;
static int errores_sin = 0;
int        errores_lex = 0; /* se puede incrementar desde lexer.l */

/* reporta un error semantico y cuenta */
static void error_sem(int linea, const char *nombre, const char *msg)
{
    fprintf(stderr, "Linea %d: %s: %s.\n", linea, nombre, msg);
    ++errores_sem;
}

/* prototipos */
static int  declarar(const char *, int tipo, int funcion, int es_const, int linea);
static int  resolver(const char *, int funcion, int linea);
static int  llamar  (const char *, const char *, int linea);
static void agregar (char *, int tipo);
static void retorno (int tipo, int linea);
static int  operar  (int a, char op, int b, int linea);
static void verificar_condicion(int tipo, int linea);
static void asignar (const char *, int tipo_expr, int linea);
static void imprimir_tabla(void);

#line 117 "build/parser.tab.c"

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

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_CABECERA = 3,                   /* CABECERA  */
  YYSYMBOL_DEFINE = 4,                     /* DEFINE  */
  YYSYMBOL_CONST = 5,                      /* CONST  */
  YYSYMBOL_INT = 6,                        /* INT  */
  YYSYMBOL_DOUBLE = 7,                     /* DOUBLE  */
  YYSYMBOL_FLOAT = 8,                      /* FLOAT  */
  YYSYMBOL_CHAR = 9,                       /* CHAR  */
  YYSYMBOL_VOID = 10,                      /* VOID  */
  YYSYMBOL_RETURN = 11,                    /* RETURN  */
  YYSYMBOL_MAIN = 12,                      /* MAIN  */
  YYSYMBOL_PRINTF = 13,                    /* PRINTF  */
  YYSYMBOL_TEXTO = 14,                     /* TEXTO  */
  YYSYMBOL_ENTERO = 15,                    /* ENTERO  */
  YYSYMBOL_DECIMAL = 16,                   /* DECIMAL  */
  YYSYMBOL_INVALIDO = 17,                  /* INVALIDO  */
  YYSYMBOL_IF = 18,                        /* IF  */
  YYSYMBOL_ELSE = 19,                      /* ELSE  */
  YYSYMBOL_WHILE = 20,                     /* WHILE  */
  YYSYMBOL_FOR = 21,                       /* FOR  */
  YYSYMBOL_BREAK = 22,                     /* BREAK  */
  YYSYMBOL_CONTINUE = 23,                  /* CONTINUE  */
  YYSYMBOL_EQ = 24,                        /* EQ  */
  YYSYMBOL_NEQ = 25,                       /* NEQ  */
  YYSYMBOL_LE = 26,                        /* LE  */
  YYSYMBOL_GE = 27,                        /* GE  */
  YYSYMBOL_AND = 28,                       /* AND  */
  YYSYMBOL_OR = 29,                        /* OR  */
  YYSYMBOL_ID = 30,                        /* ID  */
  YYSYMBOL_LOWER_THAN_ELSE = 31,           /* LOWER_THAN_ELSE  */
  YYSYMBOL_32_ = 32,                       /* '!'  */
  YYSYMBOL_33_ = 33,                       /* '<'  */
  YYSYMBOL_34_ = 34,                       /* '>'  */
  YYSYMBOL_35_ = 35,                       /* '+'  */
  YYSYMBOL_36_ = 36,                       /* '-'  */
  YYSYMBOL_37_ = 37,                       /* '*'  */
  YYSYMBOL_38_ = 38,                       /* '/'  */
  YYSYMBOL_39_ = 39,                       /* '%'  */
  YYSYMBOL_40_ = 40,                       /* ';'  */
  YYSYMBOL_41_ = 41,                       /* '='  */
  YYSYMBOL_42_ = 42,                       /* '('  */
  YYSYMBOL_43_ = 43,                       /* ')'  */
  YYSYMBOL_44_ = 44,                       /* '}'  */
  YYSYMBOL_45_ = 45,                       /* ','  */
  YYSYMBOL_46_ = 46,                       /* '{'  */
  YYSYMBOL_YYACCEPT = 47,                  /* $accept  */
  YYSYMBOL_programa = 48,                  /* programa  */
  YYSYMBOL_preambulo = 49,                 /* preambulo  */
  YYSYMBOL_funciones = 50,                 /* funciones  */
  YYSYMBOL_funcion = 51,                   /* funcion  */
  YYSYMBOL_cabecera = 52,                  /* cabecera  */
  YYSYMBOL_parametros_opt = 53,            /* parametros_opt  */
  YYSYMBOL_parametros = 54,                /* parametros  */
  YYSYMBOL_parametro = 55,                 /* parametro  */
  YYSYMBOL_inicio_main = 56,               /* inicio_main  */
  YYSYMBOL_cuerpo = 57,                    /* cuerpo  */
  YYSYMBOL_sentencias = 58,                /* sentencias  */
  YYSYMBOL_sentencia = 59,                 /* sentencia  */
  YYSYMBOL_bloque = 60,                    /* bloque  */
  YYSYMBOL_for_inicio = 61,                /* for_inicio  */
  YYSYMBOL_for_avance = 62,                /* for_avance  */
  YYSYMBOL_variable = 63,                  /* variable  */
  YYSYMBOL_tipo = 64,                      /* tipo  */
  YYSYMBOL_condicion = 65,                 /* condicion  */
  YYSYMBOL_argumentos_opt = 66,            /* argumentos_opt  */
  YYSYMBOL_argumentos = 67,                /* argumentos  */
  YYSYMBOL_mas_argumentos = 68,            /* mas_argumentos  */
  YYSYMBOL_literal = 69,                   /* literal  */
  YYSYMBOL_expresion = 70                  /* expresion  */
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
typedef yytype_uint8 yy_state_t;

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
         || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
             && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE) \
             + YYSIZEOF (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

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
#define YYLAST   257

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  47
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  24
/* YYNRULES -- Number of rules.  */
#define YYNRULES  79
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  174

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   286


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    32,     2,     2,     2,    39,     2,     2,
      42,    43,    37,    35,    45,    36,     2,    38,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,    40,
      33,    41,    34,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    46,     2,    44,     2,     2,     2,     2,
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
      25,    26,    27,    28,    29,    30,    31
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    77,    77,    81,    83,    84,    86,    88,    90,    92,
      96,    98,   102,   104,   110,   114,   116,   120,   121,   125,
     133,   138,   140,   143,   148,   150,   154,   155,   156,   158,
     160,   161,   162,   163,   166,   169,   170,   173,   174,   177,
     183,   184,   187,   189,   190,   194,   196,   201,   206,   207,
     208,   209,   210,   214,   215,   216,   217,   218,   219,   220,
     221,   222,   223,   228,   229,   234,   236,   240,   242,   246,
     247,   251,   253,   256,   258,   260,   261,   262,   263,   264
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
  "\"end of file\"", "error", "\"invalid token\"", "CABECERA", "DEFINE",
  "CONST", "INT", "DOUBLE", "FLOAT", "CHAR", "VOID", "RETURN", "MAIN",
  "PRINTF", "TEXTO", "ENTERO", "DECIMAL", "INVALIDO", "IF", "ELSE",
  "WHILE", "FOR", "BREAK", "CONTINUE", "EQ", "NEQ", "LE", "GE", "AND",
  "OR", "ID", "LOWER_THAN_ELSE", "'!'", "'<'", "'>'", "'+'", "'-'", "'*'",
  "'/'", "'%'", "';'", "'='", "'('", "')'", "'}'", "','", "'{'", "$accept",
  "programa", "preambulo", "funciones", "funcion", "cabecera",
  "parametros_opt", "parametros", "parametro", "inicio_main", "cuerpo",
  "sentencias", "sentencia", "bloque", "for_inicio", "for_avance",
  "variable", "tipo", "condicion", "argumentos_opt", "argumentos",
  "mas_argumentos", "literal", "expresion", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-85)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-25)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     -85,    16,   151,   -85,   -85,   -24,   179,   196,    14,   -85,
     -85,   -85,   -85,   -85,   -16,   -25,    15,   -85,    -4,     5,
      24,    23,    26,    20,   -85,    32,   179,   123,   -85,   -85,
     -85,   -85,    67,    13,    45,    46,   -85,    64,    98,   139,
     -85,   -85,    66,   -85,     5,   179,   -85,   -85,   118,     2,
     126,     3,     4,     6,    59,   -85,    82,   147,   -85,   -85,
     -85,   -85,   138,   156,    43,   -85,   181,   165,   158,    25,
     169,    25,   170,    62,    43,    43,   -85,    43,   -85,   155,
      43,   172,    43,    43,    43,    43,    43,   195,   -85,    89,
      25,    25,    21,   157,    89,    75,    89,   159,   174,   200,
     187,   197,   198,   199,   193,   -85,   201,   -85,   128,   128,
     -85,   -85,   -85,   -85,   -32,   -85,   -85,   223,   110,    83,
     137,    25,    25,    89,    43,    43,    43,    43,    43,    43,
     -85,    89,   -85,    43,    25,    43,   -85,   205,    43,   -85,
     -85,   206,    43,   107,    89,   -85,   -85,   219,   229,   199,
     199,   199,   199,   199,   199,   -85,   199,   -20,   199,   -85,
     199,   -85,   199,   -85,   -85,    89,   220,   -85,   208,   209,
      43,    89,   199,   -85
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       3,     0,    10,     1,     4,     0,     0,     0,     0,    48,
      49,    50,    51,    52,     0,     0,    48,    11,     0,     0,
       0,     7,     8,     0,    13,     0,    15,     0,     2,    14,
       5,     6,     0,     0,     0,    16,    17,     0,     0,     0,
      69,    70,     0,    20,     0,     0,    19,    23,     0,     0,
       0,     0,     0,     0,     0,    25,     0,     0,     9,    12,
      18,    39,     0,    72,     0,    71,     0,     0,     0,     0,
       0,     0,     0,    42,     0,    63,    26,     0,    47,     0,
      63,     0,     0,     0,     0,     0,     0,     0,    67,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    64,    65,     0,    22,     0,    74,    75,    76,
      77,    78,    79,    21,     0,    24,    41,    33,    61,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      36,     0,    38,     0,     0,     0,    28,     0,     0,    27,
      73,     0,     0,     0,     0,    62,    59,    60,    31,    53,
      54,    57,    58,    55,    56,    35,    44,     0,    43,    29,
      66,    30,    68,    40,    34,     0,    45,    32,     0,     0,
       0,     0,    46,    37
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
     -85,   -85,   -85,   -85,   -85,   -85,   -85,   -85,   210,   -85,
     207,   141,   -38,   -84,   -85,   -85,   180,    17,   -69,   177,
     -85,   -85,   222,   -49
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     1,     2,     7,    17,    18,    34,    35,    36,    19,
      28,    39,   116,   117,    98,   169,    56,    57,    92,   101,
     102,   114,    65,    93
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      66,    55,    95,    62,    68,    70,     8,    72,   121,   122,
     130,   141,   132,   142,    23,    81,     3,    40,    41,    24,
     166,   118,   119,    14,    20,   100,   103,    25,   104,    21,
      22,   103,    63,   108,   109,   110,   111,   112,    26,   148,
      40,    41,   120,    37,    64,    69,    71,   155,    73,   121,
     122,    27,   146,   147,    29,    63,    43,    90,    40,    41,
     164,    32,    37,    30,   123,   157,    31,    91,     9,    10,
      11,    12,    13,    63,    33,   149,   150,   151,   152,   153,
     154,   167,    40,    41,   156,    64,   158,   173,    44,   160,
      48,    45,    97,   162,    46,     9,    10,    11,    12,    13,
      74,    75,    50,   121,   122,    55,    58,    51,    48,    52,
      53,   121,   122,     9,    10,    11,    12,    13,   131,    54,
      50,   172,    76,    77,    38,    51,   145,    52,    53,   -24,
     -24,   -24,   -24,   -24,   -24,   115,   -24,    54,   121,   122,
      48,   -24,    47,   -24,   -24,     9,    10,    11,    12,    13,
      49,   163,    50,   -24,     4,     5,     6,    51,    61,    52,
      53,   124,   125,   126,   127,    84,    85,    86,    67,    54,
     128,   129,    82,    83,    84,    85,    86,    78,    79,    88,
     107,   124,   125,   126,   127,     9,    10,    11,    12,    13,
     128,   129,    82,    83,    84,    85,    86,    15,    80,   105,
     133,    89,    16,    10,    11,    12,    13,    82,    83,    84,
      85,    86,    94,    96,   134,   107,    82,    83,    84,    85,
      86,    87,    82,    83,    84,    85,    86,   136,    82,    83,
      84,    85,    86,   139,    82,    83,    84,    85,    86,   113,
     137,   135,   144,   138,   140,   159,   161,   121,   165,   170,
     168,    59,   171,    99,    42,    60,   143,   106
};

static const yytype_uint8 yycheck[] =
{
      49,    39,    71,     1,     1,     1,    30,     1,    28,    29,
      94,    43,    96,    45,    30,    64,     0,    15,    16,    44,
      40,    90,    91,     6,     7,    74,    75,    12,    77,    15,
      16,    80,    30,    82,    83,    84,    85,    86,    42,   123,
      15,    16,    91,    26,    42,    42,    42,   131,    42,    28,
      29,    46,   121,   122,    30,    30,    43,    32,    15,    16,
     144,    41,    45,    40,    43,   134,    40,    42,     6,     7,
       8,     9,    10,    30,    42,   124,   125,   126,   127,   128,
     129,   165,    15,    16,   133,    42,   135,   171,    43,   138,
       1,    45,    30,   142,    30,     6,     7,     8,     9,    10,
      41,    42,    13,    28,    29,   143,    40,    18,     1,    20,
      21,    28,    29,     6,     7,     8,     9,    10,    43,    30,
      13,   170,    40,    41,     1,    18,    43,    20,    21,     6,
       7,     8,     9,    10,    11,    46,    13,    30,    28,    29,
       1,    18,    44,    20,    21,     6,     7,     8,     9,    10,
      11,    44,    13,    30,     3,     4,     5,    18,    40,    20,
      21,    24,    25,    26,    27,    37,    38,    39,    42,    30,
      33,    34,    35,    36,    37,    38,    39,    30,    40,    14,
      43,    24,    25,    26,    27,     6,     7,     8,     9,    10,
      33,    34,    35,    36,    37,    38,    39,     1,    42,    44,
      41,    43,     6,     7,     8,     9,    10,    35,    36,    37,
      38,    39,    43,    43,    40,    43,    35,    36,    37,    38,
      39,    40,    35,    36,    37,    38,    39,    40,    35,    36,
      37,    38,    39,    40,    35,    36,    37,    38,    39,    44,
      43,    41,    19,    45,    43,    40,    40,    28,    19,    41,
      30,    44,    43,    73,    32,    45,   115,    80
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    48,    49,     0,     3,     4,     5,    50,    30,     6,
       7,     8,     9,    10,    64,     1,     6,    51,    52,    56,
      64,    15,    16,    30,    44,    12,    42,    46,    57,    30,
      40,    40,    41,    42,    53,    54,    55,    64,     1,    58,
      15,    16,    69,    43,    43,    45,    30,    44,     1,    11,
      13,    18,    20,    21,    30,    59,    63,    64,    40,    57,
      55,    40,     1,    30,    42,    69,    70,    42,     1,    42,
       1,    42,     1,    42,    41,    42,    40,    41,    30,    40,
      42,    70,    35,    36,    37,    38,    39,    40,    14,    43,
      32,    42,    65,    70,    43,    65,    43,    30,    61,    63,
      70,    66,    67,    70,    70,    44,    66,    43,    70,    70,
      70,    70,    70,    44,    68,    46,    59,    60,    65,    65,
      70,    28,    29,    43,    24,    25,    26,    27,    33,    34,
      60,    43,    60,    41,    40,    41,    40,    43,    45,    40,
      43,    43,    45,    58,    19,    43,    65,    65,    60,    70,
      70,    70,    70,    70,    70,    60,    70,    65,    70,    40,
      70,    40,    70,    44,    60,    19,    40,    60,    30,    62,
      41,    43,    70,    60
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    47,    48,    49,    49,    49,    49,    49,    49,    49,
      50,    50,    51,    51,    52,    53,    53,    54,    54,    55,
      56,    57,    57,    57,    58,    58,    59,    59,    59,    59,
      59,    59,    59,    59,    59,    59,    59,    59,    59,    59,
      60,    60,    61,    61,    61,    62,    62,    63,    64,    64,
      64,    64,    64,    65,    65,    65,    65,    65,    65,    65,
      65,    65,    65,    66,    66,    67,    67,    68,    68,    69,
      69,    70,    70,    70,    70,    70,    70,    70,    70,    70
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     4,     0,     2,     5,     5,     4,     4,     7,
       0,     2,     5,     2,     2,     0,     1,     1,     3,     2,
       4,     6,     6,     3,     0,     2,     2,     4,     4,     5,
       6,     5,     7,     4,     6,     5,     4,     9,     4,     2,
       3,     1,     0,     3,     3,     0,     3,     2,     1,     1,
       1,     1,     1,     3,     3,     3,     3,     3,     3,     3,
       3,     2,     3,     0,     1,     1,     3,     0,     3,     1,
       1,     1,     1,     4,     3,     3,     3,     3,     3,     3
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

/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (0)
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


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


/* YYLOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

# ifndef YYLOCATION_PRINT

#  if defined YY_LOCATION_PRINT

   /* Temporary convenience wrapper in case some people defined the
      undocumented and private YY_LOCATION_PRINT macros.  */
#   define YYLOCATION_PRINT(File, Loc)  YY_LOCATION_PRINT(File, *(Loc))

#  elif defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

YY_ATTRIBUTE_UNUSED
static int
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
{
  int res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += YYFPRINTF (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += YYFPRINTF (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += YYFPRINTF (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += YYFPRINTF (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += YYFPRINTF (yyo, "-%d", end_col);
    }
  return res;
}

#   define YYLOCATION_PRINT  yy_location_print_

    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT(File, Loc)  YYLOCATION_PRINT(File, &(Loc))

#  else

#   define YYLOCATION_PRINT(File, Loc) ((void) 0)
    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT  YYLOCATION_PRINT

#  endif
# endif /* !defined YYLOCATION_PRINT */


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, Location); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (yylocationp);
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
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  YYLOCATION_PRINT (yyo, yylocationp);
  YYFPRINTF (yyo, ": ");
  yy_symbol_value_print (yyo, yykind, yyvaluep, yylocationp);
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
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, YYLTYPE *yylsp,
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
                       &yyvsp[(yyi + 1) - (yynrhs)],
                       &(yylsp[(yyi + 1) - (yynrhs)]));
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, yylsp, Rule); \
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
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
{
  YY_USE (yyvaluep);
  YY_USE (yylocationp);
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
/* Location data for the lookahead symbol.  */
YYLTYPE yylloc
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;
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

    /* The location stack: array, bottom, top.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls = yylsa;
    YYLTYPE *yylsp = yyls;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* The locations where the error started and ended.  */
  YYLTYPE yyerror_range[3];



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  yylsp[0] = yylloc;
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
        YYLTYPE *yyls1 = yyls;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yyls1, yysize * YYSIZEOF (*yylsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
        yyls = yyls1;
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
        YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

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

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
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
      yyerror_range[1] = yylloc;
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
  *++yylsp = yylloc;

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

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  yyerror_range[1] = yyloc;
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* programa: preambulo funciones inicio_main cuerpo  */
#line 78 "src/parser.y"
        { imprimir_tabla(); }
#line 1414 "build/parser.tab.c"
    break;

  case 5: /* preambulo: preambulo DEFINE ID ENTERO ';'  */
#line 85 "src/parser.y"
        { declarar((yyvsp[-2].nombre), INT,    0, 1, (yylsp[-2]).first_line); }
#line 1420 "build/parser.tab.c"
    break;

  case 6: /* preambulo: preambulo DEFINE ID DECIMAL ';'  */
#line 87 "src/parser.y"
        { declarar((yyvsp[-2].nombre), DOUBLE, 0, 1, (yylsp[-2]).first_line); }
#line 1426 "build/parser.tab.c"
    break;

  case 7: /* preambulo: preambulo DEFINE ID ENTERO  */
#line 89 "src/parser.y"
        { declarar((yyvsp[-1].nombre), INT,    0, 1, (yylsp[-1]).first_line); }
#line 1432 "build/parser.tab.c"
    break;

  case 8: /* preambulo: preambulo DEFINE ID DECIMAL  */
#line 91 "src/parser.y"
        { declarar((yyvsp[-1].nombre), DOUBLE, 0, 1, (yylsp[-1]).first_line); }
#line 1438 "build/parser.tab.c"
    break;

  case 9: /* preambulo: preambulo CONST tipo ID '=' literal ';'  */
#line 93 "src/parser.y"
        { declarar((yyvsp[-3].nombre), (yyvsp[-4].tipo), 0, 1, (yylsp[-3]).first_line); }
#line 1444 "build/parser.tab.c"
    break;

  case 12: /* funcion: cabecera '(' parametros_opt ')' cuerpo  */
#line 103 "src/parser.y"
        { actual = -1; }
#line 1450 "build/parser.tab.c"
    break;

  case 13: /* funcion: error '}'  */
#line 105 "src/parser.y"
        { yyerrok; actual = -1;
          puts("  Se esperaba una funcion valida."); }
#line 1457 "build/parser.tab.c"
    break;

  case 14: /* cabecera: tipo ID  */
#line 111 "src/parser.y"
        { actual = declarar((yyvsp[0].nombre), (yyvsp[-1].tipo), 1, 0, (yylsp[0]).first_line); }
#line 1463 "build/parser.tab.c"
    break;

  case 19: /* parametro: tipo ID  */
#line 126 "src/parser.y"
        {
            declarar((yyvsp[0].nombre), (yyvsp[-1].tipo), 0, 0, (yylsp[0]).first_line);
            agregar(tabla[actual].firma, (yyvsp[-1].tipo));
        }
#line 1472 "build/parser.tab.c"
    break;

  case 20: /* inicio_main: INT MAIN '(' ')'  */
#line 134 "src/parser.y"
        { actual = declarar("main", INT, 1, 0, (yylsp[-2]).first_line); }
#line 1478 "build/parser.tab.c"
    break;

  case 21: /* cuerpo: '{' sentencias RETURN expresion ';' '}'  */
#line 139 "src/parser.y"
        { retorno((yyvsp[-2].tipo), (yylsp[-3]).first_line); }
#line 1484 "build/parser.tab.c"
    break;

  case 22: /* cuerpo: '{' sentencias RETURN error ';' '}'  */
#line 141 "src/parser.y"
        { yyerrok; ++errores_sin;
          puts("  Se esperaba una expresion valida despues de return."); }
#line 1491 "build/parser.tab.c"
    break;

  case 23: /* cuerpo: '{' error '}'  */
#line 144 "src/parser.y"
        { yyerrok; ++errores_sin;
          puts("  Cuerpo de funcion invalido."); }
#line 1498 "build/parser.tab.c"
    break;

  case 28: /* sentencia: ID '=' expresion ';'  */
#line 157 "src/parser.y"
        { asignar((yyvsp[-3].nombre), (yyvsp[-1].tipo), (yylsp[-3]).first_line); }
#line 1504 "build/parser.tab.c"
    break;

  case 29: /* sentencia: ID '(' argumentos_opt ')' ';'  */
#line 159 "src/parser.y"
        { llamar((yyvsp[-4].nombre), (yyvsp[-2].lista), (yylsp[-4]).first_line); }
#line 1510 "build/parser.tab.c"
    break;

  case 33: /* sentencia: IF error ')' bloque  */
#line 164 "src/parser.y"
        { yyerrok; ++errores_sin;
          puts("  Condicion invalida en if."); }
#line 1517 "build/parser.tab.c"
    break;

  case 34: /* sentencia: IF error ')' bloque ELSE bloque  */
#line 167 "src/parser.y"
        { yyerrok; ++errores_sin;
          puts("  Condicion invalida en if-else."); }
#line 1524 "build/parser.tab.c"
    break;

  case 36: /* sentencia: WHILE error ')' bloque  */
#line 171 "src/parser.y"
        { yyerrok; ++errores_sin;
          puts("  Condicion invalida en while."); }
#line 1531 "build/parser.tab.c"
    break;

  case 38: /* sentencia: FOR error ')' bloque  */
#line 175 "src/parser.y"
        { yyerrok; ++errores_sin;
          puts("  Cabecera invalida en for."); }
#line 1538 "build/parser.tab.c"
    break;

  case 39: /* sentencia: error ';'  */
#line 178 "src/parser.y"
        { yyerrok; ++errores_sin;
          puts("  Sentencia incorrecta."); }
#line 1545 "build/parser.tab.c"
    break;

  case 44: /* for_inicio: ID '=' expresion  */
#line 191 "src/parser.y"
        { asignar((yyvsp[-2].nombre), (yyvsp[0].tipo), (yylsp[-2]).first_line); }
#line 1551 "build/parser.tab.c"
    break;

  case 46: /* for_avance: ID '=' expresion  */
#line 197 "src/parser.y"
        { asignar((yyvsp[-2].nombre), (yyvsp[0].tipo), (yylsp[-2]).first_line); }
#line 1557 "build/parser.tab.c"
    break;

  case 47: /* variable: tipo ID  */
#line 202 "src/parser.y"
        { declarar((yyvsp[0].nombre), (yyvsp[-1].tipo), 0, 0, (yylsp[0]).first_line); }
#line 1563 "build/parser.tab.c"
    break;

  case 48: /* tipo: INT  */
#line 206 "src/parser.y"
           { (yyval.tipo) = INT;    }
#line 1569 "build/parser.tab.c"
    break;

  case 49: /* tipo: DOUBLE  */
#line 207 "src/parser.y"
           { (yyval.tipo) = DOUBLE; }
#line 1575 "build/parser.tab.c"
    break;

  case 50: /* tipo: FLOAT  */
#line 208 "src/parser.y"
           { (yyval.tipo) = DOUBLE; }
#line 1581 "build/parser.tab.c"
    break;

  case 51: /* tipo: CHAR  */
#line 209 "src/parser.y"
           { (yyval.tipo) = INT;    }
#line 1587 "build/parser.tab.c"
    break;

  case 52: /* tipo: VOID  */
#line 210 "src/parser.y"
           { (yyval.tipo) = 0;      }
#line 1593 "build/parser.tab.c"
    break;

  case 53: /* condicion: expresion EQ expresion  */
#line 214 "src/parser.y"
                            { verificar_condicion((yyvsp[-2].tipo), (yylsp[-1]).first_line); (yyval.tipo) = INT; }
#line 1599 "build/parser.tab.c"
    break;

  case 54: /* condicion: expresion NEQ expresion  */
#line 215 "src/parser.y"
                            { verificar_condicion((yyvsp[-2].tipo), (yylsp[-1]).first_line); (yyval.tipo) = INT; }
#line 1605 "build/parser.tab.c"
    break;

  case 55: /* condicion: expresion '<' expresion  */
#line 216 "src/parser.y"
                            { verificar_condicion((yyvsp[-2].tipo), (yylsp[-1]).first_line); (yyval.tipo) = INT; }
#line 1611 "build/parser.tab.c"
    break;

  case 56: /* condicion: expresion '>' expresion  */
#line 217 "src/parser.y"
                            { verificar_condicion((yyvsp[-2].tipo), (yylsp[-1]).first_line); (yyval.tipo) = INT; }
#line 1617 "build/parser.tab.c"
    break;

  case 57: /* condicion: expresion LE expresion  */
#line 218 "src/parser.y"
                            { verificar_condicion((yyvsp[-2].tipo), (yylsp[-1]).first_line); (yyval.tipo) = INT; }
#line 1623 "build/parser.tab.c"
    break;

  case 58: /* condicion: expresion GE expresion  */
#line 219 "src/parser.y"
                            { verificar_condicion((yyvsp[-2].tipo), (yylsp[-1]).first_line); (yyval.tipo) = INT; }
#line 1629 "build/parser.tab.c"
    break;

  case 59: /* condicion: condicion AND condicion  */
#line 220 "src/parser.y"
                            { (yyval.tipo) = INT; }
#line 1635 "build/parser.tab.c"
    break;

  case 60: /* condicion: condicion OR condicion  */
#line 221 "src/parser.y"
                            { (yyval.tipo) = INT; }
#line 1641 "build/parser.tab.c"
    break;

  case 61: /* condicion: '!' condicion  */
#line 222 "src/parser.y"
                            { (yyval.tipo) = INT; }
#line 1647 "build/parser.tab.c"
    break;

  case 62: /* condicion: '(' condicion ')'  */
#line 223 "src/parser.y"
                            { (yyval.tipo) = (yyvsp[-1].tipo); }
#line 1653 "build/parser.tab.c"
    break;

  case 63: /* argumentos_opt: %empty  */
#line 228 "src/parser.y"
        { (yyval.lista)[0] = 0; }
#line 1659 "build/parser.tab.c"
    break;

  case 64: /* argumentos_opt: argumentos  */
#line 230 "src/parser.y"
        { strcpy((yyval.lista), (yyvsp[0].lista)); }
#line 1665 "build/parser.tab.c"
    break;

  case 65: /* argumentos: expresion  */
#line 235 "src/parser.y"
        { (yyval.lista)[0] = 0; agregar((yyval.lista), (yyvsp[0].tipo)); }
#line 1671 "build/parser.tab.c"
    break;

  case 66: /* argumentos: argumentos ',' expresion  */
#line 237 "src/parser.y"
        { strcpy((yyval.lista), (yyvsp[-2].lista)); agregar((yyval.lista), (yyvsp[0].tipo)); }
#line 1677 "build/parser.tab.c"
    break;

  case 69: /* literal: ENTERO  */
#line 246 "src/parser.y"
            { (yyval.tipo) = INT;    }
#line 1683 "build/parser.tab.c"
    break;

  case 70: /* literal: DECIMAL  */
#line 247 "src/parser.y"
            { (yyval.tipo) = DOUBLE; }
#line 1689 "build/parser.tab.c"
    break;

  case 71: /* expresion: literal  */
#line 252 "src/parser.y"
        { (yyval.tipo) = (yyvsp[0].tipo); }
#line 1695 "build/parser.tab.c"
    break;

  case 72: /* expresion: ID  */
#line 254 "src/parser.y"
        { int i = resolver((yyvsp[0].nombre), 0, (yylsp[0]).first_line);
          (yyval.tipo) = i < 0 ? 0 : tabla[i].tipo; }
#line 1702 "build/parser.tab.c"
    break;

  case 73: /* expresion: ID '(' argumentos_opt ')'  */
#line 257 "src/parser.y"
        { (yyval.tipo) = llamar((yyvsp[-3].nombre), (yyvsp[-1].lista), (yylsp[-3]).first_line); }
#line 1708 "build/parser.tab.c"
    break;

  case 74: /* expresion: '(' expresion ')'  */
#line 259 "src/parser.y"
        { (yyval.tipo) = (yyvsp[-1].tipo); }
#line 1714 "build/parser.tab.c"
    break;

  case 75: /* expresion: expresion '+' expresion  */
#line 260 "src/parser.y"
                            { (yyval.tipo) = operar((yyvsp[-2].tipo), '+', (yyvsp[0].tipo), (yylsp[-1]).first_line); }
#line 1720 "build/parser.tab.c"
    break;

  case 76: /* expresion: expresion '-' expresion  */
#line 261 "src/parser.y"
                            { (yyval.tipo) = operar((yyvsp[-2].tipo), '-', (yyvsp[0].tipo), (yylsp[-1]).first_line); }
#line 1726 "build/parser.tab.c"
    break;

  case 77: /* expresion: expresion '*' expresion  */
#line 262 "src/parser.y"
                            { (yyval.tipo) = operar((yyvsp[-2].tipo), '*', (yyvsp[0].tipo), (yylsp[-1]).first_line); }
#line 1732 "build/parser.tab.c"
    break;

  case 78: /* expresion: expresion '/' expresion  */
#line 263 "src/parser.y"
                            { (yyval.tipo) = operar((yyvsp[-2].tipo), '/', (yyvsp[0].tipo), (yylsp[-1]).first_line); }
#line 1738 "build/parser.tab.c"
    break;

  case 79: /* expresion: expresion '%' expresion  */
#line 264 "src/parser.y"
                            { (yyval.tipo) = operar((yyvsp[-2].tipo), '%', (yyvsp[0].tipo), (yylsp[-1]).first_line); }
#line 1744 "build/parser.tab.c"
    break;


#line 1748 "build/parser.tab.c"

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
  *++yylsp = yyloc;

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

  yyerror_range[1] = yylloc;
  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval, &yylloc);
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

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, yylsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  ++yylsp;
  YYLLOC_DEFAULT (*yylsp, yyerror_range, 2);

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
                  yytoken, &yylval, &yylloc);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, yylsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 267 "src/parser.y"


/* registra un simbolo en la tabla; devuelve su indice */
static int declarar(const char *nombre, int tipo, int funcion, int es_const, int linea)
{
    /* buscar duplicado en el mismo ambito */
    for (int i = 0; i < n; ++i)
        if (tabla[i].ambito == actual && !strcmp(tabla[i].nombre, nombre)) {
            error_sem(linea, nombre, "declaracion duplicada");
            if (!funcion) return i;
            nombre = "<funcion duplicada>";
            break;
        }
    if (n == 256) { fputs("Tabla llena.\n", stderr); exit(2); }
    strcpy(tabla[n].nombre, nombre);
    tabla[n].tipo     = tipo;
    tabla[n].funcion  = funcion;
    tabla[n].ambito   = actual;
    tabla[n].es_const = es_const;
    tabla[n].firma[0] = '\0';
    return n++;
}

/* busca un simbolo visible en el ambito actual o global */
static int resolver(const char *nombre, int funcion, int linea)
{
    for (int i = n - 1; i >= 0; --i)
        if ((tabla[i].ambito == actual || tabla[i].ambito == -1)
            && !strcmp(tabla[i].nombre, nombre)) {
            if (tabla[i].funcion == funcion) return i;
            error_sem(linea, nombre, "uso incorrecto como dato o funcion");
            return -1;
        }
    error_sem(linea, nombre, "sin declaracion visible en este ambito");
    return -1;
}

/* agrega el tipo de un parametro o argumento a la firma */
static void agregar(char *lista, int tipo)
{
    size_t pos = strlen(lista);
    if (pos == 32) { fputs("Maximo: 32 parametros o argumentos.\n", stderr); exit(2); }
    lista[pos]     = (tipo == INT) ? 'i' : (tipo == DOUBLE) ? 'd' : '?';
    lista[pos + 1] = '\0';
}

/* verifica aridad y tipos al llamar una funcion; int->double permitido */
static int llamar(const char *nombre, const char *args, int linea)
{
    int i = resolver(nombre, 1, linea);
    if (i < 0) return 0;
    const char *firma = tabla[i].firma;
    if (strlen(firma) != strlen(args)) {
        fprintf(stderr, "Linea %d: %s espera %zu argumentos; recibio %zu.\n",
                linea, nombre, strlen(firma), strlen(args));
        ++errores_sem;
        return 0;
    }
    for (int k = 0; args[k]; ++k)
        if (args[k] == 'd' && firma[k] == 'i') {
            fprintf(stderr,
                    "Linea %d: %s, argumento %d: se esperaba int; se recibio double.\n",
                    linea, nombre, k + 1);
            ++errores_sem;
        }
    return tabla[i].tipo;
}

/* verifica que el tipo devuelto sea compatible con la firma de la funcion */
static void retorno(int tipo, int linea)
{
    if (actual < 0) return;
    int esperado = tabla[actual].tipo;
    if (esperado == INT && tipo == DOUBLE)
        error_sem(linea, tabla[actual].nombre, "return double en una funcion int");
    else if (tipo == 0)
        error_sem(linea, tabla[actual].nombre, "expresion de retorno invalida");
    /* int en funcion double: conversion implicita permitida, no es error */
}

/* calcula el tipo resultado de una operacion aritmetica */
static int operar(int a, char op, int b, int linea)
{
    int t = 0;
    if (a && b) {
        if (op == '%' && (a != INT || b != INT)) {
            fprintf(stderr, "Linea %d: %% requiere dos enteros.\n", linea);
            ++errores_sem;
        } else {
            t = (a == DOUBLE || b == DOUBLE) ? DOUBLE : INT;
        }
    }
    return t;
}

/* verifica que los operandos de una condicion sean numericos */
static void verificar_condicion(int tipo, int linea)
{
    if (tipo != INT && tipo != DOUBLE && tipo != 0)
        error_sem(linea, "condicion", "tipo no numerico en expresion condicional");
}

/* verifica una asignacion: protege constantes y chequea tipos */
static void asignar(const char *nombre, int tipo_expr, int linea)
{
    int i = resolver(nombre, 0, linea);
    if (i < 0) return; /* error ya reportado por resolver */
    if (tabla[i].es_const) {
        char msg[128];
        snprintf(msg, sizeof msg, "no se puede modificar la constante '%s'", nombre);
        error_sem(linea, nombre, msg);
        return;
    }
    /* double -> int implicito no permitido */
    if (tabla[i].tipo == INT && tipo_expr == DOUBLE)
        error_sem(linea, nombre, "asignacion de double a variable int");
}

/* imprime la tabla de simbolos y el resumen de errores */
static void imprimir_tabla(void)
{
    printf("\n");
    printf("TABLA DE SIMBOLOS\n");
    printf("%-20s %-12s %-8s %-20s %-8s %-8s\n",
           "Nombre", "Clase", "Tipo", "Ambito", "Aridad", "Const");
    printf("%-20s %-12s %-8s %-20s %-8s %-8s\n",
           "--------------------", "------------", "--------",
           "--------------------", "--------", "--------");

    for (int i = 0; i < n; ++i) {
        const char *clase  = tabla[i].funcion ? "funcion" : "variable";
        const char *tipo_s = tabla[i].tipo == INT    ? "int"    :
                             tabla[i].tipo == DOUBLE ? "double" : "?";
        char ambito_s[80];
        if (tabla[i].ambito == -1)
            strcpy(ambito_s, "global");
        else
            snprintf(ambito_s, sizeof ambito_s, "local(%s)",
                     tabla[tabla[i].ambito].nombre);

        char aridad_s[8];
        if (tabla[i].funcion)
            snprintf(aridad_s, sizeof aridad_s, "%d", (int)strlen(tabla[i].firma));
        else
            strcpy(aridad_s, "-");

        printf("%-20s %-12s %-8s %-20s %-8s %-8s\n",
               tabla[i].nombre, clase, tipo_s, ambito_s,
               aridad_s,
               tabla[i].es_const ? "si" : "no");
    }

    printf("\n");
    printf("RESUMEN DE ERRORES\n");
    printf("  Errores lexicos    : %d\n", errores_lex);
    printf("  Errores sintacticos: %d\n", errores_sin);
    printf("  Errores semanticos : %d\n", errores_sem);
    printf("  Total              : %d\n", errores_lex + errores_sin + errores_sem);
    printf("\n");
}

/* callback de bison cuando hay un error sintactico */
void yyerror(const char *mensaje)
{
    (void)mensaje;
    fprintf(stderr, "Linea %d: error sintactico.\n", yylloc.first_line);
    ++errores_sin;
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Uso: %s archivo.c\n", argv[0]);
        return 1;
    }
    yyin = fopen(argv[1], "r");
    if (!yyin) { perror(argv[1]); return 1; }
    int fallo = yyparse();
    fclose(yyin);
    int total = errores_lex + errores_sin + errores_sem;
    return (fallo && total == 0) ? 1 : (total > 0 ? 1 : 0);
}
