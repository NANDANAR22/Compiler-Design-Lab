%{
#include <stdio.h>
#include <stdlib.h>

int yylex(void);
void yyerror(const char *s);
%}

%token ID ASSIGN NUM OP SEMI

%%
stmt:
    ID ASSIGN expr SEMI
        { printf("Valid assignment statement\n"); return 0; }
  | error SEMI
        { printf("Invalid assignment statement\n"); yyerrok; }
;

expr:
      ID
    | NUM
    | expr OP expr
;
%%

int main() {
    printf("Enter an assignment statement:\n");
    yyparse();
    return 0;
}

void yyerror(const char *s) {
    printf("Syntax error: %s\n", s);
}
