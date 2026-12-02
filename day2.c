#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define INPUT "d2_input.txt"


int inst(char c,int i){
    switch (c){
        case 'r':
            return 0;
        case 'o':
            return 1;
        case 'y':
            return 2;
        case 'g':
            return 3;
        case 'b':
            return 4;
        case 'v':
            return 5;
        default:
            printf("unknown inst %c %d %d\n",c, c, i);
            exit(-1);
    }
}

int mod(int a,int b){
    return ((a%b)+b)%b;
}

int dist(int a, int b){
    return (b-a) == 0 ? 6 : mod(b-a,6);
}

int calc_dist(char* prog, int prog_len){
    int d = 0;
    int a = inst('r',-1);
    for (int i=0;i<prog_len;i++){
        int b = inst(prog[i],i);
        int c = dist(a,b);
        d +=c;
        a=b;
    }
    return d;
}

void rearrange(char* prog, int proglen){
    int prev = inst('r',-1);
    for (int i=0;i<proglen;i++){
        int curr = inst(prog[i],i);
        if (prev == curr){
            // printf("same\n");
            continue;
        }
        int maxpos=i;
        if (maxpos == proglen)
            break;
        int maxd=dist(prev,curr);
        // printf("start maxd %d\n", maxd);
        for (int j=i+1;j<proglen;j++){
            int next = inst(prog[j],j);
            int d = dist(prev,next);
            // printf("cmp %c %c %d\n",i==0?'r':prog[i-1],prog[j],d);
            if (d == 6){
                maxpos=j;
                maxd=d;
                break;
            }else if (d > maxd){
                maxd= d;
                maxpos=j;
            }
        }
        // printf("%c %d\n", prog[maxpos],maxd);
        char t = prog[maxpos];
        prog[maxpos]=prog[i];
        prog[i]=t;
        prev = inst(t,-1);
        // printf("%s\n",prog);
    }
}

int main(void){
    FILE* file = fopen(INPUT, "r");
    fseek(file,0,SEEK_END);
    int plen = ftell(file);
    fseek(file,0,SEEK_SET);
    char* prog = malloc(plen+1);
    fread(prog,1,plen,file);
    fclose(file);
    prog[plen]=0;
    printf("%d\n",calc_dist(prog,plen));
    rearrange(prog,plen);
    printf("%s\n", prog);
    printf("%d \n",calc_dist(prog,plen));
    free(prog);
    return 0;
}