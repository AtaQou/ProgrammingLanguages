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
#line 1 "testparser.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>  // For usleep() function


#define MAX_TABLE_SIZE 100
#define MAX_STACK_SIZE 100

// Structure for storing variable information
typedef struct {
    char *variable_name; // Variable name
    char *method_name;   // Method name if inside a method, otherwise NULL
    char *class_name;    // Class name
    char *scope;         // Public or private
    char *type;
} VariableEntry;

// Structure for storing method information
typedef struct {
    char *method_name;   // Method name
    char *class_name;    // Class name
    char *scope;         // Public or private
} MethodEntry;

typedef struct {
    char *object_name;  // Name of the object
    char *class_name;   // Name of the class the object belongs to
} ObjectEntry;

// Tables (Arrays of structures)
VariableEntry variables_table[MAX_TABLE_SIZE];
MethodEntry methods_table[MAX_TABLE_SIZE];
ObjectEntry object_table[MAX_TABLE_SIZE];

// Table counters (to track the number of entries)
int variable_count = 0;
int method_count = 0;
int object_count = 0;  

char *currentClass = NULL;
char *currentMethod = NULL;
char *current_type_specifier = NULL;
char *current_scope = "private"; // Default scope

char *class_stack[MAX_STACK_SIZE];  
int class_stack_top = -1; 

void pushClass(const char *class_name) {
    if (class_stack_top < MAX_STACK_SIZE - 1) {
        class_stack[++class_stack_top] = strdup(class_name);  // Push the class onto the stack
        printf("Pushed class: %s onto the stack\n", class_name); // Debug print
    } else {
        printf("Error: Class stack overflow.\n");
    }
}

char* popClass() {
    if (class_stack_top >= 0) {
        class_stack[class_stack_top--] = NULL;  // Remove the class from the stack
        char *class_name = class_stack[class_stack_top];  // Get the top class
        return class_name;  // Return the popped class name
    } else {
        printf("Error: Class stack underflow.\n");
        return NULL;
    }
}

// Functions to add entries to tables
void addVariableEntry(char *variable_name, char *method_name, char *class_name, char *scope, char *type) {
    if (variable_count < MAX_TABLE_SIZE) {
        variables_table[variable_count].variable_name = strdup(variable_name);
        variables_table[variable_count].method_name = method_name ? strdup(method_name) : NULL;
        variables_table[variable_count].class_name = strdup(currentClass); // Always use currentClass
        variables_table[variable_count].scope = strdup(scope);
        variables_table[variable_count].type = strdup(type); 
        printf("Added Variable: %s, Method: %s, Class: %s, Scope: %s, Type: %s\n", 
            variable_name, 
            method_name ? method_name : "NULL", 
            currentClass,  // Use currentClass
            scope,
            type);
        variable_count++;
    } else {
        printf("Error: Variable table is full.\n");
    }
}

void addMethodEntry(char *method_name, char *class_name, char *scope) {
    if (method_count < MAX_TABLE_SIZE) {
        printf("Current class after push: %s\n", currentClass);
        methods_table[method_count].method_name = strdup(method_name);
        methods_table[method_count].class_name = strdup(class_name);
        methods_table[method_count].scope = strdup(scope);
        printf("Added Method: %s, Class: %s, Scope: %s\n", 
            method_name, 
            class_name, 
            scope);
        method_count++;
    } else {
        printf("Error: Method table is full.\n");
    }
}

void addObjectEntry(char *object_name, char *class_name) {
    if (object_count < MAX_TABLE_SIZE) {
        object_table[object_count].object_name = strdup(object_name);
        object_table[object_count].class_name = strdup(class_name);

        printf("Added Object: %s, Class: %s\n", object_name, class_name);
        object_count++;
    } else {
        printf("Error: Object table is full.\n");
    }
}

VariableEntry *findVariable(const char *varName, const char *currentMethod, const char *currentClass) {
    for (int i = 0; i < variable_count; i++) {
        if ((strcmp(variables_table[i].variable_name, varName) == 0 && (strcmp(variables_table[i].scope, "public") == 0)) ||
            strcmp(variables_table[i].variable_name, varName) == 0 &&
            (variables_table[i].method_name == NULL || strcmp(variables_table[i].method_name, currentMethod) == 0) &&
            strcmp(variables_table[i].class_name, currentClass) == 0) {
            return &variables_table[i];  // Return pointer to the matched variable entry
        }
    }
    return NULL;  // Return NULL if variable not found
}

MethodEntry *findMethod(const char *methodName, const char *currentClass) {
    for (int i = 0; i < method_count; i++) {
        if ((strcmp(methods_table[i].method_name, methodName) == 0) && (strcmp(methods_table[i].class_name, currentClass) == 0  || strcmp(methods_table[i].scope, "public") == 0)) {
            return &methods_table[i];  // Return pointer to the matched method entry
        }
    }
    return NULL;  // Return NULL if method not found
}

int findAndCheckVariable(const char *varName, const char *currentMethod, const char *currentClass) {
    VariableEntry *var = findVariable(varName, currentMethod, currentClass);
    
    if (var == NULL) {
        return 0;  // Variable not found
    }

    if (strcmp(var->scope, "private") == 0 && strcmp(var->class_name, currentClass) != 0) {
    printf("Error: Variable is private");
    return 0;  // Access to private variable denied
    }
    current_type_specifier = var->type;
    return 1;  // Variable found and accessible
}

