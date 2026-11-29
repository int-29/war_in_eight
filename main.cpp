#include "graphics.h"
#include <cstdio>
#include <iostream>
#include <vector>

#define CLICK_STANGA WM_LBUTTONDOWN
#define ESC 27
#define BACKSPACE 8
#define ENTER 13
#define MAX 20
#define FUNDAL BLACK
#define LIMITA_MUTARI_FARA_CAPTURA 30
int WIDTH = 1280;
int HEIGHT = 720;

const int DIMENSIUNE_TABLA = 8;
int stanga = 0, sus = 0, latura = 0, razaPiesa = 0, contorMiscariFacute = 0, scorPlayer1 = 0, scorPlayer2 = 0, mutariFaraCaptura = 0;
int limbaCurenta = 1, centruX = 0, centruY = 0, maxX, maxY;
char numePlayer1[30];
char numePlayer2[30];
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
	VERSUS_AI,
	LOAD_GAME
};

struct Buton {
    int x1, y1, x2, y2;
    char text[50];
};

struct Pozitie{
    int linie, coloana;
};

Pozitie arrayJucator1[] = {{8,1}, {8,3}, {8,5}, {8,7}, {7,2}, {7,4}, {7,6}, {7,8}};
Pozitie arrayJucator2[] = {{1,2}, {1,4}, {1,6}, {1,8}, {2,1}, {2,3}, {2,5}, {2,7}};

std::vector<Pozitie> primulJucator(arrayJucator1, arrayJucator1 + sizeof(arrayJucator1) / sizeof(Pozitie));
std::vector<Pozitie> alDoileaJucator(arrayJucator2, arrayJucator2 + sizeof(arrayJucator2) / sizeof(Pozitie));

StareJoc stareCurenta = MENIU_PRINCIPAL;
ModJoc modCurent = UNU_VERSUS_UNU;

void drawBoard();
void afiseazaScor();
void deseneazaPiesa(int linia, int coloana, int culoare);
void updateTablaDeJoc(int tabla[MAX][MAX] = TablaDeJoc, const std::vector<Pozitie>& jucator1 = primulJucator, const std::vector<Pozitie>& jucator2 = alDoileaJucator);
int mutarePiesa(int jucator, Buton btnSave);
bool miscareValida(int linia1, int coloana1, int linia2, int coloana2);
bool aceeasiPiesa(int linia1, int coloana1, int linia2, int coloana2);
Pozitie alegePiesa(int jucator, Buton btnSave);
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
void deseneazaInputBox(Buton box, bool esteActiv);
bool ecranJocNou(char numeJucator1[], char numeJucator2[]);
void afiseazaLoadGame();

