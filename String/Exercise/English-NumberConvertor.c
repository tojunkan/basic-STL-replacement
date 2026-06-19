#include<stdio.h>
#include<string.h>
#include<stdlib.h>

typedef struct {
    const char *word;
    int len;
    int value;
    int *next;
} WordToken;

// 0-9
WordToken digits[] = {
    {"zero",    4,  0, NULL},
    {"one",     3,  1, NULL},
    {"two",     3,  2, NULL},
    {"three",   5,  3, NULL},
    {"four",    4,  4, NULL},
    {"five",    4,  5, NULL},
    {"six",     3,  6, NULL},
    {"seven",   5,  7, NULL},
    {"eight",   5,  8, NULL},
    {"nine",    4,  9, NULL},
    {NULL,      0,  0, NULL}  // 哨兵，用于判断结束
};

// 10-19
WordToken teens[] = {
    {"ten",       3,    10, NULL},
    {"eleven",    6,    11, NULL},
    {"twelve",    6,    12, NULL},
    {"thirteen",  8,    13, NULL},
    {"fourteen",  8,    14, NULL},
    {"fifteen",   7,    15, NULL},
    {"sixteen",   7,    16, NULL},
    {"seventeen", 9,    17, NULL},
    {"eighteen",  8,    18, NULL},
    {"nineteen",  8,    19, NULL},
    {NULL,        0,    0, NULL}
};

// 20,30,...90
WordToken tys[] = {
    {"twenty",  6,  20, NULL},
    {"thirty",  6,  30, NULL},
    {"forty",   5,  40, NULL},
    {"fifty",   5,  50, NULL},
    {"sixty",   5,  60, NULL},
    {"seventy", 7,  70, NULL},
    {"eighty",  6,  80, NULL},
    {"ninety",  6,  90, NULL},
    {NULL,      0,  0, NULL}
};

WordToken hundred[] = {
    {"hundred",  7, 100, NULL},
    {NULL,       0, 0, NULL}
};

// units
WordToken units[] = {
    {"thousand", 8, 1000, NULL},
    {"million",  7, 1000000, NULL},
    {NULL,       0, 0, NULL}
};

// sign
WordToken signs[] = {
    {"negative", 8, -1, NULL},
    {NULL,       0, 0, NULL}
};

int input(char *buffer, int max)
{
    int i=0;
    char tmp;
    while(i < max &&(tmp = getchar()) != EOF && tmp != '\n')
    {
        buffer[i++] = tmp;
    }
    buffer[i] = '\0';
    if(strlen(buffer) == 0)return 0x80000000;
    return i;
}

//this function returns an array (next) that:
//for every index in next, the value is 
//the length of the lagest prefix who is totally equal to the same length suffix.
//eg:
//for string                            abcabca:
//the according array "next" should be: 0001234.
//here, next[6] == 4 means that the longest same prefix and suffix has length of 4.
//(which is abca(string[0:3]) and abca(string[3:6]).)
int *get_prefix(char *str, int len)
{
    if(len == 0)return NULL;
    int *next = (int *)malloc(sizeof(int)* len);
    int j;
    next[0] = 0;
    //the string with only one character has neither prefix nor suffix.
    //so we set the first one to zero.
    for(int i=1;i<len;i++)
    {
        j = next[i-1];
        while(str[i] != str[j] && j > 0)j = next[j];
        //the core idea is that,
        //given the longest same suffix and prefix in the string[0:i-1], we can first check
        //if the next character after suffix and prefix are same. 
        //(note that the next character after the suffix is actually str[i]).
        //that's how we extend the consideration to the str[i](when we get the result in range[0:i-1]).

        //it's very clear that the next[i] should be next[i-1] + 1 when the prefix and suffix can be extend,
        //but what if the characters are not the same?(which is "str[i]!=str[j]" in the above code)
        //that means maybe we used too long prefix, and we should get it shorter to see if it works.
        //a critical property is that, the suffix of the suffix should be the same as the prefix of the prefix.
        //take an example:
        //for string abcabcab:
        //we see that longest same prefix and suffix is abcab
        //and we take it as a new string,
        //and the longest same prefix and suffix is ab.
        //if we use "[]" to quote the prefix and "{}" to quote the suffix, then we get:
        //[[ab]c{{[ab]}]c{ab}}
        //we can see that in prefix[[ab]c{ab}], its prefix "ab" is equal to
        //the suffix of the suffix{[ab]c{ab}}, "ab" in other words.
        //that means we can recurse to get a much smaller prefix-suffix.
        //until it reaches zero, which means no matched prefix.
        if(str[i] == str[j])j++;
        //if the loop was broke by the condition j>0, then there has two cases:
        //if the str[i] == str[0] then we can extend the array next.
        //or else, the str[i] != str[0], which means no satisfied extension, then we should reset next[i] to 0.
        next[i] = j;
    }
    return next;
}

//this function finds the position of the string pattern appear in the string text for the first time.
//if pattern is not in the text, return -1.
//note that you can generate the array next on your own (by calling function get_prefix)
//or the function can generate it if you give value NULL to the parameter next.
int KMP(char *pattern, char *text, int *next)
{
    int lenp = strlen(pattern), lent = strlen(text);
    if(lenp == 0)return -1;
    int flag = 0;
    if(next == NULL)next = get_prefix(pattern, lenp), flag=1;
    int i=0, j=0;
    //variable explanation:
    //i points to the index that current character to be judged in text;
    //j points to the index that current character to be judged in pattern.
    for(;i<lent;i++)
    {
        //here the matching process is same with the generating "next" part.
        while(text[i] != pattern[j] && j > 0)j = next[j-1];
        //given the matched part (pattern[0:j-1] and text[i-j-1:i-1]),
        //if the next character is then extend i and j(which the code below presents)
        //otherwise find the lagest same prefix and suffix that can be extended
        //until j reaches zero(which means there are no such prefix.).
        if(text[i] == pattern[j]) j++;
        if(j == lenp)return i - lenp + 1;
    }
    if(flag)free(next);
    return -1;
}

