#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <io.h>
#include <fcntl.h>
#include <string.h>
#include <commdlg.h>
#include <dos.h>
#include <dir.h>
#include "main.h"

#define NB_ANNEE	20
#define PREMIERE_ANNEE	1990
#define NB_INDICATEUR 20
struct Centre
{
	char Nom[20];
	char Rue[20];
	char CP[20];
	char Ville[20];
	char NomResp[20];
}Centre;


struct Section
{
	char Nom[20];
	char NomResp[20];
    char MotDePasse[20];
	struct Section *suivant;
}*ListeSection=NULL;

struct Groupe
{
	char Nom[20];
	char NomResp[20];
	char NomSection[20];
	char MotDePasse[20];
	struct Groupe *suivant;
}*ListeGroupe=NULL;

struct Valeur
{
	float r[12];
	float p[12];
};

struct Indicateur
{
	char Nom[20];
	char Libelle[20];
	char Utilisateur[20];
	struct Valeur Valeur[NB_ANNEE];
	struct Indicateur *suivant;
}*ListeIndicateur=NULL;

struct Indic
{
	char Nom[20];
	char Options[7];
};

struct Etat
{
	char Nom[20];
	char Utilisateur[20];
	struct Indic Indicateur[NB_INDICATEUR];
	struct Etat *suivant;
}*ListeEtat=NULL;


char Nom[20];
char NomResp[20];
char NomSection[20];
char NouveauNom[20];
char NouveauNomResp[20];
char NouveauNomSection[20];
char NomIndicateur[20];
char Utilisateur[20]="INCONNU";
int Trouve;
char MotDePasse[20];
char Libelle[20];
char NouveauLibelle[20];
char Annee[20];
char r[20];
char p[20];
int select;
int indice;
char Options[7];

char Type[20];
char LeType[20];

char ch[200];
RECT rect;
RECT rect2;
PAINTSTRUCT ps;
int n1;
int n2;
int z;
int q;
char Depuis[20];
char Jusqua[20];