int findAndCheckMethod(const char *methodName, const char *currentClass) {
    MethodEntry *method = findMethod(methodName, currentClass);
    
    if (method == NULL) {
        printf("Error: Method '%s' is not defined in class '%s'.\n", methodName, currentClass);
        return 0;  // Method not found
    }

    if (strcmp(method->scope, "private") == 0 && strcmp(method->class_name, currentClass) != 0){
        printf("Error: Method '%s' is private and cannot be accessed outside class '%s'.\n", methodName, currentClass);
        return 0;  // Access to private method denied
    }

    return 1;  // Method found and accessible
}

int checkExpressionType(const char *expected_type, const char *expression_type) {
    // Always accept method_access and member_access
    if (strcmp(expression_type, "METHOD_ACCESS") == 0 || strcmp(expression_type, "MEMBER_ACCESS") == 0) {
        return 1; // Accept method/member access without checking
    }

    // Check type for other expressions
    if (strcmp(expected_type, "int") == 0 && strcmp(expression_type, "ARITHMETIC_EXPRESSION") == 0) {
        return 1; // Valid for int and ARITHMETIC_EXPRESSION (NUM)
    } else if (strcmp(expected_type, "string") == 0 && strcmp(expression_type, "STRING_LITERAL") == 0) {
        return 1; // Valid for string and STRING_LITERAL
    } else if (strcmp(expected_type, "double") == 0 && strcmp(expression_type, "DOUBLE_LITERAL") == 0) {
        return 1; // Valid for double and DOUBLE_LITERAL
    } else if (strcmp(expected_type, "char") == 0 && strcmp(expression_type, "CHAR_LITERAL") == 0) {
        return 1; // Valid for char and CHAR_LITERAL
    } else if (strcmp(expected_type, "boolean") == 0 && (strcmp(expression_type, "TRUE") == 0 || strcmp(expression_type, "FALSE") == 0)) {
        return 1; // Valid for boolean and TRUE/FALSE
    } else {
        return 0; // Type mismatch
    }
}

int objectCheck(char *object_name, char *variable_name) {
    // 1. Find the object by name and retrieve its class name
    char *obj_class_name = NULL;
    for (int i = 0; i < object_count; i++) {
        if (strcmp(object_table[i].object_name, object_name) == 0) {
            obj_class_name = object_table[i].class_name;
            break;
        }
    }

    if (obj_class_name == NULL) {
        printf("Error: Object '%s' does not exist.\n", object_name);
        return 0; // Object doesn't exist
    }

    // 2. Find the variable by name and ensure it's in the same class as the object
    int variable_found = 0;
    char *var_scope = NULL;
    for (int i = 0; i < variable_count; i++) {
        if (strcmp(variables_table[i].variable_name, variable_name) == 0 &&
            strcmp(variables_table[i].class_name, obj_class_name) == 0) {
            var_scope = variables_table[i].scope;
            current_type_specifier = variables_table[i].type;
            variable_found = 1;
            break;
        }
    }

    if (!variable_found) {
        printf("Error: Variable '%s' not found in class '%s'.\n", variable_name, obj_class_name);
        return 0; // Variable not found in the object's class
    }

    // 3. Check the scope of the variable
    if (strcmp(var_scope, "private") == 0) {
        printf("Error: Variable '%s' is private and cannot be accessed outside class '%s'.\n", variable_name, obj_class_name);
        return 0; // Access denied to private variable
    }

    // If all checks pass, allow access
    return 1; // Variable can be accessed
}

void yyerror(const char *s);
extern int yylex();
extern int yylineno;

#line 311 "testparser.tab.c"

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

