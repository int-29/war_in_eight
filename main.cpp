#include "graphics.h"
#include <cstdio>
#include <iostream>
#include <vector>

#define CLICK_STANGA WM_LBUTTONDOWN
#define ESC 27
#define MAX 20
#define FUNDAL BLACK
#define WIDTH 800
#define HEIGHT 600

struct Pozitie{
    int linie, coloana;
};

Pozitie arrayJucator1[] = {{8,1}, {8,3}, {8,5}, {8,7}, {7,2}, {7,4}, {7,6}, {7,8}};
Pozitie arrayJucator2[] = {{1,2}, {1,4}, {1,6}, {1,8}, {2,1}, {2,3}, {2,5}, {2,7}};

std::vector<Pozitie> primulJucator(arrayJucator1, arrayJucator1 + sizeof(arrayJucator1) / sizeof(Pozitie));
std::vector<Pozitie> alDoileaJucator(arrayJucator2, arrayJucator2 + sizeof(arrayJucator2) / sizeof(Pozitie));

const int DIMENSIUNE_TABLA = 8;
int stanga = 0, sus = 0, latura = 0;
char numePlayer1[30] = "Player 1";
char numePlayer2[30] = "Player 2";

int culoare[3] = {FUNDAL, GREEN, RED};
int TablaDeJoc[MAX][MAX] = {0};

void drawBoard();
void afiseazaScor();
void deseneazaPiesa(int linia, int coloana, int culoare);
void updateTablaDeJoc(int tabla[MAX][MAX] = TablaDeJoc, const std::vector<Pozitie>& jucator1 = primulJucator, const std::vector<Pozitie>& jucator2 = alDoileaJucator);
void mutarePiesa(int jucator);
bool miscareValida(int linia1, int coloana1, int linia2, int coloana2);
bool aceeasiPiesa(int linia1, int coloana1, int linia2, int coloana2);
Pozitie alegePiesa(int jucator);
void afiseazaCineUrmeaza(int jucator);
void modificaVectorulPlayer(int linia1, int coloana1, int linia2, int coloana2, int jucator);
void deseneazaPiesaSelectata(int linia1, int coloana1, int jucator);

int main(){
    char titlu[12] = "Razboi in 8";
    initwindow(WIDTH, HEIGHT, titlu);

	drawBoard();
	updateTablaDeJoc();
	afiseazaScor();
	bool jocTerminat = false;
	int jucatorCurent = 1;

	while (!jocTerminat) {
		if (kbhit()) {
			if (getch() == 27) {
				jocTerminat = true;
				break; 
			}
		}
		afiseazaCineUrmeaza(jucatorCurent);
		mutarePiesa(jucatorCurent);
		afiseazaScor();
		delay(10);        
		jucatorCurent = (jucatorCurent == 1) ? 2 : 1;
	}

    getch();
    closegraph();
    return 0;
}

bool aceeasiPiesa(int linia1, int coloana1, int linia2, int coloana2){
    return linia1 == linia2 && coloana1 == coloana2;
}

void deseneazaPiesaSelectata(int linia1, int coloana1, int jucator){
	int xmijloc = stanga + latura * (coloana1 - 1) + latura / 2;
    int ymijloc = sus + latura * (linia1 - 1) + latura / 2;

    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    bar(xmijloc - 25, ymijloc - 25, xmijloc + 25, ymijloc + 25);

    setcolor(culoare[jucator]);
    setfillstyle(SOLID_FILL, culoare[jucator]);
    fillellipse(xmijloc, ymijloc, 18, 18);
}

Pozitie alegePiesa(int jucator){
    int linia1, coloana1, x, y;
    bool piesaValida = false;
    Pozitie piesaAleasa;
    do {
    if (kbhit()) {
        if (getch() == ESC) {
            closegraph();
            exit(0);
        }
    }
    if(ismouseclick(CLICK_STANGA))
    {
        clearmouseclick(CLICK_STANGA);
        x = mousex(); 
        y = mousey();
        linia1=(y-sus)/latura+1; 
        coloana1=(x-stanga)/latura+1;

        if (linia1 >= 1 && linia1 <= 8 && coloana1 >= 1 && coloana1 <= 8) {
            if (TablaDeJoc[linia1][coloana1] == jucator) {
                piesaValida = true;
				deseneazaPiesaSelectata(linia1, coloana1, jucator);
            }
        }
    }
    delay(10);
    } while (!piesaValida);

    piesaAleasa.coloana = coloana1;
    piesaAleasa.linie = linia1;
    return piesaAleasa;
}

void mutarePiesa(int jucator)
{
    int linia1, coloana1, linia2, coloana2, x, y;
    bool destinatieValida = false;
    Pozitie piesaAleasa = alegePiesa(jucator);

    linia1 = piesaAleasa.linie;
    coloana1 = piesaAleasa.coloana;

    while (ismouseclick(CLICK_STANGA)) {
        clearmouseclick(CLICK_STANGA);
    }
    
    do {
        if (kbhit()) {
            if (getch() == ESC) {
                closegraph();
                exit(0);
            }
        }

        if(ismouseclick(CLICK_STANGA)) {
            clearmouseclick(CLICK_STANGA);
            x = mousex(); 
            y = mousey();
            linia2 = (y - sus) / latura + 1; 
            coloana2 = (x - stanga) / latura + 1;
			
            if (linia2 >= 1 && linia2 <= 8 && coloana2 >= 1 && coloana2 <=8){
                if (aceeasiPiesa(linia1, coloana1, linia2, coloana2)) {
                    deseneazaPiesa(linia1, coloana1, FUNDAL);
                    deseneazaPiesa(linia1, coloana1, culoare[jucator]);
					piesaAleasa = alegePiesa(jucator);
				    linia1 = piesaAleasa.linie;
                    coloana1 = piesaAleasa.coloana;
                } else if (miscareValida(linia1, coloana1, linia2, coloana2)) {
					destinatieValida = true;
				}
            }

        }
        delay(10);
	} while (!destinatieValida);
	modificaVectorulPlayer(linia1, coloana1, linia2, coloana2, jucator);
}

