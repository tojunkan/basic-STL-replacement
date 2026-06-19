#include<stdio.h>
#include<stdlib.h>

#define MAXNUM 100
#define DataType int
typedef struct SeqList {
    DataType ele[MAXNUM];
    int n; /* n < MAXNUM */
} SeqList;

typedef SeqList* PSeqlist;
PSeqlist createNullList_seq(void){
    PSeqlist a = (PSeqlist)malloc(sizeof(SeqList));
    //do not allocate a local variable here!
    if (a != NULL) {
        a->n = 0;
    }
    return a;
}

int insert_seq(PSeqList plist, int p, DataType x);