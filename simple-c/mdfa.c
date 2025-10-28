#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_STATES 100
#define MAX_SYMBOLS 10

int n_states, n_symbols;
int dfa[MAX_STATES][MAX_SYMBOLS];
int final_states[MAX_STATES];
int n_final_states;

bool distinguishable[MAX_STATES][MAX_STATES];
bool is_final(int state) {
    for (int i = 0; i < n_final_states; i++) {
        if (final_states[i] == state)
            return true;
    }
    return false;
}

// Print DFA
void print_dfa() {
    printf("\nTransition Table:\n");
    printf("State\\Input");
    for (int i = 0; i < n_symbols; i++) {
        printf("\t%d", i);
    }
    printf("\n");
    for (int i = 0; i < n_states; i++) {
        printf("%d\t\t", i);
        for (int j = 0; j < n_symbols; j++) {
            printf("%d\t", dfa[i][j]);
        }
        printf("\n");
    }
}

// Mark distinguishable states
void minimize_dfa() {
    memset(distinguishable, false, sizeof(distinguishable));

    // Step 1: Mark pairs where one is final and the other is not
    for (int i = 0; i < n_states; i++) {
        for (int j = 0; j < i; j++) {
            if (is_final(i) != is_final(j)) {
                distinguishable[i][j] = true;
            }
        }
    }

    // Step 2: Iteratively mark distinguishable pairs
    bool changed;
    do {
        changed = false;
        for (int i = 0; i < n_states; i++) {
            for (int j = 0; j < i; j++) {
                if (distinguishable[i][j]) continue;

                for (int k = 0; k < n_symbols; k++) {
                    int a = dfa[i][k];
                    int b = dfa[j][k];
                    if (a == b) continue;

                    int x = a > b ? a : b;
                    int y = a > b ? b : a;

                    if (distinguishable[x][y]) {
                        distinguishable[i][j] = true;
                        changed = true;
                        break;
                    }
                }
            }
        }
    } while (changed);

    // Step 3: Group indistinguishable states
    int parent[MAX_STATES];
    for (int i = 0; i < n_states; i++) {
        parent[i] = i;
    }

    for (int i = 0; i < n_states; i++) {
        for (int j = 0; j < i; j++) {
            if (!distinguishable[i][j]) {
                parent[i] = parent[j];
                break;
            }
        }
    }

    // Step 4: Print minimized DFA
    printf("\nMinimized DFA Transitions:\n");
    printf("State\\Input");
    for (int i = 0; i < n_symbols; i++) {
        printf("\t%d", i);
    }
    printf("\n");

    bool printed[MAX_STATES] = { false };
    for (int i = 0; i < n_states; i++) {
        if (parent[i] != i || printed[i]) continue;

        printed[i] = true;
        printf("%d\t\t", i);
        for (int j = 0; j < n_symbols; j++) {
            int next = dfa[i][j];
            printf("%d\t", parent[next]);
        }
        printf("\n");
    }

    printf("\n");
}

// Main
int main() {
    printf("Enter number of states: ");
    scanf("%d", &n_states);

    printf("Enter number of input symbols: ");
    scanf("%d", &n_symbols);

    printf("Enter transition table (state x input):\n");
    for (int i = 0; i < n_states; i++) {
        for (int j = 0; j < n_symbols; j++) {
            printf("δ(%d, %d) = ", i, j);
            scanf("%d", &dfa[i][j]);
        }
    }

    printf("Enter number of final states: ");
    scanf("%d", &n_final_states);

    printf("Enter final states: ");
    for (int i = 0; i < n_final_states; i++) {
        scanf("%d", &final_states[i]);
    }

    print_dfa();
    minimize_dfa();

    return 0;
}