void modificaVectorulPlayer(int linia1, int coloana1, int linia2, int coloana2, int jucator){
	std::vector<Pozitie>& jucatorCurent = (jucator == 1) ? primulJucator : alDoileaJucator;
    for (auto it = jucatorCurent.begin(); it != jucatorCurent.end(); ++it) {
        if (it->linie == linia1 && it->coloana == coloana1) {
            jucatorCurent.erase(it);
            break;
        }
    }

	Pozitie nouaPozitie = {linia2, coloana2};
	jucatorCurent.push_back(nouaPozitie);

    TablaDeJoc[linia1][coloana1] = 0;
    TablaDeJoc[linia2][coloana2] = jucator;

	deseneazaPiesa(linia1,coloana1,FUNDAL);
    deseneazaPiesa(linia2,coloana2,culoare[jucator]);								  
}

void updateTablaDeJoc(int tabla[MAX][MAX], const std::vector<Pozitie>& jucator1, const std::vector<Pozitie>& jucator2){
	for (size_t i = 0; i < jucator1.size(); i++) {
		tabla[jucator1[i].linie][jucator1[i].coloana] = 1;
		deseneazaPiesa(jucator1[i].linie, jucator1[i].coloana, culoare[1]);
	}

	for (size_t i = 0; i < jucator2.size(); i++) {
		tabla[jucator2[i].linie][jucator2[i].coloana] = 2;
		deseneazaPiesa(jucator2[i].linie, jucator2[i].coloana, culoare[2]);
	}
}


void drawBoard(){
    int i, j, number = 8, width = 400, height = 400;

    latura = width / number;
    sus = (getmaxy() - width) / 2; 
    stanga = (getmaxx() - height) / 2;

    setbkcolor(FUNDAL);
    clearviewport();
    setcolor(WHITE);

    for (i = 1; i <= number; i++)
        for (j = 1; j <= number; j++)
            rectangle(stanga + latura * (i - 1), sus + latura * (j - 1), stanga + latura * i, sus + latura * j);
}

void afiseazaScor(){
    char sirScor1[50];
    char sirScor2[50];
    int scorPlayer1 = 0, scorPlayer2 = 0;

	int latimeTabla = latura * DIMENSIUNE_TABLA;
	int stangaTabla = (getmaxx() / 2) - (latimeTabla / 2);
	int dreaptaTabla = (getmaxx() / 2) + (latimeTabla / 2);

    setcolor(culoare[1]);
	sprintf_s(sirScor1, 50, "%s: %d", numePlayer1, scorPlayer1);
    outtextxy(stangaTabla, 50, sirScor1);

	setcolor(culoare[2]);
	sprintf_s(sirScor2, 50, "%s: %d", numePlayer2, scorPlayer2);
    outtextxy(dreaptaTabla - textwidth(sirScor2), 50, sirScor2);

    for (int i = 1; i <= DIMENSIUNE_TABLA; i++)
        for (int j = 1; j <= DIMENSIUNE_TABLA; j++)
            if (TablaDeJoc[i][j] == 1){
                scorPlayer1++;
            } else if (TablaDeJoc[i][j] == 2){
                scorPlayer2++;
            }

    setcolor(culoare[1]);
	sprintf_s(sirScor1, 50, "%s: %d", numePlayer1, scorPlayer1);
    outtextxy(stangaTabla, 50, sirScor1);

    setcolor(culoare[2]);
	sprintf_s(sirScor2, 50, "%s: %d", numePlayer2, scorPlayer2);
    outtextxy(dreaptaTabla-textwidth(sirScor2), 50, sirScor2);
}

void afiseazaCineUrmeaza(int jucator){
	char sir[50];
	if (jucator == 1) {
		setcolor(culoare[1]);
		sprintf_s(sir, 50, "Urmeaza sa mute jucatororul: %s", numePlayer1);
	} else if (jucator == 2) {
		setcolor(culoare[2]);
		sprintf_s(sir, 50, "Urmeaza sa mute jucatororul: %s", numePlayer2);
	}
    outtextxy(WIDTH / 2 - (textwidth(sir) / 2), 15, sir);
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
    
    bar(xmijloc - 24, ymijloc - 24, xmijloc + 24, ymijloc + 24);

    setcolor(culoare);
    setfillstyle(SOLID_FILL, culoare);
    fillellipse(xmijloc, ymijloc, 18, 18);
}

bool miscareValida(int linia1, int coloana1, int linia2, int coloana2){
    if (TablaDeJoc[linia2][coloana2] != 0) {
        return false; 
    }

    if ((linia2 == linia1 - 1 || linia2 == linia1 + 1) && (coloana2 == coloana1 - 1 || coloana2 == coloana1 + 1)) {
        return true;
    }

    return false;
}