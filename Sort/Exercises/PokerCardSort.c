#include<stdio.h>

typedef struct{
    int suit;
    //Spade = 3;
    //Heart = 2;
    //Club = 1;
    //Diamond = 0.
    //Spade > Heart > Club > Diamond
    int point;
    //note that A = 14, K = 13, Q = 12, J = 11.
} Poker;

void get_card(Poker *a)
{
    char buff[5];
    scanf("%s", buff);
    //need check
    if(buff[0] == 'S')a->suit = 3;
    else if(buff[0] == 'H')a->suit = 2;
    else if(buff[0] == 'C')a->suit = 1;
    else if(buff[0] == 'D')a->suit = 0;
    if(buff[1] == 'A')a->point = 14;
    else if(buff[1] == 'K')a->point = 13;
    else if(buff[1] == 'Q')a->point = 12;
    else if(buff[1] == 'J')a->point = 11;
    else if(buff[1] == '1')a->point = 10;
    else a->point = buff[1] - '0';
}

void put_card(Poker a)
{
    if(a.suit == 3)printf("S");
    else if(a.suit == 2)printf("H");
    else if(a.suit == 1)printf("C");
    else if(a.suit == 0)printf("D");
    if(a.point == 14)printf("A");
    else if(a.point == 13)printf("K");
    else if(a.point == 12)printf("Q");
    else if(a.point == 11)printf("J");
    else printf("%d", a.point);
    printf(" ");
}

int cmp(Poker a, Poker b)
{
    //Spade > Heart > Club > Diamond
    if(a.suit > b.suit)return 1;
    else if(b.suit > a.suit)return -1;
    if(a.point > b.point)return 1;
    else if(b.point > a.point)return -1;
    return 0;
}

void swap(Poker *a, Poker *b)
{
    Poker t = *a;
    *a = *b;
    *b = t;
}

void qsort(Poker a[], int l, int r)
{
    if(r - l <=1)return;
    Poker pivot = a[l];
    int mid = l+1;
    for(int i=l+1;i<r;i++)if(cmp(a[i], pivot) > 0)swap(&a[i], &a[mid++]);
    mid--;
    swap(&a[mid], &a[l]);
    qsort(a, l, mid);
    qsort(a, mid+1, r);
}

int main()
{
    Poker card[15];
    for(int i=0;i<13;i++)get_card(card+i);
    qsort(card, 0, 13);
    for(int i=0;i<13;i++)put_card(card[i]);
    return 0;
}

/*
H2 S3 C3 D5 H6 C9 H9 C10 HJ SQ DQ SK CA

CA CK CQ CJ C10 C9 S2 S3 S4 S5 S6 S7 S8

SA HA CA DA SK HK CK DK SQ HQ DQ CQ SJ
 */