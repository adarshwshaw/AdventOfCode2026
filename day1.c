#include <stdio.h>
#include <stdlib.h>

#define INPUT "d1_input.txt"

typedef struct {
    int k;
    int v;
} KV;

typedef struct {
    int len,cap;
    KV* data;
} Map;

void insert_id(Map* map, int id){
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

int compare(const void *elem1, const void *elem2){
    KV* kv1 = (KV*)elem1;
    KV* kv2 = (KV*)elem2;
    return kv2->v - kv1->v;
}

#define BUF_CAP 16
int main(void){
    FILE* file = fopen(INPUT, "r");
    char buff[BUF_CAP];
    Map hm = {0};
    while (fgets(buff,BUF_CAP,file) != NULL){
        int id = atoi(buff);
        insert_id(&hm,id);       
    }
    fclose(file);
    int cnt=0;
    qsort(hm.data,hm.len,sizeof(KV),compare);
    for (int i=0;i<hm.len;i++){
        KV kv=hm.data[i];
        printf("id=%d cnt=%d\n",kv.k,kv.v);
        cnt += kv.v;
    }
    printf("audit cnt %d\n",cnt);
    unsigned int res=1;
    for (int i=0;i<3;i++){
        KV kv=hm.data[i];
        res *= (unsigned)kv.k;
    }
    printf("result = %d\n", res);
    res=1;
    for (int i=0;i<3;i++){
        KV kv=hm.data[hm.len-1-i];
        res *= (unsigned)kv.k;
    }
    printf("min result = %d", res);
    return 0;
}