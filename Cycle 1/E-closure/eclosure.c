#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int n;

void reset(int e_closure[n][n]){
    for(int i = 0; i<n; i++)
        for(int j=0; j<n; j++){
            if(i == j)
                e_closure[i][j] = 1;
            else
                e_closure[i][j] = 0;
        }
}

void display(int e_closure[n][n]){
    printf("Epsilon closure of all states:\n");

    for(int i=0; i<n; i++){
        printf("q%d: {",i);
        for(int j=0; j<n; j++){
            if(e_closure[i][j] == 1)
                printf("q%d, ", j);
        }
        printf("}\n");
    }
}

int main() {
    char state1[3], state2[3], inp[2],filename[50];
    int end;

    printf("Enter filename: ");
    scanf("%s",filename);
    
    FILE *INPUT=fopen(filename,"r");
    if(INPUT==NULL){
        printf("Cannot open file\n");
        return 0;
    }

    printf("Enter total number of states: ");
    scanf("%d", &n);

    int e_closure[n][n];
    reset(e_closure);

    for(int i=0; i<n; i++){
        int state = i;

        while((end = fscanf(INPUT, "%s %s %s", state1, inp, state2)) != EOF){
            if(inp[0] == 'e' && state == (state1[1] - '0') ){
                e_closure[i][ (state2[1] - '0') ] = 1;
                state = (state2[1] - '0');
            }
        }
        rewind(INPUT);
    }

    display(e_closure);

}