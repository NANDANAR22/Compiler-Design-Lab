%{
#include <stdio.h>
%}

%%
[0-9]+\.[0-9]+    { printf("Decimal number: %s\n", yytext); }
[0-9]+             { printf("Integer number: %s\n", yytext); }
[ \t\n]+           ;   // Ignore spaces
.                  ;   // Ignore other symbols
%%

int yywrap() {
    return 1;
}

int main() {
    printf("Enter a string with numbers:\n");
    yylex();
    return 0;
}
