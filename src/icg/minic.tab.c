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
#line 1 "minic.y"
   
    #include <stdio.h>
    #include <string.h>
    #include <stdlib.h>
	#include "parser.h"
    #include "icg.h"
    #include "lexlog.h"

    int yylex(void);

    Node *root;
    extern FILE *yyin;


#line 86 "minic.tab.c"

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

#include "minic.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_tconst = 3,                     /* tconst  */
  YYSYMBOL_telse = 4,                      /* telse  */
  YYSYMBOL_tif = 5,                        /* tif  */
  YYSYMBOL_tint = 6,                       /* tint  */
  YYSYMBOL_tfloat = 7,                     /* tfloat  */
  YYSYMBOL_tchar = 8,                      /* tchar  */
  YYSYMBOL_tstring = 9,                    /* tstring  */
  YYSYMBOL_tbool = 10,                     /* tbool  */
  YYSYMBOL_ttrue = 11,                     /* ttrue  */
  YYSYMBOL_tfalse = 12,                    /* tfalse  */
  YYSYMBOL_tstruct = 13,                   /* tstruct  */
  YYSYMBOL_treturn = 14,                   /* treturn  */
  YYSYMBOL_tvoid = 15,                     /* tvoid  */
  YYSYMBOL_twhile = 16,                    /* twhile  */
  YYSYMBOL_tand = 17,                      /* tand  */
  YYSYMBOL_tor = 18,                       /* tor  */
  YYSYMBOL_taddAssign = 19,                /* taddAssign  */
  YYSYMBOL_tsubAssign = 20,                /* tsubAssign  */
  YYSYMBOL_tmulAssign = 21,                /* tmulAssign  */
  YYSYMBOL_tdivAssign = 22,                /* tdivAssign  */
  YYSYMBOL_tmodAssign = 23,                /* tmodAssign  */
  YYSYMBOL_tfor = 24,                      /* tfor  */
  YYSYMBOL_tarrow = 25,                    /* tarrow  */
  YYSYMBOL_tswitch = 26,                   /* tswitch  */
  YYSYMBOL_tcase = 27,                     /* tcase  */
  YYSYMBOL_tdefault = 28,                  /* tdefault  */
  YYSYMBOL_tbreak = 29,                    /* tbreak  */
  YYSYMBOL_tcontinue = 30,                 /* tcontinue  */
  YYSYMBOL_TIFX = 31,                      /* TIFX  */
  YYSYMBOL_tgreate = 32,                   /* tgreate  */
  YYSYMBOL_tlesse = 33,                    /* tlesse  */
  YYSYMBOL_tequal = 34,                    /* tequal  */
  YYSYMBOL_tnotequ = 35,                   /* tnotequ  */
  YYSYMBOL_36_ = 36,                       /* '>'  */
  YYSYMBOL_37_ = 37,                       /* '<'  */
  YYSYMBOL_38_ = 38,                       /* '+'  */
  YYSYMBOL_39_ = 39,                       /* '-'  */
  YYSYMBOL_40_ = 40,                       /* '*'  */
  YYSYMBOL_41_ = 41,                       /* '/'  */
  YYSYMBOL_42_ = 42,                       /* '%'  */
  YYSYMBOL_tinc = 43,                      /* tinc  */
  YYSYMBOL_tdec = 44,                      /* tdec  */
  YYSYMBOL_uminus = 45,                    /* uminus  */
  YYSYMBOL_tident = 46,                    /* tident  */
  YYSYMBOL_tnumber = 47,                   /* tnumber  */
  YYSYMBOL_tfloatnumber = 48,              /* tfloatnumber  */
  YYSYMBOL_tchar_literal = 49,             /* tchar_literal  */
  YYSYMBOL_tstring_literal = 50,           /* tstring_literal  */
  YYSYMBOL_51_ = 51,                       /* '{'  */
  YYSYMBOL_52_ = 52,                       /* '}'  */
  YYSYMBOL_53_ = 53,                       /* ';'  */
  YYSYMBOL_54_ = 54,                       /* '('  */
  YYSYMBOL_55_ = 55,                       /* ')'  */
  YYSYMBOL_56_ = 56,                       /* ','  */
  YYSYMBOL_57_ = 57,                       /* '='  */
  YYSYMBOL_58_ = 58,                       /* '['  */
  YYSYMBOL_59_ = 59,                       /* ']'  */
  YYSYMBOL_60_ = 60,                       /* ':'  */
  YYSYMBOL_61_ = 61,                       /* '!'  */
  YYSYMBOL_62_ = 62,                       /* '&'  */
  YYSYMBOL_63_ = 63,                       /* '.'  */
  YYSYMBOL_YYACCEPT = 64,                  /* $accept  */
  YYSYMBOL_mini_c = 65,                    /* mini_c  */
  YYSYMBOL_translation_unit = 66,          /* translation_unit  */
  YYSYMBOL_external_dcl = 67,              /* external_dcl  */
  YYSYMBOL_function_def = 68,              /* function_def  */
  YYSYMBOL_function_header = 69,           /* function_header  */
  YYSYMBOL_dcl_spec = 70,                  /* dcl_spec  */
  YYSYMBOL_dcl_specifiers = 71,            /* dcl_specifiers  */
  YYSYMBOL_dcl_specifier = 72,             /* dcl_specifier  */
  YYSYMBOL_type_qualifier = 73,            /* type_qualifier  */
  YYSYMBOL_type_specifier = 74,            /* type_specifier  */
  YYSYMBOL_struct_specifier = 75,          /* struct_specifier  */
  YYSYMBOL_struct_type_def = 76,           /* struct_type_def  */
  YYSYMBOL_struct_fields = 77,             /* struct_fields  */
  YYSYMBOL_struct_field = 78,              /* struct_field  */
  YYSYMBOL_function_name = 79,             /* function_name  */
  YYSYMBOL_formal_param = 80,              /* formal_param  */
  YYSYMBOL_opt_formal_param = 81,          /* opt_formal_param  */
  YYSYMBOL_formal_param_list = 82,         /* formal_param_list  */
  YYSYMBOL_param_dcl = 83,                 /* param_dcl  */
  YYSYMBOL_compound_st = 84,               /* compound_st  */
  YYSYMBOL_opt_dcl_list = 85,              /* opt_dcl_list  */
  YYSYMBOL_declaration_list = 86,          /* declaration_list  */
  YYSYMBOL_declaration = 87,               /* declaration  */
  YYSYMBOL_init_dcl_list = 88,             /* init_dcl_list  */
  YYSYMBOL_init_declarator = 89,           /* init_declarator  */
  YYSYMBOL_declarator = 90,                /* declarator  */
  YYSYMBOL_opt_number = 91,                /* opt_number  */
  YYSYMBOL_opt_stat_list = 92,             /* opt_stat_list  */
  YYSYMBOL_statement_list = 93,            /* statement_list  */
  YYSYMBOL_statement = 94,                 /* statement  */
  YYSYMBOL_expression_st = 95,             /* expression_st  */
  YYSYMBOL_opt_expression = 96,            /* opt_expression  */
  YYSYMBOL_loop_st = 97,                   /* loop_st  */
  YYSYMBOL_condition_st = 98,              /* condition_st  */
  YYSYMBOL_flow_st = 99,                   /* flow_st  */
  YYSYMBOL_if_st = 100,                    /* if_st  */
  YYSYMBOL_while_st = 101,                 /* while_st  */
  YYSYMBOL_return_st = 102,                /* return_st  */
  YYSYMBOL_for_st = 103,                   /* for_st  */
  YYSYMBOL_for_dcl = 104,                  /* for_dcl  */
  YYSYMBOL_for_dcl_list = 105,             /* for_dcl_list  */
  YYSYMBOL_for_exp = 106,                  /* for_exp  */
  YYSYMBOL_for_inc = 107,                  /* for_inc  */
  YYSYMBOL_for_inc_list = 108,             /* for_inc_list  */
  YYSYMBOL_continue_st = 109,              /* continue_st  */
  YYSYMBOL_break_st = 110,                 /* break_st  */
  YYSYMBOL_switch_st = 111,                /* switch_st  */
  YYSYMBOL_switch_list = 112,              /* switch_list  */
  YYSYMBOL_switch_compound = 113,          /* switch_compound  */
  YYSYMBOL_case_list = 114,                /* case_list  */
  YYSYMBOL_switch_case = 115,              /* switch_case  */
  YYSYMBOL_expression = 116,               /* expression  */
  YYSYMBOL_assignment_exp = 117,           /* assignment_exp  */
  YYSYMBOL_logical_or_exp = 118,           /* logical_or_exp  */
  YYSYMBOL_logical_and_exp = 119,          /* logical_and_exp  */
  YYSYMBOL_equality_exp = 120,             /* equality_exp  */
  YYSYMBOL_relational_exp = 121,           /* relational_exp  */
  YYSYMBOL_additive_exp = 122,             /* additive_exp  */
  YYSYMBOL_multiplicative_exp = 123,       /* multiplicative_exp  */
  YYSYMBOL_unary_exp = 124,                /* unary_exp  */
  YYSYMBOL_postfix_exp = 125,              /* postfix_exp  */
  YYSYMBOL_opt_actual_param = 126,         /* opt_actual_param  */
  YYSYMBOL_actual_param = 127,             /* actual_param  */
  YYSYMBOL_actual_param_list = 128,        /* actual_param_list  */
  YYSYMBOL_primary_exp = 129               /* primary_exp  */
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
#define YYFINAL  23
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   277

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  64
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  66
/* YYNRULES -- Number of rules.  */
#define YYNRULES  153
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  240

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   298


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
       2,     2,     2,    61,     2,     2,     2,    42,    62,     2,
      54,    55,    40,    38,    56,    39,    63,    41,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    60,    53,
      37,    57,    36,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    58,     2,    59,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    51,     2,    52,     2,     2,     2,     2,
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
      35,    43,    44,    45,    46,    47,    48,    49,    50
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_uint8 yyrline[] =
{
       0,    43,    43,    44,    45,    46,    47,    48,    49,    50,
      51,    52,    53,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    69,    70,
      71,    72,    73,    74,    75,    76,    77,    78,    79,    80,
      81,    82,    83,    84,    85,    86,    87,    88,    89,    90,
      91,    92,    93,    94,    95,    96,    97,    98,    99,   100,
     101,   102,   103,   104,   105,   106,   107,   108,   109,   110,
     111,   112,   113,   114,   115,   116,   117,   118,   119,   120,
     121,   122,   123,   124,   125,   126,   127,   128,   129,   130,
     131,   132,   133,   134,   135,   136,   137,   138,   139,   140,
     141,   142,   143,   144,   145,   146,   147,   148,   149,   150,
     151,   152,   153,   154,   155,   156,   157,   158,   159,   160,
     161,   162,   163,   164,   165,   166,   167,   168,   169,   170,
     171,   172,   173,   174,   175,   176,   177,   178,   179,   180,
     181,   182,   183,   184,   185,   186,   187,   188,   189,   190,
     191,   192,   193,   194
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
  "\"end of file\"", "error", "\"invalid token\"", "tconst", "telse",
  "tif", "tint", "tfloat", "tchar", "tstring", "tbool", "ttrue", "tfalse",
  "tstruct", "treturn", "tvoid", "twhile", "tand", "tor", "taddAssign",
  "tsubAssign", "tmulAssign", "tdivAssign", "tmodAssign", "tfor", "tarrow",
  "tswitch", "tcase", "tdefault", "tbreak", "tcontinue", "TIFX", "tgreate",
  "tlesse", "tequal", "tnotequ", "'>'", "'<'", "'+'", "'-'", "'*'", "'/'",
  "'%'", "tinc", "tdec", "uminus", "tident", "tnumber", "tfloatnumber",
  "tchar_literal", "tstring_literal", "'{'", "'}'", "';'", "'('", "')'",
  "','", "'='", "'['", "']'", "':'", "'!'", "'&'", "'.'", "$accept",
  "mini_c", "translation_unit", "external_dcl", "function_def",
  "function_header", "dcl_spec", "dcl_specifiers", "dcl_specifier",
  "type_qualifier", "type_specifier", "struct_specifier",
  "struct_type_def", "struct_fields", "struct_field", "function_name",
  "formal_param", "opt_formal_param", "formal_param_list", "param_dcl",
  "compound_st", "opt_dcl_list", "declaration_list", "declaration",
  "init_dcl_list", "init_declarator", "declarator", "opt_number",
  "opt_stat_list", "statement_list", "statement", "expression_st",
  "opt_expression", "loop_st", "condition_st", "flow_st", "if_st",
  "while_st", "return_st", "for_st", "for_dcl", "for_dcl_list", "for_exp",
  "for_inc", "for_inc_list", "continue_st", "break_st", "switch_st",
  "switch_list", "switch_compound", "case_list", "switch_case",
  "expression", "assignment_exp", "logical_or_exp", "logical_and_exp",
  "equality_exp", "relational_exp", "additive_exp", "multiplicative_exp",
  "unary_exp", "postfix_exp", "opt_actual_param", "actual_param",
  "actual_param_list", "primary_exp", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-117)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-109)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      58,  -117,  -117,  -117,  -117,  -117,  -117,   -38,  -117,    17,
      58,  -117,  -117,   -20,   -30,   204,  -117,  -117,  -117,  -117,
    -117,  -117,   -11,  -117,  -117,   204,  -117,     8,   -39,    18,
      -6,  -117,    34,    52,  -117,   262,    16,   140,   204,  -117,
    -117,    53,   204,  -117,  -117,    16,    10,  -117,    62,    36,
    -117,    44,    66,  -117,  -117,   212,    96,   101,   103,    57,
     100,   212,   212,   212,   212,  -117,  -117,  -117,  -117,  -117,
     212,   212,   212,  -117,   113,   140,  -117,  -117,   114,  -117,
    -117,  -117,  -117,  -117,  -117,  -117,  -117,  -117,  -117,  -117,
    -117,   156,   158,    35,    86,    56,   131,     6,   105,  -117,
    -117,  -117,   117,    16,   122,   125,  -117,  -117,  -117,  -117,
    -117,  -117,  -117,  -117,   129,   132,  -117,   212,   139,   212,
     212,    16,  -117,  -117,  -117,  -117,  -117,  -117,   123,  -117,
    -117,  -117,  -117,  -117,   212,   212,   212,   212,   212,   212,
     212,   212,   212,   212,   212,   212,   212,   212,   212,   212,
     212,   212,   212,   149,  -117,  -117,   212,   212,   150,  -117,
    -117,  -117,   204,  -117,  -117,   143,  -117,   144,   147,   153,
    -117,   160,  -117,   158,  -117,    35,    86,    86,    56,    56,
      56,    56,   131,   131,  -117,  -117,  -117,  -117,  -117,  -117,
    -117,  -117,  -117,  -117,  -117,   165,  -117,   169,   146,  -117,
    -117,   192,   192,   212,   212,   175,  -117,   212,  -117,   223,
    -117,   176,   156,    99,  -117,   110,  -117,   192,   212,   181,
     170,   -14,  -117,    85,  -117,  -117,   178,   188,  -117,   174,
    -117,  -117,  -117,   140,  -117,   192,   212,  -117,  -117,  -117
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       0,    15,    16,    18,    19,    20,    21,     0,    17,     0,
       2,     3,     5,     0,     0,    10,    11,    13,    14,    22,
       7,     6,    23,     1,     4,    37,     8,     0,    51,     0,
       0,    41,    43,     0,    12,     0,     0,    56,    36,    38,
      50,    54,    31,     9,    40,     0,     0,    23,     0,     0,
      25,    51,     0,   151,   152,    66,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   146,   147,   148,   149,   150,
       0,     0,     0,    59,     0,    55,    57,    60,     0,    62,
      61,    63,    69,    68,    71,    67,    72,    73,    70,    65,
     100,   101,   108,   110,   112,   115,   120,   123,   127,   134,
      39,    53,     0,     0,     0,    30,    32,    42,    48,    49,
      44,    45,    46,    47,     0,     0,    26,     0,     0,     0,
      80,     0,    91,    90,   128,   133,   130,   131,     0,   129,
     132,    35,    58,    64,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   137,   138,   142,     0,     0,    52,
      34,    29,     0,    27,    24,     0,    77,     0,     0,    79,
      82,     0,   153,   109,   123,   111,   113,   114,   118,   119,
     116,   117,   121,   122,   124,   125,   126,   103,   104,   105,
     106,   107,   102,   140,   144,     0,   141,   143,     0,   139,
      33,    66,    66,    85,     0,     0,   136,     0,   135,    74,
      76,     0,    83,    84,    81,     0,   145,    66,    87,     0,
       0,     0,    94,    66,    97,    75,     0,    86,    88,     0,
      99,    92,    93,    95,    96,    66,     0,    98,    78,    89
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -117,  -117,  -117,   227,  -117,  -117,   -18,  -117,   230,  -117,
     -26,  -117,  -117,  -117,   198,  -117,  -117,  -117,  -117,    87,
     235,  -117,  -117,    14,  -117,   205,   -73,  -117,  -117,    40,
     -75,  -117,   202,  -117,  -117,  -117,  -117,  -117,  -117,  -117,
    -117,  -117,  -117,  -117,  -117,  -117,  -117,  -117,  -117,    43,
    -117,    42,   -64,  -115,    64,  -116,   141,     4,   -34,    19,
     -60,  -117,  -117,  -117,  -117,  -117
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    49,    50,    29,    43,   104,   105,   106,
      73,    37,    38,    21,    30,    31,    32,   102,    74,    75,
      76,    77,    78,    79,    80,    81,    82,    83,    84,    85,
     168,   169,   211,   226,   227,    86,    87,    88,   221,   222,
     223,   224,    89,    90,    91,    92,    93,    94,    95,    96,
      97,    98,   195,   196,   197,    99
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
     132,   124,   125,   126,   127,   170,   128,    36,    22,    48,
      27,   129,   130,   219,   220,   -28,    28,    23,   173,    41,
      36,   108,   109,    48,   103,   147,   148,   149,   150,   151,
     160,    25,   187,   188,   189,   190,   191,   192,   231,    39,
      35,   194,     2,     3,     4,     5,     6,    44,   171,    33,
      45,     8,   100,   165,    40,   167,    27,   110,   111,   112,
     113,     1,    51,   152,     2,     3,     4,     5,     6,   136,
     137,     7,    42,     8,   174,   174,   174,   174,   174,   174,
     174,   174,   174,   174,   184,   185,   186,   213,   115,   214,
      52,    46,   216,   198,   142,   143,    53,    54,    47,    55,
     101,    56,    41,   228,   178,   179,   180,   181,   114,    57,
     122,    58,   219,   220,    59,    60,   135,  -108,   138,   139,
     117,   239,   140,   141,    61,    62,   209,   210,    63,    64,
     153,    65,    66,    67,    68,    69,    25,   219,   220,    70,
     176,   177,   225,   174,   103,    52,    71,    72,   154,   155,
     119,    53,    54,   123,    55,   120,    56,   121,   132,   156,
     238,   182,   183,   157,    57,   131,    58,   133,   158,    59,
      60,   144,   145,   146,   134,   135,   159,   161,   172,    61,
      62,   162,   163,    63,    64,   164,    65,    66,    67,    68,
      69,    25,   166,   -66,    70,   193,   199,    52,   201,   202,
     203,    71,    72,    53,    54,   208,    55,     1,    56,   204,
       2,     3,     4,     5,     6,   205,    57,    33,    58,     8,
     206,    59,    60,    53,    54,   207,   215,   217,   229,   218,
     230,    61,    62,   235,   237,    63,    64,    24,    65,    66,
      67,    68,    69,    25,   236,    34,    70,   116,    26,   200,
     107,    61,    62,    71,    72,    63,    64,   118,    65,    66,
      67,    68,    69,   233,   232,   234,    70,   212,     2,     3,
       4,     5,     6,    71,    72,    33,   175,     8
};

