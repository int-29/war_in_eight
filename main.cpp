#include "graphics.h"
#include <cstdio>
#include <iostream>
#include <vector>

#define CLICK_STANGA WM_LBUTTONDOWN
#define ESC 27
#define MAX 20
#define FUNDAL BLACK
#define LIMITA_MUTARI_FARA_CAPTURA 15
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
int stanga = 0, sus = 0, latura = 0, razaPiesa = 0, contorMiscariFacute = 0, scorPlayer1 = 0, scorPlayer2 = 0, mutariFaraCaptura = 0; 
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
bool areMiscariValide(int linie, int coloana);
void stergePiesa(int linie, int coloana, int jucator);
bool jocTerminat(int jucator);
int determinaCastigatorul();
bool afiseazaMeniuCastigator(int castigator);
void resetareJoc();

int main(){
    char titlu[12] = "Razboi in 8";
    initwindow(WIDTH, HEIGHT, titlu);

	bool joacaDinNou = true;

	while (joacaDinNou) {
		cleardevice();
		resetareJoc();
		drawBoard();
		updateTablaDeJoc();
		afiseazaScor();
		int jucatorCurent = 1, castigator = 0;
		bool gameOver = jocTerminat(jucatorCurent);

		while (!gameOver) {
			if (kbhit()) {
				if (getch() == ESC) {
					gameOver = true;
					break; 
				}
			}
			afiseazaCineUrmeaza(jucatorCurent);
			mutarePiesa(jucatorCurent);
			contorMiscariFacute++;
			afiseazaScor();
			delay(10);
			jucatorCurent = (jucatorCurent == 1) ? 2 : 1;
			gameOver = jocTerminat(jucatorCurent);
		}
		castigator = determinaCastigatorul();
		joacaDinNou = afiseazaMeniuCastigator(castigator);
	}
    closegraph();
    return 0;
}

bool aceeasiPiesa(int linia1, int coloana1, int linia2, int coloana2){
    return linia1 == linia2 && coloana1 == coloana2;
}

void deseneazaPiesaSelectata(int linia1, int coloana1, int jucator){
	int xmijloc = stanga + (latura * coloana1) - (latura / 2);
    int ymijloc = sus + (latura * linia1) - (latura / 2);

    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    bar(xmijloc - (latura / 2), ymijloc - (latura / 2), xmijloc + (latura / 2), ymijloc + (latura / 2));

	setcolor(culoare[jucator]);
    setfillstyle(SOLID_FILL, culoare[jucator]);
    fillellipse(xmijloc, ymijloc, razaPiesa, razaPiesa);
}

