
#include <stdio.h>
#include <wchar.h>
#include <wctype.h>
#include "stringfunc.h"

// 1. Подсчёт частоты каждого символа
void d1(const wchar_t *text)
{
    unsigned long count[65536]={0};
    int i;

    for(i=0;text[i]!='\0';i++)
    {
        if(text[i]>=0 && text[i]<65536)
            count[text[i]]++;
    }

    for(i=0;i<65536;i++)
    {
        if(count[i]>0)
        {
            if(i=='\n')
                wprintf(L"\\n");
            else if(i=='\t')
                wprintf(L"\\t");
            else if(i=='\r')
                wprintf(L"\\r");
            else
                wprintf(L"%lc",(wchar_t)i);

            wprintf(L"\t%lu\n",count[i]);
        }
    }
}

// 2/4. Удаление первого символа каждого слова
void d24(const wchar_t *text)
{
    int i;
    int first=1;

    for(i=0;text[i]!='\0';i++)
    {
        if(iswalnum(text[i]))
        {
            if(first)
                first=0;
            else
                wprintf(L"%lc",text[i]);
        }
        else
        {
            wprintf(L"%lc",text[i]);
            first=1;
        }
    }
}

// 3/7. Подсчёт слов между первой и последней запятыми
void d37(const wchar_t *text)
{
    const wchar_t *first=wcschr(text,L',');
    const wchar_t *last=wcsrchr(text,L',');
    const wchar_t *p;
    int count=0;
    int in_word=0;

    if(first==NULL || first==last)
    {
        wprintf(L"0\n");
        return;
    }

    for(p=first+1;p<last;p++)
    {
        if(iswalnum(*p))
        {
            if(!in_word)
                count++;

            in_word=1;
        }
        else
            in_word=0;
    }

    wprintf(L"%d\n",count);
}

// 4/1. Переворот каждого слова
void d41(const wchar_t *text)
{
    int i=0;
    int start;
    int end;
    int j;

    while(text[i]!='\0')
    {
        if(iswalnum(text[i]))
        {
            start=i;

            while(text[i]!='\0' && iswalnum(text[i]))
                i++;

            end=i;

            for(j=end-1;j>=start;j--)
                wprintf(L"%lc",text[j]);
        }
        else
        {
            wprintf(L"%lc",text[i]);
            i++;
        }
    }
}
