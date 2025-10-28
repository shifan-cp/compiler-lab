%{
#include <stdio.h>
#include <string.h>

// Function to convert Roman numeral to integer
int romanToInt(char *r) {
    int value = 0, prev = 0, current;
    for (int i = strlen(r) - 1; i >= 0; i--) {
        switch (r[i]) {
            case 'I': current = 1; break;
            case 'V': current = 5; break;
            case 'X': current = 10; break;
            case 'L': current = 50; break;
            case 'C': current = 100; break;
            case 'D': current = 500; break;
            case 'M': current = 1000; break;
            default: current = 0; // Ignore invalid chars
        }
        // If smaller value before larger, subtract it
        if (current < prev)
            value -= current;
        else
            value += current;
        prev = current;
    }
    return value;
}

char first[50], second[50];
int count = 0;
%}

%%
// Match uppercase Roman letters
[A-Z]+      { 
                if (count == 0) 
                    strcpy(first, yytext); 
                else 
                    strcpy(second, yytext); 
                count++; 
            }

// Ignore spaces, tabs, and newlines
[ \t\n]+    ;
%%

int main() {
    printf("Enter two Roman numerals: ");
    yylex(); // Run the lexer

    if (count == 2)
        printf("Sum = %d\n", romanToInt(first) + romanToInt(second));
    else
        printf("Please enter exactly two numerals.\n");

    return 0;
}

int yywrap() {
    return 1;
}