Pozitie alegePiesa(int jucator){
    int linia1, coloana1, x, y;
	int jucatorAdversar = jucator == 1 ? 2 : 1;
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
        linia1 = ((y - sus) / latura) + 1; 
        coloana1 = ((x - stanga) / latura) + 1;

        if (linia1 >= 1 && linia1 <= DIMENSIUNE_TABLA && coloana1 >= 1 && coloana1 <=DIMENSIUNE_TABLA) {
			if (TablaDeJoc[linia1][coloana1] == jucator) {
                piesaValida = true;
				deseneazaPiesaSelectata(linia1, coloana1, jucator);
			} else if (TablaDeJoc[linia1][coloana1] == jucatorAdversar && contorMiscariFacute >= 4){
				if (!areMiscariValide(linia1, coloana1)){
					stergePiesa(linia1, coloana1, jucator);
					afiseazaScor();
					mutariFaraCaptura = 0;
				}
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
            linia2 = ((y - sus) / latura) + 1; 
            coloana2 = ((x - stanga) / latura) + 1;
			
            if (linia2 >= 1 && linia2 <= DIMENSIUNE_TABLA && coloana2 >= 1 && coloana2 <= DIMENSIUNE_TABLA){
                if (aceeasiPiesa(linia1, coloana1, linia2, coloana2)) {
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
	mutariFaraCaptura++;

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

void drawBoard() {
    int i, j;
    int marimeTabla = WIDTH / 2;

    latura = marimeTabla / DIMENSIUNE_TABLA;
    stanga = (WIDTH - marimeTabla) / 2;
    sus = (HEIGHT - marimeTabla) / 2;   
	razaPiesa = latura / 2.5;

    setbkcolor(FUNDAL);
    clearviewport();
    setcolor(WHITE);

    for (i = 1; i <= DIMENSIUNE_TABLA; i++) {
        for (j = 1; j <= DIMENSIUNE_TABLA; j++) {
            rectangle(stanga + latura * (i - 1), sus + latura * (j - 1), stanga + latura * i, sus + latura * j);
        }
    }
}

void afiseazaScor(){
    char sirScor1[50];
    char sirScor2[50];

	int latimeTabla = latura * DIMENSIUNE_TABLA;
	int stangaTabla = (getmaxx() / 2) - (latimeTabla / 2);
	int dreaptaTabla = (getmaxx() / 2) + (latimeTabla / 2);

	scorPlayer1 = DIMENSIUNE_TABLA - alDoileaJucator.size();
	scorPlayer2 = DIMENSIUNE_TABLA - primulJucator.size();

    setcolor(culoare[1]);
	sprintf_s(sirScor1, 50, "%s: %d", numePlayer1, scorPlayer1);
    outtextxy(stangaTabla, 50, sirScor1);

	setcolor(culoare[2]);
	sprintf_s(sirScor2, 50, "%s: %d", numePlayer2, scorPlayer2);
    outtextxy(dreaptaTabla - textwidth(sirScor2), 50, sirScor2);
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
    
    x1 = stanga + (latura * (coloana - 1));
    y1 = sus + (latura * (linia - 1));
    x2 = x1 + latura;
    y2 = y1 + latura;
    
    xmijloc = (x1 + x2) / 2;
    ymijloc = (y1 + y2) / 2;

    setcolor(FUNDAL);
    setfillstyle(SOLID_FILL, FUNDAL);
    
    bar(xmijloc - ((latura / 2) - 1), ymijloc - ((latura / 2) - 1), xmijloc + ((latura / 2) - 0), ymijloc + ((latura / 2) - 0));

    setcolor(culoare);
    setfillstyle(SOLID_FILL, culoare);
    fillellipse(xmijloc, ymijloc, razaPiesa, razaPiesa);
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

bool areMiscariValide(int linie, int coloana){
	bool areMiscari = false;
	if (linie + 1 <= 8 && coloana + 1 <= 8 && TablaDeJoc[linie+1][coloana+1] == 0){
		areMiscari = true;
	}
	if (linie + 1 <= 8 && coloana - 1 >= 1 && TablaDeJoc[linie+1][coloana-1] == 0){
		areMiscari = true;
	}
	if (linie - 1 >= 1 && coloana + 1 <= 8 && TablaDeJoc[linie-1][coloana+1] == 0){
		areMiscari = true;
	}
	if (linie - 1 >= 1 && coloana - 1 >= 1 && TablaDeJoc[linie-1][coloana-1] == 0){
		areMiscari = true;
	}
	return areMiscari;
}

void stergePiesa(int linie, int coloana, int jucator){
	std::vector<Pozitie>& jucatorCurent = (jucator == 1) ? alDoileaJucator : primulJucator;
    for (auto it = jucatorCurent.begin(); it != jucatorCurent.end(); ++it) {
        if (it->linie == linie && it->coloana == coloana) {
            jucatorCurent.erase(it);
            break;
        }
    }
	TablaDeJoc[linie][coloana] = 0;
	deseneazaPiesa(linie,coloana,FUNDAL);
}

bool jocTerminat(int jucator){
	std::vector<Pozitie>& jucatorCurent = (jucator == 1) ? primulJucator : alDoileaJucator;

	if (primulJucator.size() == 0 || alDoileaJucator.size() == 0){
		return true;
	}
	if (mutariFaraCaptura == LIMITA_MUTARI_FARA_CAPTURA){
	   return true;
	}	
	for (auto it = jucatorCurent.begin(); it != jucatorCurent.end(); ++it) {
        if (areMiscariValide(it->linie, it->coloana)) {
			return false;
		}
    }
	return false;
}

int determinaCastigatorul(){
	int castigator = 0;
	if (primulJucator.size() > alDoileaJucator.size()){
		castigator = 1;
	} else if (alDoileaJucator.size() > primulJucator.size()){
		castigator = 2;
	}
	return castigator;
}

bool afiseazaMeniuCastigator(int castigator) {
    int maxX = getmaxx();
    int maxY = getmaxy();
    int centruX = maxX / 2;
    int centruY = maxY / 2;

    int latimeBox = 440;
    int inaltimeBox = 240;
    int stanga = centruX - latimeBox / 2;
    int sus = centruY - inaltimeBox / 2;
    int dreapta = centruX + latimeBox / 2;
    int jos = centruY + inaltimeBox / 2;

    setfillstyle(SOLID_FILL, DARKGRAY);
    bar(stanga, sus, dreapta, jos);

    setcolor(WHITE);
    setlinestyle(SOLID_LINE, 0, 3);
    rectangle(stanga, sus, dreapta, jos);
    setlinestyle(SOLID_LINE, 0, 1);
    rectangle(stanga + 6, sus + 6, dreapta - 6, jos - 6);

    char mesaj[128];
    int culoareTitlu = WHITE;

	if (castigator == 1) {
        sprintf_s(mesaj, "%s A CASTIGAT!", numePlayer1);
        culoareTitlu = culoare[1];
    } else if (castigator == 2) {
        sprintf_s(mesaj, "%s A CASTIGAT!", numePlayer2);
        culoareTitlu = culoare[2];
    } else {
        strcpy_s(mesaj, "REMIZA! EGALITATE!");
        culoareTitlu = YELLOW;
    }

    setbkcolor(DARKGRAY);
    setcolor(culoareTitlu);
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 3);
    settextjustify(CENTER_TEXT, CENTER_TEXT);
    outtextxy(centruX, sus + 65, mesaj);

    setcolor(LIGHTGRAY);
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 1);
    outtextxy(centruX, sus + 105, "Partida s-a incheiat.");

    int btnLatime = 150;
    int btnInaltime = 45;
    int btnY1 = jos - 75;
    int btnY2 = btnY1 + btnInaltime;

    // Buton stanga: Joaca Din Nou
    int btn1X1 = centruX - btnLatime - 20;
    int btn1X2 = centruX - 20;
    setfillstyle(SOLID_FILL, GREEN);
    bar(btn1X1, btnY1, btn1X2, btnY2);
    setcolor(WHITE);
    rectangle(btn1X1, btnY1, btn1X2, btnY2);
    setbkcolor(GREEN);
    outtextxy((btn1X1 + btn1X2) / 2, (btnY1 + btnY2) / 2 + 5, "JOACA DIN NOU");

    // Buton dreapta: Iesire
    int btn2X1 = centruX + 20;
    int btn2X2 = centruX + btnLatime + 20;
    setfillstyle(SOLID_FILL, RED);
    bar(btn2X1, btnY1, btn2X2, btnY2);
    setcolor(WHITE);
    rectangle(btn2X1, btnY1, btn2X2, btnY2);
    setbkcolor(RED);
    outtextxy((btn2X1 + btn2X2) / 2, (btnY1 + btnY2) / 2 + 5, "IESIRE");

    settextjustify(LEFT_TEXT, TOP_TEXT);

    clearmouseclick(WM_LBUTTONDOWN);
    while (true) {
        if (ismouseclick(WM_LBUTTONDOWN)) {
            int x, y;
            getmouseclick(WM_LBUTTONDOWN, x, y);

            // click pe "JOACA DIN NOU"
            if (x >= btn1X1 && x <= btn1X2 && y >= btnY1 && y <= btnY2) {
				return true;
            }

            // click pe "IESIRE"
            if (x >= btn2X1 && x <= btn2X2 && y >= btnY1 && y <= btnY2) {
                closegraph();
                exit(0);
            }
        }
        delay(20);
    }
	return false;
}

void resetareJoc(){
	Pozitie arrayJucator1[] = {{8,1}, {8,3}, {8,5}, {8,7}, {7,2}, {7,4}, {7,6}, {7,8}};
	Pozitie arrayJucator2[] = {{1,2}, {1,4}, {1,6}, {1,8}, {2,1}, {2,3}, {2,5}, {2,7}};

	for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            TablaDeJoc[i][j] = 0;
        }
    }

	primulJucator.assign(arrayJucator1, arrayJucator1 + sizeof(arrayJucator1) / sizeof(Pozitie));
    alDoileaJucator.assign(arrayJucator2, arrayJucator2 + sizeof(arrayJucator2) / sizeof(Pozitie));

	contorMiscariFacute = 0, scorPlayer1 = 0, scorPlayer2 = 0, mutariFaraCaptura = 0;
}