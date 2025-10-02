/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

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

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_TESTPARSER_TAB_H_INCLUDED
# define YY_YY_TESTPARSER_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 1
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    IDENTIFIER = 258,              /* IDENTIFIER  */
    CLASS_IDENTIFIER = 259,        /* CLASS_IDENTIFIER  */
    INT = 260,                     /* INT  */
    CHAR = 261,                    /* CHAR  */
    DOUBLE = 262,                  /* DOUBLE  */
    BOOLEAN = 263,                 /* BOOLEAN  */
    STRING = 264,                  /* STRING  */
    STRING_LITERAL = 265,          /* STRING_LITERAL  */
    NUM = 266,                     /* NUM  */
    CHAR_LITERAL = 267,            /* CHAR_LITERAL  */
    DOUBLE_LITERAL = 268,          /* DOUBLE_LITERAL  */
    TRUE = 269,                    /* TRUE  */
    FALSE = 270,                   /* FALSE  */
    PUBLIC = 271,                  /* PUBLIC  */
    PRIVATE = 272,                 /* PRIVATE  */
    CLASS = 273,                   /* CLASS  */
    VOID = 274,                    /* VOID  */
    NEW = 275,                     /* NEW  */
    SEMICOLON = 276,               /* SEMICOLON  */
    COLON = 277,                   /* COLON  */
    LBRACE = 278,                  /* LBRACE  */
    RBRACE = 279,                  /* RBRACE  */
    LPAREN = 280,                  /* LPAREN  */
    RPAREN = 281,                  /* RPAREN  */
    COMMA = 282,                   /* COMMA  */
    DOT = 283,                     /* DOT  */
    RETURN = 284,                  /* RETURN  */
    IF = 285,                      /* IF  */
    ELSE = 286,                    /* ELSE  */
    WHILE = 287,                   /* WHILE  */
    DO = 288,                      /* DO  */
    FOR = 289,                     /* FOR  */
    SWITCH = 290,                  /* SWITCH  */
    CASE = 291,                    /* CASE  */
    DEFAULT = 292,                 /* DEFAULT  */
    BREAK = 293,                   /* BREAK  */
    OUT_PRINT = 294,               /* OUT_PRINT  */
    ASSIGNMENT = 295,              /* ASSIGNMENT  */
    PLUS = 296,                    /* PLUS  */
    MINUS = 297,                   /* MINUS  */
    TIMES = 298,                   /* TIMES  */
    DIVIDE = 299,                  /* DIVIDE  */
    EQUALS = 300,                  /* EQUALS  */
    NOT_EQUALS = 301,              /* NOT_EQUALS  */
    GREATER = 302,                 /* GREATER  */
    LESS = 303,                    /* LESS  */
    AND = 304,                     /* AND  */
    OR = 305,                      /* OR  */
    ERROR = 306                    /* ERROR  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 243 "testparser.y"

    char *string;
    int number;  // For numerical and boolean values (not used here)

#line 120 "testparser.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_TESTPARSER_TAB_H_INCLUDED  */