LRESULT FAR PASCAL WndProc(HWND hWnd,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK CentreParamDlgProc(HWND hWndDlg,UINT Message,WPARAM wParam,LPARAM lParam);

extern BOOL CALLBACK CreerSectionDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK ModifierSectionDlgProc(HWND hWndDlg21,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK ModifierSectionChoisieDlgProc(HWND hWndDlg22,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK SupprimerSectionDlgProc(HWND hWndDlg3,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK ListeSectionDlgProc(HWND hWndDlg4,UINT Message,WPARAM wParam,LPARAM lParam);

extern BOOL CALLBACK CreerGroupeDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK ModifierGroupeDlgProc(HWND hWndDlg21,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK ModifierGroupeChoisiDlgProc(HWND hWndDlg22,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK SupprimerGroupeDlgProc(HWND hWndDlg3,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK ListeGroupeDlgProc(HWND hWndDlg4,UINT Message,WPARAM wParam,LPARAM lParam);

extern BOOL CALLBACK UtilisateurDlgProc(HWND hWndDlg8,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK MotDePasseDlgProc(HWND hWndDlg8,UINT Message,WPARAM wParam,LPARAM lParam);

extern BOOL CALLBACK CreerIndicateurDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK ModifierIndicateurDlgProc(HWND hWndDlg21,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK ModifierIndicateurChoisiDlgProc(HWND hWndDlg22,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK SupprimerIndicateurDlgProc(HWND hWndDlg3,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK ListeIndicateurDlgProc(HWND hWndDlg4,UINT Message,WPARAM wParam,LPARAM lParam);

extern BOOL CALLBACK SaisieIndicateurDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK ChoixIndicateurDlgProc(HWND hWndDlg,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK Choix2IndicateurDlgProc(HWND hWndDlg,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK VisualisationIndicateurDlgProc(HWND hWndDlg,UINT Message,WPARAM wParam,LPARAM lParam);
extern void DrawBitmap(HDC hdc,HBITMAP hBitmap,short xStart,short YStart);
extern BOOL CALLBACK IntroDlgProc(HWND hWndDlg,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK EpurationIndicateurDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK Choix3IndicateurDlgProc(HWND hWndDlg,UINT Message,WPARAM wParam,LPARAM lParam);

extern BOOL CALLBACK Choix4IndicateurDlgProc(HWND hWndDlg,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK ImprimerIndicateurDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam);

extern BOOL CALLBACK CreerEtatDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK ModifierEtatDlgProc(HWND hWndDlg21,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK ModifierEtatChoisiDlgProc(HWND hWndDlg22,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK SupprimerEtatDlgProc(HWND hWndDlg3,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK ListeEtatDlgProc(HWND hWndDlg4,UINT Message,WPARAM wParam,LPARAM lParam);

extern BOOL CALLBACK CreerGrapheDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK GrapheDlgProc(HWND hWndDlg2,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK GrapheEcranDlgProc(HWND hWndDlg3,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK GrapheAjouterDlgProc(HWND hWndDlg4,UINT Message,WPARAM wParam,LPARAM lParam);

extern BOOL CALLBACK ImprimerEtatDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam);
extern BOOL CALLBACK Outils1DlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK AncienDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam);

extern int NombreSection(void);
extern void CreerSection2(HWND hWndDlg1,char *Nom,char *NomResp,char *MotDePasse);
extern struct Section *DerniereSection(void);
struct Section *s,*sprec,*ssuppr;

extern int NombreGroupe(void);
extern void CreerGroupe2(HWND hWndDlg1,char *Nom,char *NomResp,char *NomSection,char *MotDePasse);
extern struct Groupe *DernierGroupe(void);
struct Groupe *g,*gprec,*gsuppr;

extern int NombreIndicateur(void);
extern void CreerIndicateur2(HWND hWndDlg1,char *Nom,char *Libelle,char *Utilisateur,struct Valeur Valeur[NB_ANNEE]);
extern struct Indicateur *DernierIndicateur(void);
struct Indicateur *in,*inprec,*insuppr;

extern int NombreEtat(void);
extern void CreerEtat2(HWND hWndDlg1,char *Nom,char *Utilisateur,struct Indic Indicateur[NB_INDICATEUR]);
extern struct Etat *DernierEtat(void);
struct Etat *e,*eprec,*esuppr;

struct Etat Etat;
struct Indic Indicateur[NB_INDICATEUR];

extern void AxeX(HDC hdc,int x,int y,int longueur);
extern void AxeY(HDC hdc,int x,int y,int hauteur);
extern void TraceAxe(HDC hdc,int x1,int y1,int x2,int y2);
extern void AffX(HDC hdc,float x1,float y1,float x2,float y2,float nombre_element,int modulo,int MoisDebut,int AnneeDebut,int printer);
extern void AffY(HDC hdc,float x1,float y1,float x2,float y2,float nombre_element,int modulo,int printer);
extern void AffCourbe(HDC hdc,int points[],float x1,float y1,float x2,float y2,float nombre_element,float pg,int forme,int lenumero);

extern int MoisToNombre(char *an);
extern char *NombreToMois(int n);
extern int PlusGrand(int *t,int n);
extern int PlusPetit(int *t,int n);

void RequesterCharger(HWND hWnd,char *s);
void RequesterSauver(HWND hWnd,char *s);
void ChargerCentre(char *file);
void ChargerSection(char *file);
void ChargerGroupe(char *file);
void ChargerIndicateur(char *file);
void ChargerEtat(char *file);
void SauverCentre(char *file);
void SauverSection(char *file);
void SauverGroupe(char *file);
void SauverIndicateur(char *file);
void SauverEtat(char *file);

void RequesterChargerAncien(HWND hWnd,char *file,char *s);
void ChargerAncienneSection(char *file);
void ChargerAncienGroupe(char *file);
void ChargerAncienIndicateur(char *file);
void ChargerAncienEtat(char *file);

int n;
char nstr[20];
int i;
struct Section UneSection;
struct Groupe UnGroupe;
struct Indicateur UnIndicateur;
struct Etat UnEtat;
HANDLE hInst;
FILE *Fichier;

DLGPROC dlgprcCentreParam;
DLGPROC dlgprcCreerSection;
DLGPROC dlgprcModifierSection;
DLGPROC dlgprcModifierSectionChoisie;
DLGPROC dlgprcSupprimerSection;
DLGPROC dlgprcListeSection;
DLGPROC dlgprcCreerGroupe;
DLGPROC dlgprcModifierGroupe;
DLGPROC dlgprcModifierGroupeChoisi;
DLGPROC dlgprcSupprimerGroupe;
DLGPROC dlgprcListeGroupe;
DLGPROC dlgprcUtilisateur;
DLGPROC dlgprcMotDePasse;
DLGPROC dlgprcCreerIndicateur;
DLGPROC dlgprcModifierIndicateur;
DLGPROC dlgprcModifierIndicateurChoisi;
DLGPROC dlgprcSupprimerIndicateur;
DLGPROC dlgprcListeIndicateur;
DLGPROC dlgprcSaisieIndicateur;
DLGPROC dlgprcChoixIndicateur;
DLGPROC dlgprcChoix2Indicateur;
DLGPROC dlgprcVisualisationIndicateur;
DLGPROC dlgprcIntro;
DLGPROC dlgprcEpurationIndicateur;
DLGPROC dlgprcChoix3Indicateur;
DLGPROC dlgprcCreerEtat;
DLGPROC dlgprcModifierEtat;
DLGPROC dlgprcModifierEtatChoisi;
DLGPROC dlgprcSupprimerEtat;
DLGPROC dlgprcListeEtat;
DLGPROC dlgprcChoix4Indicateur;
DLGPROC dlgprcImprimerIndicateur;
DLGPROC dlgprcCreerGraphe;
DLGPROC dlgprcGraphe;
DLGPROC dlgprcGrapheEcran;
DLGPROC dlgprcGrapheAjouter;
DLGPROC dlgprcImprimerEtat;
DLGPROC dlgprcOutils1;
DLGPROC dlgprcAncien;
HDC hDc;
int index;

static char szAppName[]="?";
HWND hWnd;	   // c'est le handle de ma fenêtre (HWND : entier)
MSG msg;	   // messages de WINDOWS (MSG : struct)
WNDCLASS wndclass; // decriptif de la fenêtre (WNDCLASS : struct )
HMENU menu;
int debut=1;

struct tagOFSTRUCT OfStruct;
int hCentre;
int hSection;
int hGroupe;
int hIndicateur;
int hEtat;
HBITMAP hBitmap;
HDC hdc;
int idroite;

extern void Charger(void);
extern void Sauver(void);
void FreeAll(void);
HDC GetPrinterDC();
char szMsg[]="FormFeed";
char szMessage[]="print1: impression en cours";
HDC hdcPrn;
short xPage,yPage;
int x;
int y;
int Pas=15;


#define NB	20*12
int points[10][NB];
int ipoints;
int m=40;
int depth=12;
int style=0;
int NBE=sizeof(points)/sizeof(int);
struct graphe
{
	char Nom[10][20];
    int points[10][NB];
    int forme[10];
}Graphe;
float pg;
float h;
float ecart;
float plus;
int MaxX;
int MaxY;


char Courbe[20];
char ModuloX[20];
char ModuloY[20];
char EchelleX[20];
char EchelleY[20];
char Hauteur[20];
char DepuisMois[20];
char DepuisAnnee[20];
char JusquaMois[20];
char JusquaAnnee[20];
HANDLE hFontTitre;
HANDLE hFontAnnee;
HANDLE hFontValeur;
HANDLE hFontDate;
LOGFONT FontTitre;
LOGFONT FontAnnee;
LOGFONT FontValeur;
LOGFONT FontDate;
int nn;
int j;
int pt=0;
int nb=0;
int m1;
int m2;
WORD num;
char Maxi[20];
char Mini[20];
char Titre[80];
PRINTDLG pd;
int max;
char chemin[200];

int pascal WinMain(HANDLE hInstance,		// instance du prg
HANDLE hPrevInstance,	// instance orecedente du prg
LPSTR lpszCmdLine,		// ptr de chaine (parametres)
int nCmdShow)		//
{

	if( !hPrevInstance )
	{
		wndclass.style=CS_HREDRAW|CS_VREDRAW;

		wndclass.lpfnWndProc=WndProc;        	// fct qui traitera
			                					// les # msg
                					
		wndclass.cbClsExtra=0;
		wndclass.cbWndExtra=0;
		wndclass.hInstance=hInstance;
		wndclass.hIcon=LoadIcon(NULL,IDI_APPLICATION);
		wndclass.hCursor=LoadCursor(NULL,IDC_ARROW);
		wndclass.hbrBackground=GetStockObject(WHITE_BRUSH);
		wndclass.lpszMenuName="menu_1";
		wndclass.lpszClassName=szAppName;

		RegisterClass(&wndclass);	// enregistremt de la classe
						// de la fenêtre

	}

	hInst=hInstance;
    // une fois la fenêtre enregistrée on crée la fenêtre
    // la fenêtre créee n'est pas affichée !

	hWnd=CreateWindow(szAppName,
			  "Suivi d'indicateurs",
			  WS_OVERLAPPEDWINDOW,
			  CW_USEDEFAULT,0,
			  CW_USEDEFAULT,0,
			  NULL,
			  NULL,
			  hInstance,
			  NULL);

	// affichage de la fenêtre crée avec le handle retourné par
	// la fct CreateWindow

	// affiche la fenêtre avec une taille maximale
	// ShowWindow(hWnd,nCmdShow);
	ShowWindow(hWnd,SW_SHOWMAXIMIZED);

	UpdateWindow(hWnd);


    // pour la boite de dialogue
	dlgprcCentreParam=(DLGPROC)MakeProcInstance((FARPROC)CentreParamDlgProc,hInst);
	dlgprcCreerSection=(DLGPROC)MakeProcInstance((FARPROC)CreerSectionDlgProc,hInst);
	dlgprcModifierSection=(DLGPROC)MakeProcInstance((FARPROC)ModifierSectionDlgProc,hInst);
	dlgprcModifierSectionChoisie=(DLGPROC)MakeProcInstance((FARPROC)ModifierSectionChoisieDlgProc,hInst);
	dlgprcSupprimerSection=(DLGPROC)MakeProcInstance((FARPROC)SupprimerSectionDlgProc,hInst);
	dlgprcListeSection=(DLGPROC)MakeProcInstance((FARPROC)ListeSectionDlgProc,hInst);
	dlgprcCreerGroupe=(DLGPROC)MakeProcInstance((FARPROC)CreerGroupeDlgProc,hInst);
	dlgprcModifierGroupe=(DLGPROC)MakeProcInstance((FARPROC)ModifierGroupeDlgProc,hInst);
	dlgprcModifierGroupeChoisi=(DLGPROC)MakeProcInstance((FARPROC)ModifierGroupeChoisiDlgProc,hInst);
	dlgprcSupprimerGroupe=(DLGPROC)MakeProcInstance((FARPROC)SupprimerGroupeDlgProc,hInst);
	dlgprcListeGroupe=(DLGPROC)MakeProcInstance((FARPROC)ListeGroupeDlgProc,hInst);
	dlgprcUtilisateur=(DLGPROC)MakeProcInstance((FARPROC)UtilisateurDlgProc,hInst);
	dlgprcMotDePasse=(DLGPROC)MakeProcInstance((FARPROC)MotDePasseDlgProc,hInst);
	dlgprcCreerIndicateur=(DLGPROC)MakeProcInstance((FARPROC)CreerIndicateurDlgProc,hInst);
	dlgprcModifierIndicateur=(DLGPROC)MakeProcInstance((FARPROC)ModifierIndicateurDlgProc,hInst);
	dlgprcModifierIndicateurChoisi=(DLGPROC)MakeProcInstance((FARPROC)ModifierIndicateurChoisiDlgProc,hInst);
	dlgprcSupprimerIndicateur=(DLGPROC)MakeProcInstance((FARPROC)SupprimerIndicateurDlgProc,hInst);
	dlgprcListeIndicateur=(DLGPROC)MakeProcInstance((FARPROC)ListeIndicateurDlgProc,hInst);
	dlgprcSaisieIndicateur=(DLGPROC)MakeProcInstance((FARPROC)SaisieIndicateurDlgProc,hInst);
	dlgprcChoixIndicateur=(DLGPROC)MakeProcInstance((FARPROC)ChoixIndicateurDlgProc,hInst);
	dlgprcChoix2Indicateur=(DLGPROC)MakeProcInstance((FARPROC)Choix2IndicateurDlgProc,hInst);
	dlgprcVisualisationIndicateur=(DLGPROC)MakeProcInstance((FARPROC)VisualisationIndicateurDlgProc,hInst);
	dlgprcIntro=(DLGPROC)MakeProcInstance((FARPROC)IntroDlgProc,hInst);
	dlgprcEpurationIndicateur=(DLGPROC)MakeProcInstance((FARPROC)EpurationIndicateurDlgProc,hInst);
	dlgprcChoix3Indicateur=(DLGPROC)MakeProcInstance((FARPROC)Choix3IndicateurDlgProc,hInst);
	dlgprcCreerEtat=(DLGPROC)MakeProcInstance((FARPROC)CreerEtatDlgProc,hInst);
	dlgprcModifierEtat=(DLGPROC)MakeProcInstance((FARPROC)ModifierEtatDlgProc,hInst);
	dlgprcModifierEtatChoisi=(DLGPROC)MakeProcInstance((FARPROC)ModifierEtatChoisiDlgProc,hInst);
	dlgprcSupprimerEtat=(DLGPROC)MakeProcInstance((FARPROC)SupprimerEtatDlgProc,hInst);
	dlgprcListeEtat=(DLGPROC)MakeProcInstance((FARPROC)ListeEtatDlgProc,hInst);
	dlgprcChoix4Indicateur=(DLGPROC)MakeProcInstance((FARPROC)Choix4IndicateurDlgProc,hInst);
	dlgprcImprimerIndicateur=(DLGPROC)MakeProcInstance((FARPROC)ImprimerIndicateurDlgProc,hInst);
	dlgprcCreerGraphe=(DLGPROC)MakeProcInstance((FARPROC)CreerGrapheDlgProc,hInst);
	dlgprcGraphe=(DLGPROC)MakeProcInstance((FARPROC)GrapheDlgProc,hInst);
	dlgprcGrapheEcran=(DLGPROC)MakeProcInstance((FARPROC)GrapheEcranDlgProc,hInst);
	dlgprcGrapheAjouter=(DLGPROC)MakeProcInstance((FARPROC)GrapheAjouterDlgProc,hInst);
	dlgprcImprimerEtat=(DLGPROC)MakeProcInstance((FARPROC)ImprimerEtatDlgProc,hInst);
	dlgprcOutils1=(DLGPROC)MakeProcInstance((FARPROC)Outils1DlgProc,hInst);
	dlgprcAncien=(DLGPROC)MakeProcInstance((FARPROC)AncienDlgProc,hInst);

	Charger();

	menu=GetMenu(hWnd);
	getcwd(chemin, sizeof(chemin));
	DialogBox(hInst,MAKEINTRESOURCE(DIALOG_INTRO),hWnd,dlgprcIntro);
	//DialogBox(hInst,MAKEINTRESOURCE(DIALOG_UTILISATEUR),hWnd,dlgprcUtilisateur);
	debut=0;

	// recuperation du message
    // message stocké dans msg
	// la boucle est interrompue si WM_QUIT car sa valeur est NULL

	while( GetMessage(&msg,NULL,0,0) )	// lecture du message
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);		// envoi à la bonne fenêtre
	}
	return(msg.wParam);
}


// LONG FAR PASCAL WndProc(HWND hWnd,WORD Message,WORD wParam,LONG lParam)

LRESULT FAR PASCAL WndProc(HWND hWnd,UINT Message,WPARAM wParam,LPARAM lParam)
{

	switch(Message)
	{
		case WM_CREATE:
        	break;
		case WM_COMMAND:
			// on a sélectionné un menu
			switch(wParam)
			{
				case QUITTER:
					if( MessageBox(hWnd,"Voulez-vous quitter SIAP ?","Quitter",MB_OKCANCEL | MB_ICONQUESTION)==IDOK )
                    {
						Sauver();
						MessageBox(hWnd,"Toutes les données sont sauvegardées !","Sauvegarde",MB_OK);
						FreeAll();
						PostQuitMessage(0);
                    }
					break;
				case APROPOS:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_INTRO),hWnd,dlgprcIntro);
					break;
				case PARAMETRAGE:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_CENTRE),hWnd,dlgprcCentreParam);
					break;
				case SECTION_CREATION:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_SECTION_CREATION),hWnd,dlgprcCreerSection);
                    break;
 				case SECTION_MODIFICATION:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_SECTION_MODIFICATION),hWnd,dlgprcModifierSection);
					break;
				case SECTION_SUPPRESSION:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_SECTION_SUPPRESSION),hWnd,dlgprcSupprimerSection);
					break;
				case SECTION_LISTE:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_SECTION_LISTE),hWnd,dlgprcListeSection);
					break;
				case GROUPE_CREATION:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_GROUPE_CREATION),hWnd,dlgprcCreerGroupe);
                    break;
				case GROUPE_MODIFICATION:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_GROUPE_MODIFICATION),hWnd,dlgprcModifierGroupe);
					break;
				case GROUPE_SUPPRESSION:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_GROUPE_SUPPRESSION),hWnd,dlgprcSupprimerGroupe);
					break;
				case GROUPE_LISTE:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_GROUPE_LISTE),hWnd,dlgprcListeGroupe);
					break;
				case INDICATEUR_CREATION:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_INDICATEUR_CREATION),hWnd,dlgprcCreerIndicateur);
     				break;
				case INDICATEUR_MODIFICATION:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_INDICATEUR_MODIFICATION),hWnd,dlgprcModifierIndicateur);
					break;
				case INDICATEUR_SUPPRESSION:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_INDICATEUR_SUPPRESSION),hWnd,dlgprcSupprimerIndicateur);
					break;
				case INDICATEUR_LISTE:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_INDICATEUR_LISTE),hWnd,dlgprcListeIndicateur);
					break;
				case EPURATION_INDICATEUR:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_INDICATEUR_CHOIX3),hWnd,dlgprcChoix3Indicateur);
					break;
				case UTILISATEUR:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_UTILISATEUR),hWnd,dlgprcUtilisateur);
					break;
				case CHANGEMENT_MOT_DE_PASSE:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_MOT_DE_PASSE),hWnd,dlgprcMotDePasse);
					break;
				case INDICATEUR_SAISIE:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_INDICATEUR_CHOIX),hWnd,dlgprcChoixIndicateur);
					break;
				case INDICATEUR_VISUALISATION:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_INDICATEUR_CHOIX2),hWnd,dlgprcChoix2Indicateur);
					break;
				case INDICATEUR_IMPRESSION:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_INDICATEUR_CHOIX4),hWnd,dlgprcChoix4Indicateur);
					break;
				case ETAT_CREATION:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_ETAT_CREATION),hWnd,dlgprcCreerEtat);
     				break;
				case ETAT_MODIFICATION:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_ETAT_MODIFICATION),hWnd,dlgprcModifierEtat);
					break;
				case ETAT_SUPPRESSION:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_ETAT_SUPPRESSION),hWnd,dlgprcSupprimerEtat);
					break;
				case ETAT_LISTE:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_ETAT_LISTE),hWnd,dlgprcListeEtat);
					break;
				case ETAT_IMPRESSION:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_ETAT_IMPRESSION),hWnd,dlgprcImprimerEtat);
					break;
				case GRAPHE_CREATION:
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_GRAPHE),hWnd,dlgprcGraphe);
					break;
                // voir les mots de passe
				case 1000:
					DialogBox(hInst,MAKEINTRESOURCE(39),hWnd,dlgprcOutils1);
					break;
                // ancien fichier -> nouveau fichier
 				case 1001:
					DialogBox(hInst,MAKEINTRESOURCE(40),hWnd,dlgprcAncien);
					break;
			   // charger le centre
				case 2000:
                	RequesterCharger(hWnd,"centre");
					break;
                // charger...
				case 2001:
					ListeSection=NULL;
					RequesterCharger(hWnd,"section");
					break;
				case 2002:
                	ListeGroupe=NULL;
					RequesterCharger(hWnd,"groupe");
					break;
				case 2003:
                	ListeIndicateur=NULL;
					RequesterCharger(hWnd,"indicateur");
					break;
				case 2004:
                	ListeEtat=NULL;
					RequesterCharger(hWnd,"etat");
					break;
                // sauver le centre
				case 3000:
					RequesterSauver(hWnd,"centre");
					break;
                // sauver...
				case 3001:
					RequesterSauver(hWnd,"section");
					break;
				case 3002:
					RequesterSauver(hWnd,"groupe");
					break;
				case 3003:
					RequesterSauver(hWnd,"indicateur");
					break;
				case 3004:
					RequesterSauver(hWnd,"etat");
					break;
                // ajouter des struct à celles qui existent déja
				case 4001:
					RequesterCharger(hWnd,"section");
					break;
				case 4002:
					RequesterCharger(hWnd,"groupe");
					break;
				case 4003:
					RequesterCharger(hWnd,"indicateur");
					break;
				case 4004:
					RequesterCharger(hWnd,"etat");
					break;
			}
			break;
		case WM_DESTROY:
        {
			Sauver();
			FreeAll();
			PostQuitMessage(0);
		}
			break;
		default:
			return DefWindowProc(hWnd,Message,wParam,lParam);
	}
	return(NULL);
}


