
#include "stringfunc.h"
#include <stdio.h>
#define MAXSIZE 100000

static int MassivDlyaPodscheta[100000];
static char text[MAXSIZE+1];
static int KolvoPovtoreniy[100000];
static int PoziciiSimvolov[100000];

// Считывание текста в массив
static int readtz(int *ln)
{
    int ch;
    *ln=0;

    while((ch=getchar())!=EOF)
    {
        if(*ln>=MAXSIZE)
            return 0;

        text[*ln]=(char)ch;
        (*ln)++;
    }

    text[*ln]='\0';
    return 1;
}

// Сколько байтов занимает первый символ
static int utf8(unsigned char ch)
{
    if(ch<128)
        return 1;
    else if(ch<224)
        return 2;
    else if(ch<240)
        return 3;
    else
        return 4;
}

// Получение числового кода символа UTF-8
static unsigned int utf8_code(int i,int size)
{
    unsigned char b0=(unsigned char)text[i];

    if(size==1)
        return b0;

    if(size==2)
    {
        unsigned char b1=(unsigned char)text[i+1];
        return ((unsigned int)(b0&31)<<6)|(b1&63);
    }

    if(size==3)
    {
        unsigned char b1=(unsigned char)text[i+1];
        unsigned char b2=(unsigned char)text[i+2];
        return ((unsigned int)(b0&15)<<12)|
               ((unsigned int)(b1&63)<<6)|(b2&63);
    }

    {
        unsigned char b1=(unsigned char)text[i+1];
        unsigned char b2=(unsigned char)text[i+2];
        unsigned char b3=(unsigned char)text[i+3];

        return ((unsigned int)(b0&7)<<18)|
               ((unsigned int)(b1&63)<<12)|
               ((unsigned int)(b2&63)<<6)|(b3&63);
    }
}

//Ф-я Подсчета частоты каждого символа
int d1(void)
{
    int dlina;
    int poz=0;
    int poisk;
    int razmer;
    int kolvo=0;
    int kod;

    if(readtz(&dlina)==0)
        return 1;

while(poz<dlina)
    {
    razmer=utf8((unsigned char)text[poz]);
    kod=utf8_code(poz,razmer);

for(poisk=0;poisk<kolvo;poisk++)
        {
if(MassivDlyaPodscheta[poisk]==kod)
    break;
        }

if(poisk==kolvo)
        {
    MassivDlyaPodscheta[kolvo]=(int)kod;
    KolvoPovtoreniy[kolvo]=1;
    PoziciiSimvolov[kolvo]=poz;
    kolvo++;
        }
else
    KolvoPovtoreniy[poisk]++;
 poz=poz+razmer;
    }

    for(poz=0;poz<kolvo;poz++)
    {
if(MassivDlyaPodscheta[poz]=='\n')
    printf("\\n");
else if(MassivDlyaPodscheta[poz]=='\t')
    printf("\\t");
else
        {
    razmer=utf8((unsigned char)text[PoziciiSimvolov[poz]]);
    printf("%.*s",razmer,&text[PoziciiSimvolov[poz]]);
        }
    printf("\t%d\n",KolvoPovtoreniy[poz]);
    }

    return 0;
}

// Ф-я убирает первую букву каждого слова
int d24(void)
{
int dlina;
int poz=0;
int razmer;
int pervaya;
int kod;

    if(readtz(&dlina)==0)
        return 1;

    while(poz<dlina)
    {
    razmer=utf8((unsigned char)text[poz]);
    kod=utf8_code(poz,razmer);

        if((kod>='A' && kod<='Z')||
    (kod>='a' && kod<='z')||
    (kod>='0' && kod<='9')||
    (kod>=1040 && kod<=1103)||
kod==1025 || kod==1105)
{
pervaya=1;

while(poz<dlina)
{
razmer=utf8((unsigned char)text[poz]);
kod=utf8_code(poz,razmer);

if(!((kod>='A' && kod<='Z')||
    (kod>='a' && kod<='z')||
    (kod>='0' && kod<='9')||
    (kod>=1040 && kod<=1103)||
    kod==1025 || kod==1105))
    break;

if(pervaya==0)
    printf("%.*s",razmer,&text[poz]);

pervaya=0;
poz=poz+razmer;
}
}
else
{
    printf("%.*s",razmer,&text[poz]);
    poz=poz+razmer;
}
}

    return 0;
}


// Ф-ия: Подсчет слов от первой запятой до последней.

int d37(void)
{
int dlina;
int poz=0;
int razmer;
int kolvo=0;
int slovavsegmente=0;
int zapyataya=0;
int slovo=0;
unsigned int kod;

if(readtz(&dlina)==0)
	return 1;

while(poz<dlina)
{
	razmer=utf8((unsigned char)text[poz]);
	kod=utf8_code(poz,razmer);

	if(kod==',')
	{
		if(zapyataya>=1)
			kolvo=kolvo+slovavsegmente;

		slovavsegmente=0;
		slovo=0;
		zapyataya++;
	}
	else if((kod>='A'&&kod<='Z')||
		(kod>='a'&&kod<='z')||
		(kod>='0'&&kod<='9')||
		(kod>=1040&&kod<=1103)||
		kod==1025||kod==1105)
	{
		if(slovo==0)
			slovavsegmente++;

		slovo=1;
	}
	else
		slovo=0;

	poz=poz+razmer;
}

if(zapyataya<2)
	kolvo=0;

printf("%d\n",kolvo);

return 0;
}



// Ф-ия переворачивает каждое слово
int d41(void)
{
int dlina;
int poz=0;
int razmer;
int startPos;
int endPos;
int currentPos;
int tekrazmer;
unsigned int kod;

if(readtz(&dlina)==0)
	return 1;

while(poz<dlina)
{
	razmer=utf8((unsigned char)text[poz]);
	kod=utf8_code(poz,razmer);

	if((kod>='A'&&kod<='Z')||
	(kod>='a'&&kod<='z')||
	(kod>='0'&&kod<='9')||
	(kod>=1040&&kod<=1103)||
	kod==1025||kod==1105)
	{
		startPos=poz;

		while(poz<dlina)
		{
			razmer=utf8((unsigned char)text[poz]);
			kod=utf8_code(poz,razmer);

			if(!((kod>='A'&&kod<='Z')||
			(kod>='a'&&kod<='z')||
			(kod>='0'&&kod<='9')||
			(kod>=1040&&kod<=1103)||
			kod==1025||kod==1105))
				break;

			poz=poz+razmer;
		}

		endPos=poz;

		while(endPos>startPos)
		{
			currentPos=startPos;

			while(currentPos<endPos)
			{
				tekrazmer=utf8((unsigned char)text[currentPos]);

				if(currentPos+tekrazmer==endPos)
					break;

				currentPos=currentPos+tekrazmer;
			}

			printf("%.*s",tekrazmer,&text[currentPos]);
			endPos=currentPos;
		}
	}
	else
	{
		printf("%.*s",razmer,&text[poz]);
		poz=poz+razmer;
	}
}

return 0;
}



