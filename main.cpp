#include "graphics.h"
#include <cstdio>
#include <iostream>
#include <vector>

#define CLICK_STANGA WM_LBUTTONDOWN
#define ESC 27
#define MAX 20
#define FUNDAL BLACK
#define LIMITA_MUTARI_FARA_CAPTURA 15
#define WIDTH 1366
#define HEIGHT 768

struct Pozitie{
    int linie, coloana;
};

Pozitie arrayJucator1[] = {{8,1}, {8,3}, {8,5}, {8,7}, {7,2}, {7,4}, {7,6}, {7,8}};
Pozitie arrayJucator2[] = {{1,2}, {1,4}, {1,6}, {1,8}, {2,1}, {2,3}, {2,5}, {2,7}};

std::vector<Pozitie> primulJucator(arrayJucator1, arrayJucator1 + sizeof(arrayJucator1) / sizeof(Pozitie));
std::vector<Pozitie> alDoileaJucator(arrayJucator2, arrayJucator2 + sizeof(arrayJucator2) / sizeof(Pozitie));

const int DIMENSIUNE_TABLA = 8;
int stanga = 0, sus = 0, latura = 0, razaPiesa = 0, contorMiscariFacute = 0, scorPlayer1 = 0, scorPlayer2 = 0, mutariFaraCaptura = 0;
int limbaCurenta = 1, centruX = 0, centruY = 0;
char numePlayer1[30] = "Player 1";
char numePlayer2[30] = "Player 2";

int culoare[3] = {FUNDAL, GREEN, RED};
int culoarePiesaJucator1 = culoare[1];
int TablaDeJoc[MAX][MAX] = {0};

enum StareJoc {
    MENIU_PRINCIPAL,
	ALEGERE_MOD,
    JOC_ACTIV,
    SETARI,
    INFO,
    IESIRE
};

enum ModJoc {
	UNU_VERSUS_UNU,
	VERSUS_CALCULATOR,
	VERSUS_AI
};

struct Buton {
    int x1, y1, x2, y2;
    char text[50];
};

StareJoc stareCurenta = MENIU_PRINCIPAL;
ModJoc modCurent = UNU_VERSUS_UNU;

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
void deseneazaButon(Buton b, int culoareFundal, int culoareText);
bool esteApasat(Buton b, int mx, int my);
void afiseazaInfo();
void afiseazaSetari();
void afiseazaMeniuPrincipal();
void afiseazaAlegereMod();
void clearKeyBuffer();

