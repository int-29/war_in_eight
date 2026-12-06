#include "graphics.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <Windows.h>

#define CLICK_STANGA WM_LBUTTONDOWN
#define ESC 27
#define BACKSPACE 8
#define ENTER 13
#define MAX 20
#define FUNDAL BLACK
#define LIMITA_MUTARI_FARA_CAPTURA 30
#define NR_SLOTURI 5
#define SEMNATURA_SAVE "RAZBOI_IN_OPT_SAVE_V2"
#define SEMNATURA_SAVE_V1 "RAZBOI_IN_OPT_SAVE_V1"

#define INF_AI 1000000
#define SCOR_VICTORIE 100000
#define BONUS_CAPTURA_RAPIDA 30
#define ADANCIME_MEDIU 3
#define ADANCIME_MAXIMA_HARD 14
#define TIMP_GANDIRE_HARD_MS 1500
#define SANSA_CAPTURA_EASY 12
#define SANSA_CAPTURA_MEDIU 60
#define SANSA_GRESEALA_MEDIU 34
#define SERIE_MAXIMA_MEDIU 4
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
int jucatorIncarcat = 1;

enum StareJoc
{
    MENIU_PRINCIPAL,
    ALEGERE_MOD,
    ALEGERE_DIFICULTATE,
    JOC_ACTIV,
    SETARI,
    INFO,
    IESIRE
};

enum ModJoc
{
    UNU_VERSUS_UNU,
    VERSUS_CALCULATOR,
    LOAD_GAME
};

enum Dificultate
{
    DIF_EASY,
    DIF_MEDIUM,
    DIF_HARD
};

int dificultateCurenta = DIF_EASY;
int serieMutariBune = 0;
int timpGandireHardMs = TIMP_GANDIRE_HARD_MS;
int ultimaAdancimeHard = 0;

struct Buton
{
    int x1, y1, x2, y2;
    char text[50];
};

struct Pozitie
{
    int linie, coloana;
};

struct DateSalvare
{
    bool exista;
    bool valid;
    int mod;
    int dificultate;
    int jucatorLaMutare;
    int contorMiscari;
    int mutariFaraCaptura;
    int scor1, scor2;
    char nume1[30], nume2[30];
    char data[20];
    std::vector<Pozitie> piese1, piese2;
};

Pozitie arrayJucator1[] = {{8, 1}, {8, 3}, {8, 5}, {8, 7}, {7, 2}, {7, 4}, {7, 6}, {7, 8}};
Pozitie arrayJucator2[] = {{1, 2}, {1, 4}, {1, 6}, {1, 8}, {2, 1}, {2, 3}, {2, 5}, {2, 7}};

std::vector<Pozitie> primulJucator(arrayJucator1, arrayJucator1 + sizeof(arrayJucator1) / sizeof(Pozitie));
std::vector<Pozitie> alDoileaJucator(arrayJucator2, arrayJucator2 + sizeof(arrayJucator2) / sizeof(Pozitie));

StareJoc stareCurenta = MENIU_PRINCIPAL;
ModJoc modCurent = UNU_VERSUS_UNU;

void drawBoard();
void afiseazaScor();
void deseneazaPiesa(int linia, int coloana, int culoare);
void updateTablaDeJoc(int tabla[MAX][MAX] = TablaDeJoc, const std::vector<Pozitie> &jucator1 = primulJucator, const std::vector<Pozitie> &jucator2 = alDoileaJucator);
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

Buton creeazaButon(int x1, int y1, int x2, int y2, const char *text);
int casetaDialog(const char *linia1, const char *linia2, const char *linia3, const char *text1, const char *text2, const char *text3);
bool casetaConfirmare(const char *linia1, const char *linia2, const char *linia3);
void casetaMesaj(const char *linia1, const char *linia2);
void caleSlot(int slot, char *cale, size_t dim);
void dataCurenta(char *buf, size_t dim);
bool citesteSalvare(int slot, DateSalvare &d);
bool scrieSalvare(int slot, int jucatorLaMutare);
bool stergeSalvare(int slot);
bool incarcaJoc(int slot);
void deseneazaRandSlot(int slot, const DateSalvare &d, Buton infoBox, Buton btnActiune, Buton btnSterge, bool modSalvare);
int ecranSloturi(bool modSalvare);
bool salveazaPartida(int jucatorCurent);
bool iesireDinPartida(int jucatorCurent, bool dinButonSave);
void deseneazaEcranJoc(Buton btnSave);
void joacaPartida(bool dinSalvare);
int afiseazaLoadGame();
void afiseazaAlegereDificultate();
bool ecranJocNouVsCalculator(char numeJucator1[], char numeJucator2[]);
bool turaCalculator(int jucator);

