
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <wchar.h>
#include "stringfunc.h"

#define MAXSIZE 100000

int main(int argc,char *argv[])
{
    // Варианты 1 2/4 3/7 4/1

    // 0 Успешное выполнение
    // 1 Ошибка чтения
    // 2 Ошибка аргументов командной строки
    // 3 Неверный параметр задания
    // 4 Маршрут отсутствует в варианте

    wchar_t text[MAXSIZE];
    wint_t ch;
    int i=0;

    if(argc!=2)
    {
        fputs("Ошибка аргументов командной строки\n",stderr);
        return 2;
    }

    if(setlocale(LC_ALL,"ru_RU.KOI8-R")==NULL &&
       setlocale(LC_ALL,"ru_RU.koi8r")==NULL &&
       setlocale(LC_ALL,"ru_RU.KOI8R")==NULL)
    {
        fputs("Не удалось установить локаль KOI8-R\n",stderr);
        return 1;
    }

    while((ch=fgetwc(stdin))!=WEOF && i<MAXSIZE-1)
    {
        text[i]=(wchar_t)ch;
        i++;
    }

    if(ferror(stdin))
    {
        fputs("Ошибка чтения\n",stderr);
        return 1;
    }

    if(i==MAXSIZE-1 && ch!=WEOF)
    {
        fputs("Слишком большой входной текст\n",stderr);
        return 1;
    }

    text[i]=L'\0';

    if(strcmp(argv[1],"1")==0)
        d1(text);
    else if(strcmp(argv[1],"2/4")==0)
        d24(text);
    else if(strcmp(argv[1],"3/7")==0)
        d37(text);
    else if(strcmp(argv[1],"4/1")==0)
        d41(text);
    else
    {
        fputs("Неверный параметр задания\n",stderr);
        return 3;
    }

    return 0;
}
