%{
#include <stdio.h>
#include <stdlib.h>

int yylex(void);              // declare the lexer function
int yyerror(const char *s);   // declare the error function
%}

%token NUMBER
%left '+' '-'
%left '*' '/'
%left UMINUS

%%
input:
    /* empty */
  | input line
  ;

line:
    '\n'
  | expr '\n'   { printf("Result = %d\n", $1); }
  ;

expr:
   NUMBER                 { $$ = $1; }
  | expr '+' expr         { $$ = $1 + $3; }
  | expr '-' expr         { $$ = $1 - $3; }
  | expr '*' expr         { $$ = $1 * $3; }
  | expr '/' expr         { 
                            if ($3 == 0) {
                                printf("Error: Division by zero\n"); 
                                exit(1);
                            }
                            $$ = $1 / $3; 
                          }
  | '-' expr %prec UMINUS { $$ = -$2; }
  | '(' expr ')'          { $$ = $2; }
  ;
%%

int main() {
    printf("Enter expressions (Ctrl+D to exit):\n");
    yyparse();
    return 0;
}
int yyerror(const char *s) {
    printf("Syntax Error: %s\n", s);
    return 0;
}
