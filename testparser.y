%{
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
%}

%debug  // Enable debugging support

%union {
    char *string;
    int number;  // For numerical and boolean values (not used here)
}

%token <string> IDENTIFIER CLASS_IDENTIFIER
%token <string> INT CHAR DOUBLE BOOLEAN STRING STRING_LITERAL
%token <number> NUM CHAR_LITERAL DOUBLE_LITERAL TRUE FALSE
%token PUBLIC PRIVATE CLASS VOID NEW
%token SEMICOLON COLON LBRACE RBRACE LPAREN RPAREN COMMA DOT
%token RETURN IF ELSE WHILE DO FOR SWITCH CASE DEFAULT BREAK OUT_PRINT
%token ASSIGNMENT PLUS MINUS TIMES DIVIDE EQUALS NOT_EQUALS GREATER LESS AND OR 
%token ERROR

%type <string> type_specifier optional_modifier expression
%type <number> optional_print_args

%left PLUS MINUS
%left TIMES DIVIDE
%nonassoc LPAREN RPAREN

%%

program:
    class_list
;

class_list:
    class_decl
    | class_decl class_list
;

class_decl:
    PUBLIC CLASS CLASS_IDENTIFIER
    {
        // Entering a class: Set currentClass and push it onto the stack
        currentClass = $3;  // $3 contains the class name (CLASS_IDENTIFIER)
        pushClass(currentClass);
        printf("Entered class: %s\n", currentClass);
    }
    LBRACE optional_members RBRACE
    {
        // Exiting a class: Pop the previous class from the stack
        printf("Exiting class: %s\n", currentClass);
        currentClass = popClass();  // Restore the previous class from the stack
    }
;

optional_members:
    /* empty */
    | members
;

members:
    class_decl optional_members
    | variable_decl SEMICOLON optional_members
    | method_decl optional_members
    | assignment_stmt SEMICOLON optional_members
    | print_stmt SEMICOLON optional_members
    | object_creation SEMICOLON optional_members
    | member_access SEMICOLON optional_members
    | method_access SEMICOLON optional_members
;

variable_decl:
    optional_modifier type_specifier IDENTIFIER
    {
        current_scope = $1;               // Set the current scope
        current_type_specifier = $2;  // Set the current type
    }
     new_variable_decl
    {
        if (findAndCheckVariable($3, currentMethod, currentClass)) {
            printf("Error: Variable '%s' is already declared in method '%s' or class '%s'.\n", $3, currentMethod, currentClass);
            YYABORT;  // Abort due to duplicate variable declaration
        }
        // Add the variable to the variable table
        addVariableEntry($3, currentMethod , currentClass , current_scope, current_type_specifier); 
        current_scope = NULL; 
    }
    | optional_modifier type_specifier IDENTIFIER ASSIGNMENT expression
    {
        current_scope = $1;               // Set the current scope
        current_type_specifier = $2;  // Set the current type
    }
     new_variable_decl
    {
        if (findAndCheckVariable($3, currentMethod, currentClass)) {
            printf("Error: Variable '%s' is already declared in method '%s' or class '%s'.\n", $3, currentMethod, currentClass);
            YYABORT;  // Abort due to duplicate variable declaration
        }                       
        // Add the variable with assignment to the variable table
        addVariableEntry($3, currentMethod, currentClass, current_scope, current_type_specifier); 
        if (!checkExpressionType(current_type_specifier, $5)) {
            yyerror("Type mismatch in assignment.");
            YYABORT;
        }
        current_scope = NULL; 
    }
;

new_variable_decl:
    /* empty */
    | COMMA IDENTIFIER
    {
        if (findAndCheckVariable($2, currentMethod, currentClass)) {
            printf("Error: Variable '%s' is already declared in method '%s' or class '%s'.\n", $2, currentMethod, currentClass);
            YYABORT;  // Abort due to duplicate variable declaration
        }
        addVariableEntry($2, currentMethod, currentClass, "current_scope", current_type_specifier); 
    }
     new_variable_decl
    | COMMA IDENTIFIER ASSIGNMENT expression
    {
        if (findAndCheckVariable($2, currentMethod, currentClass)) {
            printf("Error: Variable '%s' is already declared in method '%s' or class '%s'.\n", $2, currentMethod, currentClass);
            YYABORT;  // Abort due to duplicate variable declaration
        }
        addVariableEntry($2, currentMethod, currentClass, "current_scope", current_type_specifier);
        if (!checkExpressionType(current_type_specifier, $4)) {
            yyerror("Type mismatch in assignment.");
            YYABORT;
        }
    }
     new_variable_decl 
;

assignment_stmt:
    IDENTIFIER ASSIGNMENT expression 
    {
        if (!findAndCheckVariable($1, currentMethod, currentClass)) {
            yyerror("Variable usage failed due to incorrect definition or scope.");
            YYABORT;
        }
        if (!checkExpressionType(current_type_specifier, $3)) {
            yyerror("Type mismatch in assignment.");
            YYABORT;
        }
    }
    | member_access ASSIGNMENT expression
    {
        if (!checkExpressionType(current_type_specifier, $3)) {
            yyerror("Type mismatch in assignment.");
            YYABORT;
        }
    }    
