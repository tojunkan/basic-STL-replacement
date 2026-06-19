#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct {
    char id[7], name[15];
    int a, b, c, tot;
} Students;

void get_stu(Students *s, int subjects) {
    s->a = s->b = s->c = 0;
    if(subjects == 1)scanf("%s%s%d", s->id, s->name, &s->a);
    if(subjects == 2)scanf("%s%s%d%d", s->id, s->name, &s->a, &s->b);
    if(subjects == 3)scanf("%s%s%d%d%d", s->id, s->name, &s->a, &s->b, &s->c);
    s->tot = s->a + s->b + s->c;
}

void print_stu(Students s, int subjects) {
    if(subjects == 1)printf("%s %s %d %d", s.id, s.name, s.a, s.tot);
    if(subjects == 2)printf("%s %s %d %d %d", s.id, s.name, s.a, s.b, s.tot);
    if(subjects == 3)printf("%s %s %d %d %d %d", s.id, s.name, s.a, s.b, s.c, s.tot);
    printf("\n");
}

int sort_type;

int cmp(const void *x, const void *y) {
    Students *a = (Students*)x;
    Students *b = (Students*)y;

    if(sort_type == 0) {
        if(a->tot != b->tot)
            return b->tot - a->tot;
        else
            return strcmp(a->id, b->id);
    }
    else if(sort_type == 1) {
        return strcmp(a->id, b->id);
    }
    else if(sort_type == 2) {
        if(strcmp(a->name, b->name) != 0)
            return strcmp(a->name, b->name);
        else
            return strcmp(a->id, b->id);
    }
    return 0;
}

Students stu[100005];

int main() {
    int n, m, c;
    scanf("%d%d%d", &n, &m, &c);
    sort_type = c;

    for(int i=0;i<n;i++)
        get_stu(stu+i, m);

    qsort(stu, n, sizeof(Students), cmp);

    for(int i=0;i<n;i++)
        print_stu(stu[i], m);

    return 0;
}