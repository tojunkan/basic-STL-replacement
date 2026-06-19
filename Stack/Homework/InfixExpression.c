#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<math.h>
#include<ctype.h>

int is_empty_num(double stack[], int *top){return *top == 0;}
double pop_num(double stack[], int *top)
{
    if(!is_empty_num(stack, top))return stack[--(*top)];
    //first decrement, then fetch value
    //that's because top always points to the next empty place.
    else return nan("0x57AC");//stac(k)
}
double top_num(double stack[], int *top){return !is_empty_num(stack, top)?stack[*top - 1]:nan("0x57AC");}
void push_num(double stack[], int *top, double x){stack[(*top)++] = x;}
//direction accepts two value:
//1 means from the bottom to the top;
//-1 means from the top to the bottom.
void print_nums(double stack[], int *top, int direction)
{
    if (is_empty_num(stack, top)) {
        printf("empty.\n");
        return;
    }

    if (direction == 1) 
    {
        for (int i = 0; i < *top; ++i)printf("%lf ", stack[i]);
    } else 
    {
        for (int i = *top - 1; i >= 0; --i)printf("%lf ", stack[i]);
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

int priority_check(char op)
{
    if(op == '*' || op == '/')return 2;
    else if(op == '+' || op == '-')return 1;
    return 0;
}
int isoperator(char op){return op == '+' || op == '-' || op == '*' || op == '/';}

double calculation(double a, double b, char op)
{
    switch(op)
    {
        case '+':return (double)((int)a + (int)b);
        case '-':return (double)((int)a - (int)b);
        case '*':return (double)((int)a * (int)b);
        case '/':return (double)((int)a / (int)b);
        default:return nan("0xCAFE");
    };
}

double next_float(const char *s, char **endptr, int get_sign)
{
    const char *start = s;
    //first record the start of string, if number reading
    //encounters fatal, then assign it to endptr.
    while(isspace((unsigned char)*s))s++;
    //isspace, isdigit should pass in unsigned char. that's because
    //the realization of them lies in accessing arrays, whose indexs 
    //are the passed-in argument char.
    //another fact is that the argument will hoisted to int, not char.
    //that is to say, if there are extended characters in string, 
    //its number is 0x80 to 0xFF, then it'll be recognize as negative int
    //and program will access negative number index in an array, which
    //will cause segmentation fault.
    char *dot = NULL;
    double sgn = 1;
    if(get_sign)
    {
        if(*s == '+')s++;
        else if(*s == '-')sgn = -1, s++;
    }
    double val = 0.0;//final return value.
    int hasdigit = 0;
    *endptr = (char *)s;
    while(isdigit((unsigned char)*s))val = val * 10 + (*s - '0'), s++, hasdigit = 1;
    if(*s == '.')
    {
        s++, dot = (char *)s;
        while(isdigit((unsigned char)*s))val = val * 10 + (*s - '0'), s++, hasdigit=1;
        val /= pow(10, s-dot);
    }
    //return directly, otherwise might encounter '\0'.
    //that way up here has bug, because it can't process inputs like "123e4".


    if(*s == 'E' || *s == 'e')
    {
        s++;
        int expo = 0, expsgn = 1;
        if(*s == '+')s++;
        else if(*s == '-')expsgn = -1, s++;
        while(isdigit((unsigned char)*s))expo = expo * 10 + (*s - '0'), s++;
        val *= pow(10, expsgn * expo);
    }
    if(hasdigit == 0)
    {
        if(endptr)*endptr = (char *)start;
        //check if endptr == NULL, otherwise 
        //dereference for NULL will cause error.
        return nan("0xFA7A1");//fatal
    }
    *endptr = (char *)s;
    return sgn * val;
}

double scanexpr(char *str)
{
    double num[600];
    char op[600], oper;
    char *pointer = str;
    double tmp, num1, num2;
    int num_top = 0, op_top = 0;

    char prev = '\0';
    //this variable records the previous element in the expression.
    //it's designed to distinguish negative numbers from subtraction.
    while(*pointer != '\0')
    {
        // printf("last element is %c, while now scanning element starts with %c\n", prev, *pointer);
        if(prev == '\0' || prev == '(' || isoperator(prev))tmp = next_float(pointer, &pointer, 1);
        else tmp = next_float(pointer, &pointer, 0);
        // printf("encounter number %lf, remaining string:%s\n", tmp, pointer);
        if(isspace((unsigned char)*pointer))pointer++;
        if(tmp == tmp)//if encounters a number
        {
            push_num(num, &num_top, tmp);
            // print_nums(num, &num_top, 1);
            prev = '0';//update prev representing the last element is a number.
        }
        else //if encounters an operator:
        {
            if(*pointer == '(')
            {
                push_op(op, &op_top, '(');
                prev = '(';
            }
            else if(*pointer == ')')//deal with the quotations
            {
                while(top_op(op, &op_top) != '(')
                {
                    num2 = pop_num(num, &num_top);
                    num1 = pop_num(num, &num_top);
                    oper = pop_op(op, &op_top);
                    push_num(num, &num_top, calculation(num1, num2, oper));
                }
                pop_op(op, &op_top);//pop out the left quotation.
                prev = ')';
            }
            else
            {
                while((priority_check(*pointer) <= priority_check(top_op(op, &op_top))))
                {
                    if(*pointer == '(')break;
                    num2 = pop_num(num, &num_top);
                    num1 = pop_num(num, &num_top);
                    oper = pop_op(op, &op_top);
                    push_num(num, &num_top, calculation(num1, num2, oper));
                }
                push_op(op, &op_top, *pointer);
                prev = *pointer;
            }
            // printf("encounter operator %c\n", *pointer);
            //printf("nums:")
            // print_nums(num, &num_top, 1);
            // print_op(op, &op_top, 1);
            pointer++;
        }
    }
    while(!is_empty_op(op, &op_top))
    {
        num2 = pop_num(num, &num_top);
        num1 = pop_num(num, &num_top);
        oper = pop_op(op, &op_top);
        push_num(num, &num_top, calculation(num1, num2, oper));
        // print_nums(num, &num_top, 1);
        // print_op(op, &op_top, 1);
    }
    return top_num(num, &num_top);
    return nan("0xdefa");//defa(ult)
}

int input(char *buff, int maxn)
{
    if(buff == NULL || maxn < 0)return -1;
    int i=0;
    int ch;
    //type char may be signed or unsigned either, so int is better.
    while((ch = getchar()) != EOF && ch != '\n' && i<maxn)buff[i++] = ch;
    buff[i] = '\0';
    return i;
}

int main()
{
    char expr[605];
    int n;
    scanf("%d", &n);
    getchar();//scanf will left '\n' in buffer.
    while(n--)
    {
        input(expr, 604);
        printf("%d\n", (int)scanexpr(expr));
    }
    return 0;
}