int main(){
    char titlu[12] = "Razboi in 8";
    initwindow(WIDTH, HEIGHT, titlu);

	centruX = getmaxx() / 2;
    centruY = getmaxy() / 2;

	while (stareCurenta != IESIRE) {
        switch (stareCurenta) {
            case MENIU_PRINCIPAL:
                afiseazaMeniuPrincipal();
                break;

            case ALEGERE_MOD:
                afiseazaAlegereMod();
                break;

            case JOC_ACTIV: {
                switch (modCurent) {
                    case UNU_VERSUS_UNU: {
                        bool joacaDinNou = true;
						clearKeyBuffer();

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
                        break;
                    }

                    case VERSUS_CALCULATOR:
                        // Codul pentru modul vs Calculator
                        break;

                    case VERSUS_AI:
                        // Codul pentru modul vs AI
                        break;
                }

                stareCurenta = ALEGERE_MOD;
                break;
            }

            case SETARI:
                afiseazaSetari();
                break;

            case INFO:
                afiseazaInfo();
                break;
        }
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
	clearKeyBuffer();
    do {
    if (kbhit()) {
        if (getch() == ESC) {
			break;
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
    clearKeyBuffer();
    do {
        if (kbhit()) {
            if (getch() == ESC) {
				break;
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
	int stangaTabla = (centruX) - (latimeTabla / 2);
	int dreaptaTabla = (centruX) + (latimeTabla / 2);

	scorPlayer1 = DIMENSIUNE_TABLA - alDoileaJucator.size();
	scorPlayer2 = DIMENSIUNE_TABLA - primulJucator.size();

    setcolor(culoare[1]);
	sprintf_s(sirScor1, 50, "%s: %d", numePlayer1, scorPlayer1);
    outtextxy(stangaTabla - textwidth(sirScor1) - 50, 50, sirScor1);

	setcolor(culoare[2]);
	sprintf_s(sirScor2, 50, "%s: %d", numePlayer2, scorPlayer2);
    outtextxy(dreaptaTabla + 50, 50, sirScor2);
}

void afiseazaCineUrmeaza(int jucator){
	const char* jucatorCurent = (jucator == 1 ? numePlayer1 : numePlayer2);
	char sir[50];
	setcolor(culoare[jucator]);
	if (limbaCurenta == 0){
		sprintf_s(sir, 50, "Urmeaza sa mute jucatororul: %s", jucatorCurent);
	} else {
		sprintf_s(sir, 50, "It's %s's turn", jucatorCurent);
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
        limbaCurenta == 0 ? sprintf_s(mesaj, "%s A CASTIGAT!", numePlayer1) : sprintf_s(mesaj, "%s WON!", numePlayer1);
        culoareTitlu = culoare[1];
    } else if (castigator == 2) {
        limbaCurenta == 0 ? sprintf_s(mesaj, "%s A CASTIGAT!", numePlayer2) : sprintf_s(mesaj, "%s WON!", numePlayer2);
        culoareTitlu = culoare[2];
    } else {
        limbaCurenta == 0 ? strcpy_s(mesaj, "REMIZA! EGALITATE!") : strcpy_s(mesaj, "IT'S A DRAW!");
        culoareTitlu = YELLOW;
    }

    setbkcolor(DARKGRAY);
    setcolor(culoareTitlu);
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 3);
    settextjustify(CENTER_TEXT, CENTER_TEXT);
    outtextxy(centruX, sus + 65, mesaj);

    setcolor(LIGHTGRAY);
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 1);
    limbaCurenta == 0 ? outtextxy(centruX, sus + 105, "Partida s-a incheiat.") : outtextxy(centruX, sus + 105, "The match is over.");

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
	if (limbaCurenta == 0) {
		outtextxy((btn1X1 + btn1X2) / 2, (btnY1 + btnY2) / 2 + 5, "JOACA DIN NOU");
	} else {
		outtextxy((btn1X1 + btn1X2) / 2, (btnY1 + btnY2) / 2 + 5, "PLAY AGAIN");
	}

    // Buton dreapta: Iesire
    int btn2X1 = centruX + 20;
    int btn2X2 = centruX + btnLatime + 20;
    setfillstyle(SOLID_FILL, RED);
    bar(btn2X1, btnY1, btn2X2, btnY2);
    setcolor(WHITE);
    rectangle(btn2X1, btnY1, btn2X2, btnY2);
    setbkcolor(RED);
	if (limbaCurenta == 0){
		outtextxy((btn2X1 + btn2X2) / 2, (btnY1 + btnY2) / 2 + 5, "IESIRE");
	} else {
		outtextxy((btn2X1 + btn2X2) / 2, (btnY1 + btnY2) / 2 + 5, "EXIT");
	}

    settextjustify(LEFT_TEXT, TOP_TEXT);

    clearmouseclick(CLICK_STANGA);
    while (true) {
        if (ismouseclick(CLICK_STANGA)) {
            int x, y;
            getmouseclick(CLICK_STANGA, x, y);

            // click pe "JOACA DIN NOU"
            if (x >= btn1X1 && x <= btn1X2 && y >= btnY1 && y <= btnY2) {
				return true;
            }

            // click pe "IESIRE"
            if (x >= btn2X1 && x <= btn2X2 && y >= btnY1 && y <= btnY2) {
				return false;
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
void deseneazaButon(Buton b, int culoareFundal, int culoareText) {
    setfillstyle(SOLID_FILL, culoareFundal);
    bar(b.x1, b.y1, b.x2, b.y2);

    setcolor(WHITE);
    setlinestyle(SOLID_LINE, 0, 2);
    rectangle(b.x1, b.y1, b.x2, b.y2);

    setbkcolor(culoareFundal);
    setcolor(culoareText);
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);

    int textW = textwidth(b.text);
    int textH = textheight(b.text);
    int posX = b.x1 + (b.x2 - b.x1 - textW) / 2;
    int posY = b.y1 + (b.y2 - b.y1 - textH) / 2;

    outtextxy(posX, posY, b.text);
	setbkcolor(BLACK);
}

bool esteApasat(Buton b, int mx, int my) {
    return (mx >= b.x1 && mx <= b.x2 && my >= b.y1 && my <= b.y2);
}

void afiseazaInfo() {
	setbkcolor(BLACK);
    cleardevice();

    setcolor(WHITE);
    settextstyle(BOLD_FONT, HORIZ_DIR, 3);

    char titlu[50];
    limbaCurenta == 0 ? strcpy_s(titlu, sizeof(titlu), "REGULI - RAZBOI IN OPT") : strcpy_s(titlu, sizeof(titlu), "WAR IN EIGHT - RULES");
    outtextxy(centruX - textwidth(titlu) / 2, 50, titlu);

    setcolor(WHITE);
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);
    char linia1[100], linia2[100], linia3[100], linia4[150], linia5[150], linia6[100], linia7[100];
	char linia8[100], linia9[100], linia10[100], linia11[100], linia12[100], linia13[100], linia14[100], linia15[100];
	if (limbaCurenta == 0){
		strcpy_s(linia1, sizeof(linia1), "1. Mod de joc 1 VS 1:");
		strcpy_s(linia2, sizeof(linia2), "* La joc iau parte doua persoane, care urmaresc, fiecare, a scoate din lupta armata adversa.");
		strcpy_s(linia3, sizeof(linia3), "* Jocul se poate incheia cu victoria unuia dintre jucatori, sau amandoi - remiza.");
		strcpy_s(linia4, sizeof(linia4), "* In cursul jocului, prin mutari alternative soldatii urmaresc sa incercuiasca soldatii adversi.");
		strcpy_s(linia5, sizeof(linia5), "* Mutarea unei piese se face numai intr-un patratel vecin pe diagonala si liber.");
		strcpy_s(linia6, sizeof(linia6), "Ea se poate efectua in orice directie si sens, dar numai pe diagonala.");
		strcpy_s(linia7, sizeof(linia7), "* Oricare dintre jucatori are dreptul sa scoata de pe tabla piesa adversa blocata.");
		strcpy_s(linia8, sizeof(linia8), "* In cazul in care nici unul dintre jucatori nu observa piesa blocata jocul continua.");
		strcpy_s(linia9, sizeof(linia9), "* Castiga jocul cel care reuseste sa scoata din lupta mai multi soldati adversi.");
		strcpy_s(linia10, sizeof(linia10), "2. Mod De Joc Vs Calculator");
		strcpy_s(linia11, sizeof(linia11), "* Joci impotriva calculatorului.");
		strcpy_s(linia12, sizeof(linia12), "* Acesta face o miscare random valida atunci cand ii este randul.");
		strcpy_s(linia13, sizeof(linia13), "3. Mod De Joc Vs AI");
		strcpy_s(linia14, sizeof(linia14), "* Joci impotriva unui AI.");
		strcpy_s(linia15, sizeof(linia15), "* Acesta face o miscare avand o strategie.");
	} else {
		strcpy_s(linia1, sizeof(linia1), "1. GAMEMODE: 1 VS 1:");
		strcpy_s(linia2, sizeof(linia2), "* Two people take part in the game, each aiming to eliminate the opposing army from the battle.");
		strcpy_s(linia3, sizeof(linia3), "* The game can end with one of the players winning, or with both players tying.");
		strcpy_s(linia4, sizeof(linia4), "* During the game, the soldiers take turns making moves in an attempt to surround the opposing soldiers.");
		strcpy_s(linia5, sizeof(linia5), "* A piece may only be moved to an adjacent square that is diagonally adjacent and unoccupied.");
		strcpy_s(linia6, sizeof(linia6), "It can be performed in any direction and sense, but only diagonally.");
		strcpy_s(linia7, sizeof(linia7), "* Any player has the right to remove an opponent's blocked piece from the board.");
		strcpy_s(linia8, sizeof(linia8), "* If none of the players notice the blocked piece, the game continues.");
		strcpy_s(linia9, sizeof(linia9), "* The player who manages to take out the most enemy soldiers wins the game.");
		strcpy_s(linia10, sizeof(linia10), "2. GAMEMODE: Vs Computer");
		strcpy_s(linia11, sizeof(linia11), "* You play against the computer.");
		strcpy_s(linia12, sizeof(linia12), "* It makes a valid random move when it is its turn.");
		strcpy_s(linia13, sizeof(linia13), "3. GAMEMODE Vs AI");
		strcpy_s(linia14, sizeof(linia14), "* You play against an AI.");
		strcpy_s(linia15, sizeof(linia15), "* It makes a move based on a strategy.");
	}


    outtextxy(80, 100, linia1);
    outtextxy(80, 130, linia2);
	outtextxy(80, 160, linia3);
	outtextxy(80, 190, linia4);
    outtextxy(80, 220, linia5);
	outtextxy(80, 250, linia6);
	outtextxy(80, 280, linia7);
    outtextxy(80, 310, linia8);
	outtextxy(80, 340, linia9);
	outtextxy(80, 370, linia10);
    outtextxy(80, 400, linia11);
	outtextxy(80, 430, linia12);
	outtextxy(80, 460, linia13);
    outtextxy(80, 490, linia14);
	outtextxy(80, 520, linia15);


    Buton btnInapoi = {centruX - 100, getmaxy() - 100, centruX + 100, getmaxy() - 50, ""};
    limbaCurenta == 0 ? strcpy_s(btnInapoi.text, sizeof(btnInapoi.text), "INAPOI") : strcpy_s(btnInapoi.text, sizeof(btnInapoi.text), "BACK");
    deseneazaButon(btnInapoi, DARKGRAY, WHITE);
	clearKeyBuffer();
    int mx, my;
    while (stareCurenta == INFO) {
		if (kbhit()){
			if (getch() == ESC){
				stareCurenta = MENIU_PRINCIPAL;
			}
		}
        if (ismouseclick(CLICK_STANGA)) {
            getmouseclick(CLICK_STANGA, mx, my);
            if (esteApasat(btnInapoi, mx, my)) {
                stareCurenta = MENIU_PRINCIPAL;
            }
        }
        delay(20);
    }
}

void afiseazaSetari() {
    bool redeseneaza = true;
    int mx, my;

    Buton btnCuloare = {centruX - 150, 200, centruX + 150, 250, ""};
	Buton btnLimba = {centruX - 160, 260, centruX + 160, 315, ""}; 
    Buton btnInapoi = {centruX - 100, getmaxy() - 100, centruX + 100, getmaxy() - 50, ""};
	clearKeyBuffer();
    while (stareCurenta == SETARI) {
        if (redeseneaza) {
	        setbkcolor(BLACK);
            cleardevice();

            setcolor(WHITE);
            settextstyle(BOLD_FONT, HORIZ_DIR, 3);

            char titlu[50];

			limbaCurenta == 0 ? strcpy_s(titlu, sizeof(titlu), "SETARI JOC") : strcpy_s(titlu, sizeof(titlu), "GAME SETTINGS");
            
            outtextxy(centruX - textwidth(titlu) / 2, 60, titlu);
			sprintf_s(btnLimba.text, sizeof(btnLimba.text), "%s", (limbaCurenta == 0) ? "Limba: ROMANA" : "Language: ENGLISH");
			limbaCurenta == 0 ? strcpy_s(btnInapoi.text, sizeof(btnInapoi.text), "INAPOI") : strcpy_s(btnInapoi.text, sizeof(btnInapoi.text), "BACK");
			deseneazaButon(btnLimba, WHITE, BLACK);
            deseneazaButon(btnInapoi, DARKGRAY, WHITE);
            redeseneaza = false;
        }

		if (kbhit()){
			if (getch() == ESC) {
				stareCurenta = MENIU_PRINCIPAL;
			}
		}
        if (ismouseclick(CLICK_STANGA)) {
            getmouseclick(CLICK_STANGA, mx, my);
			if (esteApasat(btnLimba, mx, my)) {
				limbaCurenta = limbaCurenta == 0 ? 1 : 0;
				redeseneaza = true;
			}
            else if (esteApasat(btnInapoi, mx, my)) {
                stareCurenta = MENIU_PRINCIPAL;
            }
        }
        delay(20);
    }
}

void afiseazaMeniuPrincipal() {
	setbkcolor(BLACK);
    cleardevice();

    // Titlul jocului
    setcolor(WHITE);
    settextstyle(BOLD_FONT, HORIZ_DIR, 4);
    char titlu[50];
    limbaCurenta == 0 ? strcpy_s(titlu, sizeof(titlu), "RAZBOI IN OPT") : strcpy_s(titlu, sizeof(titlu), "WAR IN EIGHT");
    outtextxy(centruX - textwidth(titlu) / 2, 80, titlu);

    int latimeBtn = 240;
    int inaltimeBtn = 55;
    int startY = 200;
    int spatiu = 25;

    Buton btnStart = {centruX - latimeBtn / 2, startY, centruX + latimeBtn / 2, startY + inaltimeBtn, ""};
    Buton btnSetari = {centruX - latimeBtn / 2, startY + (inaltimeBtn + spatiu), centruX + latimeBtn / 2, startY + 2 * inaltimeBtn + spatiu, ""};
    Buton btnInfo = {centruX - latimeBtn / 2, startY + 2 * (inaltimeBtn + spatiu), centruX + latimeBtn / 2, startY + 3 * inaltimeBtn + 2 * spatiu, ""};
    Buton btnIesire = {centruX - latimeBtn / 2, startY + 3 * (inaltimeBtn + spatiu), centruX + latimeBtn / 2, startY + 4 * inaltimeBtn + 3 * spatiu, ""};

    limbaCurenta == 0 ? strcpy_s(btnStart.text, sizeof(btnStart.text), "START JOC") : strcpy_s(btnStart.text,  sizeof(btnStart.text), "PLAY GAME");
    limbaCurenta == 0 ? strcpy_s(btnSetari.text, sizeof(btnSetari.text), "SETARI") : strcpy_s(btnSetari.text, sizeof(btnSetari.text), "SETTINGS");
    limbaCurenta == 0 ? strcpy_s(btnInfo.text, sizeof(btnInfo.text), "AJUTOR") : strcpy_s(btnInfo.text, sizeof(btnInfo.text), "HELP");
    limbaCurenta == 0 ? strcpy_s(btnIesire.text, sizeof(btnIesire.text), "IESIRE"): strcpy_s(btnIesire.text, sizeof(btnIesire.text), "EXIT");

    deseneazaButon(btnStart, GREEN, WHITE);
    deseneazaButon(btnSetari, BLUE, WHITE);
    deseneazaButon(btnInfo, BROWN, WHITE);
    deseneazaButon(btnIesire, RED, WHITE);

    clearmouseclick(CLICK_STANGA);

    int mx, my;
    while (stareCurenta == MENIU_PRINCIPAL) {
        if (ismouseclick(CLICK_STANGA)) {
            getmouseclick(CLICK_STANGA, mx, my);

            if (esteApasat(btnStart, mx, my)) {
                stareCurenta = ALEGERE_MOD;
            }
            else if (esteApasat(btnSetari, mx, my)) {
                stareCurenta = SETARI;
            }
            else if (esteApasat(btnInfo, mx, my)) {
                stareCurenta = INFO;
            }
            else if (esteApasat(btnIesire, mx, my)) {
                stareCurenta = IESIRE;
            }
        }
        delay(20);
    }
}

void afiseazaAlegereMod() {
	setbkcolor(BLACK);
	cleardevice();

    setcolor(WHITE);
    settextstyle(BOLD_FONT, HORIZ_DIR, 3);
    char titlu[50];
    limbaCurenta == 0 ? strcpy_s(titlu, sizeof(titlu), "ALEGE MODUL DE JOC") : strcpy_s(titlu, sizeof(titlu), "CHOOSE GAME MODE");
    outtextxy(centruX - textwidth(titlu) / 2, 80, titlu);

    int latimeBtn = 280;
    int inaltimeBtn = 55;
    int startY = 190;
    int spatiu = 25;

    Buton btn1v1 = {centruX - latimeBtn / 2, startY, centruX + latimeBtn / 2, startY + inaltimeBtn, ""};
    Buton btnCalc = {centruX - latimeBtn / 2, startY + (inaltimeBtn + spatiu), centruX + latimeBtn / 2, startY + 2 * inaltimeBtn + spatiu, ""};
    Buton btnAI = {centruX - latimeBtn / 2, startY + 2 * (inaltimeBtn + spatiu), centruX + latimeBtn / 2, startY + 3 * inaltimeBtn + 2 * spatiu, ""};
    Buton btnInapoi = {centruX - 100, getmaxy() - 90, centruX + 100, getmaxy() - 40, ""};

    strcpy_s(btn1v1.text, sizeof(btn1v1.text), "1 VS 1");
    limbaCurenta == 0 ? strcpy_s(btnCalc.text, sizeof(btnCalc.text), "VS CALCULATOR") : strcpy_s(btnCalc.text, sizeof(btnCalc.text), "VS COMPUTER");
    strcpy_s(btnAI.text, sizeof(btnAI.text), "VS AI");
    limbaCurenta == 0 ? strcpy_s(btnInapoi.text, sizeof(btnInapoi.text), "INAPOI") : strcpy_s(btnInapoi.text, sizeof(btnInapoi.text), "BACK");

    deseneazaButon(btn1v1, GREEN, WHITE);
    deseneazaButon(btnCalc, BLUE, WHITE);
    deseneazaButon(btnAI, MAGENTA, WHITE);
    deseneazaButon(btnInapoi, DARKGRAY, WHITE);

    clearmouseclick(CLICK_STANGA);
	clearKeyBuffer();
    int mx, my;
    while (stareCurenta == ALEGERE_MOD) {
		if (kbhit()){
			if (getch() == ESC) {
				stareCurenta = MENIU_PRINCIPAL;
			}
		}
        if (ismouseclick(CLICK_STANGA)) {
            getmouseclick(CLICK_STANGA, mx, my);

            if (esteApasat(btn1v1, mx, my)) {
                modCurent = UNU_VERSUS_UNU;
                stareCurenta = JOC_ACTIV;
            }
            else if (esteApasat(btnCalc, mx, my)) {
                modCurent = VERSUS_CALCULATOR;
                stareCurenta = JOC_ACTIV;
            }
            else if (esteApasat(btnAI, mx, my)) {
                modCurent = VERSUS_AI;
                stareCurenta = JOC_ACTIV;
            }
            else if (esteApasat(btnInapoi, mx, my)) {
                stareCurenta = MENIU_PRINCIPAL;
            }
        }
        delay(20);
    }
}

void clearKeyBuffer() { while (kbhit()) getch(); }