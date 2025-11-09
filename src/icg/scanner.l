%{
	#include "minic.tab.h"
	#include "lexlog.h"
	char* toString(char* temp);
%}
%%
"const"		{ logToken(tconst, yytext); return(tconst); }
"else"		{ logToken(telse, yytext); return(telse); }
"if"		{ logToken(tif, yytext); return(tif); }
"int"		{ logToken(tint, yytext); return(tint); }
"return"	{ logToken(treturn, yytext); return(treturn); }
"float"		{ logToken(tfloat, yytext); return(tfloat); }
"char"		{ logToken(tchar, yytext); return(tchar); }
"string"	{ logToken(tstring, yytext); return(tstring); }
"bool"		{ logToken(tbool, yytext); return(tbool); }
"true"		{ logToken(ttrue, yytext); return(ttrue); }
"false"		{ logToken(tfalse, yytext); return(tfalse); }
"struct"	{ logToken(tstruct, yytext); return(tstruct); }
"void"		{ logToken(tvoid, yytext); return(tvoid); }
"while"		{ logToken(twhile, yytext); return(twhile); }
"=="		{ logToken(tequal, yytext); return(tequal); }
"!="		{ logToken(tnotequ, yytext); return(tnotequ); }
"<="		{ logToken(tlesse, yytext); return(tlesse); }
">="		{ logToken(tgreate, yytext); return(tgreate); }
"->"		{ logToken(tarrow, yytext); return(tarrow); }
"&&"		{ logToken(tand, yytext); return(tand); }
"||"		{ logToken(tor, yytext); return(tor); }
"++"		{ logToken(tinc, yytext); return(tinc); }
"--"		{ logToken(tdec, yytext); return(tdec); }
"+="		{ logToken(taddAssign, yytext); return(taddAssign); }
"-="		{ logToken(tsubAssign, yytext); return(tsubAssign); }
"*="		{ logToken(tmulAssign, yytext); return(tmulAssign); }
"/="		{ logToken(tdivAssign, yytext); return(tdivAssign); }
"%="		{ logToken(tmodAssign, yytext); return(tmodAssign); }
"for"		{ logToken(tfor, yytext); return(tfor); }
"switch"	{ logToken(tswitch, yytext); return(tswitch); }
"case"		{ logToken(tcase, yytext); return(tcase); }
"default"	{ logToken(tdefault, yytext); return(tdefault); }
"break"		{ logToken(tbreak, yytext); return(tbreak); }
"continue"	{ logToken(tcontinue, yytext); return(tcontinue); }

[A-Za-z_][A-Za-z0-9_]*		{ 
	yylval.string = toString(yytext); 
	logToken(tident, yytext);
	return(tident); 
}
[1-9][0-9]*|0([0-7]+|(x|X)[0-9A-Fa-f]*)?	{ 
	yylval.string = toString(yytext); 
	logToken(tnumber, yytext);
	return(tnumber); 
}
[0-9]+\.[0-9]+([eE][+-]?[0-9]+)?|[0-9]+[eE][+-]?[0-9]+	{
	yylval.string = toString(yytext);
	logToken(tfloatnumber, yytext);
	return(tfloatnumber);
}
'([^'\\]|\\.|\\[0-7]{1,3}|\\x[0-9A-Fa-f]+)'	{
	yylval.string = toString(yytext);
	logToken(tchar_literal, yytext);
	return(tchar_literal);
}
\"([^\"\\]|\\.)*\"	{
	yylval.string = toString(yytext);
	logToken(tstring_literal, yytext);
	return(tstring_literal);
}
"/*"([^*]|\*+[^*/])*\**"*/"		;
"//".*							;
[ \t\n]							;
.			{ logToken(yytext[0], yytext); return(yytext[0]); }
%%

int yywrap() {
	return 1;
}
