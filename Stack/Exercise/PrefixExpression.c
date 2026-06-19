#include<stdio.h>
#include<string.h>
#include<math.h>
#include<stdlib.h>

typedef double Type;


int is_empty(Type stack[], int *top){return *top == 0;}
Type pop(Type stack[], int *top)
{
    if(!is_empty(stack, top))return stack[--(*top)];
    //first decrement, then fetch value
    //that's because top always points to the next empty place.
    else return NAN;
}
void push(Type stack[], int *top, Type x){stack[(*top)++] = x;}


double calculation(double a, double b, char operation)
{
    // printf("calculating:%.6lf %c %.6lf...", a, operation, b);
    switch(operation)
    {
        case '+':return a + b;
        case '-':return a - b;
        case '*':return a * b;
        case '/':return a / b;
        default:return NAN;
    };
}

int main()
{
    char expr[1005][405];
    int n=0;
    Type stack[1005];
    double num1, num2;
    int top = 0;
    char op;
    while(scanf("%s", expr[n]) == 1)n++;
    for(int i=n-1;i>=0;i--)
    {
        // printf("%s\n", expr[i]);
        op = expr[i][0];
        if((op == '+' || op == '-' || op == '*' || op == '/') && strlen(expr[i]) == 1)
        {
            num1 = pop(stack, &top);
            num2 = pop(stack, &top);
            push(stack, &top, calculation(num1, num2, op));
        }
        else push(stack, &top, atof(expr[i]));
    }
    printf("%f\n", stack[0]);
    return 0;
}
//* + 11.0 12.0 + 24.0 35.0