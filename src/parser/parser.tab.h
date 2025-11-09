

#ifndef YY_YY_PARSER_TAB_H_INCLUDED
# define YY_YY_PARSER_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token type.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    tconst = 258,
    telse = 259,
    tif = 260,
    tint = 261,
    treturn = 262,
    tvoid = 263,
    twhile = 264,
    tand = 265,
    tor = 266,
    taddAssign = 267,
    tsubAssign = 268,
    tmulAssign = 269,
    tdivAssign = 270,
    tmodAssign = 271,
    tfor = 272,
    tswitch = 273,
    tcase = 274,
    tdefault = 275,
    tbreak = 276,
    tcontinue = 277,
    TIFX = 278,
    tgreate = 279,
    tlesse = 280,
    tequal = 281,
    tnotequ = 282,
    tinc = 283,
    tdec = 284,
    uminus = 285,
    tident = 286,
    tnumber = 287
  };
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED

union YYSTYPE
{
#line 5 "parser.y" /* yacc.c:1909  */

    struct nodeType *node;
    int value;
    char* string;

#line 93 "parser.tab.h" /* yacc.c:1909  */
};

typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;

int yyparse (void);

#endif /* !YY_YY_PARSER_TAB_H_INCLUDED  */
