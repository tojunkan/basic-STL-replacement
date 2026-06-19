#include<stdio.h>
#include<math.h>
#include<string.h>
#include<ctype.h>

typedef double Type;

int input(char *buffer, int max)
{
    int i=0;
    char ch;
    while(i<max && (ch = getchar()) != EOF && ch != '\n')buffer[i++] = ch;
    buffer[i] = '\0';
    return i;
}

int is_float_char(char c, int is_after_dot)
{
    if(!is_after_dot && c == '.')return 2;
    else if(is_after_dot && c == '.')return 0;
    return (c>='0' && c<='9') || c=='-';
}

//argument direction accepts two type of values:
//1 means left to right
//-1 means right to left
//otherwise return NAN.
//note: there is ambiguous place, for example, when gets:
//string: "...3456.6.7" and direction = -1,
//the function returns 6.7 rather than 3456.6 .
int get_first_float(char *str, int direction, double *ans)
{
    int len = strlen(str);
    char *pointer = NULL;

    if(direction == 1)pointer = str;
    else if(direction == -1)pointer = str + len - 1;
    else return NAN;//if get illegal direction, return NAN;

    while(1)
    {
        if(direction == 1 && *pointer == '\0')break;
        if(direction == -1 && pointer < str)break;
        if(is_float_char(*pointer, 0))break;
        // printf("jump from %c to %c...\n", *pointer, *(pointer + direction));
        pointer += direction;
    }
    if(pointer < str || *pointer == '\0')return NAN;
    //if the string has no float number, return NAN.
    
    char *start = pointer;
    int is_after_dot = 0, tmp;
    // printf("starts from:%d, direction:%d\n", start - str, direction);
    while(1)
    {
        if(direction == 1 && *pointer == '\0')break;
        if(direction == -1 && pointer < str)break;
        tmp = is_float_char(*pointer, is_after_dot);
        if(tmp == 2)is_after_dot = 1;
        else if(tmp == 0)break;
        // printf("jump from %c to %c...\n", *pointer, *(pointer + direction));
        pointer += direction;
    }
    // printf("ends with:%d, direction:%d\n", pointer - str, direction);
    char buffer[400];
    char *temp;
    if(direction == -1)
    {
        temp = pointer;
        pointer = start;
        start = temp;
        //when direction equals 1, 
        //  the variable start points to the first floatchar
        //  while the pointer points to the firts non-floatchar;
        //but when direction equals -1 and afer swap,
        //  the variable start points to the character before the first char,
        //  while the pointer points to the last floatchar.
        pointer++;
        start++;
    }

    strncpy(buffer, start, pointer-start);
    buffer[pointer-start] = '\0';

    // printf("%s\n", buffer);
    *ans = atof(buffer);
    return start - str;
    //return index
}

int main()
{
    char str[1005];
    double ans;
    input(str, 1004);
    get_first_float(str, 1, &ans);
    printf("%lf\n", ans);
    get_first_float(str, -1, &ans);
    printf("%lf\n", ans);
}