%{
    #include <stdio.h>
%}

%%
.*[Aa][Rr][Aa][Vv].* { printf("Rejected..has 'arav': %s\n", yytext); exit(0);}
.* { printf("Accepted: %s\n", yytext); }
%%

int main() {
    printf("Enter string(‘exit’ to exit): ");
    yylex();
}
int yywrap() {
    return 1;
}
