%{
#include "parser.tab.h"
#include <stdlib.h>
#include <string.h>
%}

%%
[0-9]+      { yylval.num = atoi(yytext); return NUMBER; }
[a-zA-Z]+   { strcpy(yylval.id, yytext); return ID; }
"+"         { return PLUS; }
"-"         { return MINUS; }
"*"         { return MUL; }
"="         { return ASSIGN; }
\n          { return NEWLINE; }
[ \t]       ;
%%

int yywrap() { return 1; }