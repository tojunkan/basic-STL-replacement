#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<math.h>
#include<ctype.h>
#include"Input.c"

double next_float(const char *s, char **endptr)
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
    if(*s == '+')s++;
    else if(*s == '-')sgn = -1, s++;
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

int main()
{
    char str[1005];
    char *pointer = NULL;
    while(input(str, 1004))
    {
        printf("%lf\n", next_float(str, &pointer));
    }
    return 0;
}