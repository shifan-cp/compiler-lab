#include <stdio.h>
#include <stdlib.h>

#define MAX 20

int n, m;                 // n = number of states, m = number of symbols
int nfa[MAX][MAX][MAX];   // nfa[state][symbol][possible_next_states]
int nfa_count[MAX][MAX];  // number of next states for (state, symbol)
int dfa[MAX][MAX];        // dfa[state][symbol]
int dfa_states[MAX][MAX]; // list of NFA states in each DFA state
int dfa_state_count[MAX]; // number of NFA states in each DFA state
int dfa_done[MAX];        // flag to check if DFA state processed
int dfa_total = 0;

int compare_sets(int *a, int na, int *b, int nb) {
    if (na != nb) return 0;
    for (int i = 0; i < na; i++) if (a[i] != b[i]) return 0;
    return 1;
}

int find_dfa_state(int *set, int count) {
    for (int i = 0; i < dfa_total; i++) {
        if (compare_sets(set, count, dfa_states[i], dfa_state_count[i])) return i;
    }
    return -1;
}

void add_dfa_state(int *set, int count) {
    for (int i = 0; i < count; i++)
        dfa_states[dfa_total][i] = set[i];
    dfa_state_count[dfa_total] = count;
    dfa_done[dfa_total] = 0;
    dfa_total++;
}

void nfa_to_dfa() {
    // Start state of DFA = {0}
    dfa_states[0][0] = 0;
    dfa_state_count[0] = 1;
    dfa_done[0] = 0;
    dfa_total = 1;

    while (1) {
        int i;
        for (i = 0; i < dfa_total; i++)
            if (!dfa_done[i]) break;
        if (i == dfa_total) break; // all processed

        dfa_done[i] = 1;

        // For each symbol
        for (int sym = 0; sym < m; sym++) {
            int newset[MAX], newcount = 0;

            // Union of all NFA transitions from this DFA state's NFA states
            for (int s = 0; s < dfa_state_count[i]; s++) {
                int nfa_state = dfa_states[i][s];
                for (int k = 0; k < nfa_count[nfa_state][sym]; k++) {
                    int next = nfa[nfa_state][sym][k];

                    // Avoid duplicates
                    int found = 0;
                    for (int z = 0; z < newcount; z++)
                        if (newset[z] == next) found = 1;
                    if (!found)
                        newset[newcount++] = next;
                }
            }

            // Sort newset for easy comparison
            for (int x = 0; x < newcount - 1; x++)
                for (int y = x + 1; y < newcount; y++)
                    if (newset[x] > newset[y]) {
                        int t = newset[x];
                        newset[x] = newset[y];
                        newset[y] = t;
                    }

            int idx = find_dfa_state(newset, newcount);
            if (idx == -1) {
                add_dfa_state(newset, newcount);
                idx = dfa_total - 1;
            }

            dfa[i][sym] = idx;
        }
    }
}

int main() {
    printf("Enter number of NFA states: ");
    scanf("%d", &n);
    printf("Enter number of input symbols: ");
    scanf("%d", &m);

    printf("Enter transitions (enter -1 to stop for a symbol):\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            printf("From state %d on symbol %d: ", i, j);
            nfa_count[i][j] = 0;
            int next;
            while (1) {
                scanf("%d", &next);
                if (next == -1) break;
                nfa[i][j][nfa_count[i][j]++] = next;
            }
        }
    }

    nfa_to_dfa();

    printf("\n--- DFA Transition Table ---\n");
    for (int i = 0; i < dfa_total; i++) {
        printf("DFA State %d = { ", i);
        for (int j = 0; j < dfa_state_count[i]; j++)
            printf("%d ", dfa_states[i][j]);
        printf("}\n");

        for (int sym = 0; sym < m; sym++) {
            int to = dfa[i][sym];
            printf("  On %d -> DFA State %d = { ", sym, to);
            for (int k = 0; k < dfa_state_count[to]; k++)
                printf("%d ", dfa_states[to][k]);
            printf("}\n");
        }
    }
    return 0;
}
