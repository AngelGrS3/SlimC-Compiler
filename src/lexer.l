%option noyywrap noinput nounput yylineno
%{
#include <string.h>
#include "parser.tab.h"
#define YY_USER_ACTION yylloc.first_line = yylineno;

extern int errores_lex;
%}

ID      [a-zA-Z_][a-zA-Z_0-9]*
D       [0-9]
EXP     [eE][+-]?{D}+
REAL    ({D}+"."{D}*|"."{D}+)({EXP})?|{D}+{EXP}

%%

"//"[^\n]*                              ;
"/*"([^*]|\*+[^*/])*\*+"/"             ;

"#include"[ \t]*"<"[a-zA-Z0-9_./]+">"  return CABECERA;
"#define"                               return DEFINE;

"int"                                   return INT;
"double"                                return DOUBLE;
"float"                                 return FLOAT;
"char"                                  return CHAR;
"void"                                  return VOID;
"const"                                 return CONST;
"return"                                return RETURN;
"main"                                  return MAIN;
"printf"                                return PRINTF;
"if"                                    return IF;
"else"                                  return ELSE;
"while"                                 return WHILE;
"for"                                   return FOR;
"break"                                 return BREAK;
"continue"                              return CONTINUE;

{REAL}                                  return DECIMAL;
{D}+                                    return ENTERO;
\"([^\"\\\n]|\\.)*\"                    return TEXTO;

{ID}                                    {
                                            if ((size_t)yyleng >= sizeof yylval.nombre) return INVALIDO;
                                            strcpy(yylval.nombre, yytext);
                                            return ID;
                                        }

"=="                                    return EQ;
"!="                                    return NEQ;
"<="                                    return LE;
">="                                    return GE;
"&&"                                    return AND;
"||"                                    return OR;
"<"                                     return '<';
">"                                     return '>';
"!"                                     return '!';

[ \t\r\n]+                              ;

.                                       return (unsigned char)yytext[0];
%%
