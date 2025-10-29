#include <stdio.h>
#include <string.h>

void gen_code_for_operator(char *inp, char operator, char *reg) {
    int i = 0, j = 0;
    char temp[100];

    while (inp[i] != '\0') {
        if (inp[i] == operator) {
            // Check that we have valid left and right operands
            if (i == 0 || inp[i + 1] == '\0') {
                printf("Invalid expression near operator '%c'\n", operator);
                return;
            }

            if (operator == '=') {
                // For assignment
                printf("%c\t%c\t%c\t--\n", operator, inp[i - 1], inp[i + 1]);
                temp[j - 1] = inp[i - 1];  // Replace expression with LHS variable
            } else {
                // For arithmetic operators
                printf("%c\t%c\t%c\t%c\n", operator, *reg, inp[i - 1], inp[i + 1]);
                temp[j - 1] = *reg;   // Replace subexpression with temporary register
                (*reg)--;             // Next temporary (Z -> Y -> X -> ...)
            }

            i += 2; // Skip operator and right operand
            continue;
        }

        temp[j] = inp[i];
        i++;
        j++;
    }

    temp[j] = '\0';
    strcpy(inp, temp);  // Copy reduced expression back
}

void gen_code(char *inp) {
    char reg = 'Z';  // Start temporary registers from 'Z'
    gen_code_for_operator(inp, '/', &reg);
    gen_code_for_operator(inp, '*', &reg);
    gen_code_for_operator(inp, '+', &reg);
    gen_code_for_operator(inp, '-', &reg);
    gen_code_for_operator(inp, '=', &reg);
}

int main() {
    char inp[100];

    printf("Enter expression (no spaces, single-letter vars): ");
    if (fgets(inp, sizeof(inp), stdin) == NULL) {
        printf("Error reading input!\n");
        return 1;
    }

    // Remove newline if present
    inp[strcspn(inp, "\n")] = '\0';

    printf("\nOprtr\tDestn\tOp1\tOp2\n");
    gen_code(inp);

    return 0;
}
