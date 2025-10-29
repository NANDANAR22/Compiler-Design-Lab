%{
#include "ifelse.tab.h"
#include <string.h>
%}

%%
"if"            { return IF; }
"else"          { return ELSE; }
"("             { return '('; }
")"             { return ')'; }
"{"             { return '{'; }
"}"             { return '}'; }
";"             { return ';'; }
[a-zA-Z_][a-zA-Z0-9_]*   { return ID; }
[0-9]+          { return NUM; }
"=="|"!="|"<"|">"|"<="|">="   { return RELOP; }
[\t\n ]+        ;     // ignore spaces, tabs, newlines
.               { return yytext[0]; }  // catch any other character
%%

int yywrap() { 
  return 1; 
}
