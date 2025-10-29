%{
#include <stdio.h>
#include <stdlib.h>

int yylex(void);
int yyerror(const char *s);
%}

%token IF ELSE ID NUM RELOP

%%
S : IF '(' E ')' STMT
    | IF '(' E ')' STMT ELSE STMT
    ;

E : ID RELOP ID
    | ID RELOP NUM
    | NUM RELOP ID
    ;

STMT : '{' BODY '}'
     | ';'
     ;

BODY : STMT
     | BODY STMT
     ;
%%

int main() {
    printf("Enter if/else statement:\n");
    yyparse();
    return 0;
}

int yyerror(const char *s) {
    printf("Invalid syntax\n");
    exit(0);
}
