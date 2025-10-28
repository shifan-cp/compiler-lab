%{
#include "y.tab.h"   // Include tokens from Yacc
%}

%%
[0-9]+      { yylval = atoi(yytext); return NUM; }  // Return NUM token for numbers
[a-zA-Z]+   { return ID; }                          // Return ID token for identifiers
[ \t\n]+    ;                                       // Ignore spaces, tabs, newlines
.           { return yytext[0]; }                   // Return single characters (operators, parentheses)
%%

int yywrap() { return 1; }  // Required by Lex
