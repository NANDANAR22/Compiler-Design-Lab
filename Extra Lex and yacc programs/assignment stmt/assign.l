%{
#include "assign.tab.h"
#include <string.h>
%}

%%
[a-zA-Z_][a-zA-Z0-9_]*      { return ID; }
"="                         { return ASSIGN; }
[0-9]+                      { return NUM; }
[+\-*/]                     { return OP; }
";"                         { return SEMI; }
[ \t\n]+                    ;    // ignore whitespace
.                           { return yytext[0]; }
%%

int yywrap(void) { 
  return 1; 
}
