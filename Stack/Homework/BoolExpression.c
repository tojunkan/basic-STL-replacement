#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<math.h>
#include<ctype.h>

int is_empty_num(int stack[], int *top){return *top == 0;}
int pop_num(int stack[], int *top)
{
    if(!is_empty_num(stack, top))return stack[--(*top)];
    //first decrement, then fetch value
    //that's because top always points to the next empty place.
    else return nan("0x57AC");//stac(k)
}
int top_num(int stack[], int *top){return !is_empty_num(stack, top)?stack[*top - 1]:nan("0x57AC");}
void push_num(int stack[], int *top, int x){stack[(*top)++] = x;}
//direction accepts two value:
//1 means from the bottom to the top;
//-1 means from the top to the bottom.
void print_nums(int stack[], int *top, int direction)
{
    if (is_empty_num(stack, top)) {
        printf("empty.\n");
        return;
    }

    if (direction == 1) 
    {
        for (int i = 0; i < *top; ++i)printf("%d ", stack[i]);
    } else 
    {
        for (int i = *top - 1; i >= 0; --i)printf("%d ", stack[i]);
    }

    printf("\n");
}



int is_empty_op(char stack[], int *top){return *top == 0;}
char pop_op(char stack[], int *top)
{
    if(!is_empty_op(stack, top))return stack[--(*top)];
    //first decrement, then fetch value
    //that's because top always points to the next empty place.
    else return '\0';
}
char top_op(char stack[], int *top){return !is_empty_op(stack, top)?stack[*top - 1]:-1;}
void push_op(char stack[], int *top, char x){stack[(*top)++] = x;}
//direction accepts two value:
//1 means from the bottom to the top;
//-1 means from the top to the bottom.
void print_op(char stack[], int *top, int direction)
{
    if (is_empty_op(stack, top)) {
        printf("empty.\n");
        return;
    }

    if (direction == 1) 
    {
        for (int i = 0; i < *top; ++i)printf("%c ", stack[i]);
    } else 
    {
        for (int i = *top - 1; i >= 0; --i)printf("%c ", stack[i]);
    }

    printf("\n");
}

int check_priority(char op)
{
    if(op == '!')return 2;
    else if(op == '&' || op == '|')return 1;
    return 0;
}
int isoperator(char op){return op == '|' || op == '&' || op == '!';}

int calculation(int a, int b, char op)
{
    switch(op)
    {
        case '|':return a || b;
        case '&':return a && b;
        case '!':return !a;
        default:return 0xFFFFFFFF;
    };
}

int scanexpr(char *str)
{
    int val_stk[1000];
    char op_stk[1000];
    char top_operator;
    int op_top = 0, val_top = 0;
    int val1, val2;
    while(*str != '\0')
    {
        while(isspace(*str))str++;
        // printf("now is char %c (%d)\n", *str, (int)*str);
        if(*str == 'V')push_num(val_stk, &val_top, 1);
        else if(*str == 'F')push_num(val_stk, &val_top, 0);
        else if(*str == '(')push_op(op_stk, &op_top, *str);
        else if(*str == ')')
        {
            
            while(!is_empty_op(op_stk, &op_top) && top_op(op_stk, &op_top) != '(')
            {
                top_operator = pop_op(op_stk, &op_top);
                // printf("searching left quotation... find %c\n", top_operator);
                if(top_operator == '!')
                {
                    val1 = pop_num(val_stk, &val_top);
                    push_num(val_stk, &val_top, !val1);
                }
                else if(top_operator == '|' || top_operator == '&')
                {
                    val1 = pop_num(val_stk, &val_top);
                    val2 = pop_num(val_stk, &val_top);
                    push_num(val_stk, &val_top, calculation(val2, val1, top_operator));
                }
                // printf("searching left quotation...\n");
                // print_nums(val_stk, &val_top, 1);
                // print_op(op_stk, &op_top, 1);
            }
            pop_op(op_stk, &op_top);
        }
        else if(isoperator(*str))
        {
            while(!is_empty_op(op_stk, &op_top))
            {
                top_operator = top_op(op_stk, &op_top);
                int top_pri = check_priority(top_operator);
                int cur_pri = check_priority(*str);
                // printf("searching higher priority operators... find %c\n", top_operator);
                int should_pop = 0;
                if(*str == '!')should_pop = (top_pri > cur_pri);
                else should_pop = (top_pri >= cur_pri);
                if(should_pop && top_operator != '(')
                {
                    pop_op(op_stk, &op_top);
                    if(top_operator == '!')
                    {
                        val1 = pop_num(val_stk, &val_top);
                        push_num(val_stk, &val_top, !val1);
                    }
                    else if(top_operator == '|' || top_operator == '&')
                    {
                        val1 = pop_num(val_stk, &val_top);
                        val2 = pop_num(val_stk, &val_top);
                        push_num(val_stk, &val_top, calculation(val2, val1, top_operator));
                    }
                }
                else break;
            }
            
            push_op(op_stk, &op_top, *str);
            // printf("normal calculation...\n");
            // print_nums(val_stk, &val_top, 1);
            // print_op(op_stk, &op_top, 1);
        }
        str++;
    }
    while(!is_empty_op(op_stk, &op_top))
    {
        top_operator = pop_op(op_stk, &op_top);
        if(top_operator == '!')
        {
            val1 = pop_num(val_stk, &val_top);
            push_num(val_stk, &val_top, !val1);
        }
        else 
        {
            val1 = pop_num(val_stk, &val_top);
            val2 = pop_num(val_stk, &val_top);
            push_num(val_stk, &val_top, calculation(val2, val1, top_operator));
        }
        // printf("final calculation...\n");
        // print_nums(val_stk, &val_top, 1);
        // print_op(op_stk, &op_top, 1);
    }
    return top_num(val_stk, &val_top);
}

int input(char *buff, int maxn)
{
    if(!buff)return -1;
    int i=0, ch = 0;
    while((ch = getchar()) != EOF && ch != '\n' && i < maxn)buff[i++] = ch;
    buff[i] = '\0';
    return i;
}

int main()
{
    char expression[1005];

    while(input(expression, 1004) > 0)
    {
        if(scanexpr(expression))printf("V\n");
        else printf("F\n");
    }
    return 0;
}

/*
( V | V ) & F & ( F| V)
 !V | V & V & !F & (F | V ) & (!F | F | !V & V)
(F&F|V|!V&!F&!(F|F&V))
*/