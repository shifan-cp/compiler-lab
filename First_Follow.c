#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 10

char production[MAX][MAX];
char first[MAX][MAX];
char follow[MAX][MAX];
int n;

void findfirst(char*, char);
void findfollow(char*, char);
int addToResultSet(char[], char);

int main() {
    int i;
    char c;
    printf("Enter number of productions: ");
    scanf("%d", &n);
    printf("Enter productions (like E=TR, R=+TR|ε):\n");

    for (i = 0; i < n; i++) {
        scanf("%s", production[i]);
    }

    char symbol;
    printf("\nFIRST sets:\n");
    for (i = 0; i < n; i++) {
        symbol = production[i][0];
        findfirst(first[i], symbol);
        printf("FIRST(%c) = { %s }\n", symbol, first[i]);
    }

    printf("\nFOLLOW sets:\n");
    for (i = 0; i < n; i++) {
        symbol = production[i][0];
        findfollow(follow[i], symbol);
        printf("FOLLOW(%c) = { %s }\n", symbol, follow[i]);
    }

    return 0;
}

void findfirst(char* result, char c) {
    int i, j, k;
    char subresult[MAX];
    int found_epsilon;

    result[0] = '\0'; // initialize

    if (!isupper(c)) { // terminal
        addToResultSet(result, c);
        return;
    }

    for (i = 0; i < n; i++) {
        if (production[i][0] == c) {
            if (production[i][2] == '#')  // epsilon
                addToResultSet(result, '#');
            else {
                j = 2;
                while (production[i][j] != '\0') {
                    found_epsilon = 0;
                    findfirst(subresult, production[i][j]);
                    for (k = 0; subresult[k] != '\0'; k++) {
                        if (subresult[k] == '#')
                            found_epsilon = 1;
                        else
                            addToResultSet(result, subresult[k]);
                    }
                    if (!found_epsilon)
                        break;
                    j++;
                }
            }
        }
    }
}

void findfollow(char* result, char c) {
    int i, j, k;
    char subresult[MAX];
    result[0] = '\0';

    if (c == production[0][0])
        addToResultSet(result, '$'); // end marker

    for (i = 0; i < n; i++) {
        for (j = 2; j < strlen(production[i]); j++) {
            if (production[i][j] == c) {
                if (production[i][j + 1] != '\0') {
                    findfirst(subresult, production[i][j + 1]);
                    for (k = 0; subresult[k] != '\0'; k++) {
                        if (subresult[k] != '#')
                            addToResultSet(result, subresult[k]);
                    }

                    if (strchr(subresult, '#') != NULL)
                        findfollow(subresult, production[i][0]);
                } else if (c != production[i][0]) {
                    findfollow(subresult, production[i][0]);
                    for (k = 0; subresult[k] != '\0'; k++)
                        addToResultSet(result, subresult[k]);
                }
            }
        }
    }
}

int addToResultSet(char result[], char val) {
    int k;
    for (k = 0; result[k] != '\0'; k++)
        if (result[k] == val)
            return 0;
    result[k] = val;
    result[k + 1] = '\0';
    return 1;
}
