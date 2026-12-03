
#include <stdio.h>
#include "stringfunc.h"
int main(int argc, char *argv[])
{
// Варианты 1 2/4 3/7 4/1

// 0	Успешное выполнение
// 1	Ошибка чтения
// 2	Ошибка аргументов командной строки
// 3	Неверный параметр задания
// 4	Маршрут отсутствует в варианте
if(argc != 2)
{
    fputs("Неправильный ввод", stderr);
    return 2;
}
if(argv[1][0]=='1'&&argv[1][1]=='\0')
    return d1();

else if(argv[1][0]=='2' && argv[1][1]=='/'&& argv[1][2]=='4' && argv[1][3]=='\0')
    return d24();

else if(argv[1][0]=='3' && argv[1][1]=='/' && argv[1][2]=='7' && argv[1][3]=='\0')
    return d37();

else if(argv[1][0]=='4' && argv[1][1]=='/' && argv[1][2]=='1' && argv[1][3]=='\0')
    return d41();
else
{
    fputs("Такого пункта нету", stderr);
    return 4;
}
    return 0;
}
