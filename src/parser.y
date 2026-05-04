%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

int yylex();
void yyerror(const char *s);
%}

%union {
    int num;
    char id[50];
    struct ASTNode* node;
}

%token <num> NUMBER
%token <id> ID
%token PLUS MINUS MUL ASSIGN NEWLINE

%type <node> expr

%%

program:
    /* empty */
    | program statement
    ;

statement:
    ID ASSIGN expr NEWLINE {
        int result = evaluate($3);
        setValue($1, result);
        printf("%s = %d\n", $1, result);
    }
    | NEWLINE
    ;

expr:
    NUMBER { $$ = createNumNode($1); }
    | ID { $$ = createIdNode($1); }
    | expr PLUS expr { $$ = createOpNode("+", $1, $3); }
    | expr MINUS expr { $$ = createOpNode("-", $1, $3); }
    | expr MUL expr { $$ = createOpNode("*", $1, $3); }
    ;

%%

void yyerror(const char *s) {
    printf("Error: %s\n", s);
}

int main() {
    return yyparse();
}