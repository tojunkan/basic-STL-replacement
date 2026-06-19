#include<stdio.h>

typedef char Type;


int is_empty(Type stack[], int *top){return *top == 0;}
Type pop(Type stack[], int *top)
{
    if(!is_empty(stack, top))return stack[--(*top)];
    //first decrement, then fetch value
    //that's because top always points to the next empty place.
    else return '\0';
}
void push(Type stack[], int *top, Type x){stack[(*top)++] = x;}

int match(char *str)
{
    Type stk[10005];
    int top = 0;
    for(int i=0;str[i] != '\0'; i++)
    {
        if(str[i] == '(' || str[i] == '[' || str[i] == '{')push(stk, &top, str[i]);
        if(str[i] == ')')if(pop(stk, &top) != '(')return 0;
        if(str[i] == ']')if(pop(stk, &top) != '[')return 0;
        if(str[i] == '}')if(pop(stk, &top) != '{')return 0;
    }
    if(is_empty(stk, &top))return 1;
    return 0;
}
int main()
{
    char quote[10005];
    scanf("%s", quote);
    if(match(quote))printf("Yes\n");
    else printf("No\n");
    return 0;
}