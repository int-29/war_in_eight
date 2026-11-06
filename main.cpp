#include <graphics.h>
#include <cstdio>

#define MAX 20
#define FUNDAL CYAN

const int DIMENSIUNE_TABLA = 8;

char numePlayer1[30] = "Player 1";
char numePlayer2[30] = "Player 2";

int culoare[3] = {FUNDAL, LIGHTRED, YELLOW};
int TablaDeJoc[MAX][MAX];

void drawBoard();
void afiseazaScor();

int main(){
    initwindow(800, 600);

    drawBoard();
    afiseazaScor();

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

void afiseazaScor(){
    char sirScor1[30];
    char sirScor2[30];

    int scorPlayer1 = 0, scorPlayer2 = 0;

    setcolor(FUNDAL);

    sprintf(sirScor1, "%s: %d", numePlayer1, scorPlayer1);
    outtextxy(200,50,sirScor1);

    sprintf(sirScor2, "%s: %d", numePlayer2, scorPlayer2);
    outtextxy(515,50,sirScor2);

    for (int i = 1; i <= DIMENSIUNE_TABLA; i++)
        for (int j = 1; j <= DIMENSIUNE_TABLA; j++)
            if (TablaDeJoc[i][j] == 1){
                scorPlayer1++;
            } else if (TablaDeJoc[i][j] == 2){
                scorPlayer2++;
            }

    setcolor(BLUE);
    sprintf(sirScor1, "%s: %d", numePlayer1, scorPlayer1);
    outtextxy(200, 50, sirScor1);

    setcolor(RED);
    sprintf(sirScor2, "%s: %d", numePlayer2, scorPlayer2);
    outtextxy(515, 50, sirScor2);
}