%{
#include <stdio.h>
#include <string.h>
%}

%%
"int"|"float"|"if"|"else"|"for"|"while"|"return"|"char"|"double"|"void" {
    printf("Keyword: %s\n", yytext);
}
[a-zA-Z_][a-zA-Z0-9_]* {
    printf("Identifier: %s\n", yytext);
}
[0-9]+ {
    printf("Number: %s\n", yytext);
}
[ \t\n]+   ;    // ignore spaces, tabs, and newlines
.           ;    // ignore other characters
%%

int yywrap() {
    return 1;
}

int main() {
    printf("Enter a program:\n");
    yylex();
    return 0;
}
