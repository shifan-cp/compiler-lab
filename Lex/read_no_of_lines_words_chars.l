%{
#include <stdio.h>
int spaceCount = 0;
int wordCount = 0;
int lineCount = 0;
int charCount = 0;
%}

%%
\n              { lineCount++; charCount += yyleng; }         /* New line */
[ \t]+          { spaceCount += yyleng; charCount += yyleng; }/* Spaces or tabs */
[^ \t\n]+       { wordCount++; charCount += yyleng; }         /* Word (non-space sequence) */
.               { charCount += yyleng; }                      /* Any other characters */
%%

int main() {
    printf("Enter the input:\n");
    yylex();
    printf("\nNumber of lines      = %d", lineCount);
    printf("\nNumber of spaces/tabs = %d", spaceCount);
    printf("\nNumber of words       = %d", wordCount);
    printf("\nNumber of characters  = %d\n", charCount);
    return 0;
}

int yywrap() {
    return 1;
}