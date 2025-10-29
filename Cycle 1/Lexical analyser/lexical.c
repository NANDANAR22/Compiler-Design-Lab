#include <stdio.h>
#include <string.h>
#include <ctype.h>

int isKeyword(char word[]){
    char keyword[32][10]={"auto","extern","static","typedef","register",
                           "break","continue","goto","switch","case","default","if","else","do","while","for","return",
                           "char","int","double","float","void",
                           "long","short","signed","unsigned",
                           "struct","union","enum",
                           "const","volatile","sizeof"};
    for(int i=0;i<32;i++){
        if(strcmp(keyword[i],word)==0){
            return 1;
        }
    }
    return 0;
}

int isOperator(char ch){
    char op[]="+-*/=%";
    for(int i=0;i<6;i++){
        if(ch==op[i]){
            return 1;
        }
    }
    return 0;
}

int isSeparator(char ch){
    char sep[]="()[]{},;#";
    for(int i=0;i<9;i++){
        if(ch==sep[i]){
            return 1;
        }
    }
    return 0;
}

int main(){
    char filename[50],word[50],ch;
    int i=0;
    
    printf("Enter filename: ");
    scanf("%s",filename);
    
    FILE *fp=fopen(filename,"r");
    if(fp==NULL){
        printf("cannot open file\n");
        return 0;
    }

    while((ch=fgetc(fp))!=EOF){
            
        if(ch=='/'){
            char next=fgetc(fp);
            if(next=='/'){
                while( (ch=fgetc(fp))!='\n' && ch != EOF)
                    continue;
            } else{
                ungetc(next,fp);
                if (i > 0) {
                    word[i] = '\0';
                    if (isKeyword(word))
                        printf("%s is a keyword\n", word);
                    else
                        printf("%s is an identifier\n", word);
                    i = 0;
                }
                printf("/ is an operator\n");
                continue;
            }
        }
        
        if(isalnum(ch) || ch=='_'){
            word[i++]=ch;
        }else{
            if(i>0){
                word[i]='\0';
                if(isKeyword(word)){
                    printf("%s is a keyword\n",word);
                }else{
                    printf("%s is a identifier\n",word);
                }
                i=0;
            }
        }
        
        if(isOperator(ch)){
            printf("%c is an operator\n",ch);
        }
        
        if(isSeparator(ch)){
            printf("%c is an separator\n",ch);
        }
    }
    
    if(i > 0){
        word[i] = '\0';
        if(isKeyword(word))
            printf("%s is a keyword\n", word);
        else
            printf("%s is an identifier\n", word);
    }

    fclose(fp);
    return 0;
}