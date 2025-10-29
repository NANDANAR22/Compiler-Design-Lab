%{
#include <stdio.h>
#include <stdlib.h>

int yylex(void);
int yyerror(const char *s);
%}

%token DO WHILE ID NUM RELOP

%%
S : DO STMT WHILE '(' E ')' ';'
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
    printf("Enter do-while loop:\n");
    yyparse();
    return 0;
}

int yyerror(const char *s) {
    printf("Invalid syntax\n");
    exit(0);
}
