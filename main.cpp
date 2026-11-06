#include <graphics.h>
#include <cstdio>

#define MAX 20
#define FUNDAL CYAN

int culoare[3] = {FUNDAL, LIGHTRED, YELLOW};

int TablaDeJoc[MAX][MAX];

void drawBoard();

int main(){
    initwindow(800, 600);

    drawBoard();

    getch();
    closegraph();
    return 0;
}

void drawBoard(){
    int i, j, number = 8, width = 400, height = 400, side = width/number;
    int up=(getmaxy()-width)/2, left=(getmaxx()-height)/2;

    setbkcolor(CYAN); 
    clearviewport();
    setcolor(BLUE);

    for (i = 1; i <= number; i++)
        for (j = 1; j <= number; j++)
            rectangle(left+side*(i-1), up+side*(j-1), left+side*i,up+side*j);
}