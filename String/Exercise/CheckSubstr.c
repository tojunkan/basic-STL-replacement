#include<stdio.h>
#include<string.h>
#include<stdlib.h>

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
    if(lenp > lent)return -1;
    int flag = 0;
    if(next == NULL)next = get_prefix(pattern, lenp), flag=1;
    int i=0, j=0;
    //variable explanation:
    //i points to the index that current character to be judged in text;
    //j points to the index that current character to be judged in pattern.
    for(;i<lent;i++)
    {
        //printf("%d", i);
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

int main()
{
    char text[205], pattern[205];
    scanf("%s%s", pattern, text);
    int ans = KMP(pattern, text, NULL);
    if(ans != -1)printf("%s is substring of %s\n", pattern, text);
    else
    {
        ans = KMP(text, pattern, NULL);
        if(ans != -1)printf("%s is substring of %s\n", text, pattern);
        else printf("No substring\n");
    }
    return 0;
}