%{
#include "calc.tab.h"
#include <stdlib.h>
%}

%%
[0-9]+     { yylval = atoi(yytext); return NUMBER; }
[\t ]+     ;               // Ignore whitespace
\n         { return '\n'; }
.          { return yytext[0]; } // Return operators and parentheses
%%

int yywrap() {
   return 1; 
}
