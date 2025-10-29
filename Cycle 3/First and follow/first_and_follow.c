#include <stdio.h>
#include <string.h>
#include <ctype.h>

int nop, m = 0;
char prod[10][10], res[10];

void result(char c);
void FIND_FIRST(char c);
void FIRST(char c);
void FOLLOW(char c);

// ---------------- MAIN ----------------
int main()
{
    int i, j;
    char nts[10]; // stores unique nonterminals (LHS symbols)
    int nt_count = 0;
    int found;

    printf("Enter number of productions: ");
    scanf("%d", &nop);

    printf("\nEnter productions (use = and # for epsilon)\n");
    for (i = 0; i < nop; i++)
    {
        printf("Production %d: ", i + 1);
        scanf("%s", prod[i]);

        // record unique LHS nonterminals
        found = 0;
        for (j = 0; j < nt_count; j++)
            if (nts[j] == prod[i][0])
                found = 1;
        if (!found)
            nts[nt_count++] = prod[i][0];
    }

    printf("\n---------------- RESULTS ----------------\n");
    for (i = 0; i < nt_count; i++)
    {
        char nt = nts[i];

        // ---- FIRST ----
        m = 0;
        memset(res, '\0', sizeof(res));
        FIND_FIRST(nt);
        printf("FIRST(%c) = { ", nt);
        for (j = 0; j < m; j++)
            printf("%c ", res[j]);
        printf("}\n");

        // ---- FOLLOW ----
        m = 0;
        memset(res, '\0', sizeof(res));
        FOLLOW(nt);
        printf("FOLLOW(%c) = { ", nt);
        for (j = 0; j < m; j++)
            printf("%c ", res[j]);
        printf("}\n\n");
    }

    return 0;
}

// ---------------- result helper ----------------
void result(char c)
{
    int i;
    for (i = 0; i < m; i++)
        if (res[i] == c)
            return;
    res[m++] = c;
}

// ---------------- FIND_FIRST (user-level) ----------------
void FIND_FIRST(char c)
{
    int i;
    if (!isupper(c))
    {
        result(c);
        return;
    }

    for (i = 0; i < nop; i++)
    {
        if (prod[i][0] == c)
        {
            if (prod[i][2] == '#')
                result('#');
            else if (islower(prod[i][2]) || !isupper(prod[i][2]))
                result(prod[i][2]);
            else if (isupper(prod[i][2]))
                FIND_FIRST(prod[i][2]);
        }
    }
}

// ---------------- FIRST (used by FOLLOW) ----------------
void FIRST(char c)
{
    int k;
    if (!isupper(c))
    {
        result(c);
        return;
    }

    for (k = 0; k < nop; k++)
    {
        if (prod[k][0] == c)
        {
            if (prod[k][2] == '#')
                FOLLOW(prod[k][0]);
            else if (prod[k][2] == c)
                return;
            else if (islower(prod[k][2]))
                result(prod[k][2]);
            else
                FIRST(prod[k][2]);
        }
    }
}

// ---------------- FOLLOW ----------------
void FOLLOW(char c)
{
    int i, j;
    if (prod[0][0] == c)
        result('$');

    for (i = 0; i < nop; i++)
    {
        for (j = 2; j < strlen(prod[i]); j++)
        {
            if (prod[i][j] == c)
            {
                if (prod[i][j + 1] != '\0')
                    FIRST(prod[i][j + 1]);
                if (prod[i][j + 1] == '\0' && c != prod[i][0])
                    FOLLOW(prod[i][0]);
            }
        }
    }
}