BOOL CALLBACK AncienDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
            CheckRadioButton(hWndDlg1,SECTIONS,ETATS,SECTIONS);
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg1,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case SECTIONS:
					CheckRadioButton(hWndDlg1,SECTIONS,ETATS,SECTIONS);
                    break;
				case GROUPES:
					CheckRadioButton(hWndDlg1,SECTIONS,ETATS,GROUPES);
                    break;
				case INDICATEURS:
					CheckRadioButton(hWndDlg1,SECTIONS,ETATS,INDICATEURS);
                    break;
				case ETATS:
					CheckRadioButton(hWndDlg1,SECTIONS,ETATS,ETATS);
					break;
				case OK:
                	if( IsDlgButtonChecked(hWndDlg1,SECTIONS)==1 ) 
						RequesterChargerAncien(hWndDlg1,"*.sia","sections");
					if( IsDlgButtonChecked(hWndDlg1,GROUPES)==1 )
						RequesterChargerAncien(hWndDlg1,"*.sia","groupes");
					if( IsDlgButtonChecked(hWndDlg1,INDICATEURS)==1 )
						RequesterChargerAncien(hWndDlg1,"*.sia","indicateurs");
					if( IsDlgButtonChecked(hWndDlg1,ETATS)==1 )
						RequesterChargerAncien(hWndDlg1,"*.sia","etats");
					EndDialog(hWndDlg1,TRUE);
					break;
				case ANNULER:
					EndDialog(hWndDlg1,FALSE);
					break;
            }
			break;
		default:
			break;
	}
	return(NULL);
}


