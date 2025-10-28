%{
#include "y.tab.h"
%}

%%
a           { return A; }        /* Token for 'a' */
b           { return B; }        /* Token for 'b' */
[ \t\n]+    ;                    /* Ignore spaces, tabs, and newlines */
.           { return -1; }       /* Invalid character */
%%

int yywrap() { return 1; }
