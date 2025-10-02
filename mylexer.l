%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "testparser.tab.h" // Ensure this matches the Bison output header name
%}

%option yylineno

%%

"public"       { printf("TOKEN: PUBLIC\n"); return PUBLIC; }
"class"        { printf("TOKEN: CLASS\n"); return CLASS; }
"int"          { printf("TOKEN: INT\n"); return INT; }
"char"         { printf("TOKEN: CHAR\n"); return CHAR; }
"double"       { printf("TOKEN: DOUBLE\n"); return DOUBLE; }
"boolean"      { printf("TOKEN: BOOLEAN\n"); return BOOLEAN; }
"string"       { printf("TOKEN: STRING\n"); return STRING; }
"new"          { printf("TOKEN: NEW\n"); return NEW; }
"return"       { printf("TOKEN: RETURN\n"); return RETURN; }
"if"           { printf("TOKEN: IF\n"); return IF; }
"else"         { printf("TOKEN: ELSE\n"); return ELSE; }
"while"        { printf("TOKEN: WHILE\n"); return WHILE; }
"do"           { printf("TOKEN: DO\n"); return DO; }
"for"          { printf("TOKEN: FOR\n"); return FOR; }
"switch"       { printf("TOKEN: SWITCH\n"); return SWITCH; }
"case"         { printf("TOKEN: CASE\n"); return CASE; }
"default"      { printf("TOKEN: DEFAULT\n"); return DEFAULT; }
"break"        { printf("TOKEN: BREAK\n"); return BREAK; }
"out_print"    { printf("TOKEN: OUT_PRINT\n"); return OUT_PRINT; }
"true"         { printf("TOKEN: TRUE\n"); return TRUE; }
"false"        { printf("TOKEN: FALSE\n"); return FALSE; }
"private"      { printf("TOKEN: PRIVATE\n"); return PRIVATE; }
"void"         { printf("TOKEN: VOID\n"); return VOID; }

[A-Z][a-zA-Z0-9_]* { printf("TOKEN: CLASS_IDENTIFIER (%s)\n", yytext); yylval.string = strdup(yytext); return CLASS_IDENTIFIER; }
[a-z_][a-zA-Z0-9_]* { printf("TOKEN: IDENTIFIER (%s)\n", yytext); yylval.string = strdup(yytext); return IDENTIFIER; }
[0-9]+                 { printf("TOKEN: NUM (%s)\n", yytext); yylval.number = atoi(yytext); return NUM; }
[0-9]+(\.[0-9]+)?[dD]  { printf("TOKEN: DOUBLE_LITERAL (%s)\n", yytext); yylval.string = strdup(yytext); return DOUBLE_LITERAL; }
'([^'\\]|\\[nrt\'\\])' { printf("TOKEN: CHAR_LITERAL (%s)\n", yytext); yylval.string = strdup(yytext); return CHAR_LITERAL; }
\"[^\"]*\"             { printf("TOKEN: STRING_LITERAL (%s)\n", yytext); yylval.string = strdup(yytext); return STRING_LITERAL; }

[ \t\n\r]+             { /* Ignore whitespace */ }
"//".*                 { /* Ignore single-line comments */ }
"/*"([^*]|(\*+[^*/]))*"*/" { /* Ignore multi-line comments */ }

"("                   { printf("TOKEN: LPAREN\n"); return LPAREN; }
")"                   { printf("TOKEN: RPAREN\n"); return RPAREN; }
"{"                   { printf("TOKEN: LBRACE\n"); return LBRACE; }
"}"                   { printf("TOKEN: RBRACE\n"); return RBRACE; }
","                   { printf("TOKEN: COMMA\n"); return COMMA; }
":"                   { printf("TOKEN: COLON\n"); return COLON; }  
";"                   { printf("TOKEN: SEMICOLON\n"); return SEMICOLON; }
"="                   { printf("TOKEN: ASSIGNMENT\n"); return ASSIGNMENT; }
"."                   { printf("TOKEN: DOT\n"); return DOT; }
"+"                   { printf("TOKEN: PLUS\n"); return PLUS; }
"-"                   { printf("TOKEN: MINUS\n"); return MINUS; }
"*"                   { printf("TOKEN: TIMES\n"); return TIMES; }
"/"                   { printf("TOKEN: DIVIDE\n"); return DIVIDE; }
"=="                  { printf("TOKEN: EQUALS\n"); return EQUALS; }
"!="                  { printf("TOKEN: NOT_EQUALS\n"); return NOT_EQUALS; }
">"                   { printf("TOKEN: GREATER\n"); return GREATER; }
"<"                   { printf("TOKEN: LESS\n"); return LESS; }
"&&"                  { printf("TOKEN: AND\n"); return AND; }
"||"                  { printf("TOKEN: OR\n"); return OR; }

.                     { fprintf(stderr, "Unexpected character: %s\n", yytext); return ERROR; }

%%

int yywrap(void) {
    return 1;
}
