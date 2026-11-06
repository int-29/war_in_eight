#include <graphics.h>
#include <cstdio>
#include <iostream>
#include <vector>

#define MAX 20
#define FUNDAL CYAN

struct Pozitie{
    int linie, coloana;
};

std::vector<Pozitie> primulJucator = {{8,1}, {8,3}, {8,5}, {8,7}, {7, 2}, {7,4}, {7,6}, {7,8}};
std::vector<Pozitie> alDoileaJucator = {{1,2}, {1,4}, {1,6}, {1,8}, {2, 1}, {2,3}, {2,5}, {2,7}};

const int DIMENSIUNE_TABLA = 8;
int stanga = 0, sus = 0, latura = 0;
char numePlayer1[30] = "Player 1";
char numePlayer2[30] = "Player 2";

int culoare[3] = {FUNDAL, LIGHTRED, YELLOW};
int TablaDeJoc[MAX][MAX] = {0};

void drawBoard();
void afiseazaScor();
void deseneazaPiesa(int linia, int coloana, int culoare);
void updateTablaDeJoc(int tabla[MAX][MAX], const std::vector<Pozitie>& jucator1, const std::vector<Pozitie>& jucator2);

int main(){
    char titlu[12] = "Razboi in 8";
    initwindow(800, 600, titlu);
    drawBoard();
    afiseazaScor();
    updateTablaDeJoc(TablaDeJoc, primulJucator, alDoileaJucator);
    getch();
    closegraph();
    return 0;
}

void updateTablaDeJoc(int tabla[MAX][MAX], const std::vector<Pozitie>& jucator1, const std::vector<Pozitie>& jucator2){
    //resetam tabla
    for (int i = 1; i <= 8; i++) {
        for (int j = 1; j <= 8; j++) {
            tabla[i][j] = 0;
        }
    }

    for (const Pozitie& piesa : jucator1){
        tabla[piesa.linie][piesa.coloana] = 1;
        deseneazaPiesa(piesa.linie, piesa.coloana, culoare[1]);
    }

    for (const Pozitie& piesa : jucator2){
        tabla[piesa.linie][piesa.coloana] = 2;
        deseneazaPiesa(piesa.linie, piesa.coloana, culoare[2]);
    }
}


void drawBoard(){
    int i, j, number = 8, width = 400, height = 400;

    latura = width / number;
    sus = (getmaxy() - width) / 2; 
    stanga = (getmaxx() - height) / 2;

    setbkcolor(CYAN);
    clearviewport();
    setcolor(BLUE);

    for (i = 1; i <= number; i++)
        for (j = 1; j <= number; j++)
            rectangle(stanga + latura * (i - 1), sus + latura * (j - 1), stanga + latura * i, sus + latura * j);
}

void afiseazaScor(){
    char sirScor1[50];
    char sirScor2[50];

    int scorPlayer1 = 0, scorPlayer2 = 0;

    setcolor(FUNDAL);

    snprintf(sirScor1, 50, "%s: %d", numePlayer1, scorPlayer1);
    outtextxy(200, 50, sirScor1);

    snprintf(sirScor2, 50, "%s: %d", numePlayer2, scorPlayer2);
    outtextxy(515, 50, sirScor2);

    for (int i = 1; i <= DIMENSIUNE_TABLA; i++)
        for (int j = 1; j <= DIMENSIUNE_TABLA; j++)
            if (TablaDeJoc[i][j] == 1){
                scorPlayer1++;
            } else if (TablaDeJoc[i][j] == 2){
                scorPlayer2++;
            }

    setcolor(BLUE);
    snprintf(sirScor1, 50, "%s: %d", numePlayer1, scorPlayer1);
    outtextxy(200, 50, sirScor1);

    setcolor(RED);
    snprintf(sirScor2, 50, "%s: %d", numePlayer2, scorPlayer2);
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
    
    bar(xmijloc - 20, ymijloc - 20, xmijloc + 20, ymijloc + 20);

    setcolor(culoare);
    setfillstyle(SOLID_FILL, culoare);
    fillellipse(xmijloc, ymijloc, 18, 18);
}