int main(){
    const char* titlu = limbaCurenta == 0 ? "Razboi in 8" : "War In Eight";
    initwindow(WIDTH, HEIGHT, titlu);

	centruX = getmaxx() / 2;
    centruY = getmaxy() / 2;
	maxX = getmaxx();
	maxY = getmaxy();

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
						int latimeBtn = 240;
						Buton btnSave = {centruX - latimeBtn / 2, maxY - 100, centruX + latimeBtn / 2, maxY - 50, ""};
						limbaCurenta == 0 ? strcpy_s(btnSave.text, sizeof(btnSave.text), "Salveaza Joc") : strcpy_s(btnSave.text,  sizeof(btnSave.text), "Save Game");

                        bool joacaDinNou;
						clearKeyBuffer();
						ecranJocNou(numePlayer1, numePlayer2) ? joacaDinNou = true : joacaDinNou = false;
                        while (joacaDinNou) {
							bool iesireFortata = false;
							bool apasatSave = false;
							int rezultatMutare;
                            cleardevice();
                            resetareJoc();
                            drawBoard();
							deseneazaButon(btnSave, GREEN, WHITE);
                            updateTablaDeJoc();
                            afiseazaScor();
                            int jucatorCurent = 1, castigator = 0;
                            bool gameOver = jocTerminat(jucatorCurent);
                            while (!gameOver) {
                                afiseazaCineUrmeaza(jucatorCurent);

								rezultatMutare = mutarePiesa(jucatorCurent, btnSave);
								if (rezultatMutare == 0) {
									iesireFortata = true;
									break;
								}
								else if (rezultatMutare == 2) {
									apasatSave = true;
									break;
								}

                                contorMiscariFacute++;
                                afiseazaScor();
                                delay(10);
                                jucatorCurent = (jucatorCurent == 1) ? 2 : 1;
                                gameOver = jocTerminat(jucatorCurent);
                            }
							if (iesireFortata) {
								//afiseaza caseta in care intrebi daca salvezi jocul sau dai quit
								// daca da quit intorci in ecran principal
								// daca da save il duci la locul unde salvezi jocul
								break;
							} else if (apasatSave) {
								//salveaza jocul si intoarcete in meniu unde alegi game modul
								break;
							} else {
								castigator = determinaCastigatorul();
								joacaDinNou = afiseazaMeniuCastigator(castigator);
							}
                        }
                        break;
                    }

                    case VERSUS_CALCULATOR:
                        // Codul pentru modul vs Calculator
                        break;

                    case VERSUS_AI:
                        // Codul pentru modul vs AI
                        break;

					case LOAD_GAME:
						afiseazaLoadGame();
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

