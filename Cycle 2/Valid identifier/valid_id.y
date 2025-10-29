%{
#include <stdio.h>
#include <stdlib.h>
int yylex(void);
int yyerror(const char *s);
%}

// token declarations
%union {
    char* str;
}
%token <str> IDENTIFIER
%token <str> INVALID

%%
input:
    /* empty */
  | input line
  ;
  
line:
    IDENTIFIER '\n'   { printf("Valid variable name: %s\n", $1); free($1); }
  | INVALID '\n'      { printf("Invalid variable name: %s\n", $1); free($1); }
  | '\n'              { /* empty line, do nothing */ }
  ;
%%

int main() {
    printf("Enter variable names :\n");
    return yyparse();
}
int yyerror(const char *s) {
    printf("Invalid variable name: %s\n", s);
    return 0;
}