void build_table(WordToken *table)
{
    for(int i=0;table[i].word != NULL;i++)
    {
        table[i].len = strlen(table[i].word);
        table[i].next = get_prefix((char *)table[i].word, table[i].len);
    }
}

void init_word_tokens(void)
{
    build_table(digits);
    build_table(teens);
    build_table(tys);
    build_table(hundred);
    build_table(units);
    build_table(signs);
}

WordToken get_closest_ele(char *str, int *pointer, WordToken *table)
{
    WordToken ans = {NULL, 0, 0, NULL};
    int tmp, minidx = strlen(str);
    for(int i=0;table[i].word != NULL;i++)
    {
        if((tmp = KMP((char *)table[i].word, str + *pointer, table[i].next)) != -1 && tmp < minidx)
        //note that here, tmp is always a variable that records the local index, start countin from *pointer.
        {
            minidx = tmp;
            ans = table[i];
        }
    }
    *pointer += (minidx != strlen(str))?minidx + ans.len:0;
    // printf("pointer:%d\n", *pointer);
    //update *pointer when found at least one element. Otherwise no change.
    //if minidx still remain the length of the string, which means no matches,
    //then we should not change the pointer.
    return ans;
}

void free_table(WordToken *table)
{
    for(int i=0;table[i].word != NULL;i++)
    {
        free(table[i].next);
        table[i].next = NULL;
    }
}

void free_word_tokens()
{
    free_table(digits);
    free_table(teens);
    free_table(tys);
    free_table(hundred);
    free_table(units);
    free_table(signs);
}

void test_print(int ans, char *str, int pointer)
{
    printf("ans:%d\n", ans);
    printf("total string is:\t %s\n", str);
    printf("start searching from: %d\n", pointer);
    printf("remaining string is:\t %s\n", str+pointer);
}

//note that here, pointer worked as a member to record the index of the matched part,
//since out of the function, the change of the pointer cannot be recognized.
int get_hundreds(char *str, int *pointer,int right)
{
    int tmp = *pointer;
    WordToken a;

    int ans=0;
    //step 1: match a number
    a = get_closest_ele(str, &tmp, digits);
    //note that here tmp is updated.
    ans = a.value;
    // test_print(ans, str, *pointer + tmp);

    //step 2: match "hundred"
    a = get_closest_ele(str, &tmp, hundred);
    //and here tmp is updated again.
    if(tmp > right)return 0;
    //if only matches "hundred" beyond current unit (e.g. "ten thousand and five hundred"), see it as 0.
    else if(a.word == NULL)return 0;
    //if no matches for word "hundred" then return 0;
    *pointer = tmp;
    //finally update *pointer.
    return ans * 100;
}

//note:this code should run after function "get_hundreds" is called.
//otherwise the recognition for number might get error.
int get_current_ele(char *str, int *pointer,int right, WordToken *table)
{
    int tmp = *pointer;
    WordToken a;

    int ans=0;

    //match "tys"
    a = get_closest_ele(str, &tmp, table);
    ans = a.value;
    // test_print(ans, str, tmp);

    //and here tmp is updated.
    if(tmp > right)return 0;
    //if only matches "hundred" beyond current unit (e.g. "ten thousand and five hundred"), see it as 0.
    else if(a.word == NULL)return 0;
    //if no matches for word "hundred" then return 0;
    *pointer = tmp;
    //finally update *pointer.
    return ans;
}

int get_current_unit(char *str, int *pointer)
{
    int right = strlen(str), tmp = *pointer;
    
    // printf("full string length is:%d, while pointer is:%d\n", right, *pointer);
    if(tmp == right)return 0;
    //here changes for the pointer is a troublemaker.
    //to deal with it, we introduced tmp for temporary index changing, and update pointer at the last.
    WordToken a = get_closest_ele(str, &tmp, units);
    //the closest "hundred" must be ahead of other units.
    //here program locates the current unit.
    if(tmp < right && tmp != *pointer)right = tmp;
    // printf("current unit extend until index:%d, while pointer is:%d\n", right, *pointer);
    if(a.word == NULL)a.value = 1;
    tmp = *pointer;//reset tmp.

    int ans = get_hundreds(str, pointer, right);
    ans += get_current_ele(str, pointer, right, tys);
    ans += get_current_ele(str, pointer, right, teens);
    ans += get_current_ele(str, pointer, right, digits);

    *pointer = right;
    return ans * a.value;
}

int get_num(char *str, int *pointer)
{
    WordToken a;
    int sign = 0, ans = 0;
    a = get_closest_ele(str, pointer, signs);
    sign = a.word == NULL?1:-1;
    // test_print(ans * sign, str, *pointer);

    ans += get_current_unit(str, pointer);
    // test_print(ans * sign, str, *pointer);
    ans += get_current_unit(str, pointer);
    // test_print(ans * sign, str, *pointer);
    ans += get_current_unit(str, pointer);
    // test_print(ans * sign, str, *pointer);
    return ans * sign;
}


int main()
{
    init_word_tokens();
    char ch[1005];

    while(input(ch, 1004) != 0x80000000)
    {
        int pointer = 0;
        printf("%d\n", get_num(ch, &pointer));
        // printf("%d\n", pointer);
    }
    free_word_tokens();
}

//negative nine hundred eighty seven million six hundred fifty four thousand three hundred and twenty one