Pozitie alegePiesa(int jucator, Buton btnSave){
    int linia1, coloana1, x, y;
	int jucatorAdversar = jucator == 1 ? 2 : 1;
    bool piesaValida = false;
    Pozitie piesaAleasa;
	clearKeyBuffer();
    do {
    if (kbhit()) {
        if (getch() == ESC) {
			piesaAleasa.coloana = -1;
			piesaAleasa.linie = -1;
			return piesaAleasa;
        }
    }
    if(ismouseclick(CLICK_STANGA))
    {
        clearmouseclick(CLICK_STANGA);
        x = mousex(); 
        y = mousey();

		if (esteApasat(btnSave, x, y)){
			piesaAleasa.coloana = -2;
			piesaAleasa.linie = -2;
			return piesaAleasa;
		}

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

int mutarePiesa(int jucator, Buton btnSave)
{
    int linia1, coloana1, linia2, coloana2, x, y;
    bool destinatieValida = false;

    Pozitie piesaAleasa = alegePiesa(jucator, btnSave);

    linia1 = piesaAleasa.linie;
    coloana1 = piesaAleasa.coloana;

	if (linia1 == -1 && coloana1 == -1){
		return 0;
	} else if (linia1 == -2 && coloana1 == -2){
		return 2;
	}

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
			if (esteApasat(btnSave, x, y)){
				return 2;
			}
            linia2 = ((y - sus) / latura) + 1; 
            coloana2 = ((x - stanga) / latura) + 1;
			
            if (linia2 >= 1 && linia2 <= DIMENSIUNE_TABLA && coloana2 >= 1 && coloana2 <= DIMENSIUNE_TABLA){
                if (aceeasiPiesa(linia1, coloana1, linia2, coloana2)) {
                    deseneazaPiesa(linia1, coloana1, culoare[jucator]);
					piesaAleasa = alegePiesa(jucator, btnSave);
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
	if (destinatieValida){
		modificaVectorulPlayer(linia1, coloana1, linia2, coloana2, jucator);
		return 1;
	}
	return 0;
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
    int marimeTabla = WIDTH / 3;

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
	const char* jucatorCurent = jucator == 1 ? numePlayer1 : numePlayer2;
	char sir[50];

	setfillstyle(SOLID_FILL, FUNDAL);
    bar(0, 10, WIDTH, 15 + textheight((char*)"A") + 5);

	setcolor(culoare[jucator]);
	if (limbaCurenta == 0){
		sprintf_s(sir, 50, "Urmeaza sa mute jucatorul: %s", jucatorCurent);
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
	return true;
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

	char* joaca = limbaCurenta == 0 ? "Joaca Din Nou" : "Play Again";
	Buton joacaDinNou = {centruX - btnLatime - 20, btnY1, centruX - 20, btnY2};
	deseneazaButon(joacaDinNou, GREEN, WHITE);
	setbkcolor(GREEN);
	outtextxy((joacaDinNou.x1 + joacaDinNou.x2) / 2, (joacaDinNou.y1 + joacaDinNou.y2) / 2 + 5, joaca); 
	
	char* nuJoaca = limbaCurenta == 0 ? "Iesire" : "Exit";
	Buton iesire = {centruX + 20, btnY1, centruX + btnLatime + 20, btnY2};
	deseneazaButon(iesire, RED, WHITE);
	setbkcolor(RED);
	outtextxy((iesire.x1 + iesire.x2) / 2, (iesire.y1 + iesire.y2) / 2 + 5, nuJoaca); 

    settextjustify(LEFT_TEXT, TOP_TEXT);

    clearmouseclick(CLICK_STANGA);
    while (true) {
        if (ismouseclick(CLICK_STANGA)) {
            int x, y;
            getmouseclick(CLICK_STANGA, x, y);
			if (esteApasat(joacaDinNou, x, y)){
				return true;
			}
			if (esteApasat(iesire, x, y)) {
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

	Buton btnLimba = {centruX - 160, 260, centruX + 160, 315, ""}; 
	Buton btnRezolutie = {centruX - 160, 360, centruX + 160, 415, ""};
    Buton btnInapoi = {centruX - 100, getmaxy() - 100, centruX + 100, getmaxy() - 50, ""};

	clearKeyBuffer();
    while (stareCurenta == SETARI) {
        if (redeseneaza) {
	        setbkcolor(BLACK);
            cleardevice();

			btnLimba.x1 = centruX - 160;
			btnLimba.y1 = 260;
			btnLimba.x2 = centruX + 160;
			btnLimba.y2 = 315;

			btnRezolutie.x1 = centruX - 160;
			btnRezolutie.y1 = 360;
			btnRezolutie.x2 = centruX + 160;
			btnRezolutie.y2 = 415;

			btnInapoi.x1 = centruX - 100;
			btnInapoi.y1 = getmaxy() - 100;
			btnInapoi.x2 = centruX + 100;
			btnInapoi.y2 = getmaxy() - 50;

            setcolor(WHITE);
            settextstyle(BOLD_FONT, HORIZ_DIR, 3);

            char titlu[50];

			limbaCurenta == 0 ? strcpy_s(titlu, sizeof(titlu), "SETARI JOC") : strcpy_s(titlu, sizeof(titlu), "GAME SETTINGS");
            outtextxy(centruX - textwidth(titlu) / 2, 60, titlu);
			sprintf_s(btnLimba.text, sizeof(btnLimba.text), "%s", (limbaCurenta == 0) ? "Limba: ROMANA" : "Language: ENGLISH");

			if (limbaCurenta == 0) {
				sprintf_s(btnRezolutie.text, sizeof(btnRezolutie.text), "Rezolutie %d x %d", WIDTH, HEIGHT);
			} else {
				sprintf_s(btnRezolutie.text, sizeof(btnRezolutie.text), "Resolution %d x %d", WIDTH, HEIGHT);
			}
			deseneazaButon(btnRezolutie, WHITE, BLACK);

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
			} else if (esteApasat(btnRezolutie, mx, my)) {
				switch (WIDTH) {
				case 1280: {
						WIDTH = 1366;
						HEIGHT = 768;
						break;
					}
				case 1366: {
						WIDTH = 1600;
						HEIGHT = 900;
						break;
					}
				case 1600: {
						WIDTH = 1920;
						HEIGHT = 1080;
						break;
					}
				case 1920: {
						WIDTH = 1280;
						HEIGHT = 720;
						break;
					}
				}
				closegraph();
				initwindow(WIDTH, HEIGHT);
				centruX = getmaxx() / 2;
				centruY = getmaxy() / 2;
				maxX = getmaxx();
				maxY = getmaxy();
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
		if (kbhit()){
			if (getch() == ESC) {
				closegraph();
				exit(0);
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
	Buton btnLoad = {centruX - latimeBtn / 2, startY + 3 * (inaltimeBtn + spatiu), centruX + latimeBtn / 2, startY + 4 * inaltimeBtn + 3 * spatiu, ""};
    Buton btnInapoi = {centruX - 100, getmaxy() - 90, centruX + 100, getmaxy() - 40, ""};

    strcpy_s(btn1v1.text, sizeof(btn1v1.text), "1 VS 1");
    limbaCurenta == 0 ? strcpy_s(btnCalc.text, sizeof(btnCalc.text), "VS CALCULATOR") : strcpy_s(btnCalc.text, sizeof(btnCalc.text), "VS COMPUTER");
    strcpy_s(btnAI.text, sizeof(btnAI.text), "VS AI");
	limbaCurenta == 0 ? strcpy_s(btnLoad.text, sizeof(btnLoad.text), "RELUARE JOC") : strcpy_s(btnLoad.text, sizeof(btnLoad.text), "LOAD GAME");
    limbaCurenta == 0 ? strcpy_s(btnInapoi.text, sizeof(btnInapoi.text), "INAPOI") : strcpy_s(btnInapoi.text, sizeof(btnInapoi.text), "BACK");

    deseneazaButon(btn1v1, GREEN, WHITE);
    deseneazaButon(btnCalc, BLUE, WHITE);
    deseneazaButon(btnAI, MAGENTA, WHITE);
	deseneazaButon(btnLoad, RED, WHITE);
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
			} else if (esteApasat(btnLoad, mx, my)) {
				modCurent = LOAD_GAME;
				stareCurenta = JOC_ACTIV;
			}
            else if (esteApasat(btnInapoi, mx, my)) {
                stareCurenta = MENIU_PRINCIPAL;
            }
        }
        delay(20);
    }
}

void clearKeyBuffer() {while (kbhit()) getch();}

void deseneazaInputBox(Buton box, bool esteActiv) {
    setfillstyle(SOLID_FILL, WHITE);
    bar(box.x1, box.y1, box.x2, box.y2);

    setcolor(esteActiv ? GREEN : DARKGRAY);
    setlinestyle(SOLID_LINE, 0, esteActiv ? 3 : 1);
    rectangle(box.x1, box.y1, box.x2, box.y2);

    setbkcolor(WHITE);
    setcolor(BLACK);
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);
    
    char textAfisat[30];

    if (esteActiv) {
        sprintf_s(textAfisat, sizeof(textAfisat), "%s|", box.text);
    } else {
        strcpy_s(textAfisat, sizeof(textAfisat), box.text);
    }
    
    outtextxy(box.x1 + 10, box.y1 + 10, textAfisat);
}

bool ecranJocNou(char numeJucator1[], char numeJucator2[]) {
    Buton box1 = {centruX - 150, 220, centruX + 150, 265, ""};
    Buton box2 = {centruX - 150, 320, centruX + 150, 365, ""};
    
    int casetaActiva = 1;
    bool redeseneazaTot = true;
	bool redeseneazaCasete = true;
    int mx, my;

    while (true) {
        if (redeseneazaTot) {
            setbkcolor(BLACK);
            cleardevice();

            setcolor(WHITE);
            settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);
			char* msgEnter = (limbaCurenta == 0) ? (char*)"Apasa ENTER pentru a incepe" : (char*)"Press ENTER to begin";
			char* numeJuc1 = limbaCurenta == 0 ? (char*)"Nume Jucator 1 (max 15 caractere):" : (char*)"Player 1 Name (max 15 characters):";
			char* numeJuc2 = limbaCurenta == 0 ? (char*)"Nume Jucator 2 (max 15 caractere):" : (char*)"Player 2 Name (max 15 characters):";
			outtextxy(centruX - 150, 190, numeJuc1);
			outtextxy(centruX - 150, 290, numeJuc2);
            outtextxy(centruX - textwidth(msgEnter) / 2, 410, msgEnter);

            deseneazaInputBox(box1, casetaActiva == 1);
            deseneazaInputBox(box2, casetaActiva == 2);

            redeseneazaTot = false;
        }

		if (redeseneazaCasete) {
            deseneazaInputBox(box1, casetaActiva == 1);
            deseneazaInputBox(box2, casetaActiva == 2);
			setfillstyle(SOLID_FILL, FUNDAL);
			bar(centruX - 200, 460, centruX + 200, 490);
            redeseneazaCasete = false;
        }

        if (ismouseclick(CLICK_STANGA)) {
            getmouseclick(CLICK_STANGA, mx, my);

			if (esteApasat(box1, mx, my)){
				casetaActiva = 1;
			} else if (esteApasat(box2, mx, my)){
				casetaActiva = 2;
			} else {
				casetaActiva = 0;
			}
            redeseneazaCasete = true;
        }

        if (kbhit()) {
            int tasta = getch();

            if (tasta == ESC) { 
				return false;
            }else if (tasta == ENTER) {
                if (casetaActiva == 1) {
                    casetaActiva = 2;
                    redeseneazaCasete = true;
                } else {
					const char* def1 = limbaCurenta == 0 ? "Jucator 1" : "Player 1";
					const char* def2 = limbaCurenta == 0 ? "Jucator 2" : "Player 2";

					strcpy_s(numeJucator1, 30, strlen(box1.text) > 0 ? box1.text : def1);
					strcpy_s(numeJucator2, 30, strlen(box2.text) > 0 ? box2.text : def2);

					if (_stricmp(numeJucator1, numeJucator2) == 0) {
						setbkcolor(FUNDAL);
						setcolor(RED);
						settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);
                
						char* msgEroare = limbaCurenta == 0 ? (char*)"Jucatorii nu pot avea acelasi nume!" : (char*)"Players cannot have the same name!";
						outtextxy(WIDTH / 2 - textwidth(msgEroare) / 2, 460, msgEroare);
					} else {
						return true;
					}
                }
			} else if (tasta == 0 || tasta == 224){ // sagetile de pe tastatura
				tasta = getch();
				switch (tasta) {
				case 72: {
						casetaActiva = 1;
						redeseneazaCasete = true;
						break;
					}
				case 80: {
						casetaActiva = 2;
						redeseneazaCasete = true;
						break;
					}
				case 75: break;
				case 77: break;
				}
			} else {
				char* textCurent = (casetaActiva == 1) ? box1.text : (casetaActiva == 2 ? box2.text : nullptr);

				if (textCurent != nullptr) {
					int len = strlen(textCurent);

					if (tasta == BACKSPACE) {
						if (len > 0) {
							textCurent[len - 1] = '\0';
							redeseneazaCasete = true;
						} else if (casetaActiva == 2) {
							casetaActiva = 1;
							redeseneazaCasete = true;
						}
					} else if (((tasta >= 48 && tasta <= 57) || (tasta >= 65 && tasta <= 90) || (tasta >= 97 && tasta <= 122)) && len < 15) {
						textCurent[len] = (char)tasta;
						textCurent[len + 1] = '\0';
						redeseneazaCasete = true;
					}
				}
			}
        }
    }
}

void afiseazaLoadGame(){
	// codul in care afisezi inerfata de load game si cand selectezi o salvare apesi enter sau click si transforma stareCurenta = JOC_ACTIV si modCurent = modul in care se juca in jocul respectiv
}