int main()
{
    srand((unsigned)time(NULL));
    const char *titlu = limbaCurenta == 0 ? "Razboi in 8" : "War In Eight";
    initwindow(WIDTH, HEIGHT, titlu);

    HWND hwnd = FindWindowA(NULL, "War In Eight");
    HICON hIcon = LoadIcon(GetModuleHandle(NULL), MAKEINTRESOURCE(101));
    SendMessage(hwnd, WM_SETICON, ICON_BIG, (LPARAM)hIcon);
    SendMessage(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)hIcon);

    centruX = getmaxx() / 2;
    centruY = getmaxy() / 2;
    maxX = getmaxx();
    maxY = getmaxy();

    while (stareCurenta != IESIRE)
    {
        switch (stareCurenta)
        {
        case MENIU_PRINCIPAL:
            afiseazaMeniuPrincipal();
            break;

        case ALEGERE_MOD:
            afiseazaAlegereMod();
            break;

        case ALEGERE_DIFICULTATE:
            afiseazaAlegereDificultate();
            break;

        case JOC_ACTIV:
        {
            switch (modCurent)
            {
            case UNU_VERSUS_UNU:
            case VERSUS_CALCULATOR:
                joacaPartida(false);
                break;

            case LOAD_GAME:
            {

                int slot = afiseazaLoadGame();
                if (slot >= 0)
                {
                    if (incarcaJoc(slot))
                    {

                        joacaPartida(true);
                    }
                    else
                    {
                        casetaMesaj(limbaCurenta == 0 ? "Eroare!" : "Error!", limbaCurenta == 0 ? "Salvarea nu a putut fi incarcata." : "The save could not be loaded.");
                    }
                }
                break;
            }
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

bool aceeasiPiesa(int linia1, int coloana1, int linia2, int coloana2)
{
    return linia1 == linia2 && coloana1 == coloana2;
}

void deseneazaPiesaSelectata(int linia1, int coloana1, int jucator)
{
    int xmijloc = stanga + (latura * coloana1) - (latura / 2);
    int ymijloc = sus + (latura * linia1) - (latura / 2);

    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    bar(xmijloc - (latura / 2), ymijloc - (latura / 2), xmijloc + (latura / 2), ymijloc + (latura / 2));

    setcolor(culoare[jucator]);
    setfillstyle(SOLID_FILL, culoare[jucator]);
    fillellipse(xmijloc, ymijloc, razaPiesa, razaPiesa);
}

Pozitie alegePiesa(int jucator, Buton btnSave)
{
    int linia1, coloana1, x, y;
    int jucatorAdversar = jucator == 1 ? 2 : 1;
    bool piesaValida = false;
    Pozitie piesaAleasa;
    clearKeyBuffer();
    do
    {
        if (kbhit())
        {
            if (getch() == ESC)
            {
                piesaAleasa.coloana = -1;
                piesaAleasa.linie = -1;
                return piesaAleasa;
            }
        }
        if (ismouseclick(CLICK_STANGA))
        {
            clearmouseclick(CLICK_STANGA);
            x = mousex();
            y = mousey();

            if (esteApasat(btnSave, x, y))
            {
                piesaAleasa.coloana = -2;
                piesaAleasa.linie = -2;
                return piesaAleasa;
            }

            linia1 = ((y - sus) / latura) + 1;
            coloana1 = ((x - stanga) / latura) + 1;

            if (linia1 >= 1 && linia1 <= DIMENSIUNE_TABLA && coloana1 >= 1 && coloana1 <= DIMENSIUNE_TABLA)
            {
                if (TablaDeJoc[linia1][coloana1] == jucator)
                {
                    piesaValida = true;
                    deseneazaPiesaSelectata(linia1, coloana1, jucator);
                }
                else if (TablaDeJoc[linia1][coloana1] == jucatorAdversar && contorMiscariFacute >= 4)
                {
                    if (!areMiscariValide(linia1, coloana1))
                    {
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

    if (linia1 == -1 && coloana1 == -1)
    {
        return 0;
    }
    else if (linia1 == -2 && coloana1 == -2)
    {
        return 2;
    }

    while (ismouseclick(CLICK_STANGA))
    {
        clearmouseclick(CLICK_STANGA);
    }
    clearKeyBuffer();
    do
    {
        if (kbhit())
        {
            if (getch() == ESC)
            {
                break;
            }
        }

        if (ismouseclick(CLICK_STANGA))
        {
            clearmouseclick(CLICK_STANGA);
            x = mousex();
            y = mousey();
            if (esteApasat(btnSave, x, y))
            {
                return 2;
            }
            linia2 = ((y - sus) / latura) + 1;
            coloana2 = ((x - stanga) / latura) + 1;

            if (linia2 >= 1 && linia2 <= DIMENSIUNE_TABLA && coloana2 >= 1 && coloana2 <= DIMENSIUNE_TABLA)
            {
                if (aceeasiPiesa(linia1, coloana1, linia2, coloana2))
                {
                    deseneazaPiesa(linia1, coloana1, culoare[jucator]);
                    piesaAleasa = alegePiesa(jucator, btnSave);
                    linia1 = piesaAleasa.linie;
                    coloana1 = piesaAleasa.coloana;
                    if (linia1 == -1 && coloana1 == -1)
                    {
                        return 0;
                    }
                    else if (linia1 == -2 && coloana1 == -2)
                    {
                        return 2;
                    }
                }
                else if (miscareValida(linia1, coloana1, linia2, coloana2))
                {
                    destinatieValida = true;
                }
            }
        }
        delay(10);
    } while (!destinatieValida);

    if (destinatieValida)
    {
        mutariFaraCaptura++;
        modificaVectorulPlayer(linia1, coloana1, linia2, coloana2, jucator);
        return 1;
    }
    return 0;
}

void modificaVectorulPlayer(int linia1, int coloana1, int linia2, int coloana2, int jucator)
{
    std::vector<Pozitie> &jucatorCurent = (jucator == 1) ? primulJucator : alDoileaJucator;
    for (auto it = jucatorCurent.begin(); it != jucatorCurent.end(); ++it)
    {
        if (it->linie == linia1 && it->coloana == coloana1)
        {
            jucatorCurent.erase(it);
            break;
        }
    }

    Pozitie nouaPozitie = {linia2, coloana2};
    jucatorCurent.push_back(nouaPozitie);

    TablaDeJoc[linia1][coloana1] = 0;
    TablaDeJoc[linia2][coloana2] = jucator;

    deseneazaPiesa(linia1, coloana1, FUNDAL);
    deseneazaPiesa(linia2, coloana2, culoare[jucator]);
}

void updateTablaDeJoc(int tabla[MAX][MAX], const std::vector<Pozitie> &jucator1, const std::vector<Pozitie> &jucator2)
{
    for (size_t i = 0; i < jucator1.size(); i++)
    {
        tabla[jucator1[i].linie][jucator1[i].coloana] = 1;
        deseneazaPiesa(jucator1[i].linie, jucator1[i].coloana, culoare[1]);
    }

    for (size_t i = 0; i < jucator2.size(); i++)
    {
        tabla[jucator2[i].linie][jucator2[i].coloana] = 2;
        deseneazaPiesa(jucator2[i].linie, jucator2[i].coloana, culoare[2]);
    }
}

void drawBoard()
{
    int i, j;
    int marimeTabla = WIDTH / 3;

    latura = marimeTabla / DIMENSIUNE_TABLA;
    stanga = (WIDTH - marimeTabla) / 2;
    sus = (HEIGHT - marimeTabla) / 2;
    razaPiesa = latura / 2.5;

    setbkcolor(FUNDAL);
    clearviewport();
    setcolor(WHITE);
    setlinestyle(SOLID_LINE, 0, 3);

    for (i = 1; i <= DIMENSIUNE_TABLA; i++)
    {
        for (j = 1; j <= DIMENSIUNE_TABLA; j++)
        {
            rectangle(stanga + latura * (i - 1), sus + latura * (j - 1), stanga + latura * i, sus + latura * j);
        }
    }
}

void afiseazaScor()
{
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

void afiseazaCineUrmeaza(int jucator)
{
    const char *jucatorCurent = jucator == 1 ? numePlayer1 : numePlayer2;
    char sir[50];

    setfillstyle(SOLID_FILL, FUNDAL);
    bar(0, 10, WIDTH, 15 + textheight((char *)"A") + 5);

    setcolor(culoare[jucator]);
    if (limbaCurenta == 0)
    {
        sprintf_s(sir, 50, "Urmeaza sa mute jucatorul: %s", jucatorCurent);
    }
    else
    {
        sprintf_s(sir, 50, "It's %s's turn", jucatorCurent);
    }
    outtextxy(WIDTH / 2 - (textwidth(sir) / 2), 15, sir);
}

void deseneazaPiesa(int linia, int coloana, int culoare)
{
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

bool miscareValida(int linia1, int coloana1, int linia2, int coloana2)
{
    if (TablaDeJoc[linia2][coloana2] != 0)
    {
        return false;
    }

    if ((linia2 == linia1 - 1 || linia2 == linia1 + 1) && (coloana2 == coloana1 - 1 || coloana2 == coloana1 + 1))
    {
        return true;
    }

    return false;
}

bool areMiscariValide(int linie, int coloana)
{
    bool areMiscari = false;
    if (linie + 1 <= 8 && coloana + 1 <= 8 && TablaDeJoc[linie + 1][coloana + 1] == 0)
    {
        areMiscari = true;
    }
    if (linie + 1 <= 8 && coloana - 1 >= 1 && TablaDeJoc[linie + 1][coloana - 1] == 0)
    {
        areMiscari = true;
    }
    if (linie - 1 >= 1 && coloana + 1 <= 8 && TablaDeJoc[linie - 1][coloana + 1] == 0)
    {
        areMiscari = true;
    }
    if (linie - 1 >= 1 && coloana - 1 >= 1 && TablaDeJoc[linie - 1][coloana - 1] == 0)
    {
        areMiscari = true;
    }
    return areMiscari;
}

void stergePiesa(int linie, int coloana, int jucator)
{
    std::vector<Pozitie> &jucatorCurent = (jucator == 1) ? alDoileaJucator : primulJucator;
    for (auto it = jucatorCurent.begin(); it != jucatorCurent.end(); ++it)
    {
        if (it->linie == linie && it->coloana == coloana)
        {
            jucatorCurent.erase(it);
            break;
        }
    }
    TablaDeJoc[linie][coloana] = 0;
    deseneazaPiesa(linie, coloana, FUNDAL);
}

bool jocTerminat(int jucator)
{
    std::vector<Pozitie> &jucatorCurent = (jucator == 1) ? primulJucator : alDoileaJucator;

    if (primulJucator.size() == 0 || alDoileaJucator.size() == 0)
    {
        return true;
    }
    if (mutariFaraCaptura == LIMITA_MUTARI_FARA_CAPTURA)
    {
        return true;
    }
    for (auto it = jucatorCurent.begin(); it != jucatorCurent.end(); ++it)
    {
        if (areMiscariValide(it->linie, it->coloana))
        {
            return false;
        }
    }
    return true;
}

int determinaCastigatorul()
{
    int castigator = 0;
    if (primulJucator.size() > alDoileaJucator.size())
    {
        castigator = 1;
    }
    else if (alDoileaJucator.size() > primulJucator.size())
    {
        castigator = 2;
    }
    return castigator;
}

bool afiseazaMeniuCastigator(int castigator)
{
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

    if (castigator == 1)
    {
        limbaCurenta == 0 ? sprintf_s(mesaj, "%s A CASTIGAT!", numePlayer1) : sprintf_s(mesaj, "%s WON!", numePlayer1);
        culoareTitlu = culoare[1];
    }
    else if (castigator == 2)
    {
        limbaCurenta == 0 ? sprintf_s(mesaj, "%s A CASTIGAT!", numePlayer2) : sprintf_s(mesaj, "%s WON!", numePlayer2);
        culoareTitlu = culoare[2];
    }
    else
    {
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

    char *joaca = limbaCurenta == 0 ? "Joaca Din Nou" : "Play Again";
    Buton joacaDinNou = {centruX - btnLatime - 20, btnY1, centruX - 20, btnY2};
    deseneazaButon(joacaDinNou, GREEN, WHITE);
    setbkcolor(GREEN);
    outtextxy((joacaDinNou.x1 + joacaDinNou.x2) / 2, (joacaDinNou.y1 + joacaDinNou.y2) / 2 + 5, joaca);

    char *nuJoaca = limbaCurenta == 0 ? "Iesire" : "Exit";
    Buton iesire = {centruX + 20, btnY1, centruX + btnLatime + 20, btnY2};
    deseneazaButon(iesire, RED, WHITE);
    setbkcolor(RED);
    outtextxy((iesire.x1 + iesire.x2) / 2, (iesire.y1 + iesire.y2) / 2 + 5, nuJoaca);

    settextjustify(LEFT_TEXT, TOP_TEXT);

    clearmouseclick(CLICK_STANGA);
    while (true)
    {
        if (ismouseclick(CLICK_STANGA))
        {
            int x, y;
            getmouseclick(CLICK_STANGA, x, y);
            if (esteApasat(joacaDinNou, x, y))
            {
                return true;
            }
            if (esteApasat(iesire, x, y))
            {
                return false;
            }
        }
        delay(20);
    }
    return false;
}

void resetareJoc()
{
    Pozitie arrayJucator1[] = {{8, 1}, {8, 3}, {8, 5}, {8, 7}, {7, 2}, {7, 4}, {7, 6}, {7, 8}};
    Pozitie arrayJucator2[] = {{1, 2}, {1, 4}, {1, 6}, {1, 8}, {2, 1}, {2, 3}, {2, 5}, {2, 7}};

    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            TablaDeJoc[i][j] = 0;
        }
    }

    primulJucator.assign(arrayJucator1, arrayJucator1 + sizeof(arrayJucator1) / sizeof(Pozitie));
    alDoileaJucator.assign(arrayJucator2, arrayJucator2 + sizeof(arrayJucator2) / sizeof(Pozitie));

    contorMiscariFacute = 0, scorPlayer1 = 0, scorPlayer2 = 0, mutariFaraCaptura = 0;
    serieMutariBune = 0;
}

void deseneazaButon(Buton b, int culoareFundal, int culoareText)
{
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

bool esteApasat(Buton b, int mx, int my)
{
    return (mx >= b.x1 && mx <= b.x2 && my >= b.y1 && my <= b.y2);
}

void afiseazaInfo()
{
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
    char linia8[100], linia9[100], linia10[150], linia11[150], linia12[150], linia13[150], linia14[300];
    if (limbaCurenta == 0)
    {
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
        strcpy_s(linia11, sizeof(linia11), "* Joci impotriva calculatorului, la dificultatea aleasa: Easy, Medium sau Hard.");
        strcpy_s(linia12, sizeof(linia12), "* Easy: muta la intamplare si scoate rar piesele blocate.");
        strcpy_s(linia13, sizeof(linia13), "* Medium: uneori greseste, scoate des.");
        strcpy_s(linia14, sizeof(linia14), "* Hard: joaca mereu cea mai buna mutare si scoate mereu piesele blocate.");
    }
    else
    {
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
        strcpy_s(linia11, sizeof(linia11), "* You play against the computer, on the difficulty you choose: Easy, Medium or Hard.");
        strcpy_s(linia12, sizeof(linia12), "* Easy: moves randomly, rarely removes blocked pieces.");
        strcpy_s(linia13, sizeof(linia13), "* Medium: sometimes blunders, often removes them.");
        strcpy_s(linia14, sizeof(linia14), "* Hard: always plays the best move and always removes blocked pieces.");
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

    Buton btnInapoi = {centruX - 100, getmaxy() - 100, centruX + 100, getmaxy() - 50, ""};
    limbaCurenta == 0 ? strcpy_s(btnInapoi.text, sizeof(btnInapoi.text), "INAPOI") : strcpy_s(btnInapoi.text, sizeof(btnInapoi.text), "BACK");
    deseneazaButon(btnInapoi, DARKGRAY, WHITE);
    clearKeyBuffer();
    int mx, my;
    while (stareCurenta == INFO)
    {
        if (kbhit())
        {
            if (getch() == ESC)
            {
                stareCurenta = MENIU_PRINCIPAL;
            }
        }
        if (ismouseclick(CLICK_STANGA))
        {
            getmouseclick(CLICK_STANGA, mx, my);
            if (esteApasat(btnInapoi, mx, my))
            {
                stareCurenta = MENIU_PRINCIPAL;
            }
        }
        delay(20);
    }
}

void afiseazaSetari()
{
    bool redeseneaza = true;
    int mx, my;

    Buton btnLimba = {centruX - 160, 260, centruX + 160, 315, ""};
    Buton btnRezolutie = {centruX - 160, 360, centruX + 160, 415, ""};
    Buton btnInapoi = {centruX - 100, getmaxy() - 100, centruX + 100, getmaxy() - 50, ""};

    clearKeyBuffer();
    while (stareCurenta == SETARI)
    {
        if (redeseneaza)
        {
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

            if (limbaCurenta == 0)
            {
                sprintf_s(btnRezolutie.text, sizeof(btnRezolutie.text), "Rezolutie %d x %d", WIDTH, HEIGHT);
            }
            else
            {
                sprintf_s(btnRezolutie.text, sizeof(btnRezolutie.text), "Resolution %d x %d", WIDTH, HEIGHT);
            }
            deseneazaButon(btnRezolutie, WHITE, BLACK);

            limbaCurenta == 0 ? strcpy_s(btnInapoi.text, sizeof(btnInapoi.text), "INAPOI") : strcpy_s(btnInapoi.text, sizeof(btnInapoi.text), "BACK");
            deseneazaButon(btnLimba, WHITE, BLACK);

            deseneazaButon(btnInapoi, DARKGRAY, WHITE);

            redeseneaza = false;
        }

        if (kbhit())
        {
            if (getch() == ESC)
            {
                stareCurenta = MENIU_PRINCIPAL;
            }
        }
        if (ismouseclick(CLICK_STANGA))
        {
            getmouseclick(CLICK_STANGA, mx, my);
            if (esteApasat(btnLimba, mx, my))
            {
                limbaCurenta = limbaCurenta == 0 ? 1 : 0;
                redeseneaza = true;
            }
            else if (esteApasat(btnRezolutie, mx, my))
            {
                switch (WIDTH)
                {
                case 1280:
                {
                    WIDTH = 1366;
                    HEIGHT = 768;
                    break;
                }
                case 1366:
                {
                    WIDTH = 1600;
                    HEIGHT = 900;
                    break;
                }
                case 1600:
                {
                    WIDTH = 1920;
                    HEIGHT = 1080;
                    break;
                }
                case 1920:
                {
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
            else if (esteApasat(btnInapoi, mx, my))
            {
                stareCurenta = MENIU_PRINCIPAL;
            }
        }
        delay(20);
    }
}

void afiseazaMeniuPrincipal()
{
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

    limbaCurenta == 0 ? strcpy_s(btnStart.text, sizeof(btnStart.text), "START JOC") : strcpy_s(btnStart.text, sizeof(btnStart.text), "PLAY GAME");
    limbaCurenta == 0 ? strcpy_s(btnSetari.text, sizeof(btnSetari.text), "SETARI") : strcpy_s(btnSetari.text, sizeof(btnSetari.text), "SETTINGS");
    limbaCurenta == 0 ? strcpy_s(btnInfo.text, sizeof(btnInfo.text), "AJUTOR") : strcpy_s(btnInfo.text, sizeof(btnInfo.text), "HELP");
    limbaCurenta == 0 ? strcpy_s(btnIesire.text, sizeof(btnIesire.text), "IESIRE") : strcpy_s(btnIesire.text, sizeof(btnIesire.text), "EXIT");

    deseneazaButon(btnStart, GREEN, WHITE);
    deseneazaButon(btnSetari, BLUE, WHITE);
    deseneazaButon(btnInfo, BROWN, WHITE);
    deseneazaButon(btnIesire, RED, WHITE);

    clearmouseclick(CLICK_STANGA);

    int mx, my;
    while (stareCurenta == MENIU_PRINCIPAL)
    {
        if (ismouseclick(CLICK_STANGA))
        {
            getmouseclick(CLICK_STANGA, mx, my);

            if (esteApasat(btnStart, mx, my))
            {
                stareCurenta = ALEGERE_MOD;
            }
            else if (esteApasat(btnSetari, mx, my))
            {
                stareCurenta = SETARI;
            }
            else if (esteApasat(btnInfo, mx, my))
            {
                stareCurenta = INFO;
            }
            else if (esteApasat(btnIesire, mx, my))
            {
                stareCurenta = IESIRE;
            }
        }
        if (kbhit())
        {
            if (getch() == ESC)
            {
                closegraph();
                exit(0);
            }
        }
        delay(20);
    }
}

void afiseazaAlegereMod()
{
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
    Buton btnLoad = {centruX - latimeBtn / 2, startY + 2 * (inaltimeBtn + spatiu), centruX + latimeBtn / 2, startY + 3 * inaltimeBtn + 2 * spatiu, ""};
    Buton btnInapoi = {centruX - 100, getmaxy() - 90, centruX + 100, getmaxy() - 40, ""};

    strcpy_s(btn1v1.text, sizeof(btn1v1.text), "1 VS 1");
    limbaCurenta == 0 ? strcpy_s(btnCalc.text, sizeof(btnCalc.text), "VS CALCULATOR") : strcpy_s(btnCalc.text, sizeof(btnCalc.text), "VS COMPUTER");
    limbaCurenta == 0 ? strcpy_s(btnLoad.text, sizeof(btnLoad.text), "RELUARE JOC") : strcpy_s(btnLoad.text, sizeof(btnLoad.text), "LOAD GAME");
    limbaCurenta == 0 ? strcpy_s(btnInapoi.text, sizeof(btnInapoi.text), "INAPOI") : strcpy_s(btnInapoi.text, sizeof(btnInapoi.text), "BACK");

    deseneazaButon(btn1v1, GREEN, WHITE);
    deseneazaButon(btnCalc, BLUE, WHITE);
    deseneazaButon(btnLoad, RED, WHITE);
    deseneazaButon(btnInapoi, DARKGRAY, WHITE);

    clearmouseclick(CLICK_STANGA);
    clearKeyBuffer();
    int mx, my;
    while (stareCurenta == ALEGERE_MOD)
    {
        if (kbhit())
        {
            if (getch() == ESC)
            {
                stareCurenta = MENIU_PRINCIPAL;
            }
        }
        if (ismouseclick(CLICK_STANGA))
        {
            getmouseclick(CLICK_STANGA, mx, my);

            if (esteApasat(btn1v1, mx, my))
            {
                modCurent = UNU_VERSUS_UNU;
                stareCurenta = JOC_ACTIV;
            }
            else if (esteApasat(btnCalc, mx, my))
            {
                stareCurenta = ALEGERE_DIFICULTATE;
            }
            else if (esteApasat(btnLoad, mx, my))
            {
                modCurent = LOAD_GAME;
                stareCurenta = JOC_ACTIV;
            }
            else if (esteApasat(btnInapoi, mx, my))
            {
                stareCurenta = MENIU_PRINCIPAL;
            }
        }
        delay(20);
    }
}

void clearKeyBuffer()
{
    while (kbhit())
        getch();
}

void deseneazaInputBox(Buton box, bool esteActiv)
{
    setfillstyle(SOLID_FILL, WHITE);
    bar(box.x1, box.y1, box.x2, box.y2);

    setcolor(esteActiv ? GREEN : DARKGRAY);
    setlinestyle(SOLID_LINE, 0, esteActiv ? 3 : 1);
    rectangle(box.x1, box.y1, box.x2, box.y2);

    setbkcolor(WHITE);
    setcolor(BLACK);
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);

    char textAfisat[30];

    if (esteActiv)
    {
        sprintf_s(textAfisat, sizeof(textAfisat), "%s|", box.text);
    }
    else
    {
        strcpy_s(textAfisat, sizeof(textAfisat), box.text);
    }

    outtextxy(box.x1 + 10, box.y1 + 10, textAfisat);
}

bool ecranJocNou(char numeJucator1[], char numeJucator2[])
{
    Buton box1 = {centruX - 150, 220, centruX + 150, 265, ""};
    Buton box2 = {centruX - 150, 320, centruX + 150, 365, ""};

    int casetaActiva = 1;
    bool redeseneazaTot = true;
    bool redeseneazaCasete = true;
    int mx, my;

    while (true)
    {
        if (redeseneazaTot)
        {
            setbkcolor(BLACK);
            cleardevice();

            setcolor(WHITE);
            settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);
            char *msgEnter = (limbaCurenta == 0) ? (char *)"Apasa ENTER pentru a incepe" : (char *)"Press ENTER to begin";
            char *numeJuc1 = limbaCurenta == 0 ? (char *)"Nume Jucator 1 (max 15 caractere):" : (char *)"Player 1 Name (max 15 characters):";
            char *numeJuc2 = limbaCurenta == 0 ? (char *)"Nume Jucator 2 (max 15 caractere):" : (char *)"Player 2 Name (max 15 characters):";
            outtextxy(centruX - 150, 190, numeJuc1);
            outtextxy(centruX - 150, 290, numeJuc2);
            outtextxy(centruX - textwidth(msgEnter) / 2, 410, msgEnter);

            deseneazaInputBox(box1, casetaActiva == 1);
            deseneazaInputBox(box2, casetaActiva == 2);

            redeseneazaTot = false;
        }

        if (redeseneazaCasete)
        {
            deseneazaInputBox(box1, casetaActiva == 1);
            deseneazaInputBox(box2, casetaActiva == 2);
            setfillstyle(SOLID_FILL, FUNDAL);
            bar(centruX - 200, 460, centruX + 200, 490);
            redeseneazaCasete = false;
        }

        if (ismouseclick(CLICK_STANGA))
        {
            getmouseclick(CLICK_STANGA, mx, my);

            if (esteApasat(box1, mx, my))
            {
                casetaActiva = 1;
            }
            else if (esteApasat(box2, mx, my))
            {
                casetaActiva = 2;
            }
            else
            {
                casetaActiva = 0;
            }
            redeseneazaCasete = true;
        }

        if (kbhit())
        {
            int tasta = getch();

            if (tasta == ESC)
            {
                return false;
            }
            else if (tasta == ENTER)
            {
                if (casetaActiva == 1)
                {
                    casetaActiva = 2;
                    redeseneazaCasete = true;
                }
                else
                {
                    const char *def1 = limbaCurenta == 0 ? "Jucator 1" : "Player 1";
                    const char *def2 = limbaCurenta == 0 ? "Jucator 2" : "Player 2";

                    strcpy_s(numeJucator1, 30, strlen(box1.text) > 0 ? box1.text : def1);
                    strcpy_s(numeJucator2, 30, strlen(box2.text) > 0 ? box2.text : def2);

                    if (_stricmp(numeJucator1, numeJucator2) == 0)
                    {
                        setbkcolor(FUNDAL);
                        setcolor(RED);
                        settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);

                        char *msgEroare = limbaCurenta == 0 ? (char *)"Jucatorii nu pot avea acelasi nume!" : (char *)"Players cannot have the same name!";
                        outtextxy(WIDTH / 2 - textwidth(msgEroare) / 2, 460, msgEroare);
                    }
                    else
                    {
                        return true;
                    }
                }
            }
            else if (tasta == 0 || tasta == 224)
            {
                tasta = getch();
                switch (tasta)
                {
                case 72:
                {
                    casetaActiva = 1;
                    redeseneazaCasete = true;
                    break;
                }
                case 80:
                {
                    casetaActiva = 2;
                    redeseneazaCasete = true;
                    break;
                }
                case 75:
                    break;
                case 77:
                    break;
                }
            }
            else
            {
                char *textCurent = (casetaActiva == 1) ? box1.text : (casetaActiva == 2 ? box2.text : nullptr);

                if (textCurent != nullptr)
                {
                    int len = strlen(textCurent);

                    if (tasta == BACKSPACE)
                    {
                        if (len > 0)
                        {
                            textCurent[len - 1] = '\0';
                            redeseneazaCasete = true;
                        }
                        else if (casetaActiva == 2)
                        {
                            casetaActiva = 1;
                            redeseneazaCasete = true;
                        }
                    }
                    else if (((tasta >= 48 && tasta <= 57) || (tasta >= 65 && tasta <= 90) || (tasta >= 97 && tasta <= 122)) && len < 15)
                    {
                        textCurent[len] = (char)tasta;
                        textCurent[len + 1] = '\0';
                        redeseneazaCasete = true;
                    }
                }
            }
        }
    }
}

Buton creeazaButon(int x1, int y1, int x2, int y2, const char *text)
{
    Buton b;
    b.x1 = x1;
    b.y1 = y1;
    b.x2 = x2;
    b.y2 = y2;
    strcpy_s(b.text, sizeof(b.text), text);
    return b;
}

int casetaDialog(const char *linia1, const char *linia2, const char *linia3, const char *text1, const char *text2, const char *text3)
{
    int latimeBox = 640;
    int inaltimeBox = 280;
    int stangaBox = centruX - latimeBox / 2;
    int susBox = centruY - inaltimeBox / 2;
    int dreaptaBox = centruX + latimeBox / 2;
    int josBox = centruY + inaltimeBox / 2;

    setfillstyle(SOLID_FILL, DARKGRAY);
    bar(stangaBox, susBox, dreaptaBox, josBox);

    setcolor(WHITE);
    setlinestyle(SOLID_LINE, 0, 3);
    rectangle(stangaBox, susBox, dreaptaBox, josBox);
    setlinestyle(SOLID_LINE, 0, 1);
    rectangle(stangaBox + 6, susBox + 6, dreaptaBox - 6, josBox - 6);

    setbkcolor(DARKGRAY);
    setcolor(WHITE);
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);
    const char *linii[3] = {linia1, linia2, linia3};
    for (int i = 0; i < 3; i++)
    {
        if (linii[i] != NULL && linii[i][0] != '\0')
        {
            outtextxy(centruX - textwidth((char *)linii[i]) / 2, susBox + 40 + i * 35, (char *)linii[i]);
        }
    }

    const char *texte[3] = {text1, text2, text3};
    int culoriButoane[3] = {GREEN, RED, BLUE};
    int nrButoane = 0;
    while (nrButoane < 3 && texte[nrButoane] != NULL)
    {
        nrButoane++;
    }

    int btnLatime = 170;
    int btnInaltime = 45;
    int spatiu = 20;
    int latimeTotala = nrButoane * btnLatime + (nrButoane - 1) * spatiu;
    int xStart = centruX - latimeTotala / 2;
    int y1 = josBox - 75;

    Buton butoane[3];
    for (int i = 0; i < nrButoane; i++)
    {
        int x1 = xStart + i * (btnLatime + spatiu);
        butoane[i] = creeazaButon(x1, y1, x1 + btnLatime, y1 + btnInaltime, texte[i]);
        deseneazaButon(butoane[i], culoriButoane[i], WHITE);
    }

    clearmouseclick(CLICK_STANGA);
    clearKeyBuffer();
    while (true)
    {
        if (kbhit())
        {
            if (getch() == ESC)
            {
                return -1;
            }
        }
        if (ismouseclick(CLICK_STANGA))
        {
            int x, y;
            getmouseclick(CLICK_STANGA, x, y);
            for (int i = 0; i < nrButoane; i++)
            {
                if (esteApasat(butoane[i], x, y))
                {
                    return i;
                }
            }
        }
        delay(20);
    }
}

bool casetaConfirmare(const char *linia1, const char *linia2, const char *linia3)
{
    return casetaDialog(linia1, linia2, linia3, limbaCurenta == 0 ? "DA" : "YES", limbaCurenta == 0 ? "NU" : "NO", NULL) == 0;
}

void casetaMesaj(const char *linia1, const char *linia2)
{
    casetaDialog(linia1, linia2, "", "OK", NULL, NULL);
}

void caleSlot(int slot, char *cale, size_t dim)
{
    sprintf_s(cale, dim, "razboi8_save%d.txt", slot + 1);
}

void dataCurenta(char *buf, size_t dim)
{
    time_t acum = time(NULL);
    tm t;
    localtime_s(&t, &acum);
    strftime(buf, dim, "%d.%m.%Y %H:%M", &t);
}

void taieCapat(std::string &s)
{
    while (!s.empty() && (s[s.size() - 1] == '\r' || s[s.size() - 1] == '\n'))
    {
        s.erase(s.size() - 1);
    }
}

bool citesteSalvare(int slot, DateSalvare &d)
{
    d.exista = false;
    d.valid = false;
    d.mod = 0;
    d.dificultate = 0;
    d.jucatorLaMutare = 1;
    d.contorMiscari = 0;
    d.mutariFaraCaptura = 0;
    d.scor1 = 0;
    d.scor2 = 0;
    d.nume1[0] = '\0';
    d.nume2[0] = '\0';
    d.data[0] = '\0';
    d.piese1.clear();
    d.piese2.clear();

    char cale[64];
    caleSlot(slot, cale, sizeof(cale));
    std::ifstream fin(cale);
    if (!fin.is_open())
    {
        return false;
    }
    d.exista = true;

    std::string semnatura, nume1, nume2, data;
    std::getline(fin, semnatura);
    std::getline(fin, nume1);
    std::getline(fin, nume2);
    std::getline(fin, data);
    taieCapat(semnatura);
    taieCapat(nume1);
    taieCapat(nume2);
    taieCapat(data);

    bool v2 = (semnatura == SEMNATURA_SAVE);
    if (!v2 && semnatura != SEMNATURA_SAVE_V1)
        return false;
    if (nume1.empty() || nume1.size() >= sizeof(d.nume1))
        return false;
    if (nume2.empty() || nume2.size() >= sizeof(d.nume2))
        return false;
    if (data.size() >= sizeof(d.data))
        return false;

    int nr1 = 0, nr2 = 0;
    fin >> d.mod;
    if (v2)
    {
        fin >> d.dificultate;
    }
    fin >> d.jucatorLaMutare >> d.contorMiscari >> d.mutariFaraCaptura >> d.scor1 >> d.scor2 >> nr1;
    if (fin.fail() || nr1 < 0 || nr1 > DIMENSIUNE_TABLA)
        return false;
    for (int i = 0; i < nr1; i++)
    {
        Pozitie p;
        fin >> p.linie >> p.coloana;
        d.piese1.push_back(p);
    }

    fin >> nr2;
    if (fin.fail() || nr2 < 0 || nr2 > DIMENSIUNE_TABLA)
        return false;
    for (int i = 0; i < nr2; i++)
    {
        Pozitie p;
        fin >> p.linie >> p.coloana;
        d.piese2.push_back(p);
    }
    if (fin.fail())
        return false;

    if (d.mod != UNU_VERSUS_UNU && d.mod != VERSUS_CALCULATOR)
        return false;
    if (d.dificultate < DIF_EASY || d.dificultate > DIF_HARD)
        return false;
    if (d.jucatorLaMutare != 1 && d.jucatorLaMutare != 2)
        return false;
    if (d.contorMiscari < 0 || d.mutariFaraCaptura < 0)
        return false;

    bool ocupat[DIMENSIUNE_TABLA + 1][DIMENSIUNE_TABLA + 1];
    memset(ocupat, 0, sizeof(ocupat));
    for (int jucator = 1; jucator <= 2; jucator++)
    {
        const std::vector<Pozitie> &piese = (jucator == 1) ? d.piese1 : d.piese2;
        for (size_t i = 0; i < piese.size(); i++)
        {
            int l = piese[i].linie;
            int c = piese[i].coloana;
            if (l < 1 || l > DIMENSIUNE_TABLA || c < 1 || c > DIMENSIUNE_TABLA)
                return false;
            if (ocupat[l][c])
                return false;
            ocupat[l][c] = true;
        }
    }

    strcpy_s(d.nume1, sizeof(d.nume1), nume1.c_str());
    strcpy_s(d.nume2, sizeof(d.nume2), nume2.c_str());
    strcpy_s(d.data, sizeof(d.data), data.c_str());
    d.valid = true;
    return true;
}

bool scrieSalvare(int slot, int jucatorLaMutare)
{
    char cale[64];
    caleSlot(slot, cale, sizeof(cale));
    std::ofstream fout(cale);
    if (!fout.is_open())
    {
        return false;
    }

    char data[20];
    dataCurenta(data, sizeof(data));
    int scor1 = DIMENSIUNE_TABLA - (int)alDoileaJucator.size();
    int scor2 = DIMENSIUNE_TABLA - (int)primulJucator.size();

    fout << SEMNATURA_SAVE << "\n";
    fout << numePlayer1 << "\n";
    fout << numePlayer2 << "\n";
    fout << data << "\n";
    fout << (int)modCurent << "\n";
    fout << dificultateCurenta << "\n";
    fout << jucatorLaMutare << "\n";
    fout << contorMiscariFacute << " " << mutariFaraCaptura << "\n";
    fout << scor1 << " " << scor2 << "\n";

    fout << primulJucator.size() << "\n";
    for (size_t i = 0; i < primulJucator.size(); i++)
    {
        fout << primulJucator[i].linie << " " << primulJucator[i].coloana << "\n";
    }
    fout << alDoileaJucator.size() << "\n";
    for (size_t i = 0; i < alDoileaJucator.size(); i++)
    {
        fout << alDoileaJucator[i].linie << " " << alDoileaJucator[i].coloana << "\n";
    }

    fout.close();
    return !fout.fail();
}

bool stergeSalvare(int slot)
{
    char cale[64];
    caleSlot(slot, cale, sizeof(cale));
    return remove(cale) == 0;
}

bool incarcaJoc(int slot)
{
    DateSalvare d;
    if (!citesteSalvare(slot, d) || !d.valid)
    {
        return false;
    }

    strcpy_s(numePlayer1, sizeof(numePlayer1), d.nume1);
    strcpy_s(numePlayer2, sizeof(numePlayer2), d.nume2);
    modCurent = (ModJoc)d.mod;
    dificultateCurenta = d.dificultate;
    serieMutariBune = 0;
    jucatorIncarcat = d.jucatorLaMutare;
    contorMiscariFacute = d.contorMiscari;
    mutariFaraCaptura = d.mutariFaraCaptura;
    scorPlayer1 = d.scor1;
    scorPlayer2 = d.scor2;

    primulJucator = d.piese1;
    alDoileaJucator = d.piese2;

    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            TablaDeJoc[i][j] = 0;
        }
    }
    return true;
}

void deseneazaRandSlot(int slot, const DateSalvare &d, Buton infoBox, Buton btnActiune, Buton btnSterge, bool modSalvare)
{
    setfillstyle(SOLID_FILL, FUNDAL);
    bar(infoBox.x1, infoBox.y1, infoBox.x2, infoBox.y2);
    setcolor(WHITE);
    setlinestyle(SOLID_LINE, 0, 2);
    rectangle(infoBox.x1, infoBox.y1, infoBox.x2, infoBox.y2);

    char linie1[100], linie2[100];
    linie2[0] = '\0';
    if (!d.exista)
    {
        sprintf_s(linie1, sizeof(linie1), "%d. %s", slot + 1, limbaCurenta == 0 ? "[liber]" : "[empty]");
    }
    else if (!d.valid)
    {
        sprintf_s(linie1, sizeof(linie1), "%d. %s", slot + 1, limbaCurenta == 0 ? "[salvare corupta]" : "[corrupted save]");
    }
    else
    {
        sprintf_s(linie1, sizeof(linie1), "%d. %s vs %s", slot + 1, d.nume1, d.nume2);
        if (limbaCurenta == 0)
        {
            sprintf_s(linie2, sizeof(linie2), "Scor %d - %d  |  %s", d.scor1, d.scor2, d.data);
        }
        else
        {
            sprintf_s(linie2, sizeof(linie2), "Score %d - %d  |  %s", d.scor1, d.scor2, d.data);
        }
    }

    setbkcolor(FUNDAL);
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);
    setcolor((d.exista && d.valid) ? WHITE : LIGHTGRAY);
    outtextxy(infoBox.x1 + 12, infoBox.y1 + 6, linie1);
    if (linie2[0] != '\0')
    {
        int yLinia2 = infoBox.y1 + 6 + textheight(linie1) + 4;
        settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 1);
        setcolor(LIGHTGRAY);
        outtextxy(infoBox.x1 + 12, yLinia2, linie2);
    }

    bool poateActiona = modSalvare ? true : (d.exista && d.valid);
    int culoareActiune = poateActiona ? (modSalvare ? GREEN : BLUE) : DARKGRAY;
    int culoareTextActiune = poateActiona ? WHITE : LIGHTGRAY;
    deseneazaButon(btnActiune, culoareActiune, culoareTextActiune);

    int culoareSterge = d.exista ? RED : DARKGRAY;
    int culoareTextSterge = d.exista ? WHITE : LIGHTGRAY;
    deseneazaButon(btnSterge, culoareSterge, culoareTextSterge);
}

int ecranSloturi(bool modSalvare)
{
    DateSalvare date[NR_SLOTURI];
    Buton infoBox[NR_SLOTURI], btnActiune[NR_SLOTURI], btnSterge[NR_SLOTURI];

    int latimeInfo = 480, latimeActiune = 150, latimeSterge = 130, spatiu = 10;
    int latimeTotala = latimeInfo + latimeActiune + latimeSterge + 2 * spatiu;
    int xInfo = centruX - latimeTotala / 2;
    int xActiune = xInfo + latimeInfo + spatiu;
    int xSterge = xActiune + latimeActiune + spatiu;
    int inaltimeRand = 64, pasRand = 78, yStart = 120;

    const char *textActiune;
    if (modSalvare)
    {
        textActiune = limbaCurenta == 0 ? "Salveaza" : "Save";
    }
    else
    {
        textActiune = limbaCurenta == 0 ? "Incarca" : "Load";
    }
    const char *textSterge = limbaCurenta == 0 ? "Sterge" : "Delete";

    for (int i = 0; i < NR_SLOTURI; i++)
    {
        int y = yStart + i * pasRand;
        infoBox[i] = creeazaButon(xInfo, y, xInfo + latimeInfo, y + inaltimeRand, "");
        btnActiune[i] = creeazaButon(xActiune, y, xActiune + latimeActiune, y + inaltimeRand, textActiune);
        btnSterge[i] = creeazaButon(xSterge, y, xSterge + latimeSterge, y + inaltimeRand, textSterge);
        citesteSalvare(i, date[i]);
    }
    Buton btnInapoi = creeazaButon(centruX - 100, maxY - 90, centruX + 100, maxY - 40, limbaCurenta == 0 ? "INAPOI" : "BACK");

    bool redeseneaza = true;
    int mx, my;
    clearmouseclick(CLICK_STANGA);
    clearKeyBuffer();

    while (true)
    {
        if (redeseneaza)
        {
            setbkcolor(FUNDAL);
            cleardevice();

            setcolor(WHITE);
            settextstyle(BOLD_FONT, HORIZ_DIR, 3);
            const char *titlu;
            if (modSalvare)
            {
                titlu = limbaCurenta == 0 ? "SALVEAZA JOCUL" : "SAVE GAME";
            }
            else
            {
                titlu = limbaCurenta == 0 ? "INCARCA JOCUL" : "LOAD GAME";
            }
            outtextxy(centruX - textwidth((char *)titlu) / 2, 50, (char *)titlu);

            for (int i = 0; i < NR_SLOTURI; i++)
            {
                deseneazaRandSlot(i, date[i], infoBox[i], btnActiune[i], btnSterge[i], modSalvare);
            }
            deseneazaButon(btnInapoi, DARKGRAY, WHITE);
            redeseneaza = false;
        }

        if (kbhit())
        {
            if (getch() == ESC)
            {
                return -1;
            }
        }

        if (ismouseclick(CLICK_STANGA))
        {
            getmouseclick(CLICK_STANGA, mx, my);

            if (esteApasat(btnInapoi, mx, my))
            {
                return -1;
            }

            for (int i = 0; i < NR_SLOTURI; i++)
            {
                if (esteApasat(btnActiune[i], mx, my))
                {
                    if (modSalvare)
                    {
                        if (!date[i].exista)
                        {
                            return i;
                        }
                        bool continua;
                        if (limbaCurenta == 0)
                        {
                            continua = casetaConfirmare("Daca vreti sa salvati jocul pe slotul dat,",
                                                        "salvarea anterioara va fi stersa.",
                                                        "Doriti sa continuati?");
                        }
                        else
                        {
                            continua = casetaConfirmare("If you save the game to this slot,",
                                                        "the previous save will be deleted.",
                                                        "Do you want to continue?");
                        }
                        if (continua)
                        {
                            return i;
                        }
                        redeseneaza = true;
                    }
                    else if (date[i].exista && date[i].valid)
                    {
                        return i;
                    }
                    break;
                }
                else if (esteApasat(btnSterge[i], mx, my))
                {
                    if (date[i].exista)
                    {
                        bool sterge;
                        if (limbaCurenta == 0)
                        {
                            sterge = casetaConfirmare("Sigur doriti sa stergeti", "salvarea de pe acest slot?", "");
                        }
                        else
                        {
                            sterge = casetaConfirmare("Are you sure you want to delete", "the save in this slot?", "");
                        }
                        if (sterge)
                        {
                            stergeSalvare(i);
                            citesteSalvare(i, date[i]);
                        }
                        redeseneaza = true;
                    }
                    break;
                }
            }
        }
        delay(20);
    }
}

int afiseazaLoadGame()
{
    return ecranSloturi(false);
}

bool salveazaPartida(int jucatorCurent)
{
    int slot = ecranSloturi(true);
    if (slot < 0)
    {
        return false;
    }

    if (!scrieSalvare(slot, jucatorCurent))
    {
        casetaMesaj(limbaCurenta == 0 ? "Eroare!" : "Error!",
                    limbaCurenta == 0 ? "Jocul nu a putut fi salvat." : "The game could not be saved.");
        return false;
    }

    char mesaj[80];
    if (limbaCurenta == 0)
    {
        sprintf_s(mesaj, sizeof(mesaj), "Jocul a fost salvat in slotul %d.", slot + 1);
    }
    else
    {
        sprintf_s(mesaj, sizeof(mesaj), "The game was saved to slot %d.", slot + 1);
    }
    casetaMesaj(mesaj, limbaCurenta == 0 ? "Revenire la meniu." : "Returning to the menu.");
    return true;
}

bool iesireDinPartida(int jucatorCurent, bool dinButonSave)
{
    int alegere = 0;
    if (!dinButonSave)
    {
        alegere = casetaDialog(
            limbaCurenta == 0 ? "Iesire din partida" : "Leave the game",
            limbaCurenta == 0 ? "Doriti sa salvati jocul inainte de a iesi?" : "Do you want to save the game before leaving?",
            "",
            limbaCurenta == 0 ? "Salveaza" : "Save",
            limbaCurenta == 0 ? "Iesire" : "Quit",
            limbaCurenta == 0 ? "Continua" : "Resume");
    }

    if (alegere == 0)
    {
        return salveazaPartida(jucatorCurent);
    }
    return alegere == 1;
}

void deseneazaEcranJoc(Buton btnSave)
{
    cleardevice();
    drawBoard();
    deseneazaButon(btnSave, GREEN, WHITE);
    updateTablaDeJoc();
    afiseazaScor();
}

void afiseazaAlegereDificultate()
{
    setbkcolor(BLACK);
    cleardevice();

    setcolor(WHITE);
    settextstyle(BOLD_FONT, HORIZ_DIR, 3);
    char titlu[50];
    limbaCurenta == 0 ? strcpy_s(titlu, sizeof(titlu), "ALEGE DIFICULTATEA") : strcpy_s(titlu, sizeof(titlu), "CHOOSE DIFFICULTY");
    outtextxy(centruX - textwidth(titlu) / 2, 80, titlu);

    int latimeBtn = 280;
    int inaltimeBtn = 55;
    int startY = 190;
    int spatiu = 25;

    Buton btnEasy = creeazaButon(centruX - latimeBtn / 2, startY, centruX + latimeBtn / 2, startY + inaltimeBtn, "EASY");
    Buton btnMedium = creeazaButon(centruX - latimeBtn / 2, startY + (inaltimeBtn + spatiu), centruX + latimeBtn / 2, startY + 2 * inaltimeBtn + spatiu, "MEDIUM");
    Buton btnHard = creeazaButon(centruX - latimeBtn / 2, startY + 2 * (inaltimeBtn + spatiu), centruX + latimeBtn / 2, startY + 3 * inaltimeBtn + 2 * spatiu, "HARD");
    Buton btnInapoi = creeazaButon(centruX - 100, getmaxy() - 90, centruX + 100, getmaxy() - 40, limbaCurenta == 0 ? "INAPOI" : "BACK");

    deseneazaButon(btnEasy, GREEN, WHITE);
    deseneazaButon(btnMedium, BLUE, WHITE);
    deseneazaButon(btnHard, RED, WHITE);
    deseneazaButon(btnInapoi, DARKGRAY, WHITE);

    clearmouseclick(CLICK_STANGA);
    clearKeyBuffer();
    int mx, my;
    while (stareCurenta == ALEGERE_DIFICULTATE)
    {
        if (kbhit())
        {
            if (getch() == ESC)
            {
                stareCurenta = ALEGERE_MOD;
            }
        }
        if (ismouseclick(CLICK_STANGA))
        {
            getmouseclick(CLICK_STANGA, mx, my);

            if (esteApasat(btnEasy, mx, my))
            {
                dificultateCurenta = DIF_EASY;
                modCurent = VERSUS_CALCULATOR;
                stareCurenta = JOC_ACTIV;
            }
            else if (esteApasat(btnMedium, mx, my))
            {
                dificultateCurenta = DIF_MEDIUM;
                modCurent = VERSUS_CALCULATOR;
                stareCurenta = JOC_ACTIV;
            }
            else if (esteApasat(btnHard, mx, my))
            {
                dificultateCurenta = DIF_HARD;
                modCurent = VERSUS_CALCULATOR;
                stareCurenta = JOC_ACTIV;
            }
            else if (esteApasat(btnInapoi, mx, my))
            {
                stareCurenta = ALEGERE_MOD;
            }
        }
        delay(20);
    }
}

bool ecranJocNouVsCalculator(char numeJucator1[], char numeJucator2[])
{
    Buton box1 = {centruX - 150, 250, centruX + 150, 295, ""};
    const char *numeDificultate[3] = {"Easy", "Medium", "Hard"};
    char numeCalc[30];
    sprintf_s(numeCalc, sizeof(numeCalc), "%s (%s)", limbaCurenta == 0 ? "Calculator" : "Computer", numeDificultate[dificultateCurenta]);

    bool redeseneazaTot = true;
    bool redeseneazaCasete = true;

    clearmouseclick(CLICK_STANGA);
    while (true)
    {
        if (redeseneazaTot)
        {
            setbkcolor(BLACK);
            cleardevice();

            setcolor(WHITE);
            settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);
            char *numeJuc = limbaCurenta == 0 ? (char *)"Numele tau (max 15 caractere):" : (char *)"Your name (max 15 characters):";
            char *msgEnter = limbaCurenta == 0 ? (char *)"Apasa ENTER pentru a incepe" : (char *)"Press ENTER to begin";
            char linieAdversar[60];
            sprintf_s(linieAdversar, sizeof(linieAdversar), limbaCurenta == 0 ? "Adversar: %s" : "Opponent: %s", numeCalc);

            outtextxy(centruX - 150, 220, numeJuc);
            outtextxy(centruX - textwidth(linieAdversar) / 2, 340, linieAdversar);
            outtextxy(centruX - textwidth(msgEnter) / 2, 390, msgEnter);
            redeseneazaTot = false;
        }

        if (redeseneazaCasete)
        {
            deseneazaInputBox(box1, true);
            redeseneazaCasete = false;
        }

        if (ismouseclick(CLICK_STANGA))
        {
            clearmouseclick(CLICK_STANGA);
        }

        if (kbhit())
        {
            int tasta = getch();

            if (tasta == ESC)
            {
                return false;
            }
            else if (tasta == ENTER)
            {
                const char *def1 = limbaCurenta == 0 ? "Jucator 1" : "Player 1";
                strcpy_s(numeJucator1, 30, strlen(box1.text) > 0 ? box1.text : def1);
                strcpy_s(numeJucator2, 30, numeCalc);
                return true;
            }
            else if (tasta == 0 || tasta == 224)
            {
                getch();
            }
            else
            {
                int len = strlen(box1.text);
                if (tasta == BACKSPACE)
                {
                    if (len > 0)
                    {
                        box1.text[len - 1] = '\0';
                        redeseneazaCasete = true;
                    }
                }
                else if (((tasta >= 48 && tasta <= 57) || (tasta >= 65 && tasta <= 90) || (tasta >= 97 && tasta <= 122)) && len < 15)
                {
                    box1.text[len] = (char)tasta;
                    box1.text[len + 1] = '\0';
                    redeseneazaCasete = true;
                }
            }
        }
        delay(10);
    }
}

struct StareAI
{
    char t[10][10];
    int nr[3];
    unsigned char pl[3][8], pc[3][8];
    int faraCaptura;
    int mutari;
};

struct MutareAI
{
    int idx;
    int l1, c1, l2, c2;
};

const int DIR_L[4] = {-1, -1, 1, 1};
const int DIR_C[4] = {-1, 1, -1, 1};

long noduriCautate = 0;
clock_t momentLimita = 0;
bool limitaTimpActiva = false;
bool timpExpirat = false;

StareAI construiesteStareAI()
{
    StareAI s;
    memset(&s, 0, sizeof(s));
    for (int i = 0; i < 10; i++)
    {
        s.t[0][i] = 3;
        s.t[9][i] = 3;
        s.t[i][0] = 3;
        s.t[i][9] = 3;
    }
    s.nr[1] = (int)primulJucator.size();
    if (s.nr[1] > 8)
        s.nr[1] = 8;
    for (int i = 0; i < s.nr[1]; i++)
    {
        s.pl[1][i] = (unsigned char)primulJucator[i].linie;
        s.pc[1][i] = (unsigned char)primulJucator[i].coloana;
        s.t[primulJucator[i].linie][primulJucator[i].coloana] = 1;
    }
    s.nr[2] = (int)alDoileaJucator.size();
    if (s.nr[2] > 8)
        s.nr[2] = 8;
    for (int i = 0; i < s.nr[2]; i++)
    {
        s.pl[2][i] = (unsigned char)alDoileaJucator[i].linie;
        s.pc[2][i] = (unsigned char)alDoileaJucator[i].coloana;
        s.t[alDoileaJucator[i].linie][alDoileaJucator[i].coloana] = 2;
    }
    s.faraCaptura = mutariFaraCaptura;
    s.mutari = contorMiscariFacute > 4 ? 4 : contorMiscariFacute;
    return s;
}

inline int mobilitateAI(const StareAI &s, int l, int c)
{
    int m = 0;
    for (int d = 0; d < 4; d++)
    {
        if (s.t[l + DIR_L[d]][c + DIR_C[d]] == 0)
        {
            m++;
        }
    }
    return m;
}

int genereazaMutariAI(const StareAI &s, int p, MutareAI *out)
{
    int n = 0;
    for (int i = 0; i < s.nr[p]; i++)
    {
        int l = s.pl[p][i];
        int c = s.pc[p][i];
        for (int d = 0; d < 4; d++)
        {
            int nl = l + DIR_L[d];
            int nc = c + DIR_C[d];
            if (s.t[nl][nc] == 0)
            {
                out[n].idx = i;
                out[n].l1 = l;
                out[n].c1 = c;
                out[n].l2 = nl;
                out[n].c2 = nc;
                n++;
            }
        }
    }
    return n;
}

bool areMutariAI(const StareAI &s, int p)
{
    for (int i = 0; i < s.nr[p]; i++)
    {
        if (mobilitateAI(s, s.pl[p][i], s.pc[p][i]) > 0)
        {
            return true;
        }
    }
    return false;
}

void aplicaMutareAI(StareAI &s, int p, const MutareAI &m)
{
    s.t[m.l1][m.c1] = 0;
    s.t[m.l2][m.c2] = (char)p;
    s.pl[p][m.idx] = (unsigned char)m.l2;
    s.pc[p][m.idx] = (unsigned char)m.c2;
    s.faraCaptura++;
    if (s.mutari < 4)
    {
        s.mutari++;
    }
}

int indexPiesaDeScosAI(const StareAI &s, int p)
{
    int adv = (p == 1) ? 2 : 1;
    int alesIdx = -1;
    int alesPenalizare = 100;
    for (int i = 0; i < s.nr[adv]; i++)
    {
        int l = s.pl[adv][i];
        int c = s.pc[adv][i];
        if (mobilitateAI(s, l, c) != 0)
        {
            continue;
        }
        int penalizare = 0;
        for (int d = 0; d < 4; d++)
        {
            int nl = l + DIR_L[d];
            int nc = c + DIR_C[d];
            if (s.t[nl][nc] == adv && mobilitateAI(s, nl, nc) == 0)
            {
                penalizare++;
            }
        }
        if (penalizare < alesPenalizare)
        {
            alesPenalizare = penalizare;
            alesIdx = i;
        }
    }
    return alesIdx;
}

int scoateBlocateAI(StareAI &s, int p)
{
    if (s.mutari < 4)
    {
        return 0;
    }
    int adv = (p == 1) ? 2 : 1;
    int total = 0;
    while (true)
    {
        int idx = indexPiesaDeScosAI(s, p);
        if (idx < 0)
        {
            break;
        }
        s.t[s.pl[adv][idx]][s.pc[adv][idx]] = 0;
        s.nr[adv]--;
        s.pl[adv][idx] = s.pl[adv][s.nr[adv]];
        s.pc[adv][idx] = s.pc[adv][s.nr[adv]];
        total++;
    }
    if (total > 0)
    {
        s.faraCaptura = 0;
    }
    return total;
}

bool terminalAI(const StareAI &s, int p)
{
    if (s.nr[1] == 0 || s.nr[2] == 0)
    {
        return true;
    }
    if (s.faraCaptura >= LIMITA_MUTARI_FARA_CAPTURA)
    {
        return true;
    }
    return !areMutariAI(s, p);
}

int puncteAI(const StareAI &s, int p)
{
    int total = 0;
    for (int i = 0; i < s.nr[p]; i++)
    {
        int l = s.pl[p][i];
        int c = s.pc[p][i];
        int m = mobilitateAI(s, l, c);
        total += 1000 + m * 12;
        if (m == 0)
        {
            total -= 300;
        }
        else if (m == 1)
        {
            total -= 60;
        }
        if (l == 1 || l == 8 || c == 1 || c == 8)
        {
            total -= 15;
        }
    }
    return total;
}

int evalAI(const StareAI &s, int p)
{
    int adv = (p == 1) ? 2 : 1;
    return puncteAI(s, p) - puncteAI(s, adv);
}

int cautaAI(const StareAI &init, int p, int adancime, int alfa, int beta)
{
    if (timpExpirat)
    {
        return 0;
    }
    if (limitaTimpActiva)
    {
        noduriCautate++;
        if ((noduriCautate & 1023) == 0 && clock() > momentLimita)
        {
            timpExpirat = true;
            return 0;
        }
    }

    int adv = (p == 1) ? 2 : 1;
    if (terminalAI(init, p))
    {
        int dif = init.nr[p] - init.nr[adv];
        if (dif > 0)
            return SCOR_VICTORIE + adancime;
        if (dif < 0)
            return -(SCOR_VICTORIE + adancime);
        return 0;
    }

    StareAI s = init;
    int capturi = scoateBlocateAI(s, p);
    if (s.nr[adv] == 0)
    {
        return SCOR_VICTORIE + adancime;
    }
    int bonus = capturi * BONUS_CAPTURA_RAPIDA * (adancime + 1);
    if (adancime <= 0)
    {
        return evalAI(s, p) + bonus;
    }

    MutareAI mv[32];
    int n = genereazaMutariAI(s, p, mv);
    if (n == 0)
    {
        return evalAI(s, p) + bonus;
    }

    StareAI copii[32];
    int ord[32];
    int sc[32];
    for (int i = 0; i < n; i++)
    {
        copii[i] = s;
        aplicaMutareAI(copii[i], p, mv[i]);
        ord[i] = i;
        sc[i] = (adancime >= 3) ? evalAI(copii[i], p) : 0;
    }
    if (adancime >= 3)
    {
        for (int i = 1; i < n; i++)
        {
            int x = ord[i];
            int j = i - 1;
            while (j >= 0 && sc[ord[j]] < sc[x])
            {
                ord[j + 1] = ord[j];
                j--;
            }
            ord[j + 1] = x;
        }
    }

    int a = alfa - bonus;
    int b = beta - bonus;
    int best = -INF_AI;
    for (int k = 0; k < n; k++)
    {
        int i = ord[k];
        int v = -cautaAI(copii[i], adv, adancime - 1, -b, -a);
        if (timpExpirat)
        {
            return 0;
        }
        if (v > best)
            best = v;
        if (best > a)
            a = best;
        if (a >= b)
            break;
    }
    return best + bonus;
}

MutareAI alegeMutareHard(const StareAI &radacina, int p, const MutareAI *mv, int n)
{
    int adv = (p == 1) ? 2 : 1;
    StareAI copii[32];
    int ord[32];
    for (int i = 0; i < n; i++)
    {
        copii[i] = radacina;
        aplicaMutareAI(copii[i], p, mv[i]);
        ord[i] = i;
    }

    MutareAI aleasa = mv[rand() % n];
    noduriCautate = 0;
    timpExpirat = false;
    limitaTimpActiva = true;
    momentLimita = clock() + (clock_t)((long)timpGandireHardMs * CLOCKS_PER_SEC / 1000);
    ultimaAdancimeHard = 0;

    for (int adancime = 1; adancime <= ADANCIME_MAXIMA_HARD; adancime++)
    {
        int best = -INF_AI;
        int egale[32];
        int nrEgale = 0;
        int sc[32];
        bool complet = true;

        for (int k = 0; k < n; k++)
        {
            int i = ord[k];
            int alfa = (best == -INF_AI) ? -INF_AI : best - 1;
            int v = -cautaAI(copii[i], adv, adancime - 1, -INF_AI, -alfa);
            if (timpExpirat)
            {
                complet = false;
                break;
            }
            sc[i] = v;
            if (v > best)
            {
                best = v;
                nrEgale = 0;
                egale[nrEgale++] = i;
            }
            else if (v == best)
            {
                egale[nrEgale++] = i;
            }
        }
        if (!complet)
        {
            break;
        }

        aleasa = mv[egale[rand() % nrEgale]];
        ultimaAdancimeHard = adancime;

        for (int i = 1; i < n; i++)
        {
            int x = ord[i];
            int j = i - 1;
            while (j >= 0 && sc[ord[j]] < sc[x])
            {
                ord[j + 1] = ord[j];
                j--;
            }
            ord[j + 1] = x;
        }
        if (best > SCOR_VICTORIE / 2)
        {
            break;
        }
    }
    limitaTimpActiva = false;
    return aleasa;
}

MutareAI alegeMutareMediu(const StareAI &radacina, int p, const MutareAI *mv, int n)
{
    int adv = (p == 1) ? 2 : 1;
    int sc[32];
    int best = -INF_AI;

    limitaTimpActiva = false;
    timpExpirat = false;
    for (int i = 0; i < n; i++)
    {
        StareAI copie = radacina;
        aplicaMutareAI(copie, p, mv[i]);
        sc[i] = -cautaAI(copie, adv, ADANCIME_MEDIU - 1, -INF_AI, INF_AI);
        if (sc[i] > best)
        {
            best = sc[i];
        }
    }

    int bune[32], slabe[32];
    int nrBune = 0, nrSlabe = 0;
    for (int i = 0; i < n; i++)
    {
        if (sc[i] == best)
        {
            bune[nrBune++] = i;
        }
        else
        {
            slabe[nrSlabe++] = i;
        }
    }

    bool vreaGreseala = (serieMutariBune >= SERIE_MAXIMA_MEDIU) || (rand() % 100 < SANSA_GRESEALA_MEDIU);
    if (vreaGreseala && nrSlabe > 0)
    {
        serieMutariBune = 0;
        return mv[slabe[rand() % nrSlabe]];
    }
    serieMutariBune++;
    return mv[bune[rand() % nrBune]];
}

bool alegeMutareCalculator(int jucator, MutareAI &rezultat)
{
    StareAI s = construiesteStareAI();
    MutareAI mv[32];
    int n = genereazaMutariAI(s, jucator, mv);
    if (n == 0)
    {
        return false;
    }

    if (dificultateCurenta == DIF_EASY)
    {
        rezultat = mv[rand() % n];
    }
    else if (dificultateCurenta == DIF_MEDIUM)
    {
        rezultat = alegeMutareMediu(s, jucator, mv, n);
    }
    else
    {
        rezultat = alegeMutareHard(s, jucator, mv, n);
    }
    return true;
}

int sansaCapturaCalculator()
{
    if (dificultateCurenta == DIF_EASY)
        return SANSA_CAPTURA_EASY;
    if (dificultateCurenta == DIF_MEDIUM)
        return SANSA_CAPTURA_MEDIU;
    return 100;
}

bool turaCalculator(int jucator)
{
    if (contorMiscariFacute >= 4)
    {
        int sansa = sansaCapturaCalculator();
        while (true)
        {
            StareAI s = construiesteStareAI();
            int idx = indexPiesaDeScosAI(s, jucator);
            if (idx < 0)
            {
                break;
            }
            if (rand() % 100 >= sansa)
            {
                break;
            }
            int adv = (jucator == 1) ? 2 : 1;
            int linie = s.pl[adv][idx];
            int coloana = s.pc[adv][idx];
            delay(400);
            stergePiesa(linie, coloana, jucator);
            afiseazaScor();
            mutariFaraCaptura = 0;
        }
    }

    MutareAI m;
    if (!alegeMutareCalculator(jucator, m))
    {
        return false;
    }
    deseneazaPiesaSelectata(m.l1, m.c1, jucator);
    delay(450);
    mutariFaraCaptura++;
    modificaVectorulPlayer(m.l1, m.c1, m.l2, m.c2, jucator);
    return true;
}

void joacaPartida(bool dinSalvare)
{
    bool vsCalculator = (modCurent == VERSUS_CALCULATOR);

    int latimeBtn = 240;
    Buton btnSave = {centruX - latimeBtn / 2, maxY - 100, centruX + latimeBtn / 2, maxY - 50, ""};
    limbaCurenta == 0 ? strcpy_s(btnSave.text, sizeof(btnSave.text), "Salveaza Joc") : strcpy_s(btnSave.text, sizeof(btnSave.text), "Save Game");

    bool joacaDinNou;
    bool reiaDinSalvare = dinSalvare;

    clearKeyBuffer();
    if (dinSalvare)
    {
        joacaDinNou = true;
    }
    else if (vsCalculator)
    {
        joacaDinNou = ecranJocNouVsCalculator(numePlayer1, numePlayer2);
    }
    else
    {
        joacaDinNou = ecranJocNou(numePlayer1, numePlayer2);
    }
    clearmouseclick(CLICK_STANGA);

    while (joacaDinNou)
    {
        bool parasesteJoc = false;
        int jucatorCurent = 1;

        if (reiaDinSalvare)
        {
            jucatorCurent = jucatorIncarcat;
            reiaDinSalvare = false;
        }
        else
        {
            resetareJoc();
        }

        deseneazaEcranJoc(btnSave);
        bool gameOver = jocTerminat(jucatorCurent);
        while (!gameOver)
        {
            afiseazaCineUrmeaza(jucatorCurent);

            int rezultatMutare = 1;
            if (vsCalculator && jucatorCurent == 2)
            {
                delay(400);
                if (!turaCalculator(jucatorCurent))
                {
                    break;
                }
                clearmouseclick(CLICK_STANGA);
                clearKeyBuffer();
            }
            else
            {
                rezultatMutare = mutarePiesa(jucatorCurent, btnSave);
            }

            if (rezultatMutare != 1)
            {
                if (iesireDinPartida(jucatorCurent, rezultatMutare == 2))
                {
                    parasesteJoc = true;
                    break;
                }
                deseneazaEcranJoc(btnSave);
                continue;
            }

            contorMiscariFacute++;
            afiseazaScor();
            delay(10);
            jucatorCurent = (jucatorCurent == 1) ? 2 : 1;
            gameOver = jocTerminat(jucatorCurent);
        }

        if (parasesteJoc)
        {
            break;
        }

        int castigator = determinaCastigatorul();
        joacaDinNou = afiseazaMeniuCastigator(castigator);
    }
}