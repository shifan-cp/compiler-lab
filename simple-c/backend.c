#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

char tac[100][100];
int n;

void generate8086(char *line) {
    char lhs[10], op1[10], op2[10], oper;
    int len = strlen(line);
    int i = 0, j = 0;

    // Extract LHS (e.g., t1 from t1 = a + b)
    while (i < len && line[i] != '=')
        lhs[j++] = line[i++];
    lhs[j] = '\0';
    i++;

    // Skip spaces
    while (i < len && line[i] == ' ')
        i++;

    // Extract first operand
    j = 0;
    while (i < len && line[i] != ' ' && !strchr("+-*/", line[i]))
        op1[j++] = line[i++];
    op1[j] = '\0';

    // Skip spaces
    while (i < len && line[i] == ' ')
        i++;

    // Extract operator
    oper = line[i++];

    // Skip spaces
    while (i < len && line[i] == ' ')
        i++;

    // Extract second operand
    j = 0;
    while (i < len)
        op2[j++] = line[i++];
    op2[j] = '\0';

    // Generate equivalent 8086 assembly
    printf("// %s\n", line);
    printf("MOV AX, %s\n", op1);
    switch (oper) {
        case '+': printf("ADD AX, %s\n", op2); break;
        case '-': printf("SUB AX, %s\n", op2); break;
        case '*': printf("MUL %s\n", op2); break;
        case '/': printf("DIV %s\n", op2); break;
        default: printf("// Unsupported operator: %c\n", oper);
    }
    printf("MOV %s, AX\n\n", lhs);
}

int main() {
    printf("Enter number of TAC lines: ");
    scanf("%d", &n);

    printf("Enter TAC lines (e.g., t1 = a + b):\n");
    getchar(); // consume newline

    for (int i = 0; i < n; i++) {
        fgets(tac[i], 100, stdin);
        tac[i][strcspn(tac[i], "\n")] = 0; // remove newline
    }

    printf("\nGenerated 8086 Assembly:\n\n");
    for (int i = 0; i < n; i++) {
        generate8086(tac[i]);
    }

    return 0;
}