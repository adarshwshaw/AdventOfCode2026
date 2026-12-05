#define _CRT_DEPRECATE_TEXT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    NUMBER,
    OCT,
    BKSP,
    DIV,
    MUL,
    ARROW
} ButtonType;

typedef struct {
    ButtonType type;
    int i1;
    int i2;
} Button;

typedef struct {
    int k;
    int v;
} KV;

typedef struct {
    int len,cap;
    KV* data;
} Map;

void insert_sum(Map* map, int id){
    if (map->cap == 0){
        map->cap=32;
        map->data = malloc(map->cap*sizeof(KV));
        map->data[map->len++]=(KV){.k=id,.v=1};
    }else if (map->len == map->cap){
        map->cap *=2;
        map->data = realloc(map->data,map->cap*sizeof(KV));
    }
    int not_found=1;
    for (int i = 0;i<map->len;i++){
        if (map->data[i].k == id){
            not_found=0;
            map->data[i].v += 1;
            break;
        }
    }
    if (not_found){
        map->data[map->len++]=(KV){.k=id,.v=1};
    }
}

typedef struct {
    int k;
    int v;
} KVis;

typedef struct {
    int len,cap;
    KVis* data;
} Vis;

int is_visited(Vis* map, int k, int start_val){
    for (int i = 0;i<map->len;i++){
        if (map->data[i].k == k && map->data[i].v==start_val){
            return 1;
        }
    }
    return 0;
}

void mark_visited(Vis* map, int k, int start_val){
    if (map->cap == 0){
        map->cap=32;
        map->data = malloc(map->cap*sizeof(KVis));
        map->data[map->len++]=(KVis){.k=k,.v=start_val};
    }else if (map->len == map->cap){
        map->cap *=2;
        map->data = realloc(map->data,map->cap*sizeof(KVis));
    }
    map->data[map->len++]=(KVis){.k=k,.v=start_val};
}

int but_calc(int val, Button b){
    char new[255]={0};
    switch(b.type){
        case NUMBER:
            return (val*10)+b.i1;
        case OCT:
            sprintf(new,"%o",val);
            val = atoi(new);
            return val;
        case BKSP:
            val = val/10;
            return val;
        case DIV:
            val = val/b.i1;
            return val;
        case MUL:
            val = val*b.i1;
            return val;
        case ARROW:
            _itoa(val, new,10);
            int l = strlen(new);
            char x = '0'+b.i1;
            char y = '0'+b.i2;
            for (int i =0;i<l;i++){
                if (new[i]==x)
                    new[i]=y;
            }
            val = atoi(new);
            return val;
        default:
            printf("Error unknown button type\n");
            exit(1);
    }
}
Map map = {0};
Vis kvis={0};
int permut(const Button* arr,int buts, int k,int lim, int start_val){
    if (start_val >= lim){
        return start_val;
    }
    if (k == 0){
        if (start_val < lim)
            insert_sum(&map,start_val);
        return start_val;
    }
    if (is_visited(&kvis,k,start_val)){
        return start_val;
    }
    mark_visited(&kvis,k,start_val);
    k--;
    for (int i=0;i<buts;i++){
        int new_val = but_calc(start_val,arr[i]);
        if (new_val < lim){
            insert_sum(&map,new_val);
            permut(arr,buts,k,lim,new_val);
        }
    }
    return 0;
}

int main(void){
    //[9] [*9] [/2] [1->9] [oct] [bksp]
    // Button btns[]={
    //     {
    //         .type=NUMBER,
    //         .i1=9
    //     },
    //     {
    //         .type=MUL,
    //         .i1=9
    //     },
    //     {
    //         .type=DIV,
    //         .i1=2
    //     },
    //     {
    //         .type=ARROW,
    //         .i1=1,
    //         .i2=9
    //     },
    //     {
    //         .type=OCT
    //     },
    //     {
    //         .type=BKSP
    //     }
    // };

    //[*6] [1->9] [9] [3] [0->4] [oct] [bksp] [/3] [*5]
    Button btns[]={
        { .type=MUL, .i1=6 },
        { .type=ARROW, .i1=1, .i2=9 },
        { .type=NUMBER, .i1=9 },
        { .type=NUMBER, .i1=3 },
        { .type=ARROW, .i1=0, .i2=4 },
        { .type=OCT },
        { .type=BKSP },
        { .type=DIV, .i1=3 },
        { .type=MUL, .i1=5 }
    };
    int l = sizeof(btns)/sizeof(btns[0]);
    int ll = map.len;
    for(int i=0;i<15;i++){
        printf("round %d\n",i);
        permut(btns,l,i,10000,0);
        if (map.len > ll){
            ll = map.len;
        }else{
            break;
        }
    }
    int sum=0;
    for (int i=0;i<map.len;i++){
        sum+=map.data[i].k;
        printf("return %d\n",map.data[i].k);
    }
    printf("len %d\n",map.len);
    printf("sum=%d\n",sum);
    return 0;
}