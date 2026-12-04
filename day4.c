#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INPUT "d4_input.txt"
char* strdup_s(char* s){
    int l = strlen(s);
    char* res = malloc(l);
    strcpy(res,s);
    return res;
}

int calc_p(const char* processable){
    char prefix[20000];
    int k=0,len=strlen(processable);
    for (int i =1;i<len;i++){
        memset(prefix,0,20000);
        int flag=1;
        for (int j=0;j<len;j++){
            int pos=j%i;
            char c=processable[j];
            if (c != '?'){
                if (prefix[pos]==0)
                    prefix[pos]=c;
                else if(prefix[pos] != c){
                    flag=0;
                    break;
                }
            } 
        }
        if (flag){
            k=i;
            break;
        }
    }
    for (int i =0;i<k;i++){
        if (prefix[i] == 0)
            prefix[i]='.';
    }
    // if (k == 0 ) k = strlen(processable);
    printf("in %s\tlen %d\tp %s\n",processable,k,prefix);
    return k;
}
#define BUF_CAP 128

void sanatize_inp(char* dst,char*src,int len){
    int j=0;
    for (int i=0;i<len;i++){
        if (src[i]!='\n'){
            dst[j++]=src[i];
        }
    }
}
int main(void){
    // part 1
    // FILE* file = fopen(INPUT, "r");
    // char buff[BUF_CAP];
    // int sum=0;
    // while (fgets(buff,BUF_CAP,file) != NULL){
    //     int l=strlen(buff);
    //     buff[l-1]=0;
    //     sum += calc_p(buff);    
    // }
    // fclose(file);
    FILE* file = fopen(INPUT, "r");
    fseek(file,0,SEEK_END);
    int plen = ftell(file);
    fseek(file,0,SEEK_SET);
    char* prog = malloc(plen+1);
    fread(prog,1,plen,file);
    fclose(file);
    prog[plen]=0;
    char *map=calloc(plen+1,1);
    sanatize_inp(map,prog,plen+1);
    int sum = calc_p(map);
    printf("tot %d \n",sum);
    return 0;
}