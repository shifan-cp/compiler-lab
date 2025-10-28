%{
#include <stdio.h>
#include <stdlib.h>
int yylex(void);
int yyerror(const char *s);
%}

%token NUMBER
%left '+' '-'
%left '*' '/'

%%
input:
      /* empty */
    | input expr          { printf("= %d\n", $2); }
    ;

expr:
      NUMBER              { $$ = $1; }
    | expr '+' expr       { $$ = $1 + $3; }
    | expr '-' expr       { $$ = $1 - $3; }
    | expr '*' expr       { $$ = $1 * $3; }
    | expr '/' expr       {
                              if ($3 == 0) {
                                  printf("Error: Division by zero!\n");
                                  $$ = 0;
                              } else $$ = $1 / $3;
                           }
    | '(' expr ')'        { $$ = $2; }
    ;
%%

int main() {
    printf("Enter expressions (Ctrl+C to exit):\n");
    yyparse();
    return 0;
}

int yyerror(const char *s) {
    printf("Invalid expression\n");
    return 0;
}