static const yytype_uint8 yycheck[] =
{
      75,    61,    62,    63,    64,   120,    70,    25,    46,    35,
      40,    71,    72,    27,    28,    54,    46,     0,   134,    58,
      38,    11,    12,    49,    42,    19,    20,    21,    22,    23,
     103,    51,   147,   148,   149,   150,   151,   152,    52,    25,
      51,   156,     6,     7,     8,     9,    10,    53,   121,    13,
      56,    15,    38,   117,    46,   119,    40,    47,    48,    49,
      50,     3,    46,    57,     6,     7,     8,     9,    10,    34,
      35,    13,    54,    15,   134,   135,   136,   137,   138,   139,
     140,   141,   142,   143,   144,   145,   146,   203,    52,   204,
       5,    57,   207,   157,    38,    39,    11,    12,    46,    14,
      47,    16,    58,   218,   138,   139,   140,   141,    46,    24,
      53,    26,    27,    28,    29,    30,    17,    18,    32,    33,
      54,   236,    36,    37,    39,    40,   201,   202,    43,    44,
      25,    46,    47,    48,    49,    50,    51,    27,    28,    54,
     136,   137,   217,   203,   162,     5,    61,    62,    43,    44,
      54,    11,    12,    53,    14,    54,    16,    54,   233,    54,
     235,   142,   143,    58,    24,    52,    26,    53,    63,    29,
      30,    40,    41,    42,    18,    17,    59,    55,    55,    39,
      40,    56,    53,    43,    44,    53,    46,    47,    48,    49,
      50,    51,    53,    53,    54,    46,    46,     5,    55,    55,
      53,    61,    62,    11,    12,    59,    14,     3,    16,    56,
       6,     7,     8,     9,    10,    55,    24,    13,    26,    15,
      55,    29,    30,    11,    12,    56,    51,     4,    47,    53,
      60,    39,    40,    55,    60,    43,    44,    10,    46,    47,
      48,    49,    50,    51,    56,    15,    54,    49,    13,   162,
      45,    39,    40,    61,    62,    43,    44,    55,    46,    47,
      48,    49,    50,   223,   221,   223,    54,   203,     6,     7,
       8,     9,    10,    61,    62,    13,   135,    15
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,     3,     6,     7,     8,     9,    10,    13,    15,    65,
      66,    67,    68,    69,    70,    71,    72,    73,    74,    75,
      76,    87,    46,     0,    67,    51,    84,    40,    46,    79,
      88,    89,    90,    13,    72,    51,    70,    85,    86,    87,
      46,    58,    54,    80,    53,    56,    57,    46,    74,    77,
      78,    46,     5,    11,    12,    14,    16,    24,    26,    29,
      30,    39,    40,    43,    44,    46,    47,    48,    49,    50,
      54,    61,    62,    84,    92,    93,    94,    95,    96,    97,
      98,    99,   100,   101,   102,   103,   109,   110,   111,   116,
     117,   118,   119,   120,   121,   122,   123,   124,   125,   129,
      87,    47,    91,    70,    81,    82,    83,    89,    11,    12,
      47,    48,    49,    50,    46,    52,    78,    54,    96,    54,
      54,    54,    53,    53,   124,   124,   124,   124,   116,   124,
     124,    52,    94,    53,    18,    17,    34,    35,    32,    33,
      36,    37,    38,    39,    40,    41,    42,    19,    20,    21,
      22,    23,    57,    25,    43,    44,    54,    58,    63,    59,
      90,    55,    56,    53,    53,   116,    53,   116,   104,   105,
     117,    90,    55,   119,   124,   120,   121,   121,   122,   122,
     122,   122,   123,   123,   124,   124,   124,   117,   117,   117,
     117,   117,   117,    46,   117,   126,   127,   128,   116,    46,
      83,    55,    55,    53,    56,    55,    55,    56,    59,    94,
      94,   106,   118,   119,   117,    51,   117,     4,    53,    27,
      28,   112,   113,   114,   115,    94,   107,   108,   117,    47,
      60,    52,   113,    93,   115,    55,    56,    60,    94,   117
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_uint8 yyr1[] =
{
       0,    64,    65,    66,    66,    67,    67,    67,    68,    69,
      70,    71,    71,    72,    72,    73,    74,    74,    74,    74,
      74,    74,    74,    75,    76,    77,    77,    78,    79,    80,
      81,    81,    82,    82,    83,    84,    85,    85,    86,    86,
      87,    88,    88,    89,    89,    89,    89,    89,    89,    89,
      90,    90,    90,    91,    91,    92,    92,    93,    93,    94,
      94,    94,    94,    94,    95,    96,    96,    97,    97,    98,
      98,    99,    99,    99,   100,   100,   101,   102,   103,   104,
     104,   105,   105,   106,   106,   106,   107,   107,   108,   108,
     109,   110,   111,   112,   112,   113,   114,   114,   115,   115,
     116,   117,   117,   117,   117,   117,   117,   117,   118,   118,
     119,   119,   120,   120,   120,   121,   121,   121,   121,   121,
     122,   122,   122,   123,   123,   123,   123,   124,   124,   124,
     124,   124,   124,   124,   125,   125,   125,   125,   125,   125,
     125,   126,   126,   127,   128,   128,   129,   129,   129,   129,
     129,   129,   129,   129
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     1,     2,     1,     1,     1,     2,     3,
       1,     1,     2,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     2,     6,     1,     2,     3,     1,     3,
       1,     0,     1,     3,     2,     4,     1,     0,     1,     2,
       3,     1,     3,     1,     3,     3,     3,     3,     3,     3,
       2,     1,     4,     1,     0,     1,     0,     1,     2,     1,
       1,     1,     1,     1,     2,     1,     0,     1,     1,     1,
       1,     1,     1,     1,     5,     7,     5,     3,     9,     1,
       0,     3,     1,     1,     1,     0,     1,     0,     1,     3,
       2,     2,     7,     2,     1,     2,     2,     1,     3,     2,
       1,     1,     3,     3,     3,     3,     3,     3,     1,     3,
       1,     3,     1,     3,     3,     1,     3,     3,     3,     3,
       1,     3,     3,     1,     3,     3,     3,     1,     2,     2,
       2,     2,     2,     2,     1,     4,     4,     2,     2,     3,
       3,     1,     0,     1,     1,     3,     1,     1,     1,     1,
       1,     1,     1,     3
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
  case 2: /* mini_c: translation_unit  */
#line 43 "minic.y"
                                                            {root = buildTree(PROGRAM, (yyvsp[0].node));}
#line 1395 "minic.tab.c"
    break;

  case 3: /* translation_unit: external_dcl  */
#line 44 "minic.y"
                                                            { (yyval.node) = (yyvsp[0].node);}
#line 1401 "minic.tab.c"
    break;

  case 4: /* translation_unit: translation_unit external_dcl  */
#line 45 "minic.y"
                                                            {appendNext((yyvsp[-1].node), (yyvsp[0].node)); (yyval.node) = (yyvsp[-1].node);}
#line 1407 "minic.tab.c"
    break;

  case 5: /* external_dcl: function_def  */
#line 46 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1413 "minic.tab.c"
    break;

  case 6: /* external_dcl: declaration  */
#line 47 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1419 "minic.tab.c"
    break;

  case 7: /* external_dcl: struct_type_def  */
#line 48 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1425 "minic.tab.c"
    break;

  case 8: /* function_def: function_header compound_st  */
#line 49 "minic.y"
                                                            {appendNext((yyvsp[-1].node), (yyvsp[0].node)); (yyval.node) = buildTree(FUNC_DEF, (yyvsp[-1].node));}
#line 1431 "minic.tab.c"
    break;

  case 9: /* function_header: dcl_spec function_name formal_param  */
#line 50 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[-1].node)); appendNext((yyvsp[-1].node), (yyvsp[0].node)); (yyval.node) = buildTree(FUNC_HEAD, (yyvsp[-2].node));}
#line 1437 "minic.tab.c"
    break;

  case 10: /* dcl_spec: dcl_specifiers  */
#line 51 "minic.y"
                                                            {(yyval.node) = buildTree(DCL_SPEC, (yyvsp[0].node));}
#line 1443 "minic.tab.c"
    break;

  case 11: /* dcl_specifiers: dcl_specifier  */
#line 52 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1449 "minic.tab.c"
    break;

  case 12: /* dcl_specifiers: dcl_specifiers dcl_specifier  */
#line 53 "minic.y"
                                                            {appendNext((yyvsp[-1].node), (yyvsp[0].node)); (yyval.node) = (yyvsp[-1].node);}
#line 1455 "minic.tab.c"
    break;

  case 13: /* dcl_specifier: type_qualifier  */
#line 54 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1461 "minic.tab.c"
    break;

  case 14: /* dcl_specifier: type_specifier  */
#line 55 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1467 "minic.tab.c"
    break;

  case 15: /* type_qualifier: tconst  */
#line 56 "minic.y"
                                                            {(yyval.node) = buildTree(CONST_TYPE, NULL);}
#line 1473 "minic.tab.c"
    break;

  case 16: /* type_specifier: tint  */
#line 57 "minic.y"
                                                            {(yyval.node) = buildTree(INT_TYPE, NULL);}
#line 1479 "minic.tab.c"
    break;

  case 17: /* type_specifier: tvoid  */
#line 58 "minic.y"
                                                            {(yyval.node) = buildTree(VOID_TYPE, NULL);}
#line 1485 "minic.tab.c"
    break;

  case 18: /* type_specifier: tfloat  */
#line 59 "minic.y"
                                                            {(yyval.node) = buildTree(FLOAT_TYPE, NULL);}
#line 1491 "minic.tab.c"
    break;

  case 19: /* type_specifier: tchar  */
#line 60 "minic.y"
                                                            {(yyval.node) = buildTree(CHAR_TYPE, NULL);}
#line 1497 "minic.tab.c"
    break;

  case 20: /* type_specifier: tstring  */
#line 61 "minic.y"
                                                            {(yyval.node) = buildTree(STRING_TYPE, NULL);}
#line 1503 "minic.tab.c"
    break;

  case 21: /* type_specifier: tbool  */
#line 62 "minic.y"
                                                            {(yyval.node) = buildTree(BOOL_TYPE, NULL);}
#line 1509 "minic.tab.c"
    break;

  case 22: /* type_specifier: struct_specifier  */
#line 63 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1515 "minic.tab.c"
    break;

  case 23: /* struct_specifier: tstruct tident  */
#line 64 "minic.y"
                                                            {(yyval.node) = buildTree(STRUCT_TYPE, buildNode(IDENT, (yyvsp[0].string)));}
#line 1521 "minic.tab.c"
    break;

  case 24: /* struct_type_def: tstruct tident '{' struct_fields '}' ';'  */
#line 65 "minic.y"
                                                            {Node *nameNode = buildNode(IDENT, (yyvsp[-4].string)); appendNext(nameNode, (yyvsp[-2].node)); (yyval.node) = buildTree(STRUCT_DCL, nameNode);}
#line 1527 "minic.tab.c"
    break;

  case 25: /* struct_fields: struct_field  */
#line 66 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1533 "minic.tab.c"
    break;

  case 26: /* struct_fields: struct_fields struct_field  */
#line 67 "minic.y"
                                                            {appendNext((yyvsp[-1].node), (yyvsp[0].node)); (yyval.node) = (yyvsp[-1].node);}
#line 1539 "minic.tab.c"
    break;

  case 27: /* struct_field: type_specifier tident ';'  */
#line 68 "minic.y"
                                                            {appendNext((yyvsp[-2].node), buildNode(IDENT, (yyvsp[-1].string))); (yyval.node) = buildTree(DCL, (yyvsp[-2].node));}
#line 1545 "minic.tab.c"
    break;

  case 28: /* function_name: tident  */
#line 69 "minic.y"
                                                            {(yyval.node) = buildNode(IDENT, (yyvsp[0].string)); }
#line 1551 "minic.tab.c"
    break;

  case 29: /* formal_param: '(' opt_formal_param ')'  */
#line 70 "minic.y"
                                                            {(yyval.node) = buildTree(FORMAL_PARA, (yyvsp[-1].node));}
#line 1557 "minic.tab.c"
    break;

  case 30: /* opt_formal_param: formal_param_list  */
#line 71 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1563 "minic.tab.c"
    break;

  case 31: /* opt_formal_param: %empty  */
#line 72 "minic.y"
                                                                                {(yyval.node) = NULL;}
#line 1569 "minic.tab.c"
    break;

  case 32: /* formal_param_list: param_dcl  */
#line 73 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1575 "minic.tab.c"
    break;

  case 33: /* formal_param_list: formal_param_list ',' param_dcl  */
#line 74 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node));  (yyval.node) = (yyvsp[-2].node);}
#line 1581 "minic.tab.c"
    break;

  case 34: /* param_dcl: dcl_spec declarator  */
#line 75 "minic.y"
                                                            {appendNext((yyvsp[-1].node), (yyvsp[0].node)); (yyval.node) = buildTree(PARAM_DCL, (yyvsp[-1].node));}
#line 1587 "minic.tab.c"
    break;

  case 35: /* compound_st: '{' opt_dcl_list opt_stat_list '}'  */
#line 76 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[-1].node)); (yyval.node) = buildTree(COMPOUND_ST, (yyvsp[-2].node));}
#line 1593 "minic.tab.c"
    break;

  case 36: /* opt_dcl_list: declaration_list  */
#line 77 "minic.y"
                                                            {(yyval.node) = buildTree(DCL_LIST, (yyvsp[0].node));}
#line 1599 "minic.tab.c"
    break;

  case 37: /* opt_dcl_list: %empty  */
#line 78 "minic.y"
                                                            {(yyval.node) = buildTree(DCL_LIST, NULL);}
#line 1605 "minic.tab.c"
    break;

  case 38: /* declaration_list: declaration  */
#line 79 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1611 "minic.tab.c"
    break;

  case 39: /* declaration_list: declaration_list declaration  */
#line 80 "minic.y"
                                                            {appendNext((yyvsp[-1].node), (yyvsp[0].node)); (yyval.node) = (yyvsp[-1].node);}
#line 1617 "minic.tab.c"
    break;

  case 40: /* declaration: dcl_spec init_dcl_list ';'  */
#line 81 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[-1].node)); (yyval.node) = buildTree(DCL, (yyvsp[-2].node));}
#line 1623 "minic.tab.c"
    break;

  case 41: /* init_dcl_list: init_declarator  */
#line 82 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1629 "minic.tab.c"
    break;

  case 42: /* init_dcl_list: init_dcl_list ',' init_declarator  */
#line 83 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = (yyvsp[-2].node);}
#line 1635 "minic.tab.c"
    break;

  case 43: /* init_declarator: declarator  */
#line 84 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1641 "minic.tab.c"
    break;

  case 44: /* init_declarator: declarator '=' tnumber  */
#line 85 "minic.y"
                                                            {appendNext((yyvsp[-2].node)->son, buildNode(NUMBER, (yyvsp[0].string))); (yyval.node) = (yyvsp[-2].node);}
#line 1647 "minic.tab.c"
    break;

  case 45: /* init_declarator: declarator '=' tfloatnumber  */
#line 86 "minic.y"
                                                            {appendNext((yyvsp[-2].node)->son, buildNode(FLOAT_NUMBER, (yyvsp[0].string))); (yyval.node) = (yyvsp[-2].node);}
#line 1653 "minic.tab.c"
    break;

  case 46: /* init_declarator: declarator '=' tchar_literal  */
#line 87 "minic.y"
                                                            {appendNext((yyvsp[-2].node)->son, buildNode(CHAR_LITERAL, (yyvsp[0].string))); (yyval.node) = (yyvsp[-2].node);}
#line 1659 "minic.tab.c"
    break;

  case 47: /* init_declarator: declarator '=' tstring_literal  */
#line 88 "minic.y"
                                                            {appendNext((yyvsp[-2].node)->son, buildNode(STRING_LITERAL, (yyvsp[0].string))); (yyval.node) = (yyvsp[-2].node);}
#line 1665 "minic.tab.c"
    break;

  case 48: /* init_declarator: declarator '=' ttrue  */
#line 89 "minic.y"
                                                            {appendNext((yyvsp[-2].node)->son, buildNode(BOOL_LITERAL, "1")); (yyval.node) = (yyvsp[-2].node);}
#line 1671 "minic.tab.c"
    break;

  case 49: /* init_declarator: declarator '=' tfalse  */
#line 90 "minic.y"
                                                            {appendNext((yyvsp[-2].node)->son, buildNode(BOOL_LITERAL, "0")); (yyval.node) = (yyvsp[-2].node);}
#line 1677 "minic.tab.c"
    break;

  case 50: /* declarator: '*' tident  */
#line 91 "minic.y"
                                                            {Node* ptr = buildTree(POINTER_VAR, buildNode(IDENT, (yyvsp[0].string))); (yyval.node) = buildTree(DCL_ITEM, ptr);}
#line 1683 "minic.tab.c"
    break;

  case 51: /* declarator: tident  */
#line 92 "minic.y"
                                                            {Node* ptr = buildTree(SIMPLE_VAR, buildNode(IDENT, (yyvsp[0].string))); (yyval.node) = buildTree(DCL_ITEM, ptr);}
#line 1689 "minic.tab.c"
    break;

  case 52: /* declarator: tident '[' opt_number ']'  */
#line 93 "minic.y"
                                                            {Node* ptr = buildNode(IDENT, (yyvsp[-3].string)); appendNext(ptr, (yyvsp[-1].node)); (yyval.node) = buildTree(DCL_ITEM, buildTree(ARRAY_VAR, ptr));}
#line 1695 "minic.tab.c"
    break;

  case 53: /* opt_number: tnumber  */
#line 94 "minic.y"
                                                            {(yyval.node) = buildNode(NUMBER, (yyvsp[0].string));}
#line 1701 "minic.tab.c"
    break;

  case 54: /* opt_number: %empty  */
#line 95 "minic.y"
                                                            {(yyval.node) = NULL;}
#line 1707 "minic.tab.c"
    break;

  case 55: /* opt_stat_list: statement_list  */
#line 96 "minic.y"
                                                            {(yyval.node) = buildTree(STAT_LIST, (yyvsp[0].node));}
#line 1713 "minic.tab.c"
    break;

  case 56: /* opt_stat_list: %empty  */
#line 97 "minic.y"
                                                            {(yyval.node) = NULL; }
#line 1719 "minic.tab.c"
    break;

  case 57: /* statement_list: statement  */
#line 98 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1725 "minic.tab.c"
    break;

  case 58: /* statement_list: statement_list statement  */
#line 99 "minic.y"
                                                            {appendNext((yyvsp[-1].node), (yyvsp[0].node)); (yyval.node) = (yyvsp[-1].node);}
#line 1731 "minic.tab.c"
    break;

  case 59: /* statement: compound_st  */
#line 100 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1737 "minic.tab.c"
    break;

  case 60: /* statement: expression_st  */
#line 101 "minic.y"
                                                                {(yyval.node) = (yyvsp[0].node);}
#line 1743 "minic.tab.c"
    break;

  case 61: /* statement: condition_st  */
#line 102 "minic.y"
                                                                {(yyval.node) = (yyvsp[0].node);}
#line 1749 "minic.tab.c"
    break;

  case 62: /* statement: loop_st  */
#line 103 "minic.y"
                                                                {(yyval.node) = (yyvsp[0].node);}
#line 1755 "minic.tab.c"
    break;

  case 63: /* statement: flow_st  */
#line 104 "minic.y"
                                                                {(yyval.node) = (yyvsp[0].node);}
#line 1761 "minic.tab.c"
    break;

  case 64: /* expression_st: opt_expression ';'  */
#line 105 "minic.y"
                                                            {(yyval.node) = buildTree(EXP_ST, (yyvsp[-1].node));}
#line 1767 "minic.tab.c"
    break;

  case 65: /* opt_expression: expression  */
#line 106 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1773 "minic.tab.c"
    break;

  case 66: /* opt_expression: %empty  */
#line 107 "minic.y"
                                                            {(yyval.node) = NULL;}
#line 1779 "minic.tab.c"
    break;

  case 67: /* loop_st: for_st  */
#line 108 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1785 "minic.tab.c"
    break;

  case 68: /* loop_st: while_st  */
#line 109 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1791 "minic.tab.c"
    break;

  case 69: /* condition_st: if_st  */
#line 110 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1797 "minic.tab.c"
    break;

  case 70: /* condition_st: switch_st  */
#line 111 "minic.y"
                                                                {(yyval.node) = (yyvsp[0].node);}
#line 1803 "minic.tab.c"
    break;

  case 71: /* flow_st: return_st  */
#line 112 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1809 "minic.tab.c"
    break;

  case 72: /* flow_st: continue_st  */
#line 113 "minic.y"
                                                                {(yyval.node) = (yyvsp[0].node);}
#line 1815 "minic.tab.c"
    break;

  case 73: /* flow_st: break_st  */
#line 114 "minic.y"
                                                                {(yyval.node) = (yyvsp[0].node);}
#line 1821 "minic.tab.c"
    break;

  case 74: /* if_st: tif '(' expression ')' statement  */
#line 115 "minic.y"
                                                               {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = buildTree(IF_ST, (yyvsp[-2].node));}
#line 1827 "minic.tab.c"
    break;

  case 75: /* if_st: tif '(' expression ')' statement telse statement  */
#line 116 "minic.y"
                                                                     {appendNext((yyvsp[-4].node), (yyvsp[-2].node)); appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = buildTree(IF_ELSE_ST, (yyvsp[-4].node));}
#line 1833 "minic.tab.c"
    break;

  case 76: /* while_st: twhile '(' expression ')' statement  */
#line 117 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = buildTree(WHILE_ST, (yyvsp[-2].node));}
#line 1839 "minic.tab.c"
    break;

  case 77: /* return_st: treturn opt_expression ';'  */
#line 118 "minic.y"
                                                            {(yyval.node) = buildTree(RETURN_ST, (yyvsp[-1].node));}
#line 1845 "minic.tab.c"
    break;

  case 78: /* for_st: tfor '(' for_dcl ';' for_exp ';' for_inc ')' statement  */
#line 119 "minic.y"
                                                                            {appendNext((yyvsp[-6].node), (yyvsp[-4].node));appendNext((yyvsp[-4].node), (yyvsp[-2].node));appendNext((yyvsp[-2].node), (yyvsp[0].node));(yyval.node) = buildTree(FOR_ST,(yyvsp[-6].node));}
#line 1851 "minic.tab.c"
    break;

  case 79: /* for_dcl: for_dcl_list  */
#line 120 "minic.y"
                                                            {(yyval.node) = buildTree(FOR_DCL, (yyvsp[0].node));}
#line 1857 "minic.tab.c"
    break;

  case 80: /* for_dcl: %empty  */
#line 121 "minic.y"
                                                                {(yyval.node) = buildTree(FOR_DCL,NULL); }
#line 1863 "minic.tab.c"
    break;

  case 81: /* for_dcl_list: for_dcl_list ',' assignment_exp  */
#line 122 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node));(yyval.node) = (yyvsp[-2].node);}
#line 1869 "minic.tab.c"
    break;

  case 82: /* for_dcl_list: assignment_exp  */
#line 123 "minic.y"
                                                                {(yyval.node) = (yyvsp[0].node);}
#line 1875 "minic.tab.c"
    break;

  case 83: /* for_exp: logical_or_exp  */
#line 124 "minic.y"
                                                            {(yyval.node) = buildTree(FOR_EXP, (yyvsp[0].node));}
#line 1881 "minic.tab.c"
    break;

  case 84: /* for_exp: logical_and_exp  */
#line 125 "minic.y"
                                                            {(yyval.node) = buildTree(FOR_EXP, (yyvsp[0].node));}
#line 1887 "minic.tab.c"
    break;

  case 85: /* for_exp: %empty  */
#line 126 "minic.y"
                                                                {(yyval.node) = buildTree(FOR_EXP, NULL); }
#line 1893 "minic.tab.c"
    break;

  case 86: /* for_inc: for_inc_list  */
#line 127 "minic.y"
                                                            {(yyval.node) = buildTree(FOR_INC, (yyvsp[0].node));}
#line 1899 "minic.tab.c"
    break;

  case 87: /* for_inc: %empty  */
#line 128 "minic.y"
                                                                { (yyval.node) = buildTree(FOR_INC,NULL); }
#line 1905 "minic.tab.c"
    break;

  case 88: /* for_inc_list: assignment_exp  */
#line 129 "minic.y"
                                                            { (yyval.node) = (yyvsp[0].node); }
#line 1911 "minic.tab.c"
    break;

  case 89: /* for_inc_list: for_inc_list ',' assignment_exp  */
#line 130 "minic.y"
                                                                {appendNext((yyvsp[-2].node), (yyvsp[0].node));(yyval.node) = (yyvsp[-2].node);}
#line 1917 "minic.tab.c"
    break;

  case 90: /* continue_st: tcontinue ';'  */
#line 131 "minic.y"
                                                           {(yyval.node) = buildTree(CONTINUE_ST,NULL);}
#line 1923 "minic.tab.c"
    break;

  case 91: /* break_st: tbreak ';'  */
#line 132 "minic.y"
                                                            {(yyval.node) = buildTree(BREAK_ST, NULL);}
#line 1929 "minic.tab.c"
    break;

  case 92: /* switch_st: tswitch '(' declarator ')' '{' switch_list '}'  */
#line 133 "minic.y"
                                                                        {appendNext((yyvsp[-4].node), (yyvsp[-1].node));(yyval.node) = buildTree(SWITCH_ST, (yyvsp[-4].node));}
#line 1935 "minic.tab.c"
    break;

  case 93: /* switch_list: switch_list switch_compound  */
#line 134 "minic.y"
                                                            {appendNext((yyvsp[-1].node), (yyvsp[0].node));}
#line 1941 "minic.tab.c"
    break;

  case 94: /* switch_list: switch_compound  */
#line 135 "minic.y"
                                                                {(yyval.node) = (yyvsp[0].node);}
#line 1947 "minic.tab.c"
    break;

  case 95: /* switch_compound: case_list statement_list  */
#line 136 "minic.y"
                                                            {Node *p = buildTree(CASE_EXP,(yyvsp[0].node)); Node *q = buildTree(CASE_LST,(yyvsp[-1].node)); appendNext(q, p); (yyval.node) = q;}
#line 1953 "minic.tab.c"
    break;

  case 96: /* case_list: case_list switch_case  */
#line 137 "minic.y"
                                                            {appendNext((yyvsp[-1].node), (yyvsp[0].node));}
#line 1959 "minic.tab.c"
    break;

  case 97: /* case_list: switch_case  */
#line 138 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1965 "minic.tab.c"
    break;

  case 98: /* switch_case: tcase tnumber ':'  */
#line 139 "minic.y"
                                                            {Node * son = buildNode(NUMBER, (yyvsp[-1].string)); (yyval.node) = buildTree(CASE_ST, son);}
#line 1971 "minic.tab.c"
    break;

  case 99: /* switch_case: tdefault ':'  */
#line 140 "minic.y"
                                                                {(yyval.node) = buildTree(DEFAULT_ST, NULL);}
#line 1977 "minic.tab.c"
    break;

  case 100: /* expression: assignment_exp  */
#line 141 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1983 "minic.tab.c"
    break;

  case 101: /* assignment_exp: logical_or_exp  */
#line 142 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 1989 "minic.tab.c"
    break;

  case 102: /* assignment_exp: unary_exp '=' assignment_exp  */
#line 143 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = buildTree(ASSIGN_OP, (yyvsp[-2].node));}
#line 1995 "minic.tab.c"
    break;

  case 103: /* assignment_exp: unary_exp taddAssign assignment_exp  */
#line 144 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = buildTree(ADD_ASSIGN, (yyvsp[-2].node));}
#line 2001 "minic.tab.c"
    break;

  case 104: /* assignment_exp: unary_exp tsubAssign assignment_exp  */
#line 145 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = buildTree(SUB_ASSIGN, (yyvsp[-2].node));}
#line 2007 "minic.tab.c"
    break;

  case 105: /* assignment_exp: unary_exp tmulAssign assignment_exp  */
#line 146 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = buildTree(MUL_ASSIGN, (yyvsp[-2].node));}
#line 2013 "minic.tab.c"
    break;

  case 106: /* assignment_exp: unary_exp tdivAssign assignment_exp  */
#line 147 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = buildTree(DIV_ASSIGN, (yyvsp[-2].node));}
#line 2019 "minic.tab.c"
    break;

  case 107: /* assignment_exp: unary_exp tmodAssign assignment_exp  */
#line 148 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = buildTree(MOD_ASSIGN, (yyvsp[-2].node));}
#line 2025 "minic.tab.c"
    break;

  case 108: /* logical_or_exp: logical_and_exp  */
#line 149 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 2031 "minic.tab.c"
    break;

  case 109: /* logical_or_exp: logical_or_exp tor logical_and_exp  */
#line 150 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = buildTree(LOGICAL_OR, (yyvsp[-2].node));}
#line 2037 "minic.tab.c"
    break;

  case 110: /* logical_and_exp: equality_exp  */
#line 151 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 2043 "minic.tab.c"
    break;

  case 111: /* logical_and_exp: logical_and_exp tand equality_exp  */
#line 152 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = buildTree(LOGICAL_AND, (yyvsp[-2].node));}
#line 2049 "minic.tab.c"
    break;

  case 112: /* equality_exp: relational_exp  */
#line 153 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 2055 "minic.tab.c"
    break;

  case 113: /* equality_exp: equality_exp tequal relational_exp  */
#line 154 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = buildTree(EQ, (yyvsp[-2].node));}
#line 2061 "minic.tab.c"
    break;

  case 114: /* equality_exp: equality_exp tnotequ relational_exp  */
#line 155 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = buildTree(NE, (yyvsp[-2].node));}
#line 2067 "minic.tab.c"
    break;

  case 115: /* relational_exp: additive_exp  */
#line 156 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 2073 "minic.tab.c"
    break;

  case 116: /* relational_exp: relational_exp '>' additive_exp  */
#line 157 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = buildTree(GT, (yyvsp[-2].node));}
#line 2079 "minic.tab.c"
    break;

  case 117: /* relational_exp: relational_exp '<' additive_exp  */
#line 158 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = buildTree(LT, (yyvsp[-2].node));}
#line 2085 "minic.tab.c"
    break;

  case 118: /* relational_exp: relational_exp tgreate additive_exp  */
#line 159 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = buildTree(GE, (yyvsp[-2].node));}
#line 2091 "minic.tab.c"
    break;

  case 119: /* relational_exp: relational_exp tlesse additive_exp  */
#line 160 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = buildTree(LE, (yyvsp[-2].node));}
#line 2097 "minic.tab.c"
    break;

  case 120: /* additive_exp: multiplicative_exp  */
#line 161 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 2103 "minic.tab.c"
    break;

  case 121: /* additive_exp: additive_exp '+' multiplicative_exp  */
#line 162 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = buildTree(ADD, (yyvsp[-2].node));}
#line 2109 "minic.tab.c"
    break;

  case 122: /* additive_exp: additive_exp '-' multiplicative_exp  */
#line 163 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = buildTree(SUB, (yyvsp[-2].node));}
#line 2115 "minic.tab.c"
    break;

  case 123: /* multiplicative_exp: unary_exp  */
#line 164 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 2121 "minic.tab.c"
    break;

  case 124: /* multiplicative_exp: multiplicative_exp '*' unary_exp  */
#line 165 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = buildTree(MUL, (yyvsp[-2].node));}
#line 2127 "minic.tab.c"
    break;

  case 125: /* multiplicative_exp: multiplicative_exp '/' unary_exp  */
#line 166 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = buildTree(DIV, (yyvsp[-2].node));}
#line 2133 "minic.tab.c"
    break;

  case 126: /* multiplicative_exp: multiplicative_exp '%' unary_exp  */
#line 167 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = buildTree(REMAINDER, (yyvsp[-2].node));}
#line 2139 "minic.tab.c"
    break;

  case 127: /* unary_exp: postfix_exp  */
#line 168 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 2145 "minic.tab.c"
    break;

  case 128: /* unary_exp: '-' unary_exp  */
#line 169 "minic.y"
                                                            {(yyval.node) = buildTree(UNARY_MINUS, (yyvsp[0].node));}
#line 2151 "minic.tab.c"
    break;

  case 129: /* unary_exp: '!' unary_exp  */
#line 170 "minic.y"
                                                            {(yyval.node) = buildTree(LOGICAL_NOT, (yyvsp[0].node));}
#line 2157 "minic.tab.c"
    break;

  case 130: /* unary_exp: tinc unary_exp  */
#line 171 "minic.y"
                                                            {(yyval.node) = buildTree(PRE_INC, (yyvsp[0].node));}
#line 2163 "minic.tab.c"
    break;

  case 131: /* unary_exp: tdec unary_exp  */
#line 172 "minic.y"
                                                            {(yyval.node) = buildTree(PRE_DEC, (yyvsp[0].node));}
#line 2169 "minic.tab.c"
    break;

  case 132: /* unary_exp: '&' unary_exp  */
#line 173 "minic.y"
                                                            {(yyval.node) = buildTree(ADDRESS_OF, (yyvsp[0].node));}
#line 2175 "minic.tab.c"
    break;

  case 133: /* unary_exp: '*' unary_exp  */
#line 174 "minic.y"
                                                            {(yyval.node) = buildTree(DEREFERENCE, (yyvsp[0].node));}
#line 2181 "minic.tab.c"
    break;

  case 134: /* postfix_exp: primary_exp  */
#line 175 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 2187 "minic.tab.c"
    break;

  case 135: /* postfix_exp: postfix_exp '[' expression ']'  */
#line 176 "minic.y"
                                                            {appendNext((yyvsp[-3].node), (yyvsp[-1].node)); (yyval.node) = buildTree(INDEX, (yyvsp[-3].node));}
#line 2193 "minic.tab.c"
    break;

  case 136: /* postfix_exp: postfix_exp '(' opt_actual_param ')'  */
#line 177 "minic.y"
                                                            {appendNext((yyvsp[-3].node), (yyvsp[-1].node)); (yyval.node) = buildTree(CALL, (yyvsp[-3].node));}
#line 2199 "minic.tab.c"
    break;

  case 137: /* postfix_exp: postfix_exp tinc  */
#line 178 "minic.y"
                                                            {(yyval.node) = buildTree(POST_INC, (yyvsp[-1].node));}
#line 2205 "minic.tab.c"
    break;

  case 138: /* postfix_exp: postfix_exp tdec  */
#line 179 "minic.y"
                                                            {(yyval.node) = buildTree(POST_DEC, (yyvsp[-1].node));}
#line 2211 "minic.tab.c"
    break;

  case 139: /* postfix_exp: postfix_exp '.' tident  */
#line 180 "minic.y"
                                                            {appendNext((yyvsp[-2].node), buildNode(IDENT, (yyvsp[0].string))); (yyval.node) = buildTree(DOT_ACCESS, (yyvsp[-2].node));}
#line 2217 "minic.tab.c"
    break;

  case 140: /* postfix_exp: postfix_exp tarrow tident  */
#line 181 "minic.y"
                                                            {appendNext((yyvsp[-2].node), buildNode(IDENT, (yyvsp[0].string))); (yyval.node) = buildTree(ARROW_ACCESS, (yyvsp[-2].node));}
#line 2223 "minic.tab.c"
    break;

  case 141: /* opt_actual_param: actual_param  */
#line 182 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 2229 "minic.tab.c"
    break;

  case 142: /* opt_actual_param: %empty  */
#line 183 "minic.y"
                                                            {(yyval.node) = NULL; }
#line 2235 "minic.tab.c"
    break;

  case 143: /* actual_param: actual_param_list  */
#line 184 "minic.y"
                                                            {(yyval.node) = buildTree(ACTUAL_PARAM, (yyvsp[0].node));}
#line 2241 "minic.tab.c"
    break;

  case 144: /* actual_param_list: assignment_exp  */
#line 185 "minic.y"
                                                            {(yyval.node) = (yyvsp[0].node);}
#line 2247 "minic.tab.c"
    break;

  case 145: /* actual_param_list: actual_param_list ',' assignment_exp  */
#line 186 "minic.y"
                                                            {appendNext((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = (yyvsp[-2].node);}
#line 2253 "minic.tab.c"
    break;

  case 146: /* primary_exp: tident  */
#line 187 "minic.y"
                                                            {(yyval.node) = buildNode(IDENT, (yyvsp[0].string));}
#line 2259 "minic.tab.c"
    break;

  case 147: /* primary_exp: tnumber  */
#line 188 "minic.y"
                                                            {(yyval.node) = buildNode(NUMBER, (yyvsp[0].string));}
#line 2265 "minic.tab.c"
    break;

  case 148: /* primary_exp: tfloatnumber  */
#line 189 "minic.y"
                                                            {(yyval.node) = buildNode(FLOAT_NUMBER, (yyvsp[0].string));}
#line 2271 "minic.tab.c"
    break;

  case 149: /* primary_exp: tchar_literal  */
#line 190 "minic.y"
                                                            {(yyval.node) = buildNode(CHAR_LITERAL, (yyvsp[0].string));}
#line 2277 "minic.tab.c"
    break;

  case 150: /* primary_exp: tstring_literal  */
#line 191 "minic.y"
                                                            {(yyval.node) = buildNode(STRING_LITERAL, (yyvsp[0].string));}
#line 2283 "minic.tab.c"
    break;

  case 151: /* primary_exp: ttrue  */
#line 192 "minic.y"
                                                            {(yyval.node) = buildNode(BOOL_LITERAL, "1");}
#line 2289 "minic.tab.c"
    break;

  case 152: /* primary_exp: tfalse  */
#line 193 "minic.y"
                                                            {(yyval.node) = buildNode(BOOL_LITERAL, "0");}
#line 2295 "minic.tab.c"
    break;

  case 153: /* primary_exp: '(' expression ')'  */
#line 194 "minic.y"
                                                            {(yyval.node) = (yyvsp[-1].node);}
#line 2301 "minic.tab.c"
    break;


#line 2305 "minic.tab.c"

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

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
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

#line 195 "minic.y"


Node* parse(FILE *mcFile)
{
    yyin = mcFile;
    do{
        yyparse();
    } while(!feof(yyin));

    return root;
}

int main(int argc, char *argv[]) {
    Node *root;
    FILE *inFile;
    FILE *astFile;
    FILE *ucoFile;
    char filename[256];
    char baseFilename[256];
    char lexFilename[256];
    char astFilename[256];
    char ucoFilename[256];
    char *dotPos;
    
    // Copy original filename
    strcpy(filename, argv[1]);
    
    // Extract base filename (without extension)
    strcpy(baseFilename, filename);
    dotPos = strrchr(baseFilename, '.');
    if (dotPos != NULL) {
        *dotPos = '\0';
    }
	
    if((inFile = fopen(filename, "r")) == NULL){
        printf("File path error: Invalid file path(%s).\n", filename);
        return -1;
    }
    
    // Generate .lex filename
    sprintf(lexFilename, "%s.lex", baseFilename);
    if((lexFile = fopen(lexFilename, "w")) == NULL){
        printf("Making lex file error: Don't make lex file.\n");
        fclose(inFile);
        return -1;
    }
    
    // Write header to .lex file
    fprintf(lexFile, "=== Lexical Analysis Output ===\n");
    fprintf(lexFile, "Source File: %s\n", filename);
    fprintf(lexFile, "================================\n\n");
    
    // Generate .ast filename
    sprintf(astFilename, "%s.ast", baseFilename);
    if((astFile = fopen(astFilename, "w"))==NULL){
        printf("Making ast file error: Don't make ast file.\n");
        fclose(inFile);
        fclose(lexFile);
        return -1;
    }
    
    // Generate .uco filename
    sprintf(ucoFilename, "%s.uco", baseFilename);
    if((ucoFile = fopen(ucoFilename, "w"))==NULL){
        printf("Making uco file error: Don't make uco file.\n");
        fclose(inFile);
        fclose(lexFile);
        fclose(astFile);
        return -1;
    }
	
    root = parse(inFile);
    printTree(root, 0, astFile);
    codeGen(root, ucoFile);
	    
    fclose(inFile);
    fclose(lexFile);
    fclose(astFile);
    fclose(ucoFile);
    
    printf("Compilation successful!\n");
    printf("  - Lexical analysis: %s\n", lexFilename);
    printf("  - AST output: %s\n", astFilename);
    printf("  - Ucode output: %s\n", ucoFilename);
    
    return 0;
}