void RequesterChargerAncien(HWND hWnd,char *file,char *s)
{
	OPENFILENAME ofn;
	char sysdir[256];
	char File[256];
	char FileTitle[256];

    strcpy(File,file);
	getcwd(sysdir, sizeof(sysdir));
	memset(&ofn, 0, sizeof(OPENFILENAME));
	ofn.lStructSize = sizeof(OPENFILENAME);
	ofn.hwndOwner = hWnd;
	ofn.lpstrFilter =0;
	ofn.nFilterIndex = 1;
	ofn.lpstrFile= File;
	ofn.nMaxFile = sizeof(File);
	ofn.lpstrFileTitle = FileTitle;
	ofn.nMaxFileTitle = sizeof(FileTitle);
	ofn.lpstrInitialDir = sysdir;
	ofn.Flags = OFN_SHOWHELP | OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;
	if (GetOpenFileName(&ofn))
	{
		if( !strcmp(s,"sections") )
        	//MessageBox(hWnd,"Chargement sections...","Sections",MB_OK);
			ChargerAncienneSection(ofn.lpstrFile);
		if( !strcmp(s,"groupes") )
			//MessageBox(hWnd,"Chargement groupes...","Groupes",MB_OK);
			ChargerAncienGroupe(ofn.lpstrFile);
		if( !strcmp(s,"indicateurs") )
			//MessageBox(hWnd,"Chargement indicateurs...","Indicateurs",MB_OK);
			ChargerAncienIndicateur(ofn.lpstrFile);
		if( !strcmp(s,"etats") )
			//MessageBox(hWnd,"Chargement etats...","Etats",MB_OK);
			ChargerAncienEtat(ofn.lpstrFile);
		MessageBox(hWnd,"Conversion terminée !","Succès",MB_OK);
	}
}

