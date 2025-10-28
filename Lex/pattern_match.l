%{
#include <stdio.h>
%}

%%
/* 1️⃣ Words ending with 'x' */
[a-zA-Z0-9]*x            { printf("Word ending with 'x' : %s\n", yytext); }

/* 2️⃣ Words starting with 'x' */
x[a-zA-Z0-9]*            { printf("Word starting with 'x' : %s\n", yytext); }

/* 3️⃣ Words containing 'x' anywhere */
[a-zA-Z0-9]*x[a-zA-Z0-9]* { printf("Word containing 'x' : %s\n", yytext); }

/* 4️⃣ Words with only alphabets */
[a-zA-Z]+                { printf("Alphabetic word : %s\n", yytext); }

/* 5️⃣ Words with only numbers */
[0-9]+                   { printf("Numeric word : %s\n", yytext); }

/* Ignore everything else (spaces, punctuation, etc.) */
[ \t\n]+                 { /* skip */ }
.                        { /* skip other symbols */ }
%%

int main() {
    printf("Enter text (Ctrl+D to stop):\n");
    yylex();
    return 0;
}

int yywrap() {
    return 1;
}