#include "testparser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_IDENTIFIER = 3,                 /* IDENTIFIER  */
  YYSYMBOL_CLASS_IDENTIFIER = 4,           /* CLASS_IDENTIFIER  */
  YYSYMBOL_INT = 5,                        /* INT  */
  YYSYMBOL_CHAR = 6,                       /* CHAR  */
  YYSYMBOL_DOUBLE = 7,                     /* DOUBLE  */
  YYSYMBOL_BOOLEAN = 8,                    /* BOOLEAN  */
  YYSYMBOL_STRING = 9,                     /* STRING  */
  YYSYMBOL_STRING_LITERAL = 10,            /* STRING_LITERAL  */
  YYSYMBOL_NUM = 11,                       /* NUM  */
  YYSYMBOL_CHAR_LITERAL = 12,              /* CHAR_LITERAL  */
  YYSYMBOL_DOUBLE_LITERAL = 13,            /* DOUBLE_LITERAL  */
  YYSYMBOL_TRUE = 14,                      /* TRUE  */
  YYSYMBOL_FALSE = 15,                     /* FALSE  */
  YYSYMBOL_PUBLIC = 16,                    /* PUBLIC  */
  YYSYMBOL_PRIVATE = 17,                   /* PRIVATE  */
  YYSYMBOL_CLASS = 18,                     /* CLASS  */
  YYSYMBOL_VOID = 19,                      /* VOID  */
  YYSYMBOL_NEW = 20,                       /* NEW  */
  YYSYMBOL_SEMICOLON = 21,                 /* SEMICOLON  */
  YYSYMBOL_COLON = 22,                     /* COLON  */
  YYSYMBOL_LBRACE = 23,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 24,                    /* RBRACE  */
  YYSYMBOL_LPAREN = 25,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 26,                    /* RPAREN  */
  YYSYMBOL_COMMA = 27,                     /* COMMA  */
  YYSYMBOL_DOT = 28,                       /* DOT  */
  YYSYMBOL_RETURN = 29,                    /* RETURN  */
  YYSYMBOL_IF = 30,                        /* IF  */
  YYSYMBOL_ELSE = 31,                      /* ELSE  */
  YYSYMBOL_WHILE = 32,                     /* WHILE  */
  YYSYMBOL_DO = 33,                        /* DO  */
  YYSYMBOL_FOR = 34,                       /* FOR  */
  YYSYMBOL_SWITCH = 35,                    /* SWITCH  */
  YYSYMBOL_CASE = 36,                      /* CASE  */
  YYSYMBOL_DEFAULT = 37,                   /* DEFAULT  */
  YYSYMBOL_BREAK = 38,                     /* BREAK  */
  YYSYMBOL_OUT_PRINT = 39,                 /* OUT_PRINT  */
  YYSYMBOL_ASSIGNMENT = 40,                /* ASSIGNMENT  */
  YYSYMBOL_PLUS = 41,                      /* PLUS  */
  YYSYMBOL_MINUS = 42,                     /* MINUS  */
  YYSYMBOL_TIMES = 43,                     /* TIMES  */
  YYSYMBOL_DIVIDE = 44,                    /* DIVIDE  */
  YYSYMBOL_EQUALS = 45,                    /* EQUALS  */
  YYSYMBOL_NOT_EQUALS = 46,                /* NOT_EQUALS  */
  YYSYMBOL_GREATER = 47,                   /* GREATER  */
  YYSYMBOL_LESS = 48,                      /* LESS  */
  YYSYMBOL_AND = 49,                       /* AND  */
  YYSYMBOL_OR = 50,                        /* OR  */
  YYSYMBOL_ERROR = 51,                     /* ERROR  */
  YYSYMBOL_YYACCEPT = 52,                  /* $accept  */
  YYSYMBOL_program = 53,                   /* program  */
  YYSYMBOL_class_list = 54,                /* class_list  */
  YYSYMBOL_class_decl = 55,                /* class_decl  */
  YYSYMBOL_56_1 = 56,                      /* $@1  */
  YYSYMBOL_optional_members = 57,          /* optional_members  */
  YYSYMBOL_members = 58,                   /* members  */
  YYSYMBOL_variable_decl = 59,             /* variable_decl  */
  YYSYMBOL_60_2 = 60,                      /* $@2  */
  YYSYMBOL_61_3 = 61,                      /* $@3  */
  YYSYMBOL_new_variable_decl = 62,         /* new_variable_decl  */
  YYSYMBOL_63_4 = 63,                      /* $@4  */
  YYSYMBOL_64_5 = 64,                      /* $@5  */
  YYSYMBOL_assignment_stmt = 65,           /* assignment_stmt  */
  YYSYMBOL_method_decl = 66,               /* method_decl  */
  YYSYMBOL_67_6 = 67,                      /* $@6  */
  YYSYMBOL_optional_arguments = 68,        /* optional_arguments  */
  YYSYMBOL_method_body = 69,               /* method_body  */
  YYSYMBOL_statement = 70,                 /* statement  */
  YYSYMBOL_object_creation = 71,           /* object_creation  */
  YYSYMBOL_member_access = 72,             /* member_access  */
  YYSYMBOL_method_access = 73,             /* method_access  */
  YYSYMBOL_print_stmt = 74,                /* print_stmt  */
  YYSYMBOL_optional_print_args = 75,       /* optional_print_args  */
  YYSYMBOL_do_while = 76,                  /* do_while  */
  YYSYMBOL_for_loop = 77,                  /* for_loop  */
  YYSYMBOL_if_stmt = 78,                   /* if_stmt  */
  YYSYMBOL_optional_else_if = 79,          /* optional_else_if  */
  YYSYMBOL_switch_stmt = 80,               /* switch_stmt  */
  YYSYMBOL_case_list = 81,                 /* case_list  */
  YYSYMBOL_type_specifier = 82,            /* type_specifier  */
  YYSYMBOL_expression = 83,                /* expression  */
  YYSYMBOL_arithmetic_expression = 84,     /* arithmetic_expression  */
  YYSYMBOL_condition = 85,                 /* condition  */
  YYSYMBOL_compare_expression = 86,        /* compare_expression  */
  YYSYMBOL_logical_expression = 87,        /* logical_expression  */
  YYSYMBOL_optional_modifier = 88          /* optional_modifier  */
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
#define YYFINAL  6
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   352

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  52
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  37
/* YYNRULES -- Number of rules.  */
#define YYNRULES  98
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  218

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   306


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
      45,    46,    47,    48,    49,    50,    51
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   267,   267,   271,   272,   277,   276,   291,   293,   297,
     298,   299,   300,   301,   302,   303,   304,   309,   308,   324,
     323,   344,   347,   346,   356,   355,   371,   382,   393,   392,
     405,   407,   408,   411,   413,   414,   418,   419,   420,   421,
     422,   423,   424,   425,   426,   427,   428,   432,   440,   450,
     460,   467,   468,   472,   476,   480,   483,   485,   486,   490,
     493,   495,   496,   506,   507,   508,   509,   510,   511,   515,
     516,   517,   518,   519,   520,   521,   522,   525,   527,   528,
     535,   536,   537,   538,   539,   540,   544,   545,   546,   550,
     551,   552,   553,   556,   557,   558,   563,   564,   566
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
  "\"end of file\"", "error", "\"invalid token\"", "IDENTIFIER",
  "CLASS_IDENTIFIER", "INT", "CHAR", "DOUBLE", "BOOLEAN", "STRING",
  "STRING_LITERAL", "NUM", "CHAR_LITERAL", "DOUBLE_LITERAL", "TRUE",
  "FALSE", "PUBLIC", "PRIVATE", "CLASS", "VOID", "NEW", "SEMICOLON",
  "COLON", "LBRACE", "RBRACE", "LPAREN", "RPAREN", "COMMA", "DOT",
  "RETURN", "IF", "ELSE", "WHILE", "DO", "FOR", "SWITCH", "CASE",
  "DEFAULT", "BREAK", "OUT_PRINT", "ASSIGNMENT", "PLUS", "MINUS", "TIMES",
  "DIVIDE", "EQUALS", "NOT_EQUALS", "GREATER", "LESS", "AND", "OR",
  "ERROR", "$accept", "program", "class_list", "class_decl", "$@1",
  "optional_members", "members", "variable_decl", "$@2", "$@3",
  "new_variable_decl", "$@4", "$@5", "assignment_stmt", "method_decl",
  "$@6", "optional_arguments", "method_body", "statement",
  "object_creation", "member_access", "method_access", "print_stmt",
  "optional_print_args", "do_while", "for_loop", "if_stmt",
  "optional_else_if", "switch_stmt", "case_list", "type_specifier",
  "expression", "arithmetic_expression", "condition", "compare_expression",
  "logical_expression", "optional_modifier", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-123)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-94)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      -8,    30,    42,  -123,    -8,    47,  -123,  -123,  -123,    53,
      49,     3,    78,    30,  -123,    64,    49,    75,  -123,    70,
      83,    49,    85,   -18,    97,   106,   248,   126,   321,   101,
     327,  -123,  -123,    49,    49,  -123,    49,    49,   321,    49,
      49,  -123,  -123,  -123,  -123,  -123,  -123,   142,   109,   119,
    -123,  -123,  -123,  -123,  -123,  -123,    52,  -123,  -123,  -123,
      82,   129,   125,   128,  -123,  -123,  -123,  -123,  -123,  -123,
    -123,  -123,   -24,    67,   130,  -123,    71,    52,    52,    52,
      52,   158,   321,  -123,  -123,   321,   136,  -123,   141,   146,
     248,   170,  -123,    77,    77,  -123,  -123,   155,  -123,    67,
    -123,   184,  -123,    67,  -123,   192,  -123,   171,   172,   136,
     156,  -123,   162,  -123,   182,  -123,   321,   136,   279,  -123,
    -123,   181,   185,   186,   187,   189,   193,   195,   183,   255,
     199,     4,   200,   201,   204,  -123,  -123,  -123,   136,   220,
     279,    94,   321,  -123,  -123,  -123,  -123,  -123,  -123,  -123,
    -123,  -123,  -123,  -123,   131,    -9,   237,  -123,   203,   215,
     211,   321,   321,   321,   321,   216,   220,   220,   107,   209,
     321,   219,  -123,  -123,  -123,  -123,   279,   107,   107,   218,
     223,    95,   236,   220,   258,   321,   242,   241,   235,    11,
      22,   247,   228,   252,   279,  -123,    -2,  -123,  -123,   253,
     255,  -123,   279,   250,   279,    95,   254,   220,   256,  -123,
    -123,    45,  -123,   261,   279,   257,   235,  -123
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     2,     3,     0,     1,     4,     5,     0,
      96,     0,     0,    97,    98,     0,    96,     0,     8,     0,
       0,    96,     0,     0,     0,     0,     0,     0,    77,     0,
      77,     9,     6,    96,    96,    11,    96,    96,    77,    96,
      96,    63,    64,    65,    66,    67,    68,     0,    48,    79,
      70,    78,    72,    71,    73,    74,    77,    76,    75,    26,
      69,     0,    70,     0,    51,    10,    12,    14,    15,    27,
      16,    13,    17,    96,    79,    84,     0,    77,    77,    77,
      77,     0,    77,    50,    28,    77,    21,    97,    31,     0,
       0,     0,    85,    80,    81,    82,    83,     0,    52,    96,
      19,     0,    18,    96,    49,     0,    48,     0,     0,    21,
      22,    32,    17,    47,     0,    20,    77,    21,    96,    24,
      23,     0,     0,     0,     0,     0,     0,     0,     0,    96,
       0,     0,     0,     0,     0,    43,    44,    45,    21,    77,
      96,    96,    77,    46,    36,    37,    29,    35,    39,    40,
      41,    38,    42,    25,     0,     0,    77,    87,     0,     0,
       0,    77,    77,    77,    77,     0,    77,    77,    88,     0,
      77,     0,    89,    92,    90,    91,    96,    94,    95,     0,
       0,    60,     0,    77,     0,    77,     0,     0,    56,     0,
       0,     0,     0,     0,    96,    59,     0,    55,    53,     0,
      96,    62,    96,     0,    96,    60,     0,    77,     0,    61,
      58,     0,    54,     0,    96,     0,    56,    57
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -123,  -123,   273,    10,  -123,   149,  -123,   -54,  -123,  -123,
    -104,  -123,  -123,   -33,  -123,  -123,     6,  -122,  -123,    15,
     -10,    -1,    24,  -123,  -123,  -123,  -123,    81,  -123,    93,
     210,   -26,    23,  -109,   132,  -123,   289
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     2,     3,    16,     9,    17,    18,    19,    86,   109,
     102,   117,   138,    20,    21,    99,    89,   128,   129,    22,
      57,    58,    25,    63,   134,   135,   136,   197,   137,   187,
      47,   154,    60,   155,   156,   157,    90
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      23,    84,    59,    37,    64,   115,    23,   147,     1,    24,
       4,    23,    69,   120,     4,    24,    85,   165,   158,    88,
      24,   202,    38,    23,    23,   149,    23,    23,   203,    23,
      23,    27,    24,    24,   153,    24,    24,   198,    24,    24,
     166,   167,     6,    28,    38,    88,    75,   168,     5,    88,
      91,     8,    11,    12,   182,    74,    98,   177,   178,   100,
     166,   167,    28,    51,   126,    13,    14,    75,    75,    75,
      75,   213,   201,    -7,   189,   126,    10,    56,   205,    76,
     206,    29,   208,    87,    14,   127,   126,   159,    15,    30,
     119,    33,   215,   -30,   166,   167,   127,    92,   211,    32,
      93,    94,    95,    96,    34,   108,    36,   127,   131,   111,
      87,    14,    77,    78,    79,    80,   160,   132,    39,   131,
      79,    80,   126,    77,    78,    79,    80,    40,   132,    48,
     131,   185,   186,   130,    73,   172,   173,   174,   175,   132,
     126,    61,   133,   127,   130,    72,   126,    27,   126,    81,
     126,   191,    82,   133,    83,   130,   166,   167,    91,   193,
     126,   127,    97,   101,   133,    31,   131,   127,   103,   127,
      35,   127,   104,   106,   192,   132,   161,   162,   163,   164,
     107,   127,    65,    66,   131,    67,    68,   110,    70,    71,
     131,   130,   131,   132,   131,   112,   116,   113,   114,   132,
     133,   132,    85,   132,   131,   118,   139,   146,   140,   130,
     143,   141,   142,   132,   144,   130,   145,   130,   133,   130,
     148,   150,   151,    49,   133,   152,   133,   169,   133,   130,
      50,    51,    52,    53,    54,    55,   170,   171,   133,   176,
      49,   179,   181,   183,   184,    56,   -93,    50,    51,    52,
      53,    54,    55,    41,    42,    43,    44,    45,    11,    12,
     188,   190,    56,   -86,   194,   195,   196,    46,    38,   -93,
     -93,    87,    14,   199,   200,   207,   204,     7,   210,   -33,
     212,   216,    11,    12,   214,   121,   -86,   -86,   122,   123,
     124,   -33,   -33,   125,    15,    87,    14,   217,   209,    26,
     105,     0,   180,   -33,     0,    26,     0,     0,     0,   121,
      26,     0,   122,   123,   124,     0,     0,   125,    15,     0,
       0,     0,    26,    26,    49,    26,    26,     0,    26,    26,
      49,    50,    51,    52,    53,    54,    55,    62,    51,    52,
      53,    54,    55,     0,     0,     0,    56,     0,     0,     0,
       0,     0,    56
};