;

method_decl:
    optional_modifier type_specifier IDENTIFIER LPAREN 
    {
        currentMethod = $3;
        printf("Entered method: %s in class: %s\n", currentMethod, currentClass);
    }
    optional_arguments RPAREN LBRACE method_body RBRACE
    {
        // Add the method to the method table
        addMethodEntry($3, currentClass, $1);
        currentMethod = NULL;  
    }
;

optional_arguments:
    /* empty */
    | variable_decl
    | variable_decl COMMA optional_arguments
;

method_body:
    /* empty */
    | statement 
    | statement method_body
; 

statement:
    variable_decl SEMICOLON
    | assignment_stmt SEMICOLON
    | print_stmt SEMICOLON
    | object_creation SEMICOLON
    | member_access SEMICOLON
    | method_access SEMICOLON
    | do_while SEMICOLON
    | for_loop
    | if_stmt
    | switch_stmt
    | BREAK SEMICOLON
;

object_creation:
    CLASS_IDENTIFIER IDENTIFIER ASSIGNMENT NEW CLASS_IDENTIFIER LPAREN RPAREN
    {
         // Add the object and class to the object table
        addObjectEntry($2, $1);  // $2 is the object name (IDENTIFIER), $1 is the class name (CLASS_IDENTIFIER)
    }
;

member_access:
    IDENTIFIER DOT IDENTIFIER  // Αναφορά σε μέλος (μεταβλητή)
    {
        if (!objectCheck($1, $3)) {
            yyerror("Access to member failed due to incorrect class, scope, or variable.");
            YYABORT;  // Abort due to failed member access check
        }
    }
;

method_access:
    IDENTIFIER DOT IDENTIFIER LPAREN optional_arguments RPAREN // μέθοδος
    {
        if (!findAndCheckMethod($3, currentClass)) {
            yyerror("Method call failed due to incorrect definition or scope.");
            YYABORT;
        }
    }
;

print_stmt:
    OUT_PRINT LPAREN optional_print_args RPAREN 
{
    printf("Successfully parsed OUT_PRINT statement\n");
}
;

optional_print_args:
    expression 
    | STRING_LITERAL COMMA expression
;

do_while:
    DO LBRACE method_body RBRACE WHILE LPAREN condition RPAREN 
;

for_loop:
    FOR LPAREN variable_decl SEMICOLON compare_expression SEMICOLON assignment_stmt RPAREN LBRACE method_body RBRACE
;

if_stmt:
    IF LPAREN condition RPAREN LBRACE method_body RBRACE optional_else_if 
;

optional_else_if:
    /* empty */
    | ELSE IF LPAREN condition RPAREN LBRACE method_body RBRACE optional_else_if
    | ELSE LBRACE method_body RBRACE
;

switch_stmt:
    SWITCH LPAREN expression RPAREN LBRACE case_list RBRACE
;

case_list:
    /* empty */
    | CASE expression COLON method_body case_list
    | DEFAULT COLON method_body
;


return_stmt:
    RETURN LPAREN optional_arguments RPAREN SEMICOLON
    | RETURN SEMICOLON
;

type_specifier:
    INT  { $$ = "int"; }
    | CHAR { $$ = "char"; }
    | DOUBLE { $$ = "double"; }
    | BOOLEAN { $$ = "boolean"; }
    | STRING { $$ = "string"; }
    | VOID { $$ = "void"; }
;

expression:
    arithmetic_expression { $$= "ARITHMETIC_EXPRESSION";}
    | STRING_LITERAL { $$ = "STRING_LITERAL"; }
    | DOUBLE_LITERAL { $$ = "DOUBLE_LITERAL"; }
    | CHAR_LITERAL { $$ = "CHAR_LITERAL"; }
    | TRUE { $$ = "TRUE"; }
    | FALSE { $$ = "FALSE"; }
    | method_access { $$ = "METHOD_ACCESS"; }
    | member_access { $$ = "MEMBER_ACCESS"; }
;

arithmetic_expression:
     /* empty */
    | NUM 
    | IDENTIFIER
    {
        if (!findAndCheckVariable($1, currentMethod, currentClass)) {
            yyerror("Variable usage failed due to incorrect definition or scope.");
            YYABORT;
        }
    }
    | arithmetic_expression PLUS arithmetic_expression
    | arithmetic_expression MINUS arithmetic_expression
    | arithmetic_expression TIMES arithmetic_expression
    | arithmetic_expression DIVIDE arithmetic_expression
    | member_access
    | LPAREN arithmetic_expression RPAREN  
;

condition:
    compare_expression
    | logical_expression
    | compare_expression condition
;

compare_expression:
    expression EQUALS expression
    | expression GREATER expression
    | expression LESS expression
    | expression NOT_EQUALS expression
;

logical_expression:
    | condition AND condition
    | condition OR condition
;

optional_modifier:
    /* empty */
    { $$ = "private"; }  // Default to private if no modifier is given
    | PUBLIC
    { $$ = "public"; }
    | PRIVATE
    { $$ = "private"; }
;
%%

void yyerror(const char *s) {
    fprintf(stderr, "Error at line %d: %s\n", yylineno, s);
}

int main() {
    return yyparse();
}
