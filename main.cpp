#include <graphics.h>
#include <cstdio>

#define MAX 20
#define FUNDAL CYAN

const int DIMENSIUNE_TABLA = 8;
int stanga = 0, sus = 0, latura = 0;
char numePlayer1[30] = "Player 1";
char numePlayer2[30] = "Player 2";

int culoare[3] = {FUNDAL, LIGHTRED, YELLOW};
int TablaDeJoc[MAX][MAX];

void drawBoard();
void afiseazaScor();
void deseneazaPiesa(int linia, int coloana, int culoare);

int main(){
    initwindow(800, 600, "Razboi in 8");
    drawBoard();
    afiseazaScor();
    
    getch();
    closegraph();
    return 0;
}

void drawBoard(){
    int i, j, number = 8, width = 400, height = 400;

    latura = width/number;
    sus = (getmaxy() - width) / 2; 
    stanga = (getmaxx() - height) / 2;

    setbkcolor(CYAN); 
    clearviewport();
    setcolor(BLUE);

    for (i = 1; i <= number; i++)
        for (j = 1; j <= number; j++)
            rectangle(stanga+latura*(i-1), sus+latura*(j-1), stanga+latura*i, sus+latura*j);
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

void deseneazaPiesa(int linia, int coloana, int culoare){
    int x1, y1, x2, y2;
    int xmijloc, ymijloc;
    
    x1 = stanga + latura * (coloana - 1);
    y1 = sus + latura * (linia - 1);
    x2 = x1 + latura;
    y2 = y1 + latura;
    
    xmijloc = (x1 + x2) / 2; 
    ymijloc = (y1 + y2) / 2;

    setcolor(FUNDAL);
    setfillstyle(SOLID_FILL, FUNDAL);
    
    bar(xmijloc - 20,ymijloc - 20,xmijloc + 20,ymijloc + 20);

    setcolor(culoare);
    setfillstyle(SOLID_FILL,culoare);
    fillellipse(xmijloc, ymijloc, 18, 18);
}