#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define idx(r,c,w) (c)*(w)+(r)
#define INPUT "d3_input.txt"

int calc_sqr_xy(char* map, int cx,int cy, int len,int w){
    int cnt=0;

    for (int i=1;i<len;i++){
        char c1=map[idx(cx+i,cy,w)];
        char c2=map[idx(cx,cy+i,w)];
        char c3=map[idx(cx+i,cy+i,w)];
        if (c1=='#' && c2=='#' && c3 == '#'){
            cnt++;
        }
    }
    return cnt;
}
int calc_rot_sqr_xy(char* map, int cx, int cy ,int len, int w){
    int cnt=0;
    for (int i=1;i<len;i++){
        for (int j=0;j<i;j++){
            char r1 = map[idx(cx+j,cy,w)];
            char r2 = map[idx(cx+i,cy+j,w)];
            char r3 = map[idx(cx,cy+i-j,w)];
            char r4 = map[idx(cx+i-j, cy+i,w)];
            if (r1=='#' && r2=='#' && r3 == '#' && r4=='#'){
                cnt++;
            }
        }
    }
    return cnt;
}
int calc_sqr(char* map, int w, int h ){
    int scnt=0;
    for (int i=0;i<w;i++){
        for (int j=0;j<h;j++){
            int maxl = ((w-i)>(h-j))?(h-j):(w-i);
            // if (map[idx(i,j,w)] == '#'){
            //     // printf("maxl %d\n",maxl);
            //     int c = calc_sqr_xy(map,i,j,maxl,w);
            //     scnt += c;
            // }
            int c = calc_rot_sqr_xy(map,i,j,maxl,w);
            scnt += c;
        }
    }
    return scnt;
}

void sanatize_inp(char* dst,char*src,int len){
    int j=0;
    for (int i=0;i<len;i++){
        if (src[i]!='\n'){
            dst[j++]=src[i];
        }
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

    char *map=calloc(plen+1,1);
    sanatize_inp(map,prog,plen+1);
    int map_len = sqrt(strlen(map));
    printf("len %zu\n", strlen(map));
    printf("len %zu\n", strlen(prog));
    int cnt = calc_sqr(map,map_len,map_len);
    printf("%d\n",cnt);
    return 0;
}