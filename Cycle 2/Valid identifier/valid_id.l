%{
#include "valid_id.tab.h"
#include <string.h>
%}

%%
[_a-zA-Z][_a-zA-Z0-9]*     { yylval.str = strdup(yytext); return IDENTIFIER; }
\n                       { return '\n'; }  // let yacc handle newline
.*                       { yylval.str = strdup(yytext); return INVALID; }  // invalid token
%%

int yywrap() {
    return 1;
}