static const yytype_int16 yycheck[] =
{
      10,    25,    28,    21,    30,   109,    16,   129,    16,    10,
       0,    21,    38,   117,     4,    16,    40,    26,   140,    73,
      21,    23,    40,    33,    34,    21,    36,    37,    30,    39,
      40,    28,    33,    34,   138,    36,    37,    26,    39,    40,
      49,    50,     0,    40,    40,    99,    56,   156,    18,   103,
      28,     4,     3,     4,   176,     3,    82,   166,   167,    85,
      49,    50,    40,    11,   118,    16,    17,    77,    78,    79,
      80,    26,   194,    24,   183,   129,    23,    25,   200,    56,
     202,     3,   204,    16,    17,   118,   140,   141,    39,    25,
     116,    21,   214,    26,    49,    50,   129,    26,   207,    24,
      77,    78,    79,    80,    21,    99,    21,   140,   118,   103,
      16,    17,    41,    42,    43,    44,   142,   118,    21,   129,
      43,    44,   176,    41,    42,    43,    44,    21,   129,     3,
     140,    36,    37,   118,    25,   161,   162,   163,   164,   140,
     194,    40,   118,   176,   129,     3,   200,    28,   202,    20,
     204,   184,    27,   129,    26,   140,    49,    50,    28,   185,
     214,   194,     4,    27,   140,    16,   176,   200,    27,   202,
      21,   204,    26,     3,   184,   176,    45,    46,    47,    48,
      25,   214,    33,    34,   194,    36,    37,     3,    39,    40,
     200,   176,   202,   194,   204,     3,    40,    26,    26,   200,
     176,   202,    40,   204,   214,    23,    25,    24,    23,   194,
      21,    25,    25,   214,    21,   200,    21,   202,   194,   204,
      21,    21,    21,     3,   200,    21,   202,    24,   204,   214,
      10,    11,    12,    13,    14,    15,    21,    26,   214,    23,
       3,    32,    23,    25,    21,    25,    26,    10,    11,    12,
      13,    14,    15,     5,     6,     7,     8,     9,     3,     4,
      24,     3,    25,    26,    22,    24,    31,    19,    40,    49,
      50,    16,    17,    26,    22,    25,    23,     4,    24,    24,
      24,    24,     3,     4,    23,    30,    49,    50,    33,    34,
      35,    36,    37,    38,    39,    16,    17,   216,   205,    10,
      90,    -1,   170,    24,    -1,    16,    -1,    -1,    -1,    30,
      21,    -1,    33,    34,    35,    -1,    -1,    38,    39,    -1,
      -1,    -1,    33,    34,     3,    36,    37,    -1,    39,    40,
       3,    10,    11,    12,    13,    14,    15,    10,    11,    12,
      13,    14,    15,    -1,    -1,    -1,    25,    -1,    -1,    -1,
      -1,    -1,    25
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    16,    53,    54,    55,    18,     0,    54,     4,    56,
      23,     3,     4,    16,    17,    39,    55,    57,    58,    59,
      65,    66,    71,    72,    73,    74,    88,    28,    40,     3,
      25,    57,    24,    21,    21,    57,    21,    21,    40,    21,
      21,     5,     6,     7,     8,     9,    19,    82,     3,     3,
      10,    11,    12,    13,    14,    15,    25,    72,    73,    83,
      84,    40,    10,    75,    83,    57,    57,    57,    57,    83,
      57,    57,     3,    25,     3,    72,    84,    41,    42,    43,
      44,    20,    27,    26,    25,    40,    60,    16,    59,    68,
      88,    28,    26,    84,    84,    84,    84,     4,    83,    67,
      83,    27,    62,    27,    26,    82,     3,    25,    68,    61,
       3,    68,     3,    26,    26,    62,    40,    63,    23,    83,
      62,    30,    33,    34,    35,    38,    59,    65,    69,    70,
      71,    72,    73,    74,    76,    77,    78,    80,    64,    25,
      23,    25,    25,    21,    21,    21,    24,    69,    21,    21,
      21,    21,    21,    62,    83,    85,    86,    87,    69,    59,
      83,    45,    46,    47,    48,    26,    49,    50,    85,    24,
      21,    26,    83,    83,    83,    83,    23,    85,    85,    32,
      86,    23,    69,    25,    21,    36,    37,    81,    24,    85,
       3,    65,    72,    83,    22,    24,    31,    79,    26,    26,
      22,    69,    23,    30,    23,    69,    69,    25,    69,    81,
      24,    85,    24,    26,    23,    69,    24,    79
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    52,    53,    54,    54,    56,    55,    57,    57,    58,
      58,    58,    58,    58,    58,    58,    58,    60,    59,    61,
      59,    62,    63,    62,    64,    62,    65,    65,    67,    66,
      68,    68,    68,    69,    69,    69,    70,    70,    70,    70,
      70,    70,    70,    70,    70,    70,    70,    71,    72,    73,
      74,    75,    75,    76,    77,    78,    79,    79,    79,    80,
      81,    81,    81,    82,    82,    82,    82,    82,    82,    83,
      83,    83,    83,    83,    83,    83,    83,    84,    84,    84,
      84,    84,    84,    84,    84,    84,    85,    85,    85,    86,
      86,    86,    86,    87,    87,    87,    88,    88,    88
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     1,     2,     0,     7,     0,     1,     2,
       3,     2,     3,     3,     3,     3,     3,     0,     5,     0,
       7,     0,     0,     4,     0,     6,     3,     3,     0,    10,
       0,     1,     3,     0,     1,     2,     2,     2,     2,     2,
       2,     2,     2,     1,     1,     1,     2,     7,     3,     6,
       4,     1,     3,     8,    11,     8,     0,     9,     4,     7,
       0,     5,     3,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     0,     1,     1,
       3,     3,     3,     3,     1,     3,     1,     1,     2,     3,
       3,     3,     3,     0,     3,     3,     0,     1,     1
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
  case 5: /* $@1: %empty  */
#line 277 "testparser.y"
    {
        // Entering a class: Set currentClass and push it onto the stack
        currentClass = (yyvsp[0].string);  // $3 contains the class name (CLASS_IDENTIFIER)
        pushClass(currentClass);
        printf("Entered class: %s\n", currentClass);
    }
#line 1563 "testparser.tab.c"
    break;

  case 6: /* class_decl: PUBLIC CLASS CLASS_IDENTIFIER $@1 LBRACE optional_members RBRACE  */
#line 284 "testparser.y"
    {
        // Exiting a class: Pop the previous class from the stack
        printf("Exiting class: %s\n", currentClass);
        currentClass = popClass();  // Restore the previous class from the stack
    }
#line 1573 "testparser.tab.c"
    break;

  case 17: /* $@2: %empty  */
#line 309 "testparser.y"
    {
        current_scope = (yyvsp[-2].string);               // Set the current scope
        current_type_specifier = (yyvsp[-1].string);  // Set the current type
    }
#line 1582 "testparser.tab.c"
    break;

  case 18: /* variable_decl: optional_modifier type_specifier IDENTIFIER $@2 new_variable_decl  */
#line 314 "testparser.y"
    {
        if (findAndCheckVariable((yyvsp[-2].string), currentMethod, currentClass)) {
            printf("Error: Variable '%s' is already declared in method '%s' or class '%s'.\n", (yyvsp[-2].string), currentMethod, currentClass);
            YYABORT;  // Abort due to duplicate variable declaration
        }
        // Add the variable to the variable table
        addVariableEntry((yyvsp[-2].string), currentMethod , currentClass , current_scope, current_type_specifier); 
        current_scope = NULL; 
    }
#line 1596 "testparser.tab.c"
    break;

  case 19: /* $@3: %empty  */
#line 324 "testparser.y"
    {
        current_scope = (yyvsp[-4].string);               // Set the current scope
        current_type_specifier = (yyvsp[-3].string);  // Set the current type
    }
#line 1605 "testparser.tab.c"
    break;

  case 20: /* variable_decl: optional_modifier type_specifier IDENTIFIER ASSIGNMENT expression $@3 new_variable_decl  */
#line 329 "testparser.y"
    {
        if (findAndCheckVariable((yyvsp[-4].string), currentMethod, currentClass)) {
            printf("Error: Variable '%s' is already declared in method '%s' or class '%s'.\n", (yyvsp[-4].string), currentMethod, currentClass);
            YYABORT;  // Abort due to duplicate variable declaration
        }                       
        // Add the variable with assignment to the variable table
        addVariableEntry((yyvsp[-4].string), currentMethod, currentClass, current_scope, current_type_specifier); 
        if (!checkExpressionType(current_type_specifier, (yyvsp[-2].string))) {
            yyerror("Type mismatch in assignment.");
            YYABORT;
        }
        current_scope = NULL; 
    }
#line 1623 "testparser.tab.c"
    break;

  case 22: /* $@4: %empty  */
#line 347 "testparser.y"
    {
        if (findAndCheckVariable((yyvsp[0].string), currentMethod, currentClass)) {
            printf("Error: Variable '%s' is already declared in method '%s' or class '%s'.\n", (yyvsp[0].string), currentMethod, currentClass);
            YYABORT;  // Abort due to duplicate variable declaration
        }
        addVariableEntry((yyvsp[0].string), currentMethod, currentClass, "current_scope", current_type_specifier); 
    }
#line 1635 "testparser.tab.c"
    break;

  case 24: /* $@5: %empty  */
#line 356 "testparser.y"
    {
        if (findAndCheckVariable((yyvsp[-2].string), currentMethod, currentClass)) {
            printf("Error: Variable '%s' is already declared in method '%s' or class '%s'.\n", (yyvsp[-2].string), currentMethod, currentClass);
            YYABORT;  // Abort due to duplicate variable declaration
        }
        addVariableEntry((yyvsp[-2].string), currentMethod, currentClass, "current_scope", current_type_specifier);
        if (!checkExpressionType(current_type_specifier, (yyvsp[0].string))) {
            yyerror("Type mismatch in assignment.");
            YYABORT;
        }
    }
#line 1651 "testparser.tab.c"
    break;

  case 26: /* assignment_stmt: IDENTIFIER ASSIGNMENT expression  */
#line 372 "testparser.y"
    {
        if (!findAndCheckVariable((yyvsp[-2].string), currentMethod, currentClass)) {
            yyerror("Variable usage failed due to incorrect definition or scope.");
            YYABORT;
        }
        if (!checkExpressionType(current_type_specifier, (yyvsp[0].string))) {
            yyerror("Type mismatch in assignment.");
            YYABORT;
        }
    }
#line 1666 "testparser.tab.c"
    break;

  case 27: /* assignment_stmt: member_access ASSIGNMENT expression  */
#line 383 "testparser.y"
    {
        if (!checkExpressionType(current_type_specifier, (yyvsp[0].string))) {
            yyerror("Type mismatch in assignment.");
            YYABORT;
        }
    }
#line 1677 "testparser.tab.c"
    break;

  case 28: /* $@6: %empty  */
#line 393 "testparser.y"
    {
        currentMethod = (yyvsp[-1].string);
        printf("Entered method: %s in class: %s\n", currentMethod, currentClass);
    }
#line 1686 "testparser.tab.c"
    break;

  case 29: /* method_decl: optional_modifier type_specifier IDENTIFIER LPAREN $@6 optional_arguments RPAREN LBRACE method_body RBRACE  */
#line 398 "testparser.y"
    {
        // Add the method to the method table
        addMethodEntry((yyvsp[-7].string), currentClass, (yyvsp[-9].string));
        currentMethod = NULL;  
    }
#line 1696 "testparser.tab.c"
    break;

  case 47: /* object_creation: CLASS_IDENTIFIER IDENTIFIER ASSIGNMENT NEW CLASS_IDENTIFIER LPAREN RPAREN  */
#line 433 "testparser.y"
    {
         // Add the object and class to the object table
        addObjectEntry((yyvsp[-5].string), (yyvsp[-6].string));  // $2 is the object name (IDENTIFIER), $1 is the class name (CLASS_IDENTIFIER)
    }
#line 1705 "testparser.tab.c"
    break;

  case 48: /* member_access: IDENTIFIER DOT IDENTIFIER  */
#line 441 "testparser.y"
    {
        if (!objectCheck((yyvsp[-2].string), (yyvsp[0].string))) {
            yyerror("Access to member failed due to incorrect class, scope, or variable.");
            YYABORT;  // Abort due to failed member access check
        }
    }
#line 1716 "testparser.tab.c"
    break;

  case 49: /* method_access: IDENTIFIER DOT IDENTIFIER LPAREN optional_arguments RPAREN  */
#line 451 "testparser.y"
    {
        if (!findAndCheckMethod((yyvsp[-3].string), currentClass)) {
            yyerror("Method call failed due to incorrect definition or scope.");
            YYABORT;
        }
    }
#line 1727 "testparser.tab.c"
    break;

  case 50: /* print_stmt: OUT_PRINT LPAREN optional_print_args RPAREN  */
#line 461 "testparser.y"
{
    printf("Successfully parsed OUT_PRINT statement\n");
}
#line 1735 "testparser.tab.c"
    break;

  case 63: /* type_specifier: INT  */
#line 506 "testparser.y"
         { (yyval.string) = "int"; }
#line 1741 "testparser.tab.c"
    break;

  case 64: /* type_specifier: CHAR  */
#line 507 "testparser.y"
           { (yyval.string) = "char"; }
#line 1747 "testparser.tab.c"
    break;

  case 65: /* type_specifier: DOUBLE  */
#line 508 "testparser.y"
             { (yyval.string) = "double"; }
#line 1753 "testparser.tab.c"
    break;

  case 66: /* type_specifier: BOOLEAN  */
#line 509 "testparser.y"
              { (yyval.string) = "boolean"; }
#line 1759 "testparser.tab.c"
    break;

  case 67: /* type_specifier: STRING  */
#line 510 "testparser.y"
             { (yyval.string) = "string"; }
#line 1765 "testparser.tab.c"
    break;

  case 68: /* type_specifier: VOID  */
#line 511 "testparser.y"
           { (yyval.string) = "void"; }
#line 1771 "testparser.tab.c"
    break;

  case 69: /* expression: arithmetic_expression  */
#line 515 "testparser.y"
                          { (yyval.string)= "ARITHMETIC_EXPRESSION";}
#line 1777 "testparser.tab.c"
    break;

  case 70: /* expression: STRING_LITERAL  */
#line 516 "testparser.y"
                     { (yyval.string) = "STRING_LITERAL"; }
#line 1783 "testparser.tab.c"
    break;

  case 71: /* expression: DOUBLE_LITERAL  */
#line 517 "testparser.y"
                     { (yyval.string) = "DOUBLE_LITERAL"; }
#line 1789 "testparser.tab.c"
    break;

  case 72: /* expression: CHAR_LITERAL  */
#line 518 "testparser.y"
                   { (yyval.string) = "CHAR_LITERAL"; }
#line 1795 "testparser.tab.c"
    break;

  case 73: /* expression: TRUE  */
#line 519 "testparser.y"
           { (yyval.string) = "TRUE"; }
#line 1801 "testparser.tab.c"
    break;

  case 74: /* expression: FALSE  */
#line 520 "testparser.y"
            { (yyval.string) = "FALSE"; }
#line 1807 "testparser.tab.c"
    break;

  case 75: /* expression: method_access  */
#line 521 "testparser.y"
                    { (yyval.string) = "METHOD_ACCESS"; }
#line 1813 "testparser.tab.c"
    break;

  case 76: /* expression: member_access  */
#line 522 "testparser.y"
                    { (yyval.string) = "MEMBER_ACCESS"; }
#line 1819 "testparser.tab.c"
    break;

  case 79: /* arithmetic_expression: IDENTIFIER  */
#line 529 "testparser.y"
    {
        if (!findAndCheckVariable((yyvsp[0].string), currentMethod, currentClass)) {
            yyerror("Variable usage failed due to incorrect definition or scope.");
            YYABORT;
        }
    }
#line 1830 "testparser.tab.c"
    break;

  case 96: /* optional_modifier: %empty  */
#line 563 "testparser.y"
    { (yyval.string) = "private"; }
#line 1836 "testparser.tab.c"
    break;

  case 97: /* optional_modifier: PUBLIC  */
#line 565 "testparser.y"
    { (yyval.string) = "public"; }
#line 1842 "testparser.tab.c"
    break;

  case 98: /* optional_modifier: PRIVATE  */
#line 567 "testparser.y"
    { (yyval.string) = "private"; }
#line 1848 "testparser.tab.c"
    break;


#line 1852 "testparser.tab.c"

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

#line 569 "testparser.y"


void yyerror(const char *s) {
    fprintf(stderr, "Error at line %d: %s\n", yylineno, s);
}

int main() {
    return yyparse();
}
