%{
#include <stdio.h>

int spaceCount = 0;
int wordCount = 0;
int lineCount = 0;
int charCount = 0;
extern FILE *yyin;
%}

%%
\n              { lineCount++; charCount += yyleng; }         /* New line */
[ \t]+          { spaceCount += yyleng; charCount += yyleng; }/* Spaces or tabs */
[^ \t\n]+       { wordCount++; charCount += yyleng; }         /* Word (non-space sequence) */
.               { charCount += yyleng; }                      /* Any other characters */
%%

int main() {
    char filename[100];
    printf("Enter the input filename: ");
    scanf("%s", filename);

    yyin = fopen(filename, "r");
    if (!yyin) {
        printf("Cannot open file %s\n", filename);
        return 1;
    }

    yylex();

    printf("\nNumber of lines       = %d", lineCount);
    printf("\nNumber of spaces/tabs = %d", spaceCount);
    printf("\nNumber of words       = %d", wordCount);
    printf("\nNumber of characters  = %d\n", charCount);

    fclose(yyin);
    return 0;
}

int yywrap() {
    return 1;
}
