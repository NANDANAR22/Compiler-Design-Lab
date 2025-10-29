%{
#include <stdio.h>
int op_count = 0;
%}

%%
[+\-*/=]      { op_count++; }
.             ;     // ignore other characters
\n            ;     // ignore newline
%%

int yywrap(void) {
    printf("Total number of operators: %d\n", op_count);
    return 1;
}

int main() {
    printf("Enter an expression:\n");
    yylex();
    return 0;
}