void ChargerAncienneSection(char *file)
{
	struct ANCIENNESECTION
	{
		char Nom[21];
		char NomResp[51];
    }UneSection;
    // section
	hSection=OpenFile(file,&OfStruct,OF_READ | OF_SHARE_DENY_WRITE );
	if( hSection==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
	n=read(hSection,&UneSection,sizeof(struct ANCIENNESECTION));
	while( n )
	{
    	// le mot de passe est le nom de la section
		CreerSection2(hWnd,UneSection.Nom,UneSection.NomResp,UneSection.Nom);
		n=read(hSection,&UneSection,sizeof(struct ANCIENNESECTION));
	}
	if( close(hSection)==-1 )
	{
		MessageBox(hWnd,"Fermeture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
}


void ChargerAncienGroupe(char *file)
{
	struct ANCIENGROUPE
	{
		char Nom[21];
		char NomResp[51];
        char NomSection[21];
    }UnGroupe;
	// groupe
	hGroupe=OpenFile(file,&OfStruct,OF_READ | OF_SHARE_DENY_WRITE );
	if( hGroupe==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
	n=read(hGroupe,&UnGroupe,sizeof(struct ANCIENGROUPE));
	while( n )
	{
		// le mot de passe est le nom du groupe
		CreerGroupe2(hWnd,UnGroupe.Nom,UnGroupe.NomResp,UnGroupe.NomSection,UnGroupe.Nom);
		n=read(hGroupe,&UnGroupe,sizeof(struct ANCIENGROUPE));
	}
	if( close(hGroupe)==-1 )
	{
		MessageBox(hWnd,"Fermeture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
}


void ChargerAncienIndicateur(char *file)
{
	struct ANCIENINDICATEUR
	{
		char Nom[21];
		char Libelle[51];
		char Utilisateur[21];
		char Type;
		char Index[9];
    }UnIndicateur;
	struct Valeur Valeur[20];
	HFILE hIndex;
	int nn;
	struct INDICVALEUR
	{
		char Annee[5];
		char Mois[3];
		double p;
		char psaisi;
		double r;
		char rsaisi;
	}UnIndicValeur;
    char dir[256];

    // indicateur
	hIndicateur=OpenFile(file,&OfStruct,OF_READ | OF_SHARE_DENY_WRITE );
	if( hIndicateur==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
	n=read(hIndicateur,&UnIndicateur,sizeof(struct ANCIENINDICATEUR));
	while( n )
	{
		for( i=0 ; i<20 ; i++ )
		{
			for( j=0 ; j<12 ; j++ )
			{
				Valeur[i].r[j]=0;
				Valeur[i].p[j]=0;
			}
        }
		getcwd(dir,sizeof(dir));
		strcat(dir,"\\");
		strcat(dir,UnIndicateur.Index);
		strcat(dir,".sia");
		hIndex=OpenFile(dir,&OfStruct,OF_READ | OF_SHARE_DENY_WRITE );
		if( hIndex==-1 )
		{
			MessageBox(hWnd,"Ouverture impossible !",dir,MB_OK);
            goto lecturesuite;
            return;
		}
		nn=read(hIndex,&UnIndicValeur,sizeof(struct INDICVALEUR));
		while( nn )
		{
			Valeur[atoi(UnIndicValeur.Annee)-1990].r[atoi(UnIndicValeur.Mois)-1]=(float)UnIndicValeur.r;
			Valeur[atoi(UnIndicValeur.Annee)-1990].p[atoi(UnIndicValeur.Mois)-1]=(float)UnIndicValeur.p;
			nn=read(hIndex,&UnIndicValeur,sizeof(struct INDICVALEUR));
            //char info[256];
			//sprintf(info,"an:%s mois:%s r:<%.2lf> P:<%.2lf>",UnIndicValeur.Annee,UnIndicValeur.Mois,UnIndicValeur.r,UnIndicValeur.p);
			//if( MessageBox(hWnd,info,"debug",MB_OKCANCEL)==IDCANCEL )
			//	return;
		}
		if( close(hIndex)==-1 )
		{
			MessageBox(hWnd,"Fermeture impossible !",dir,MB_OK);
            return;
		}
		lecturesuite:
		// ici on stocke l'indicateur
		CreerIndicateur2(hWnd,UnIndicateur.Nom,UnIndicateur.Libelle,UnIndicateur.Utilisateur,Valeur);
		n=read(hIndicateur,&UnIndicateur,sizeof(struct ANCIENINDICATEUR));
	}
	if( close(hIndicateur)==-1 )
	{
		MessageBox(hWnd,"Fermeture impossible !",file,MB_OK);
        return;
	}
}


void ChargerAncienEtat(char *file)
{
	struct ANCIENETAT
	{
		char Nom[9];
		char Utilisateur[21];
    }UnEtat;
	struct Indic Indic[20];
	HFILE hNom;
	int nn;
	struct NOMINDIC
	{
		char Nom[21];
		int flag;
    }UnNom;
	char dir[256];

	// etat
	hEtat=OpenFile(file,&OfStruct,OF_READ | OF_SHARE_DENY_WRITE );
	if( hEtat==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
	n=read(hEtat,&UnEtat,sizeof(struct ANCIENETAT));
	while( n )
	{
		for( i=0 ; i<20 ; i++ )
		{
			Indic[i].Nom[0]=0;
			Indic[i].Nom[0]=0;
		}
		getcwd(dir,sizeof(dir));
		strcat(dir,"\\");
		strcat(dir,UnEtat.Nom);
		strcat(dir,".eta");

		hNom=OpenFile(dir,&OfStruct,OF_READ | OF_SHARE_DENY_WRITE );
		if( hNom==-1 )
		{
			MessageBox(hWnd,"Ouverture impossible !",dir,MB_OK);
            goto lecturesuite2;
            return;
		}
		nn=read(hNom,&UnNom,sizeof(struct NOMINDIC));
        i=0;
		while( nn )
		{
			strcpy(Indic[i].Nom,UnNom.Nom);
			//sprintf(Indic[i].Options,"%d",UnNom.flag);
            /*
			int mask=0x01;
			for( j=0 ; j<8 ; j++ )
			{
				if( UnNom.flag&mask )
					Indic[i].Options[j]='1';
				mask<<=1;
			}
			*/
			if( UnNom.flag&1 )
				Indic[i].Options[1]='1';
			if( UnNom.flag&2 )
				Indic[i].Options[0]='1';
			if( UnNom.flag&4 )
				Indic[i].Options[3]='1';
			if( UnNom.flag&8 )
				Indic[i].Options[2]='1';
			if( UnNom.flag&16 )
				Indic[i].Options[5]='1';
			if( UnNom.flag&32 )
				Indic[i].Options[4]='1';
			if( UnNom.flag&64 )
				Indic[i].Options[6]='1';
			if( strlen(UnNom.Nom) )
            {
				//char info[256];
				//sprintf(info,"Nom:%s flag:%d",UnNom.Nom,UnNom.flag);
				//if( MessageBox(hWnd,info,"debug",MB_OKCANCEL)==IDCANCEL )
				//	return;
                i++;
            }
			nn=read(hNom,&UnNom,sizeof(struct NOMINDIC));
		}
		if( close(hNom)==-1 )
		{
			MessageBox(hWnd,"Fermeture impossible !",dir,MB_OK);
            return;
		}
		lecturesuite2:
		CreerEtat2(hWnd,UnEtat.Nom,UnEtat.Utilisateur,Indic);
		n=read(hEtat,&UnEtat,sizeof(struct ANCIENETAT));
	}
	if( close(hEtat)==-1 )
	{
		MessageBox(hWnd,"Fermeture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
}



void SauverCentre(char *file)
{
	// centre
	hCentre=OpenFile(file,&OfStruct,OF_CREATE | OF_SHARE_EXCLUSIVE );
	if( hCentre==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
	if( write(hCentre,&Centre,sizeof(struct Centre))<sizeof(struct Centre) )
	{
		MessageBox(hWnd,"Ecriture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
	if( close(hCentre)==-1 )
	{
		MessageBox(hWnd,"Fermeture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
}

void SauverSection(char *file)
{
	//section
	hSection=OpenFile(file,&OfStruct,OF_CREATE | OF_SHARE_EXCLUSIVE );
	if( hSection==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
	s=ListeSection;
	while( s )
	{
		write(hSection,s,sizeof(struct Section));
		s=s->suivant;
	}
	if( close(hSection)==-1 )
	{
		MessageBox(hWnd,"Fermeture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
}

void SauverGroupe(char *file)
{
	// groupe
	hGroupe=OpenFile(file,&OfStruct,OF_CREATE | OF_SHARE_EXCLUSIVE );
	if( hGroupe==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
	g=ListeGroupe;
	while( g )
	{
		write(hGroupe,g,sizeof(struct Groupe));
		g=g->suivant;
	}
	if( close(hGroupe)==-1 )
	{
		MessageBox(hWnd,"Fermeture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
}

void SauverIndicateur(char *file)
{
	// indicateur
	hIndicateur=OpenFile(file,&OfStruct,OF_CREATE | OF_SHARE_EXCLUSIVE );
	if( hIndicateur==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
	in=ListeIndicateur;
	while( in )
	{
		write(hIndicateur,in,sizeof(struct Indicateur));
		in=in->suivant;
	}
	if( close(hIndicateur)==-1 )
	{
		MessageBox(hWnd,"Fermeture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
}

void SauverEtat(char *file)
{
   	// etat
	hEtat=OpenFile(file,&OfStruct,OF_CREATE | OF_SHARE_EXCLUSIVE );
	if( hEtat==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
          int nbetatecrit=0;
	e=ListeEtat;
	while( e )
	{
		nbetatecrit++;
		write(hEtat,e,sizeof(struct Etat));
		e=e->suivant;
	}
	if( close(hEtat)==-1 )
	{
		MessageBox(hWnd,"Fermeture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
}



void ChargerCentre(char *file)
{
	// centre
	hCentre=OpenFile(file,&OfStruct,OF_READ | OF_SHARE_DENY_WRITE );
	if( hCentre==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
    if( read(hCentre,&Centre,sizeof(struct Centre))==0 )
    {
		MessageBox(hWnd,"Lecture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
 	if( close(hCentre)==-1 )
	{
		MessageBox(hWnd,"Fermeture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
}

void ChargerSection(char *file)
{
    // section
	hSection=OpenFile(file,&OfStruct,OF_READ | OF_SHARE_DENY_WRITE );
	if( hSection==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
	n=read(hSection,&UneSection,sizeof(struct Section));
	while( n )
	{
 		CreerSection2(hWnd,UneSection.Nom,UneSection.NomResp,UneSection.MotDePasse);
		n=read(hSection,&UneSection,sizeof(struct Section));
	}
	if( close(hSection)==-1 )
	{
		MessageBox(hWnd,"Fermeture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
}

void ChargerGroupe(char *file)
{
    // groupe
	hGroupe=OpenFile(file,&OfStruct,OF_READ | OF_SHARE_DENY_WRITE );
	if( hGroupe==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
	n=read(hGroupe,&UnGroupe,sizeof(struct Groupe));
	while( n )
	{
		CreerGroupe2(hWnd,UnGroupe.Nom,UnGroupe.NomResp,UnGroupe.NomSection,UnGroupe.MotDePasse);
		n=read(hGroupe,&UnGroupe,sizeof(struct Groupe));
	}
	if( close(hGroupe)==-1 )
	{
		MessageBox(hWnd,"Fermeture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
}

void ChargerIndicateur(char *file)
{
    // indicateur
	hIndicateur=OpenFile(file,&OfStruct,OF_READ | OF_SHARE_DENY_WRITE );
	if( hIndicateur==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
	n=read(hIndicateur,&UnIndicateur,sizeof(struct Indicateur));
	while( n )
	{
		CreerIndicateur2(hWnd,UnIndicateur.Nom,UnIndicateur.Libelle,UnIndicateur.Utilisateur,UnIndicateur.Valeur);
		n=read(hIndicateur,&UnIndicateur,sizeof(struct Indicateur));
	}
	if( close(hIndicateur)==-1 )
	{
		MessageBox(hWnd,"Fermeture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
}

void ChargerEtat(char *file)
{
	// etat
	hEtat=OpenFile(file,&OfStruct,OF_READ | OF_SHARE_DENY_WRITE );
	if( hEtat==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
    int nbetatlu=0;
	n=read(hEtat,&UnEtat,sizeof(struct Etat));
	while( n )
	{
		nbetatlu++;
		CreerEtat2(hWnd,UnEtat.Nom,UnEtat.Utilisateur,UnEtat.Indicateur);
		n=read(hEtat,&UnEtat,sizeof(struct Etat));
	}
	if( close(hEtat)==-1 )
	{
		MessageBox(hWnd,"Fermeture impossible !",file,MB_OK);
		PostQuitMessage(0);
	}
}


void RequesterCharger(HWND hWnd,char *s)
{
	OPENFILENAME ofn;
	char sysdir[256];
	char File[256]="*.dat";
	char FileTitle[256];

	getcwd(sysdir, sizeof(sysdir));
	memset(&ofn, 0, sizeof(OPENFILENAME));
	ofn.lStructSize = sizeof(OPENFILENAME);
	ofn.hwndOwner = hWnd;
	ofn.lpstrFilter =0;
	ofn.nFilterIndex = 1;
	ofn.lpstrFile= File;
	ofn.nMaxFile = sizeof(File);
	ofn.lpstrFileTitle = FileTitle;
	ofn.nMaxFileTitle = sizeof(FileTitle);
	ofn.lpstrInitialDir = sysdir;
	ofn.Flags = OFN_SHOWHELP | OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;
	if (GetOpenFileName(&ofn))
	{
		if( !strcmp(s,"centre") )
			ChargerCentre(ofn.lpstrFile);
		if( !strcmp(s,"section") )
			ChargerSection(ofn.lpstrFile);
		if( !strcmp(s,"groupe") )
			ChargerGroupe(ofn.lpstrFile);
		if( !strcmp(s,"indicateur") )
			ChargerIndicateur(ofn.lpstrFile);
		if( !strcmp(s,"etat") )
			ChargerEtat(ofn.lpstrFile);
	}
}

void RequesterSauver(HWND hWnd,char *s)
{
	OPENFILENAME ofn;
	char sysdir[256];
	char File[256]="*.dat";
	char FileTitle[256];

	getcwd(sysdir, sizeof(sysdir));
	memset(&ofn, 0, sizeof(OPENFILENAME));
	ofn.lStructSize = sizeof(OPENFILENAME);
	ofn.hwndOwner = hWnd;
	ofn.lpstrFilter =0;
	ofn.nFilterIndex = 1;
	ofn.lpstrFile= File;
	ofn.nMaxFile = sizeof(File);
	ofn.lpstrFileTitle = FileTitle;
	ofn.nMaxFileTitle = sizeof(FileTitle);
	ofn.lpstrInitialDir = sysdir;
	ofn.Flags = OFN_SHOWHELP | OFN_OVERWRITEPROMPT;
	if (GetSaveFileName(&ofn))
	{
		if( !strcmp(s,"centre") )
			SauverCentre(ofn.lpstrFile);
		if( !strcmp(s,"section") )
			SauverSection(ofn.lpstrFile);
		if( !strcmp(s,"groupe") )
			SauverGroupe(ofn.lpstrFile);
		if( !strcmp(s,"indicateur") )
			SauverIndicateur(ofn.lpstrFile);
		if( !strcmp(s,"etat") )
			SauverEtat(ofn.lpstrFile);
	}
}


void FreeAll(void)
{
	FreeProcInstance(dlgprcCentreParam);
	FreeProcInstance(dlgprcCreerSection);
	FreeProcInstance(dlgprcModifierSection);
	FreeProcInstance(dlgprcModifierSectionChoisie);
	FreeProcInstance(dlgprcSupprimerSection);
	FreeProcInstance(dlgprcListeSection);
	FreeProcInstance(dlgprcCreerGroupe);
	FreeProcInstance(dlgprcModifierGroupe);
	FreeProcInstance(dlgprcModifierGroupeChoisi);
	FreeProcInstance(dlgprcSupprimerGroupe);
	FreeProcInstance(dlgprcListeGroupe);
	FreeProcInstance(dlgprcUtilisateur);
	FreeProcInstance(dlgprcMotDePasse);
	FreeProcInstance(dlgprcCreerIndicateur);
	FreeProcInstance(dlgprcModifierIndicateur);
	FreeProcInstance(dlgprcModifierIndicateurChoisi);
	FreeProcInstance(dlgprcSupprimerIndicateur);
	FreeProcInstance(dlgprcListeIndicateur);
	FreeProcInstance(dlgprcSaisieIndicateur);
	FreeProcInstance(dlgprcChoixIndicateur);
	FreeProcInstance(dlgprcChoix2Indicateur);
	FreeProcInstance(dlgprcVisualisationIndicateur);
	FreeProcInstance(dlgprcIntro);
	FreeProcInstance(dlgprcEpurationIndicateur);
	FreeProcInstance(dlgprcChoix3Indicateur);
	FreeProcInstance(dlgprcCreerEtat);
	FreeProcInstance(dlgprcModifierEtat);
	FreeProcInstance(dlgprcModifierEtatChoisi);
	FreeProcInstance(dlgprcSupprimerEtat);
	FreeProcInstance(dlgprcListeEtat);
	FreeProcInstance(dlgprcImprimerIndicateur);
	FreeProcInstance(dlgprcChoix4Indicateur);
	FreeProcInstance(dlgprcCreerGraphe);
	FreeProcInstance(dlgprcGraphe);
	FreeProcInstance(dlgprcGrapheEcran);
	FreeProcInstance(dlgprcGrapheAjouter);
	FreeProcInstance(dlgprcImprimerEtat);
	FreeProcInstance(dlgprcOutils1);
	FreeProcInstance(dlgprcAncien);
}


