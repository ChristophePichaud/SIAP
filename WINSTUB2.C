#include <stdio.h>
#include <dos.h>
void print(int x,int y,int attr,char *s);
void cadre_s(int x1, int y1, int x2, int y2);
void main(void)
{
	int i;
	int j;
	clrscr();
	cadre_s(18,1,41,3);
	print(20,2,135,"SIAP II pour WINDOWS");
	print(20,5,7,"Logiciel r‚alis‚ par :");
	cadre_s(18,6,40,12);
	print(20,7,7,"Christophe Pichaud");
	print(20,8,7,"67, rue des ‚rables");
	print(20,9,7,"21800 Qu‚tigny");
	print(20,10,7,"FRANCE");
	print(20,11,7,"Tel : 80-46-29-58");
	print(10,13,7,"Ce programme doit ˆtre lanc‚ sous WINDOWS.");
	gotoxy(10,14);
	printf("\n");
}

void cadre_s(int x1, int y1, int x2, int y2)
{
#define NORMAL	7
	int i;
	int x;
	int y;

	print(x1,y1,NORMAL,"Ú");
	print(x2,y1,NORMAL,"¿");
	print(x2,y2,NORMAL,"Ù");
	print(x1,y2,NORMAL,"À");

	for(x=x1+1 ; x<x2 ; x++)
	{
		print(x,y1,NORMAL,"Ä");
		print(x,y2,NORMAL,"Ä");
	}
	for(y=y1+1 ; y<y2 ; y++)
	{
		print(x1,y,NORMAL,"³");
		print(x2,y,NORMAL,"³");
	}
}

void print(int x,int y,int attr,char *s)
{
	char far *ptr=MK_FP(0xb800,80*2*(y-1)+(x-1)*2);
	while( *s )
	{
		*ptr=*s;
		*(ptr+1)=attr;
		ptr+=2;
		s++;
	}
}