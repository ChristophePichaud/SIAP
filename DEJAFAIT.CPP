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

extern struct Centre
{
	char Nom[20];
	char Rue[20];
	char CP[20];
	char Ville[20];
	char NomResp[20];
}Centre;


extern struct Section
{
	char Nom[20];
	char NomResp[20];
    char MotDePasse[20];
	struct Section *suivant;
}*ListeSection;

extern struct Groupe
{
	char Nom[20];
	char NomResp[20];
	char NomSection[20];
	char MotDePasse[20];
	struct Groupe *suivant;
}*ListeGroupe;

extern struct Valeur
{
	float r[12];
	float p[12];
}v;

extern struct Indicateur
{
	char Nom[20];
	char Libelle[20];
	char Utilisateur[20];
	struct Valeur Valeur[NB_ANNEE];
	struct Indicateur *suivant;
}*ListeIndicateur;

extern struct Indic
{
	char Nom[20];
	char Options[7];
}vv;

extern struct Etat
{
	char Nom[20];
	char Utilisateur[20];
	struct Indic Indicateur[NB_INDICATEUR];
	struct Etat *suivant;
}*ListeEtat;


extern char Nom[20];
extern char NomResp[20];
extern char NomSection[20];
extern char NouveauNom[20];
extern char NouveauNomResp[20];
extern char NouveauNomSection[20];
extern char NomIndicateur[20];
extern char Utilisateur[20];
extern int Trouve;
extern char MotDePasse[20];
extern char Libelle[20];
extern char NouveauLibelle[20];
extern char Annee[20];
extern char r[20];
extern char p[20];
extern int select;
extern int indice;
extern char Options[7];
extern char Type[20];
extern char LeType[20];
extern char ch[200];
extern RECT rect;
extern RECT rect2;
extern PAINTSTRUCT ps;
extern int n1;
extern int n2;
extern int z;
extern int q;
extern char Depuis[20];
extern char Jusqua[20];
extern struct Section *s,*sprec,*ssuppr;
extern struct Groupe *g,*gprec,*gsuppr;
extern struct Indicateur *in,*inprec,*insuppr;
extern struct Etat *e,*eprec,*esuppr;
extern struct Etat Etat;
extern struct Indic Indicateur[NB_INDICATEUR];
extern int n;
extern char nstr[20];
extern int i;
extern struct Section UneSection;
extern struct Groupe UnGroupe;
extern struct Indicateur UnIndicateur;
extern struct Etat UnEtat;
extern HANDLE hInst;
extern FILE *Fichier;
extern DLGPROC dlgprcCentreParam;
extern DLGPROC dlgprcCreerSection;
extern DLGPROC dlgprcModifierSection;
extern DLGPROC dlgprcModifierSectionChoisie;
extern DLGPROC dlgprcSupprimerSection;
extern DLGPROC dlgprcListeSection;
extern DLGPROC dlgprcCreerGroupe;
extern DLGPROC dlgprcModifierGroupe;
extern DLGPROC dlgprcModifierGroupeChoisi;
extern DLGPROC dlgprcSupprimerGroupe;
extern DLGPROC dlgprcListeGroupe;
extern DLGPROC dlgprcUtilisateur;
extern DLGPROC dlgprcMotDePasse;
extern DLGPROC dlgprcCreerIndicateur;
extern DLGPROC dlgprcModifierIndicateur;
extern DLGPROC dlgprcModifierIndicateurChoisi;
extern DLGPROC dlgprcSupprimerIndicateur;
extern DLGPROC dlgprcListeIndicateur;
extern DLGPROC dlgprcSaisieIndicateur;
extern DLGPROC dlgprcChoixIndicateur;
extern DLGPROC dlgprcChoix2Indicateur;
extern DLGPROC dlgprcVisualisationIndicateur;
extern DLGPROC dlgprcIntro;
extern DLGPROC dlgprcEpurationIndicateur;
extern DLGPROC dlgprcChoix3Indicateur;
extern DLGPROC dlgprcCreerEtat;
extern DLGPROC dlgprcModifierEtat;
extern DLGPROC dlgprcModifierEtatChoisi;
extern DLGPROC dlgprcSupprimerEtat;
extern DLGPROC dlgprcListeEtat;
extern DLGPROC dlgprcChoix4Indicateur;
extern DLGPROC dlgprcImprimerIndicateur;
extern DLGPROC dlgprcCreerGraphe;
extern DLGPROC dlgprcGraphe;
extern DLGPROC dlgprcGrapheEcran;
extern DLGPROC dlgprcGrapheAjouter;
extern DLGPROC dlgprcImprimerEtat;
extern DLGPROC dlgprcOutils1;
extern DLGPROC dlgprcAncien;
extern HDC hDc;
extern int index;
extern HWND hWnd;	   // c'est le handle de ma fenêtre (HWND : entier)
extern MSG msg;	   // messages de WINDOWS (MSG : struct)
extern WNDCLASS wndclass; // decriptif de la fenêtre (WNDCLASS : struct )
extern HMENU menu;
extern int debut;
extern struct tagOFSTRUCT OfStruct;
extern int hCentre;
extern int hSection;
extern int hGroupe;
extern int hIndicateur;
extern int hEtat;
extern HBITMAP hBitmap;
extern HDC hdc;
extern int idroite;
extern char szMsg[20];
extern char szMessage[20];
extern HDC hdcPrn;
extern short xPage,yPage;
extern int x;
extern int y;
extern int Pas;
#define NB	20*12
extern int points[10][NB];
extern int ipoints;
extern int m;
extern int depth;
extern int style;
extern int NBE;
extern struct graphe
{
	char Nom[10][20];
    int points[10][NB];
    int forme[10];
}Graphe;
extern float pg;
extern float h;
extern float ecart;
extern float plus;
extern int MaxX;
extern int MaxY;
extern char Courbe[20];
extern char ModuloX[20];
extern char ModuloY[20];
extern char EchelleX[20];
extern char EchelleY[20];
extern char Hauteur[20];
extern char DepuisMois[20];
extern char DepuisAnnee[20];
extern char JusquaMois[20];
extern char JusquaAnnee[20];
extern HANDLE hFontTitre;
extern HANDLE hFontAnnee;
extern HANDLE hFontValeur;
extern HANDLE hFontDate;
extern LOGFONT FontTitre;
extern LOGFONT FontAnnee;
extern LOGFONT FontValeur;
extern LOGFONT FontDate;
extern int nn;
extern int j;
extern int pt;
extern int nb;
extern int m1;
extern int m2;
extern WORD num;
extern char Maxi[20];
extern char Mini[20];
extern char Titre[80];
extern PRINTDLG pd;
extern int max;
extern char chemin[200];

//--------------------
BOOL CALLBACK CentreParamDlgProc(HWND hWndDlg,UINT Message,WPARAM wParam,LPARAM lParam);

BOOL CALLBACK CreerSectionDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK ModifierSectionDlgProc(HWND hWndDlg21,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK ModifierSectionChoisieDlgProc(HWND hWndDlg22,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK SupprimerSectionDlgProc(HWND hWndDlg3,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK ListeSectionDlgProc(HWND hWndDlg4,UINT Message,WPARAM wParam,LPARAM lParam);

BOOL CALLBACK CreerGroupeDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK ModifierGroupeDlgProc(HWND hWndDlg21,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK ModifierGroupeChoisiDlgProc(HWND hWndDlg22,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK SupprimerGroupeDlgProc(HWND hWndDlg3,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK ListeGroupeDlgProc(HWND hWndDlg4,UINT Message,WPARAM wParam,LPARAM lParam);

BOOL CALLBACK UtilisateurDlgProc(HWND hWndDlg8,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK MotDePasseDlgProc(HWND hWndDlg8,UINT Message,WPARAM wParam,LPARAM lParam);

BOOL CALLBACK CreerIndicateurDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK ModifierIndicateurDlgProc(HWND hWndDlg21,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK ModifierIndicateurChoisiDlgProc(HWND hWndDlg22,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK SupprimerIndicateurDlgProc(HWND hWndDlg3,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK ListeIndicateurDlgProc(HWND hWndDlg4,UINT Message,WPARAM wParam,LPARAM lParam);

BOOL CALLBACK SaisieIndicateurDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK ChoixIndicateurDlgProc(HWND hWndDlg,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK Choix2IndicateurDlgProc(HWND hWndDlg,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK VisualisationIndicateurDlgProc(HWND hWndDlg,UINT Message,WPARAM wParam,LPARAM lParam);
void DrawBitmap(HDC hdc,HBITMAP hBitmap,short xStart,short YStart);
BOOL CALLBACK IntroDlgProc(HWND hWndDlg,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK EpurationIndicateurDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK Choix3IndicateurDlgProc(HWND hWndDlg,UINT Message,WPARAM wParam,LPARAM lParam);

BOOL CALLBACK Choix4IndicateurDlgProc(HWND hWndDlg,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK ImprimerIndicateurDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam);

BOOL CALLBACK CreerEtatDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK ModifierEtatDlgProc(HWND hWndDlg21,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK ModifierEtatChoisiDlgProc(HWND hWndDlg22,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK SupprimerEtatDlgProc(HWND hWndDlg3,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK ListeEtatDlgProc(HWND hWndDlg4,UINT Message,WPARAM wParam,LPARAM lParam);

BOOL CALLBACK CreerGrapheDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK GrapheDlgProc(HWND hWndDlg2,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK GrapheEcranDlgProc(HWND hWndDlg3,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK GrapheAjouterDlgProc(HWND hWndDlg4,UINT Message,WPARAM wParam,LPARAM lParam);

BOOL CALLBACK ImprimerEtatDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam);
BOOL CALLBACK Outils1DlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam);

int NombreSection(void);
void CreerSection2(HWND hWndDlg1,char *Nom,char *NomResp,char *MotDePasse);
struct Section *DerniereSection(void);

int NombreGroupe(void);
void CreerGroupe2(HWND hWndDlg1,char *Nom,char *NomResp,char *NomSection,char *MotDePasse);
struct Groupe *DernierGroupe(void);

int NombreIndicateur(void);
void CreerIndicateur2(HWND hWndDlg1,char *Nom,char *Libelle,char *Utilisateur,struct Valeur Valeur[NB_ANNEE]);
struct Indicateur *DernierIndicateur(void);

int NombreEtat(void);
void CreerEtat2(HWND hWndDlg1,char *Nom,char *Utilisateur,struct Indic Indicateur[NB_INDICATEUR]);
struct Etat *DernierEtat(void);

void AxeX(HDC hdc,int x,int y,int longueur);
void AxeY(HDC hdc,int x,int y,int hauteur);
void TraceAxe(HDC hdc,int x1,int y1,int x2,int y2);
void AffX(HDC hdc,float x1,float y1,float x2,float y2,float nombre_element,int modulo,int MoisDebut,int AnneeDebut,int printer);
void AffY(HDC hdc,float x1,float y1,float x2,float y2,float nombre_element,int modulo,int printer);
void AffCourbe(HDC hdc,int points[],float x1,float y1,float x2,float y2,float nombre_element,float pg,int forme,int lenumero);

int MoisToNombre(char *an);
char *NombreToMois(int n);
int PlusGrand(int *t,int n);
int PlusPetit(int *t,int n);




//--------------------
BOOL CALLBACK Outils1DlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			sprintf(ch,"------------ LES DIFFERENTES SECTIONS ------------");
			SendDlgItemMessage(hWndDlg1,LISTE,LB_ADDSTRING,0,(LONG)ch);
			s=ListeSection;
			while( s )
			{
            	sprintf(ch,"--- %s --- %s ---",s->Nom,s->MotDePasse);
				SendDlgItemMessage(hWndDlg1,LISTE,LB_ADDSTRING,0,(LONG)ch);
				s=s->suivant;
            }
			sprintf(ch,"------------  LES DIFFERENTS GROUPES  ------------");
			SendDlgItemMessage(hWndDlg1,LISTE,LB_ADDSTRING,0,(LONG)ch);
			g=ListeGroupe;
			while( g )
			{
				sprintf(ch,"--- %s --- %s ---",g->Nom,g->MotDePasse);
				SendDlgItemMessage(hWndDlg1,LISTE,LB_ADDSTRING,0,(LONG)ch);
				g=g->suivant;
            }
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg1,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case QUITTER:
					EndDialog(hWndDlg1,FALSE);
					break;
            }
			break;
		default:
			break;
	}
	return(NULL);
}


BOOL CALLBACK ImprimerEtatDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam)
{
	struct date date;
	switch(Message)
	{
		case WM_INITDIALOG:
			SetDlgItemText(hWndDlg1,DEPUISANNEE,"1994");
			e=ListeEtat;
            if( ListeEtat!=NULL )
				SetDlgItemText(hWndDlg1,NOM_ETAT,e->Nom);
			else
				SetDlgItemText(hWndDlg1,NOM_ETAT,"");
			while( e )
			{
				SendDlgItemMessage(hWndDlg1,NOM_ETAT,CB_ADDSTRING,0,(LONG)e->Nom);
				e=e->suivant;
            }
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg1,TRUE);
			break;
		case WM_HSCROLL:
		{
			WORD num;
			num=GetWindowWord(HIWORD(lParam),GWW_ID);
			switch(num)
			{
				case DEPUISANNEEPLUSMOINS:
					switch(wParam)
					{
							case SB_LINERIGHT:
								GetDlgItemText(hWndDlg1,DEPUISANNEE,DepuisAnnee,20);
								GetDlgItemText(hWndDlg1,JUSQUAANNEE,JusquaAnnee,20);
								n=atoi(DepuisAnnee);
								n++;
								if( n>=2010 )
									n=2009;
								sprintf(DepuisAnnee,"%d",n);
								SetDlgItemText(hWndDlg1,DEPUISANNEE,DepuisAnnee);
								break;
							case SB_LINELEFT:
								GetDlgItemText(hWndDlg1,DEPUISANNEE,DepuisAnnee,20);
								n=atoi(DepuisAnnee);
								n--;
								if( n<=1990 )
									n=1990;
								sprintf(DepuisAnnee,"%d",n);
								SetDlgItemText(hWndDlg1,DEPUISANNEE,DepuisAnnee);
							break;
					}
					break;
			}
			break;
        }
		case WM_COMMAND:
			switch(wParam)
			{
				case IMPRIMER:
					GetDlgItemText(hWndDlg1,DEPUISANNEE,DepuisAnnee,20);
					GetDlgItemText(hWndDlg1,NOM_ETAT,Nom,20);
					if( strlen(Nom)==0 )
                    {
						MessageBox(hWndDlg1,"Veuillez recommencer !","Erreur sur le nom de l'état",MB_OK);
						break;
					}
					Trouve=FALSE;
					e=ListeEtat;
					while( e )
					{
						if( !strcmp(Nom,e->Nom) )
						{
							Trouve=FALSE;
							break;
						}
						e=e->suivant;
					}
					if( Trouve=FALSE )
					{
						MessageBox(hWndDlg1,"Cet état n'existe pas !","Erreur",MB_OK);
						break;
					}
					n1=atoi(DepuisAnnee);
					if( NBE<0 )
						NBE=0;
						memset(&pd,0,sizeof(PRINTDLG));
						pd.lStructSize=sizeof(PRINTDLG);
						pd.hwndOwner=hWndDlg1;
						pd.Flags=PD_RETURNDC;
						if( PrintDlg(&pd)!=0 )
                        {
							hdcPrn=pd.hDC;
							xPage=GetDeviceCaps(hdcPrn,HORZRES);
							yPage=GetDeviceCaps(hdcPrn,VERTRES);
							double xx=(double)GetDeviceCaps(hdcPrn,HORZRES)/3000.0;
							double yy=(double)GetDeviceCaps(hdcPrn,VERTRES)/3000.0;
							ecart=xPage/16;
							FontValeur.lfHeight=50*yy;
							FontValeur.lfWidth=18*xx;
							FontValeur.lfEscapement=0;
							FontValeur.lfOrientation=0;
							FontValeur.lfWeight=FW_BOLD;
							FontValeur.lfItalic=0;
							FontValeur.lfUnderline=0;
							FontValeur.lfStrikeOut=0;
							FontValeur.lfCharSet=ANSI_CHARSET;
							FontValeur.lfOutPrecision=OUT_DEFAULT_PRECIS;
							FontValeur.lfClipPrecision=CLIP_DEFAULT_PRECIS;
							FontValeur.lfQuality=PROOF_QUALITY;
							FontValeur.lfPitchAndFamily=VARIABLE_PITCH|FF_ROMAN;
                            lstrcpy(FontValeur.lfFaceName,"Times New Roman");
							FontTitre=FontValeur;
							FontTitre.lfHeight=120*yy;
							FontTitre.lfWidth=30*xx;
							FontAnnee=FontValeur;
							FontAnnee.lfWeight=FW_NORMAL;
							FontAnnee.lfItalic=1;
							FontAnnee.lfUnderline=1;
							FontDate=FontValeur;
                            FontDate.lfWeight=FW_NORMAL;
							hFontValeur=CreateFontIndirect(&FontValeur);
							hFontTitre=CreateFontIndirect(&FontTitre);
							hFontAnnee=CreateFontIndirect(&FontAnnee);
							hFontDate=CreateFontIndirect(&FontDate);
							if( Escape(hdcPrn,STARTDOC,sizeof(szMessage)-1,szMessage,NULL)>0 )
							{
								x=100;
								y=50;
								struct date date;
                                getdate(&date);
								SelectObject(hdcPrn,hFontDate);
								sprintf(ch,"Date : %2d/%02d/%04d",date.da_day,date.da_mon,date.da_year);
								TextOut(hdcPrn,x,y,ch,strlen(ch));
								SelectObject(hdcPrn,hFontTitre);
								sprintf(ch,"Etat : %s",Nom);
								TextOut(hdcPrn,x+ecart*5,y,ch,strlen(ch));
								y+=200;
								SelectObject(hdcPrn,hFontAnnee);
								sprintf(ch,"Année : %d",n1);
								TextOut(hdcPrn,x,y,ch,strlen(ch));
								y+=100;
                                x=4*ecart;
								for( i=0 ; i<12 ; i++ )
                                {
									SelectObject(hdcPrn,hFontDate);
									TextOut(hdcPrn,x+25,y,NombreToMois(i),strlen(NombreToMois(i)));
                                    x+=ecart;
								}
								x=100;
                                y+=100;
								for( i=0 ; i<NB_INDICATEUR ; i++ )
								{
									Trouve=FALSE;
									in=ListeIndicateur;
									while( in )
									{
										if( !strcmp(in->Nom,e->Indicateur[i].Nom) )
										{
											Trouve=TRUE;
											break;
										}
										in=in->suivant;
									}
									if( Trouve==TRUE )
                                    {
										SelectObject(hdcPrn,hFontValeur);
                                        x=ecart;
										sprintf(ch,"%s",in->Nom);
										TextOut(hdcPrn,x,y,ch,strlen(ch));
										if( e->Indicateur[i].Options[0]=='1' )
                                        {
											SelectObject(hdcPrn,hFontValeur);
                                            MoveTo(hdcPrn,0,y-25);
											LineTo(hdcPrn,xPage,y-25);
											MoveTo(hdcPrn,0,y-25);
											LineTo(hdcPrn,0,y+100-25);
											MoveTo(hdcPrn,xPage-1,y-25);
											LineTo(hdcPrn,xPage-1,y+100-25);
											x=50; //ecart;
											sprintf(ch,"%s",in->Nom);
                                            strcat(ch,"  (VMR)");
											TextOut(hdcPrn,x,y,ch,strlen(ch));
											x=4*ecart;
											for( j=0 ; j<12 ; j++ )
											{
												MoveTo(hdcPrn,x-25,y-25);
												LineTo(hdcPrn,x-25,y+100-25);
												sprintf(ch,"%3.2f",in->Valeur[n1-1990].r[j]);
												TextOut(hdcPrn,x,y,ch,strlen(ch));
												x+=ecart;
											}
											y+=100;
										}
										if( e->Indicateur[i].Options[1]=='1' )
                                        {
											SelectObject(hdcPrn,hFontValeur);
											MoveTo(hdcPrn,0,y-25);
                                            LineTo(hdcPrn,xPage,y-25);
											MoveTo(hdcPrn,0,y-25);
											LineTo(hdcPrn,0,y+100-25);
											MoveTo(hdcPrn,xPage-1,y-25);
											LineTo(hdcPrn,xPage-1,y+100-25);
											x=50; //ecart;
											sprintf(ch,"%s",in->Nom);
											strcat(ch,"  (VMP)");
											TextOut(hdcPrn,x,y,ch,strlen(ch));
											x=4*ecart;
											for( j=0 ; j<12 ; j++ )
											{
												MoveTo(hdcPrn,x-25,y-25);
												LineTo(hdcPrn,x-25,y+100-25);
												sprintf(ch,"%3.2f",in->Valeur[n1-1990].p[j]);
												TextOut(hdcPrn,x,y,ch,strlen(ch));
												x+=ecart;
											}
											y+=100;
										}
										if( e->Indicateur[i].Options[2]=='1' )
										{
											int jj;
											float tab[20*12];
                                            pt=0;
											for( jj=0 ; jj<20; jj++ )
											{
												for( j=0 ; j<12 ; j++ )
												{
													tab[pt]=in->Valeur[jj].r[j];
                                                    pt++;
												}
											}
											SelectObject(hdcPrn,hFontValeur);
											MoveTo(hdcPrn,0,y-25);
                                            LineTo(hdcPrn,xPage,y-25);
											MoveTo(hdcPrn,0,y-25);
											LineTo(hdcPrn,0,y+100-25);
											MoveTo(hdcPrn,xPage-1,y-25);
											LineTo(hdcPrn,xPage-1,y+100-25);
											x=50; //ecart;
											sprintf(ch,"%s",in->Nom);
											strcat(ch,"  (MMR)");
											TextOut(hdcPrn,x,y,ch,strlen(ch));
											x=4*ecart;
											for( j=0 ; j<12 ; j++ )
											{
												MoveTo(hdcPrn,x-25,y-25);
												LineTo(hdcPrn,x-25,y+100-25);
												if( n1==1990 )
                                                {
													sprintf(ch,"/");
												}
												else
												{
													float som=0;
													for( jj=0 ; jj<12 ; jj++ )
													{
														som+=tab[(n1-1-1990)*12+j+jj];
													}
	   	                                             som/=12;
													sprintf(ch,"%3.2f",som); //in->Valeur[n1-1990].p[j]);
                                            	}
												TextOut(hdcPrn,x,y,ch,strlen(ch));
												x+=ecart;
											}
											y+=100;
										}
										if( e->Indicateur[i].Options[3]=='1' )
										{
											int jj;
											float tab[20*12];
                                            pt=0;
											for( jj=0 ; jj<20; jj++ )
											{
												for( j=0 ; j<12 ; j++ )
												{
													tab[pt]=in->Valeur[jj].p[j];
                                                    pt++;
												}
											}
											SelectObject(hdcPrn,hFontValeur);
											MoveTo(hdcPrn,0,y-25);
                                            LineTo(hdcPrn,xPage,y-25);
											MoveTo(hdcPrn,0,y-25);
											LineTo(hdcPrn,0,y+100-25);
											MoveTo(hdcPrn,xPage-1,y-25);
											LineTo(hdcPrn,xPage-1,y+100-25);
											x=50; //ecart;
											sprintf(ch,"%s",in->Nom);
											strcat(ch,"  (MMP)");
											TextOut(hdcPrn,x,y,ch,strlen(ch));
											x=4*ecart;
											for( j=0 ; j<12 ; j++ )
											{
												MoveTo(hdcPrn,x-25,y-25);
												LineTo(hdcPrn,x-25,y+100-25);
												if( n1==1990 )
                                                {
													sprintf(ch,"/");
												}
												else
												{
													float som=0;
													for( jj=0 ; jj<12 ; jj++ )
													{
														som+=tab[(n1-1-1990)*12+j+jj];
													}
	   	                                             som/=12;
													sprintf(ch,"%3.2f",som); //in->Valeur[n1-1990].p[j]);
                                            	}
												TextOut(hdcPrn,x,y,ch,strlen(ch));
												x+=ecart;
											}
											y+=100;
										}
										if( e->Indicateur[i].Options[4]=='1' )
										{
											int jj;
											float tab[20*12];
                                            pt=0;
											for( jj=0 ; jj<20; jj++ )
											{
												for( j=0 ; j<12 ; j++ )
												{
													tab[pt]=in->Valeur[jj].r[j];
                                                    pt++;
												}
											}
											SelectObject(hdcPrn,hFontValeur);
											MoveTo(hdcPrn,0,y-25);
                                            LineTo(hdcPrn,xPage,y-25);
											MoveTo(hdcPrn,0,y-25);
											LineTo(hdcPrn,0,y+100-25);
											MoveTo(hdcPrn,xPage-1,y-25);
											LineTo(hdcPrn,xPage-1,y+100-25);
											x=50; //ecart;
											sprintf(ch,"%s",in->Nom);
											strcat(ch,"  (CDR)");
											TextOut(hdcPrn,x,y,ch,strlen(ch));
											x=4*ecart;
											for( j=0 ; j<12 ; j++ )
											{
												MoveTo(hdcPrn,x-25,y-25);
												LineTo(hdcPrn,x-25,y+100-25);
												if( n1==1990 )
                                                {
													sprintf(ch,"/");
												}
												else
												{
													float som=0;
													for( jj=0 ; jj<12 ; jj++ )
													{
														som+=tab[(n1-1-1990)*12+j+jj];
													}
													sprintf(ch,"%3.2f",som); //in->Valeur[n1-1990].p[j]);
                                            	}
												TextOut(hdcPrn,x,y,ch,strlen(ch));
												x+=ecart;
											}
											y+=100;
										}
										if( e->Indicateur[i].Options[5]=='1' )
										{
											int jj;
											float tab[20*12];
                                            pt=0;
											for( jj=0 ; jj<20; jj++ )
											{
												for( j=0 ; j<12 ; j++ )
												{
													tab[pt]=in->Valeur[jj].p[j];
                                                    pt++;
												}
											}
											SelectObject(hdcPrn,hFontValeur);
											MoveTo(hdcPrn,0,y-25);
                                            LineTo(hdcPrn,xPage,y-25);
											MoveTo(hdcPrn,0,y-25);
											LineTo(hdcPrn,0,y+100-25);
											MoveTo(hdcPrn,xPage-1,y-25);
											LineTo(hdcPrn,xPage-1,y+100-25);
											x=50; //ecart;
											sprintf(ch,"%s",in->Nom);
											strcat(ch,"  (CDP)");
											TextOut(hdcPrn,x,y,ch,strlen(ch));
											x=4*ecart;
											for( j=0 ; j<12 ; j++ )
											{
												MoveTo(hdcPrn,x-25,y-25);
												LineTo(hdcPrn,x-25,y+100-25);
												if( n1==1990 )
                                                {
													sprintf(ch,"/");
												}
												else
												{
													float som=0;
													for( jj=0 ; jj<12 ; jj++ )
													{
														som+=tab[(n1-1-1990)*12+j+jj];
													}
													sprintf(ch,"%3.2f",som); //in->Valeur[n1-1990].p[j]);
                                            	}
												TextOut(hdcPrn,x,y,ch,strlen(ch));
												x+=ecart;
											}
											y+=100;
										}
										if( e->Indicateur[i].Options[6]=='1' )
                                        {
											SelectObject(hdcPrn,hFontValeur);
                                            MoveTo(hdcPrn,0,y-25);
                                            LineTo(hdcPrn,xPage,y-25);
											MoveTo(hdcPrn,0,y-25);
											LineTo(hdcPrn,0,y+100-25);
											MoveTo(hdcPrn,xPage-1,y-25);
											LineTo(hdcPrn,xPage-1,y+100-25);
											x=50; //ecart;
											sprintf(ch,"%s",in->Nom);
											strcat(ch,"  (EV)");
											TextOut(hdcPrn,x,y,ch,strlen(ch));
											x=4*ecart;
											for( j=0 ; j<12 ; j++ )
											{
												MoveTo(hdcPrn,x-25,y-25);
												LineTo(hdcPrn,x-25,y+100-25);
												sprintf(ch,"%3.2f",in->Valeur[n1-1990].p[j]-in->Valeur[n1-1990].r[j]);
												TextOut(hdcPrn,x,y,ch,strlen(ch));
												x+=ecart;
											}
											y+=100;
										}
									}
									MoveTo(hdcPrn,0,y-25);
									LineTo(hdcPrn,xPage,y-25);
									if( y>yPage )
                                    {
                                    	goto finpage;
									}
								}
								finpage:
								if( Escape(hdcPrn,NEWFRAME,0,NULL,NULL)>0)
									Escape(hdcPrn,ENDDOC,0,NULL,NULL);
							}
							SelectObject(hdcPrn,GetStockObject(SYSTEM_FONT));
							DeleteObject(hFontValeur);
							DeleteObject(hFontTitre);
							DeleteObject(hFontAnnee);
							DeleteDC(hdcPrn);
						}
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



int PlusGrand(int *t,int n)
{
	int max=t[0];
	int i;
	for( i=1 ; i<n ; i++ )
	{
		if( t[i]>max )
			max=t[i];
	}
	return(max);
}

int PlusPetit(int *t,int n)
{
	int min=t[0];
	int i;
	for( i=1 ; i<n ; i++ )
	{
		if( t[i]<min )
			min=t[i];
	}
	return(min);
}

void TraceAxe(HDC hdc,int x1,int y1,int x2,int y2)
{
	AxeX(hdc,x1+40,y2-40,x2-x1-40-40);
	AxeY(hdc,x1+40,y2-40,y2-y1-40-40);
}

void AxeX(HDC hdc,int x,int y,int longueur)
{
	MoveTo(hdc,x,y);
	LineTo(hdc,x+longueur,y);
}

void AxeY(HDC hdc,int x,int y,int hauteur)
{
	MoveTo(hdc,x,y);
	LineTo(hdc,x,y-hauteur);
}

void AffCourbe(HDC hdc,int points[],float x1,float y1,float x2,float y2,float nombre_element,float pg,int forme,int lenumero)
{
	int i;
	char ch[20];
	float x=x1+40;
	float y=y2-40;
	float ecart;
	float plus;
	if( nombre_element==0 )
    	nombre_element=1;
	if( pg==0 )
		pg=1;
	ecart=(x2-x1-40-40)/nombre_element;
	plus=(y2-y1-40-40)/pg;
	MoveTo(hdc,x,y);
	for( i=0 ; i<nombre_element ; i++ )
	{
		switch(forme)
		{
			case 1: Rectangle(hdc,x-1,y-points[i]*plus-1,x+1,y-points[i]*plus+1);
				break;
			case 2: LineTo(hdc,x,y-points[i]*plus);
				break;
			case 3: LineTo(hdc,x,y-points[i]*plus);
					Rectangle(hdc,x-1,y-points[i]*plus-1,x+1,y-points[i]*plus+1);
				break;
			case 4:	LineTo(hdc,x,y-points[i]*plus);
				break;
			case 5:	//Rectangle(hdc,x,y-points[i]*plus,x+ecart+1,y);
					LineTo(hdc,x,y-points[i]*plus);
					LineTo(hdc,x+ecart,y-points[i]*plus);
                    LineTo(hdc,x+ecart,y);
				break;
			default:
					//Rectangle(hdc,x,y-points[i]*plus,x+ecart+1,y);
					LineTo(hdc,x,y-points[i]*plus);
					LineTo(hdc,x+ecart,y-points[i]*plus);
					LineTo(hdc,x+ecart,y);
				break;
		}
		x+=ecart;
		if( forme!=2 && forme !=3 )
			MoveTo(hdc,x,y);
	}
    sprintf(ch,"%d",lenumero);
	TextOut(hdc,x-ecart,y-points[i-1]*plus,ch,strlen(ch));
}

void AffX(HDC hdc,float x1,float y1,float x2,float y2,float nombre_element,int modulo,int MoisDebut,int AnneeDebut,int printer)
{
	int i;
	char ch[20];
	float x=x1+40;
	float y=y2-40;
	float ecart;
	int Mois=MoisDebut;
	if( nombre_element==0 )
		nombre_element=1;
	if( modulo==0 )
    	modulo=1;
	ecart=(x2-x1-40-40)/nombre_element;
	MoveTo(hdc,x,y);
	/* on trace les traits des x */
    
	for( i=0 ; i<nombre_element ; i++,Mois++ )
	{
		//sprintf(ch,"%2d",i);
		if( (Mois%12)==MoisDebut )
        {
			sprintf(ch,"%s%02d",NombreToMois(Mois%12),AnneeDebut<=1999 ? AnneeDebut-1900 : AnneeDebut-2000);
			AnneeDebut++;
		}
		else
			sprintf(ch,"%s",NombreToMois(Mois%12));
		if( i%modulo==0 )
		{
			if( printer==0 )
            {
				LineTo(hdc,x,y+5);
				TextOut(hdc,x-5,y+5,ch,strlen(ch));
            }
			else
            {
            	LineTo(hdc,x,y+15);
				TextOut(hdc,x-50,y+50,ch,strlen(ch));
			}
		}
		x+=ecart;
		MoveTo(hdc,x,y);
	}
}

void AffY(HDC hdc,float x1,float y1,float x2,float y2,float nombre_element,int modulo,int printer)
{
	int i;
	char ch[20];
	float x=x1+40;
	float y=y2-40;
	float ecart;
	int nbm;
	if( nombre_element==0 )
    	nombre_element=1;
	if( modulo==0 )
    	modulo=1;
	ecart=(y2-y1-40-40)/nombre_element;
	MoveTo(hdc,x,y);
	/* on trace les traits des y */

	nbm=nombre_element/modulo;
	for( i=0 ; i<nbm ; i++ )
	{
		sprintf(ch,"%4d",(int)i*modulo);
		if( printer==0 )
        {
			LineTo(hdc,x-5,y);
			TextOut(hdc,x-35,y-3,ch,strlen(ch));
        }
		else
        {
			LineTo(hdc,x-15,y);
			TextOut(hdc,x-180,y-20,ch,strlen(ch));
        }
		y=y2-40-(i+1)*modulo*ecart;
		MoveTo(hdc,x,y);
	}
}


BOOL CALLBACK GrapheDlgProc(HWND hWndDlg2,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
        	ipoints=0;
			SetDlgItemText(hWndDlg2,GRAPHE_NOM,"");
			SetDlgItemText(hWndDlg2,GRAPHE_NOM_SOURCE,"");
			CheckDlgButton(hWndDlg2,IVMR,1);
			CheckDlgButton(hWndDlg2,IVMP,0);
			CheckDlgButton(hWndDlg2,IETAT,0);
			in=ListeIndicateur;
			while( in )
			{
				SendDlgItemMessage(hWndDlg2,LISTE,LB_ADDSTRING,0,(LONG)in->Nom);
				in=in->suivant;
            }
			return(TRUE);
		case WM_COMMAND:
			switch(wParam)
			{
				case LISTE:
					switch(HIWORD(lParam))
					{
						case LBN_DBLCLK:
							index=SendDlgItemMessage(hWndDlg2,LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
							{
								SendDlgItemMessage(hWndDlg2,LISTE,LB_GETTEXT,index,(LONG)Nom);
							}
							SetDlgItemText(hWndDlg2,GRAPHE_NOM_SOURCE,Nom);
							SendMessage(hWndDlg2,WM_COMMAND,OK,0L);
							break;
						case LBN_SELCHANGE:
							index=SendDlgItemMessage(hWndDlg2,LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
							{
								SendDlgItemMessage(hWndDlg2,LISTE,LB_GETTEXT,index,(LONG)Nom);
							}
							SetDlgItemText(hWndDlg2,GRAPHE_NOM_SOURCE,Nom);
							break;
					}
                    break;
				case IVMR:
					CheckRadioButton(hWndDlg2,IVMR,IETAT,IVMR);
					SendDlgItemMessage(hWndDlg2,LISTE,LB_RESETCONTENT,0,0L);
					in=ListeIndicateur;
					while( in )
					{
						SendDlgItemMessage(hWndDlg2,LISTE,LB_ADDSTRING,0,(LONG)in->Nom);
						in=in->suivant;
					}
					break;
				case IVMP:
					CheckRadioButton(hWndDlg2,IVMR,IETAT,IVMP);
					SendDlgItemMessage(hWndDlg2,LISTE,LB_RESETCONTENT,0,0L);
					in=ListeIndicateur;
					while( in )
					{
						SendDlgItemMessage(hWndDlg2,LISTE,LB_ADDSTRING,0,(LONG)in->Nom);
						in=in->suivant;
					}
					break;
				case IETAT:
					CheckRadioButton(hWndDlg2,IVMR,IETAT,IETAT);
					SendDlgItemMessage(hWndDlg2,LISTE,LB_RESETCONTENT,0,0L);
					e=ListeEtat;
					while( e )
					{
						SendDlgItemMessage(hWndDlg2,LISTE,LB_ADDSTRING,0,(LONG)e->Nom);
						e=e->suivant;
					}
					break;
				case OK:
					GetDlgItemText(hWndDlg2,GRAPHE_NOM_SOURCE,Nom,20);
					if( strlen(Nom)==0 )
					{
						MessageBox(hWndDlg2,"Vous n'avez pas mentionné le nom de la source","Erreur",MB_OK);
						break;
                    }
					if( IsDlgButtonChecked(hWndDlg2,IVMR)==0 && IsDlgButtonChecked(hWndDlg2,IVMP)==0 && IsDlgButtonChecked(hWndDlg2,IETAT)==0 )
					{
						MessageBox(hWndDlg2,"Vous n'avez pas mentionné le type de la source !","Erreur",MB_OK);
						break;
					}
					if( IsDlgButtonChecked(hWndDlg2,IVMR)==1 || IsDlgButtonChecked(hWndDlg2,IVMP)==1 )
					{
						Trouve=FALSE;
						in=ListeIndicateur;
						while( in )
						{
							if( !strcmp(in->Nom,Nom) )
							{
								Trouve=TRUE;
								break;
                            }
							in=in->suivant;
						}
						if( Trouve==TRUE )
						{
							if( IsDlgButtonChecked(hWndDlg2,IVMR)==1 )
							{
                            	pt=0;
								for( i=0 ; i<20; i++ )
								{
									for( j=0 ; j<12 ; j++,pt++ )
									{
										points[ipoints][pt]=in->Valeur[i].r[j];
   		            				}
								}
							}
							if( IsDlgButtonChecked(hWndDlg2,IVMP)==1 )
							{
                            	pt=0;
								for( i=0 ; i<20; i++ )
								{
									for( j=0 ; j<12 ; j++,pt++ )
									{
										points[ipoints][pt]=in->Valeur[i].p[j];
   		            				}
								}
							}
                            ipoints++;
							EndDialog(hWndDlg2,TRUE);
							DialogBox(hInst,MAKEINTRESOURCE(DIALOG_GRAPHE_CREATION),hWnd,dlgprcCreerGraphe);
						}
						else
						{
							MessageBox(hWndDlg2,"Ce indicateur n'existe pas !","Erreur",MB_OK);
						}
                    }
					if( IsDlgButtonChecked(hWndDlg2,IETAT)==1 )
					{
						e=ListeEtat;
						Trouve=FALSE;
						while( e )
						{
							if( !strcmp(e->Nom,Nom) )
							{
								Trouve=TRUE;
								break;
                            }
							e=e->suivant;
						}
						if( Trouve==TRUE )
						{
							for( n=0 ; n<NB_INDICATEUR ; n++ )
							{
								strcpy(Nom,e->Indicateur[n].Nom);
								in=ListeIndicateur;
								Trouve=FALSE;
								while( in )
								{
									if( !strcmp(Nom,in->Nom) )
									{
										Trouve=TRUE;
										break;
									}
									in=in->suivant;
								}
								if( Trouve==TRUE )
								{
									if( e->Indicateur[n].Options[0]=='1' )
                                    {
										pt=0;
										for( i=0 ; i<20; i++ )
										{
											for( j=0 ; j<12 ; j++,pt++ )
											{
												points[ipoints][pt]=in->Valeur[i].r[j];
   			   	         					}
										}
										ipoints++;
									}
									if( ipoints>9 )
                                    {
										EndDialog(hWndDlg2,TRUE);
										DialogBox(hInst,MAKEINTRESOURCE(DIALOG_GRAPHE_CREATION),hWnd,dlgprcCreerGraphe);
										break;
                                    }
									if( e->Indicateur[n].Options[1]=='1' )
                                    {
										pt=0;
										for( i=0 ; i<20; i++ )
										{
											for( j=0 ; j<12 ; j++,pt++ )
											{
												points[ipoints][pt]=in->Valeur[i].p[j];
   			   	         					}
										}
										ipoints++;
                                    }
									if( ipoints>9 )
									{
										EndDialog(hWndDlg2,TRUE);
										DialogBox(hInst,MAKEINTRESOURCE(DIALOG_GRAPHE_CREATION),hWnd,dlgprcCreerGraphe);
										break;
                                    }
								}
                            }
							EndDialog(hWndDlg2,TRUE);
							DialogBox(hInst,MAKEINTRESOURCE(DIALOG_GRAPHE_CREATION),hWnd,dlgprcCreerGraphe);
						}
						else
						{
							MessageBox(hWndDlg2,"Ce etat n'existe pas !","Erreur",MB_OK);
						}
                    }
					break;
				case ANNULER:
					EndDialog(hWndDlg2,FALSE);
					break;
            }
			break;
		case WM_CLOSE:
			EndDialog(hWndDlg2,TRUE);
			break;
		default:
			break;
	}
	return(NULL);
}

char *NombreToMois(int n)
{
	switch(n)
	{
		case 0:	return("Jan");
		case 1:	return("Fev");
		case 2:	return("Mar");
		case 3:	return("Avr");
		case 4:	return("Mai");
		case 5:	return("Juin");
		case 6:	return("Juil");
		case 7:	return("Aoû");
		case 8:	return("Sep");
		case 9:	return("Oct");
		case 10:return("Nov");
		case 11:return("Dec");
	}
    return("Jan");
}


int MoisToNombre(char *an)
{
	if( !strcmp(an,"Jan") )	return(0);
	if( !strcmp(an,"Fev") )	return(1);
	if( !strcmp(an,"Mar") )	return(2);
	if( !strcmp(an,"Avr") )	return(3);
	if( !strcmp(an,"Mai") )	return(4);
	if( !strcmp(an,"Juin") )return(5);
	if( !strcmp(an,"Juil") )return(6);
	if( !strcmp(an,"Aoû") )	return(7);
	if( !strcmp(an,"Sep") )	return(8);
	if( !strcmp(an,"Oct") )	return(9);
	if( !strcmp(an,"Nov") )	return(10);
	if( !strcmp(an,"Dec") )	return(11);
	return(0);
}



BOOL CALLBACK CreerGrapheDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			sprintf(Courbe,"%d",ipoints);
			SetDlgItemText(hWndDlg1,COURBE,Courbe);
			SetDlgItemText(hWndDlg1,MINI,"0");
			SetDlgItemText(hWndDlg1,MAXI,"100");
			SetDlgItemText(hWndDlg1,ECHELLEX,"6");
			SetDlgItemText(hWndDlg1,ECHELLEY,"10");
			SetDlgItemText(hWndDlg1,DEPUISMOIS,"Jan");
			SetDlgItemText(hWndDlg1,DEPUISANNEE,"1994");
			SetDlgItemText(hWndDlg1,JUSQUAMOIS,"Dec");
			SetDlgItemText(hWndDlg1,JUSQUAANNEE,"1996");
			for( i=0 ; i<10 ; i++ )
			{
				Graphe.forme[i]=2;
			}
			return(TRUE);
		case WM_PAINT:
			GetDlgItemText(hWndDlg1,COURBE,Courbe,20);
			GetDlgItemText(hWndDlg1,MAXI,Maxi,20);
			GetDlgItemText(hWndDlg1,MINI,Mini,20);
			GetDlgItemText(hWndDlg1,ECHELLEX,EchelleX,20);
			GetDlgItemText(hWndDlg1,ECHELLEY,EchelleY,20);
			GetDlgItemText(hWndDlg1,DEPUISMOIS,DepuisMois,20);
			GetDlgItemText(hWndDlg1,DEPUISANNEE,DepuisAnnee,20);
			GetDlgItemText(hWndDlg1,JUSQUAMOIS,JusquaMois,20);
			GetDlgItemText(hWndDlg1,JUSQUAANNEE,JusquaAnnee,20);
			n1=atoi(DepuisAnnee);
			n2=atoi(JusquaAnnee);
			m1=MoisToNombre(DepuisMois);
			m2=MoisToNombre(JusquaMois);
			NBE=(n2-n1)*12+m2-m1;
			if( NBE<0 )
				NBE=0;
			hdc=BeginPaint(hWndDlg1,&ps);
			GetClientRect(hWndDlg1,&rect);
			rect2=rect;
			rect2.bottom=rect.bottom-125;
			MaxX=rect2.right;
            MaxY=rect2.bottom;
			//pg=PlusGrand(points,NBE);
			TraceAxe(hdc,0,0,MaxX,MaxY);
			AffX(hdc,0,0,MaxX,MaxY,NBE,atoi(EchelleX),MoisToNombre(DepuisMois),atoi(DepuisAnnee),0);
			AffY(hdc,0,0,MaxX,MaxY,atoi(Maxi),atoi(EchelleY),0);
			for( i=0 ; i<ipoints ; i++ )
			{
				AffCourbe(hdc,&points[i][(n1-1990)*12+m1],0,0,MaxX,MaxY,NBE,atoi(Maxi),Graphe.forme[i],i+1);
			}
			EndPaint(hWndDlg1,&ps);
			break;
		case WM_HSCROLL:
		{
			num=GetWindowWord(HIWORD(lParam),GWW_ID);
			switch(num)
			{
				case COURBEPLUSMOINS:
					switch(wParam)
					{
							case SB_LINERIGHT:
								GetDlgItemText(hWndDlg1,COURBE,Courbe,20);
								n=atoi(Courbe);
								if( n>=1 && n<ipoints)
                                {
									n++;
									sprintf(Courbe,"%d",n);
									SetDlgItemText(hWndDlg1,COURBE,Courbe);
                                }
								break;
							case SB_LINELEFT:
								GetDlgItemText(hWndDlg1,COURBE,Courbe,20);
								n=atoi(Courbe);
								if( n>1 && n<=ipoints )
								{
                                	n--;
									sprintf(Courbe,"%d",n);
									SetDlgItemText(hWndDlg1,COURBE,Courbe);
                                }
							break;
					}
					break;
				case MAXIPLUSMOINS:
					switch(wParam)
					{
							case SB_LINERIGHT:
								GetDlgItemText(hWndDlg1,MAXI,Maxi,20);
								n=atoi(Maxi);
								n++;
								sprintf(Maxi,"%d",n);
								SetDlgItemText(hWndDlg1,MAXI,Maxi);
								InvalidateRect(hWndDlg1,&rect2,TRUE);
								break;
							case SB_LINELEFT:
								GetDlgItemText(hWndDlg1,MAXI,Maxi,20);
								n=atoi(Maxi);
								if( n>1 )
                                {
									n--;
									sprintf(Maxi,"%d",n);
									SetDlgItemText(hWndDlg1,MAXI,Maxi);
									InvalidateRect(hWndDlg1,&rect2,TRUE);
                                }
							break;
					}
					break;
				case ECHELLEXPLUSMOINS:
					switch(wParam)
					{
							case SB_LINERIGHT:
								GetDlgItemText(hWndDlg1,ECHELLEX,EchelleX,20);
								n=atoi(EchelleX);
								n++;
								sprintf(EchelleX,"%d",n);
								SetDlgItemText(hWndDlg1,ECHELLEX,EchelleX);
								InvalidateRect(hWndDlg1,&rect2,TRUE);
								break;
							case SB_LINELEFT:
								GetDlgItemText(hWndDlg1,ECHELLEX,EchelleX,20);
								n=atoi(EchelleX);
								if( n>1 )
                                {
									n--;
									sprintf(EchelleX,"%d",n);
									SetDlgItemText(hWndDlg1,ECHELLEX,EchelleX);
									InvalidateRect(hWndDlg1,&rect2,TRUE);
                                }
							break;
					}
					break;
				case ECHELLEYPLUSMOINS:
					switch(wParam)
					{
							case SB_LINERIGHT:
								GetDlgItemText(hWndDlg1,ECHELLEY,EchelleY,20);
								n=atoi(EchelleY);
								n++;
								sprintf(EchelleY,"%d",n);
								SetDlgItemText(hWndDlg1,ECHELLEY,EchelleY);
								InvalidateRect(hWndDlg1,&rect2,TRUE);
								break;
							case SB_LINELEFT:
								GetDlgItemText(hWndDlg1,ECHELLEY,EchelleY,20);
								n=atoi(EchelleY);
								if( n>1 )
                                {
									n--;
									sprintf(EchelleY,"%d",n);
									SetDlgItemText(hWndDlg1,ECHELLEY,EchelleY);
									InvalidateRect(hWndDlg1,&rect2,TRUE);
                                }
							break;
					}
					break;
				case DEPUISMOISPLUSMOINS:
					switch(wParam)
					{
							case SB_LINERIGHT:
								GetDlgItemText(hWndDlg1,DEPUISMOIS,DepuisMois,20);
								n=MoisToNombre(DepuisMois);
								if( n>=0 && n<=10)
                                {
									n++;
									sprintf(DepuisMois,"%s",NombreToMois(n));
									SetDlgItemText(hWndDlg1,DEPUISMOIS,DepuisMois);
									InvalidateRect(hWndDlg1,&rect2,TRUE);
                                }
								break;
							case SB_LINELEFT:
								GetDlgItemText(hWndDlg1,DEPUISMOIS,DepuisMois,20);
								n=MoisToNombre(DepuisMois);
								if( n>0 && n<=11 )
                                {
									n--;
									sprintf(DepuisMois,"%s",NombreToMois(n));
									SetDlgItemText(hWndDlg1,DEPUISMOIS,DepuisMois);
									InvalidateRect(hWndDlg1,&rect2,TRUE);
                                }
							break;
					}
					break;
				case DEPUISANNEEPLUSMOINS:
					switch(wParam)
					{
							case SB_LINERIGHT:
								GetDlgItemText(hWndDlg1,DEPUISANNEE,DepuisAnnee,20);
								GetDlgItemText(hWndDlg1,JUSQUAANNEE,JusquaAnnee,20);
								n=atoi(DepuisAnnee);
								nn=atoi(JusquaAnnee);
								if( n>=1990 && n<=2008 )
                                {
	                                n++;
									sprintf(DepuisAnnee,"%d",n);
									SetDlgItemText(hWndDlg1,DEPUISANNEE,DepuisAnnee);
									InvalidateRect(hWndDlg1,&rect2,TRUE);
                                }
								break;
							case SB_LINELEFT:
								GetDlgItemText(hWndDlg1,DEPUISANNEE,DepuisAnnee,20);
								n=atoi(DepuisAnnee);
								if( n>1990 && n<=2009 )
                                {
									n--;
									sprintf(DepuisAnnee,"%d",n);
									SetDlgItemText(hWndDlg1,DEPUISANNEE,DepuisAnnee);
									InvalidateRect(hWndDlg1,&rect2,TRUE);
                                }
							break;
					}
					break;
				case JUSQUAMOISPLUSMOINS:
					switch(wParam)
					{
							case SB_LINERIGHT:
								GetDlgItemText(hWndDlg1,JUSQUAMOIS,JusquaMois,20);
								n=MoisToNombre(JusquaMois);
								if( n>=0 && n<=10 )
                                {
									n++;
									sprintf(JusquaMois,"%s",NombreToMois(n));
									SetDlgItemText(hWndDlg1,JUSQUAMOIS,JusquaMois);
									InvalidateRect(hWndDlg1,&rect2,TRUE);
                                }
								break;
							case SB_LINELEFT:
								GetDlgItemText(hWndDlg1,JUSQUAMOIS,JusquaMois,20);
								n=MoisToNombre(JusquaMois);
								if( n>0 && n<=11 )
                                {
									n--;
									sprintf(JusquaMois,"%s",NombreToMois(n));
									SetDlgItemText(hWndDlg1,JUSQUAMOIS,JusquaMois);
									InvalidateRect(hWndDlg1,&rect2,TRUE);
                                }
							break;
					}
					break;
				case JUSQUAANNEEPLUSMOINS:
					switch(wParam)
					{
							case SB_LINERIGHT:
								GetDlgItemText(hWndDlg1,JUSQUAANNEE,JusquaAnnee,20);
								n=atoi(JusquaAnnee);
								if( n>=1990 && n<=2008 )
                                {
									n++;
									sprintf(JusquaAnnee,"%d",n);
									SetDlgItemText(hWndDlg1,JUSQUAANNEE,JusquaAnnee);
									InvalidateRect(hWndDlg1,&rect2,TRUE);
                                }
								break;
							case SB_LINELEFT:
								GetDlgItemText(hWndDlg1,JUSQUAANNEE,JusquaAnnee,20);
								n=atoi(JusquaAnnee);
								if( n>1990 && n<=2009 )
                                {
									n--;
									sprintf(JusquaAnnee,"%d",n);
									SetDlgItemText(hWndDlg1,JUSQUAANNEE,JusquaAnnee);
									InvalidateRect(hWndDlg1,&rect2,TRUE);
                                }
							break;
					}
					break;
			}
		}
		break;
		case WM_MOUSEMOVE:
			x=LOWORD(lParam);
			y=HIWORD(lParam);
			sprintf(ch,"%d",x);
            SetDlgItemText(hWndDlg1,210,ch);
			sprintf(ch,"%d",y);
            SetDlgItemText(hWndDlg1,220,ch);
			break;
		case WM_LBUTTONDOWN:
			x=LOWORD(lParam);
			y=HIWORD(lParam);
			if( x>=544 && x<=572 )
			{
				if( y>=300 && y<=326 )
				{
					// points
					GetDlgItemText(hWndDlg1,COURBE,Courbe,20);
					n=atoi(Courbe);
					Graphe.forme[n-1]=1;
					InvalidateRect(hWndDlg1,&rect2,TRUE);
                }
				if( y>=333 && y<=358 )
				{
					// lignepoints
					GetDlgItemText(hWndDlg1,COURBE,Courbe,20);
					n=atoi(Courbe);
					Graphe.forme[n-1]=3;
					InvalidateRect(hWndDlg1,&rect2,TRUE);
				}
				if( y>=365 && y<=390 )
				{
					// barre
					GetDlgItemText(hWndDlg1,COURBE,Courbe,20);
					n=atoi(Courbe);
					Graphe.forme[n-1]=5;
					InvalidateRect(hWndDlg1,&rect2,TRUE);
				}
            }
			if( x>=585 && x<=612 )
			{
				if( y>=300 && y<=326 )
				{
					// sommet
					GetDlgItemText(hWndDlg1,COURBE,Courbe,20);
					n=atoi(Courbe);
					Graphe.forme[n-1]=4;
					InvalidateRect(hWndDlg1,&rect2,TRUE);
                }
				if( y>=333 && y<=358 )
				{
					// ligne
					GetDlgItemText(hWndDlg1,COURBE,Courbe,20);
					n=atoi(Courbe);
					Graphe.forme[n-1]=2;
					InvalidateRect(hWndDlg1,&rect2,TRUE);
				}
				if( y>=365 && y<=390 )
				{
					// pleinecran
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_GRAPHE_ECRAN),hWnd,dlgprcGrapheEcran);
					SetActiveWindow(hWndDlg1);
					//InvalidateRect(hWndDlg1,&rect2,TRUE);
				}
			}
            break;
		case WM_COMMAND:
			switch(wParam)
			{
				case MAXI:
					switch(HIWORD(lParam))
					{
                    	case EN_KILLFOCUS:
							GetDlgItemText(hWndDlg1,MAXI,Maxi,20);
							n=atoi(Maxi);
							if( n>=1 )
       	 	        		{
								InvalidateRect(hWndDlg1,&rect2,TRUE);
							}
							else
							{
								n=100;
								sprintf(Maxi,"%d",n);
								SetDlgItemText(hWndDlg1,MAXI,Maxi);
								InvalidateRect(hWndDlg1,&rect2,TRUE);
							}
							break;
					}
                    break;
				case AJOUTER:
					if( ipoints>9 )
						break;
					DialogBox(hInst,MAKEINTRESOURCE(DIALOG_GRAPHE_AJOUTER),hWnd,dlgprcGrapheAjouter);
					sprintf(Courbe,"%d",ipoints);
					SetDlgItemText(hWndDlg1,COURBE,Courbe);
					SetActiveWindow(hWndDlg1);
					InvalidateRect(hWndDlg1,&rect2,TRUE);
					break;
				case SUPPRIMER:
					//celui de avant 4h
					GetDlgItemText(hWndDlg1,COURBE,Courbe,20);
					n=atoi(Courbe);
					if( n==0 )
						break;
                    /*
					if( n==ipoints-1 )
					{
						n--;
						if( n<0 )
							n=0;
                        sprintf(Courbe,"%d",n);
						SetDlgItemText(hWndDlg1,COURBE,Courbe);
					}
                    */
					for( i=n-1 ; i<ipoints ; i++ )
					{
						for( j=0 ; j<NB ; j++ )
                        {
							points[i][j]=points[i+1][j];
						}
					}
					for( i=n-1 ; i<ipoints ; i++ )
					{
						Graphe.forme[i]=Graphe.forme[i+1];
					}
					ipoints--;
                    /*
					if( ipoints<1 )
						ipoints=1;
                    */
					sprintf(Courbe,"%d",ipoints);
					SetDlgItemText(hWndDlg1,COURBE,Courbe);
					InvalidateRect(hWndDlg1,&rect2,TRUE);
					break;
				case ANNULER:
					EndDialog(hWndDlg1,TRUE);
                    break;
			}
            break;
		case WM_CLOSE:
			EndDialog(hWndDlg1,TRUE);
			break;
		default:
			break;
	}
	return(NULL);
}


BOOL CALLBACK GrapheAjouterDlgProc(HWND hWndDlg4,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			SetDlgItemText(hWndDlg4,GRAPHE_NOM_SOURCE,"");
			in=ListeIndicateur;
			while( in )
			{
				SendDlgItemMessage(hWndDlg4,LISTE,LB_ADDSTRING,0,(LONG)in->Nom);
				in=in->suivant;
            }
			CheckRadioButton(hWndDlg4,IVMR,IVMP,IVMR);
			return(TRUE);
		case WM_COMMAND:
			switch(wParam)
			{
				case IVMR:
					CheckRadioButton(hWndDlg4,IVMR,IVMP,IVMR);
					break;
				case IVMP:
					CheckRadioButton(hWndDlg4,IVMR,IVMP,IVMP);
					break;
				case LISTE:
					switch(HIWORD(lParam))
					{
						case LBN_DBLCLK:
							index=SendDlgItemMessage(hWndDlg4,LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SendDlgItemMessage(hWndDlg4,LISTE,LB_GETTEXT,index,(LONG)Nom);
							}
							SetDlgItemText(hWndDlg4,GRAPHE_NOM_SOURCE,Nom);
							SendMessage(hWndDlg4,WM_COMMAND,OK,0L);
							break;
						case LBN_SELCHANGE:
							index=SendDlgItemMessage(hWndDlg4,LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SendDlgItemMessage(hWndDlg4,LISTE,LB_GETTEXT,index,(LONG)Nom);
							}
							SetDlgItemText(hWndDlg4,GRAPHE_NOM_SOURCE,Nom);
							break;
					}
                    break;
				case OK:
					if( strlen(Nom)==0 )
					{
						MessageBox(hWndDlg4,"Vous n'avez pas mentionné le nom de la source !","Erreur",MB_OK);
						break;
					}
					if( IsDlgButtonChecked(hWndDlg4,IVMR)==0 && IsDlgButtonChecked(hWndDlg4,IVMP)==0 )
					{
						MessageBox(hWndDlg4,"Vous n'avez pas mentionné le type de la source !","Erreur",MB_OK);
						break;
					}
					in=ListeIndicateur;
                    Trouve=FALSE;
					while( in )
					{
						if( !strcmp(in->Nom,Nom) )
						{
							Trouve=TRUE;
							break;
                        }
						in=in->suivant;
					}
					if( Trouve==TRUE )
					{
						if( IsDlgButtonChecked(hWndDlg4,IVMR)==1 )
						{
                        	pt=0;
							for( i=0 ; i<20; i++ )
							{
								for( j=0 ; j<12 ; j++,pt++ )
								{
									points[ipoints][pt]=in->Valeur[i].r[j];
  		            			}
							}
						}
						if( IsDlgButtonChecked(hWndDlg4,IVMP)==1 )
						{
                        	pt=0;
							for( i=0 ; i<20; i++ )
							{
								for( j=0 ; j<12 ; j++,pt++ )
								{
									points[ipoints][pt]=in->Valeur[i].p[j];
  		            			}
							}
						}
						ipoints++;
						EndDialog(hWndDlg4,TRUE);
					}
					else
					{
						MessageBox(hWndDlg4,"Ce indicateur n'existe pas !","Erreur",MB_OK);
					}
					EndDialog(hWndDlg4,TRUE);
					break;
				case ANNULER:
					EndDialog(hWndDlg4,FALSE);
					break;
            }
			break;
		case WM_CLOSE:
			EndDialog(hWndDlg4,TRUE);
			break;
		default:
			break;
	}
	return(NULL);
}



BOOL CALLBACK GrapheEcranDlgProc(HWND hWndDlg3,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			SetDlgItemText(hWndDlg3,TITRE,Titre);
			return(TRUE);
        case WM_PAINT:
			hdc=BeginPaint(hWndDlg3,&ps);
			//SelectObject(hdc,GetStockObject(OEM_FIXED_FONT));
			GetClientRect(hWndDlg3,&rect);
			rect2=rect;
			rect2.bottom=rect.bottom;
			MaxX=rect2.right;
            MaxY=rect2.bottom;
			TraceAxe(hdc,0,0,MaxX,MaxY);
			AffX(hdc,0,0,MaxX,MaxY,NBE,atoi(EchelleX),MoisToNombre(DepuisMois),atoi(DepuisAnnee),0);
			AffY(hdc,0,0,MaxX,MaxY,atoi(Maxi),atoi(EchelleY),0);
			for( i=0 ; i<ipoints ; i++ )
            {
				AffCourbe(hdc,&points[i][(n1-1990)*12+m1],0,0,MaxX,MaxY,NBE,atoi(Maxi),Graphe.forme[i],i+1);
            }
			SelectObject(hdc,GetStockObject(SYSTEM_FONT));
			EndPaint(hWndDlg3,&ps);
			break;
		case WM_CLOSE:
			EndDialog(hWndDlg3,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case IMPRIMER:
						memset(&pd,0,sizeof(PRINTDLG));
						pd.lStructSize=sizeof(PRINTDLG);
						pd.hwndOwner=hWndDlg3;
						pd.Flags=PD_RETURNDC;
						if( PrintDlg(&pd)!=0 )
                        {
							GetDlgItemText(hWndDlg3,TITRE,Titre,80);
							//if( NULL==(hdcPrn=GetPrinterDC()))
							//	MessageBox(hWndDlg3,"Impossible d'imprimer","Erreur",MB_OK|MB_ICONEXCLAMATION);
							//else
							//{
                            hdcPrn=pd.hDC;
								xPage=GetDeviceCaps(hdcPrn,HORZRES);
								yPage=GetDeviceCaps(hdcPrn,VERTRES);
								if( Escape(hdcPrn,STARTDOC,sizeof szMessage -1,szMessage,NULL)>0 )
								{
									xPage=MaxX;
   									yPage=MaxY;
									sprintf(ch,"%s",Titre);
									TextOut(hdcPrn,200,150,ch,strlen(ch));
									MaxX=GetDeviceCaps(hdcPrn,HORZRES);
									MaxY=GetDeviceCaps(hdcPrn,VERTRES);
									//MaxX=MaxX*0.75
									MaxY=MaxY*0.9;
									TraceAxe(hdcPrn,200,400,MaxX,MaxY);
									AffX(hdcPrn,200,400,MaxX,MaxY,NBE,atoi(EchelleX),MoisToNombre(DepuisMois),atoi(DepuisAnnee),1);
									AffY(hdcPrn,200,400,MaxX,MaxY,atoi(Maxi),atoi(EchelleY),1);
									for( i=0 ; i<ipoints ; i++ )
   	                            	{
										AffCourbe(hdcPrn,&points[i][(n1-1990)*12+m1],200,400,MaxX,MaxY,NBE,atoi(Maxi),Graphe.forme[i],i+1);
									}
									finpage:
									if( Escape(hdcPrn,NEWFRAME,0,NULL,NULL)>0)
										Escape(hdcPrn,ENDDOC,0,NULL,NULL);
								}
								DeleteDC(hdcPrn);
								MaxX=xPage;
								MaxY=yPage;
							//}
                        }
					break;
				case REVENIR:
					GetDlgItemText(hWndDlg3,TITRE,Titre,80);
					EndDialog(hWndDlg3,TRUE);
                    break;
			}
			break;
		default:
			break;
	}
	return(NULL);
}



BOOL CALLBACK Choix4IndicateurDlgProc(HWND hWndDlg,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			in=ListeIndicateur;
			while( in )
			{
				SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_ADDSTRING,0,(LONG)in->Nom);
				in=in->suivant;
			}
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case INDICATEUR_LISTE:
					switch(HIWORD(lParam))
					{
						case LBN_SELCHANGE:
							index=SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SetDlgItemText(hWndDlg,INDICATEUR_NOM,Nom);
							}
							break;
						case LBN_DBLCLK:
							index=SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SetDlgItemText(hWndDlg,INDICATEUR_NOM,Nom);
								SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SendMessage(hWndDlg,WM_COMMAND,OK,0L);
							}
							break;
					}
					break;
				case OK:
                {
					GetDlgItemText(hWndDlg,INDICATEUR_NOM,Nom,20);
					in=ListeIndicateur;
                    Trouve=FALSE;
					while( in )
					{
						if( !strcmp(in->Nom,Nom) )
						{
							Trouve=TRUE;
							break;
						}
						in=in->suivant;
					}
					if( Trouve==TRUE )
					{
						//if( !strcmp(in->Utilisateur,Utilisateur) || !strcmp(Utilisateur,"administrateur") )
                        //{
							EndDialog(hWndDlg,TRUE);
							DialogBox(hInst,MAKEINTRESOURCE(DIALOG_INDICATEUR_IMPRESSION),hWnd,dlgprcImprimerIndicateur);
						//}
						//else
						//{
						//	MessageBox(hWndDlg,"Cet indicateur ne vous appartient pas !","Erreur",MB_OK);
						//}
    				}
					else
					{
						MessageBox(hWndDlg,"Impression Annulée !!!","Impression",MB_OK);
					}
				}
					break;
				case ANNULER:
                	EndDialog(hWndDlg,FALSE);
					break;
			}
			break;
		default:
			break;
	}
	return(NULL);
}


BOOL CALLBACK ImprimerIndicateurDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			CheckDlgButton(hWndDlg1,VMR,1);
			CheckDlgButton(hWndDlg1,VMP,1);
			SetDlgItemText(hWndDlg1,DEPUISMOIS,"Jan");
			SetDlgItemText(hWndDlg1,DEPUISANNEE,"1994");
			SetDlgItemText(hWndDlg1,JUSQUAMOIS,"Dec");
			SetDlgItemText(hWndDlg1,JUSQUAANNEE,"1996");
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg1,TRUE);
			break;
		case WM_HSCROLL:
		{
			WORD num;
			num=GetWindowWord(HIWORD(lParam),GWW_ID);
			switch(num)
			{
				case DEPUISMOISPLUSMOINS:
					switch(wParam)
					{
							case SB_LINERIGHT:
								GetDlgItemText(hWndDlg1,DEPUISMOIS,DepuisMois,20);
								n=MoisToNombre(DepuisMois);
								n++;
								if( n>=12 )
                                {
									n=11;
								}
								sprintf(DepuisMois,"%s",NombreToMois(n));
								SetDlgItemText(hWndDlg1,DEPUISMOIS,DepuisMois);
								break;
							case SB_LINELEFT:
								GetDlgItemText(hWndDlg1,DEPUISMOIS,DepuisMois,20);
								n=MoisToNombre(DepuisMois);
								n--;
								if( n<=0 )
                                {
                                	n=0;
								}
								sprintf(DepuisMois,"%s",NombreToMois(n));
								SetDlgItemText(hWndDlg1,DEPUISMOIS,DepuisMois);
							break;
					}
					break;
				case DEPUISANNEEPLUSMOINS:
					switch(wParam)
					{
							case SB_LINERIGHT:
								GetDlgItemText(hWndDlg1,DEPUISANNEE,DepuisAnnee,20);
								GetDlgItemText(hWndDlg1,JUSQUAANNEE,JusquaAnnee,20);
								n=atoi(DepuisAnnee);
								nn=atoi(JusquaAnnee);
                                n++;
								if( n>=2010 )
									n=2009;
								if( n>nn )
								{
									n=nn;
                                }
								sprintf(DepuisAnnee,"%d",n);
								SetDlgItemText(hWndDlg1,DEPUISANNEE,DepuisAnnee);
								break;
							case SB_LINELEFT:
								GetDlgItemText(hWndDlg1,DEPUISANNEE,DepuisAnnee,20);
								n=atoi(DepuisAnnee);
								n--;
								if( n<=1990 )
									n=1990;
								sprintf(DepuisAnnee,"%d",n);
								SetDlgItemText(hWndDlg1,DEPUISANNEE,DepuisAnnee);
							break;
					}
					break;
				case JUSQUAMOISPLUSMOINS:
					switch(wParam)
					{
							case SB_LINERIGHT:
								GetDlgItemText(hWndDlg1,JUSQUAMOIS,JusquaMois,20);
								n=MoisToNombre(JusquaMois);
								n++;
								if( n>=12 )
                                {
									n=11;
								}
								sprintf(JusquaMois,"%s",NombreToMois(n));
								SetDlgItemText(hWndDlg1,JUSQUAMOIS,JusquaMois);
								break;
							case SB_LINELEFT:
								GetDlgItemText(hWndDlg1,JUSQUAMOIS,JusquaMois,20);
								n=MoisToNombre(JusquaMois);
								n--;
								if( n<=0 )
                                {
                                	n=0;
								}
								sprintf(JusquaMois,"%s",NombreToMois(n));
								SetDlgItemText(hWndDlg1,JUSQUAMOIS,JusquaMois);
							break;
					}
					break;
				case JUSQUAANNEEPLUSMOINS:
					switch(wParam)
					{
							case SB_LINERIGHT:
								GetDlgItemText(hWndDlg1,JUSQUAANNEE,JusquaAnnee,20);
								n=atoi(JusquaAnnee);
								n++;
								if( n>=2010 )
									n=2009;
								sprintf(JusquaAnnee,"%d",n);
								SetDlgItemText(hWndDlg1,JUSQUAANNEE,JusquaAnnee);
								break;
							case SB_LINELEFT:
								GetDlgItemText(hWndDlg1,JUSQUAANNEE,JusquaAnnee,20);
								n=atoi(JusquaAnnee);
								n--;
								if( n<=1989 )
									n=1990;
								sprintf(JusquaAnnee,"%d",n);
								SetDlgItemText(hWndDlg1,JUSQUAANNEE,JusquaAnnee);
							break;
					}
					break;
			}
			break;
        }
		case WM_COMMAND:
			switch(wParam)
			{
				case VMR:
					CheckDlgButton(hWndDlg1,VMR,!IsDlgButtonChecked(hWndDlg1,VMR));
					break;
				case VMP:
					CheckDlgButton(hWndDlg1,VMP,!IsDlgButtonChecked(hWndDlg1,VMP));
					break;
				case IMPRIMER:
					if( !IsDlgButtonChecked(hWndDlg1,VMR) && !IsDlgButtonChecked(hWndDlg1,VMP) )
					{
						MessageBox(hWndDlg1,"Choisissez le(s) types(s) de valeur !","Erreur",MB_OK);
						break;
					}
					GetDlgItemText(hWndDlg1,DEPUISMOIS,DepuisMois,20);
					GetDlgItemText(hWndDlg1,DEPUISANNEE,DepuisAnnee,20);
					GetDlgItemText(hWndDlg1,JUSQUAMOIS,JusquaMois,20);
					GetDlgItemText(hWndDlg1,JUSQUAANNEE,JusquaAnnee,20);
					n1=atoi(DepuisAnnee);
					n2=atoi(JusquaAnnee);
					m1=MoisToNombre(DepuisMois);
					m2=MoisToNombre(JusquaMois);
					NBE=(n2-n1)*12+m2-m1;
					if( NBE<0 )
						NBE=0;
					if( n1>n2 )
                    {
						MessageBox(hWndDlg1,"Veuillez recommencer !","Erreur, ordre des années",MB_OK);
						break;
					}
					//if( MessageBox(hWndDlg1,"Voulez-vous confirmer ?","Confirmation",MB_OKCANCEL)==IDOK )
					//{
						memset(&pd,0,sizeof(PRINTDLG));
						pd.lStructSize=sizeof(PRINTDLG);
						pd.hwndOwner=hWndDlg1;
						pd.Flags=PD_RETURNDC;
						if( PrintDlg(&pd)!=0 )
                        {
							//if( NULL==(hdcPrn=GetPrinterDC()))
							//	MessageBox(hWndDlg1,"Impossible d'imprimer","Erreur",MB_OK|MB_ICONEXCLAMATION);
							//else
							//{
                            hdcPrn=pd.hDC;
							xPage=GetDeviceCaps(hdcPrn,HORZRES);
							yPage=GetDeviceCaps(hdcPrn,VERTRES);
							double xx=(double)GetDeviceCaps(hdcPrn,HORZRES)/3000.0;
							double yy=(double)GetDeviceCaps(hdcPrn,VERTRES)/3000.0;
							ecart=xPage/13;
							FontValeur.lfHeight=50*yy;
							FontValeur.lfWidth=18*xx;
							FontValeur.lfEscapement=0;
							FontValeur.lfOrientation=0;
							FontValeur.lfWeight=FW_BOLD;
							FontValeur.lfItalic=0;
							FontValeur.lfUnderline=0;
							FontValeur.lfStrikeOut=0;
							FontValeur.lfCharSet=ANSI_CHARSET;
							FontValeur.lfOutPrecision=OUT_DEFAULT_PRECIS;
							FontValeur.lfClipPrecision=CLIP_DEFAULT_PRECIS;
							FontValeur.lfQuality=PROOF_QUALITY;
							FontValeur.lfPitchAndFamily=VARIABLE_PITCH|FF_ROMAN;
                            lstrcpy(FontValeur.lfFaceName,"Times New Roman");
							FontTitre=FontValeur;
							FontTitre.lfHeight=120*yy;
							FontTitre.lfWidth=30*xx;
							FontAnnee=FontValeur;
							FontAnnee.lfWeight=FW_NORMAL;
							FontAnnee.lfItalic=1;
							FontAnnee.lfUnderline=1;
							FontDate=FontValeur;
                            FontDate.lfWeight=FW_NORMAL;
							hFontValeur=CreateFontIndirect(&FontValeur);
							hFontTitre=CreateFontIndirect(&FontTitre);
							hFontAnnee=CreateFontIndirect(&FontAnnee);
							hFontDate=CreateFontIndirect(&FontDate);
							if( Escape(hdcPrn,STARTDOC,sizeof szMessage -1,szMessage,NULL)>0 )
							{
								//PageGDICalls(hdcPrn,xPage,yPage);
								//Rectangle(hdcPrn,0,0,xPage,yPage);
								sprintf(ch,"%d %d %d %d",0,0,xPage,yPage);
								x=100;
								y=50;
								struct date date;
                                getdate(&date);
								SelectObject(hdcPrn,hFontDate);
								sprintf(ch,"Date : %2d/%02d/%04d",date.da_day,date.da_mon,date.da_year);
								TextOut(hdcPrn,x,y,ch,strlen(ch));
								SelectObject(hdcPrn,hFontTitre);
								sprintf(ch,"Indicateur : %s",in->Nom);
								TextOut(hdcPrn,x+ecart*5,y,ch,strlen(ch));
								y+=300;
								for( i=n1 ; i<n2+1 ; i++ )
								{
									SelectObject(hdcPrn,hFontAnnee);
									sprintf(ch,"Année: %d",i);
									TextOut(hdcPrn,x,y,ch,strlen(ch));
									y+=100;
									Rectangle(hdcPrn,x-10,y-10,x+12*ecart-100,y+160);
									Rectangle(hdcPrn,x-10,y+49,x+12*ecart-100,y+160);
									for( n=0 ; n<12 ; n++ )
                                    {
										char ch2[20];
										if( IsDlgButtonChecked(hWndDlg1,VMR) )
										{
											SelectObject(hdcPrn,hFontValeur);
											sprintf(ch,"%3.2f",in->Valeur[i-1990].r[n]);
											TextOut(hdcPrn,x,y+50,ch,strlen(ch));
										}
										if( IsDlgButtonChecked(hWndDlg1,VMP) )
                                        {
											SelectObject(hdcPrn,hFontValeur);
											sprintf(ch2,"%3.2f",in->Valeur[i-1990].p[n]);
											TextOut(hdcPrn,x,y+100,ch2,strlen(ch2));
										}
										SelectObject(hdcPrn,hFontDate);
										TextOut(hdcPrn,x,y,NombreToMois(n),strlen(NombreToMois(n)));
										x+=ecart;
										if( y>yPage )
                                        {
                                            goto finpage;
										}
                                    }
									x=100;
									y+=200;
								}
								finpage:
								if( Escape(hdcPrn,NEWFRAME,0,NULL,NULL)>0)
									Escape(hdcPrn,ENDDOC,0,NULL,NULL);
							}
							SelectObject(hdcPrn,GetStockObject(SYSTEM_FONT));
							DeleteObject(hFontValeur);
							DeleteObject(hFontTitre);
							DeleteObject(hFontAnnee);
							DeleteDC(hdcPrn);
						}
						EndDialog(hWndDlg1,TRUE);
					//}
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



HDC GetPrinterDC()
{
	char szPrinter[80];
	char *szDevice,*szDriver,*szOutput;
	GetProfileString("windows","device",",,,",szPrinter,80);
	if( NULL!=(szDevice=strtok(szPrinter,",")) &&
		NULL!=(szDriver=strtok(NULL,     ",")) &&
		NULL!=(szOutput=strtok(NULL,     ",")))
		return CreateDC(szDriver,szDevice,szOutput,NULL);
	return 0;
}


BOOL CALLBACK CreerEtatDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
        	idroite=0;
			CheckDlgButton(hWndDlg1,VMR,0);
			CheckDlgButton(hWndDlg1,VMP,0);
			CheckDlgButton(hWndDlg1,MMR,0);
			CheckDlgButton(hWndDlg1,MMP,0);
			CheckDlgButton(hWndDlg1,CDR,0);
			CheckDlgButton(hWndDlg1,CDP,0);
			CheckDlgButton(hWndDlg1,EV,0);
			for( i=0 ; i<NB_INDICATEUR ; i++ )
			{
				UnEtat.Indicateur[i].Nom[0]=0;
                UnEtat.Indicateur[i].Nom[0]=0;
				strcpy(UnEtat.Indicateur[i].Options,"0000000");
			}
			SetDlgItemText(hWndDlg1,CREATION_NOM,"");
			in=ListeIndicateur;
			while( in )
			{
				SendDlgItemMessage(hWndDlg1,LISTE_GAUCHE,LB_ADDSTRING,0,(LONG)in->Nom);
				in=in->suivant;
			}
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg1,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case LISTE_GAUCHE:
					switch(HIWORD(lParam))
					{
						case LBN_DBLCLK:
							index=SendDlgItemMessage(hWndDlg1,LISTE_GAUCHE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
							{
								SendDlgItemMessage(hWndDlg1,LISTE_GAUCHE,LB_GETTEXT,index,(LONG)Nom);
								if( idroite>NB_INDICATEUR-1 )
								{
   	   	   	    					sprintf(ch,"Le nombre d'indicateurs sélectionnés ne doit être supérieur à %d.",NB_INDICATEUR); 
									MessageBox(hWndDlg1,ch,"Erreur",MB_OK);
									break;
								}
								else
								{
									Trouve=FALSE;
									for( i=0 ; i<NB_INDICATEUR ; i++ )
									{
										if( !strcmp(UnEtat.Indicateur[i].Nom,Nom) )
										{
											Trouve=TRUE;
											break;
										}
									}
									if( Trouve==FALSE )
									{
										if( IsDlgButtonChecked(hWndDlg1,VMR) )
											UnEtat.Indicateur[idroite].Options[0]='1';
										else
											UnEtat.Indicateur[idroite].Options[0]='0';
										if( IsDlgButtonChecked(hWndDlg1,VMP) )
											UnEtat.Indicateur[idroite].Options[1]='1';
										else
											UnEtat.Indicateur[idroite].Options[1]='0';
										if( IsDlgButtonChecked(hWndDlg1,MMR) )
											UnEtat.Indicateur[idroite].Options[2]='1';
										else
											UnEtat.Indicateur[idroite].Options[2]='0';
										if( IsDlgButtonChecked(hWndDlg1,MMP) )
											UnEtat.Indicateur[idroite].Options[3]='1';
										else
											UnEtat.Indicateur[idroite].Options[3]='0';
										if( IsDlgButtonChecked(hWndDlg1,CDR) )
											UnEtat.Indicateur[idroite].Options[4]='1';
										else
											UnEtat.Indicateur[idroite].Options[4]='0';
										if( IsDlgButtonChecked(hWndDlg1,CDP) )
											UnEtat.Indicateur[idroite].Options[5]='1';
										else
											UnEtat.Indicateur[idroite].Options[5]='0';
										if( IsDlgButtonChecked(hWndDlg1,EV) )
											UnEtat.Indicateur[idroite].Options[6]='1';
										else
											UnEtat.Indicateur[idroite].Options[6]='0';
										if( !strcmp(UnEtat.Indicateur[idroite].Options,"0000000") )
										{
											MessageBox(hWndDlg1,"Vous devez sélectionner une ou plusieurs options parmis les 7 proposées !","Erreur",MB_OK);
                                        	break;
										}
										strcpy(UnEtat.Indicateur[idroite].Nom,Nom);
										SendDlgItemMessage(hWndDlg1,LISTE_DROITE,LB_ADDSTRING,0,(LONG)Nom);
										idroite++;
									}
									else
									{
										MessageBox(hWndDlg1,"Cet indicateur existe déjà !","Erreur",MB_OK);
									}
								}
							}
							break;
					}
					break;
				case LISTE_DROITE:
					switch(HIWORD(lParam))
					{
						case LBN_DBLCLK:
							Trouve=FALSE;
							index=SendDlgItemMessage(hWndDlg1,LISTE_DROITE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
							{
								SendDlgItemMessage(hWndDlg1,LISTE_DROITE,LB_GETTEXT,index,(LONG)Nom);
								for( i=index ; i<NB_INDICATEUR-1 ; i++ )
								{
									UnEtat.Indicateur[i]=UnEtat.Indicateur[i+1];
								}
								UnEtat.Indicateur[i].Nom[0]=0;
								UnEtat.Indicateur[i].Options[0]=0;
								idroite--;
								if( idroite<0 )
									idroite=0;
								SendDlgItemMessage(hWndDlg1,LISTE_DROITE,LB_DELETESTRING,index,0L);
							}
							break;
						case LBN_SELCHANGE:
							Trouve=FALSE;
							index=SendDlgItemMessage(hWndDlg1,LISTE_DROITE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
							{
								SendDlgItemMessage(hWndDlg1,LISTE_DROITE,LB_GETTEXT,index,(LONG)Nom);
								CheckDlgButton(hWndDlg1,VMR,0);
								CheckDlgButton(hWndDlg1,VMP,0);
								CheckDlgButton(hWndDlg1,MMR,0);
								CheckDlgButton(hWndDlg1,MMP,0);
								CheckDlgButton(hWndDlg1,CDR,0);
								CheckDlgButton(hWndDlg1,CDP,0);
								CheckDlgButton(hWndDlg1,EV,0);
								if( UnEtat.Indicateur[index].Options[0]=='1' )
									CheckDlgButton(hWndDlg1,VMR,1);
								else
									CheckDlgButton(hWndDlg1,VMR,0);

								if( UnEtat.Indicateur[index].Options[1]=='1' )
									CheckDlgButton(hWndDlg1,VMP,1);
								else
									CheckDlgButton(hWndDlg1,VMP,0);

								if( UnEtat.Indicateur[index].Options[2]=='1' )
									CheckDlgButton(hWndDlg1,MMR,1);
								else
									CheckDlgButton(hWndDlg1,MMR,0);

								if( UnEtat.Indicateur[index].Options[3]=='1' )
									CheckDlgButton(hWndDlg1,MMP,1);
								else
									CheckDlgButton(hWndDlg1,MMP,0);

								if( UnEtat.Indicateur[index].Options[4]=='1' )
									CheckDlgButton(hWndDlg1,CDR,1);
								else
									CheckDlgButton(hWndDlg1,CDR,0);

								if( UnEtat.Indicateur[index].Options[5]=='1' )
									CheckDlgButton(hWndDlg1,CDP,1);
								else
									CheckDlgButton(hWndDlg1,CDP,0);

								if( UnEtat.Indicateur[index].Options[6]=='1' )
									CheckDlgButton(hWndDlg1,EV,1);
								else
									CheckDlgButton(hWndDlg1,EV,0);
                                /*
								sprintf(ch,"Index:%d Nom:%s",index,UnEtat.Indicateur[index].Nom);
								MessageBox(hWndDlg1,ch,"Sélection à droite",MB_OK);
								*/
							}
							else
							{
								MessageBox(hWndDlg1,"Trouve vaut FALSE !","Erreur",MB_OK);
							}
							break;
					}
					break;
				case VMP:
					CheckDlgButton(hWndDlg1,VMP,!IsDlgButtonChecked(hWndDlg1,VMP));
					break;
				case VMR:
					CheckDlgButton(hWndDlg1,VMR,!IsDlgButtonChecked(hWndDlg1,VMR));
					break;
				case MMP:
					CheckDlgButton(hWndDlg1,MMP,!IsDlgButtonChecked(hWndDlg1,MMP));
					break;
				case MMR:
					CheckDlgButton(hWndDlg1,MMR,!IsDlgButtonChecked(hWndDlg1,MMR));
					break;
				case CDP:
					CheckDlgButton(hWndDlg1,CDP,!IsDlgButtonChecked(hWndDlg1,CDP));
					break;
				case CDR:
					CheckDlgButton(hWndDlg1,CDR,!IsDlgButtonChecked(hWndDlg1,CDR));
					break;
				case EV:
					CheckDlgButton(hWndDlg1,EV,!IsDlgButtonChecked(hWndDlg1,EV));
					break;
				case CREATION_OK:
				{
					GetDlgItemText(hWndDlg1,CREATION_NOM,UnEtat.Nom,20);
					if( strlen(UnEtat.Nom)==0 )
					{
						MessageBox(hWndDlg1,"Le nom de l'état n'est pas rempli !","Erreur",MB_OK);
						break;
					}
					strcpy(UnEtat.Utilisateur,Utilisateur);
					Trouve=FALSE;
					e=ListeEtat;
					while( e )
					{
						if( !strcmp(e->Nom,UnEtat.Nom) )
						{
							Trouve=TRUE;
							break;
						}
                        e=e->suivant;
					}
					if( Trouve==TRUE )
					{
						MessageBox(hWndDlg1,"Cet état existe déjà !","Erreur",MB_OK);
						break;
					}
					else
                    {
						struct Etat *LEtat=(struct Etat*)malloc(sizeof(struct Etat));
						if( LEtat==NULL )
						{
							MessageBox(hWndDlg1,"Allocation mémoire impossible !","Erreur",MB_OK);
							break;
						}
						else
                        {
							strcpy(LEtat->Nom,UnEtat.Nom);
							strcpy(LEtat->Utilisateur,UnEtat.Utilisateur);
							for( i=0 ; i<NB_INDICATEUR ; i++ )
   	                    	{
								LEtat->Indicateur[i]=UnEtat.Indicateur[i];
   	                    	}
							LEtat->suivant=ListeEtat;
							ListeEtat=LEtat;
							//CreerEtat2(hWndDlg1,UnEtat.Nom,Utilisateur,UnEtat.Indicateur);
							EndDialog(hWndDlg1,TRUE);
                        }
					}
				}
					break;
				case CREATION_ANNULER:
                	EndDialog(hWndDlg1,FALSE);
					break;
               }
			break;
		default:
			break;
	}
	return(NULL);
}


BOOL CALLBACK ModifierEtatDlgProc(HWND hWndDlg21,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			e=ListeEtat;
			while( e )
			{
				SendDlgItemMessage(hWndDlg21,MODIFICATION_LISTE,LB_ADDSTRING,0,(LONG)e->Nom);
				e=e->suivant;
			}
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg21,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case MODIFICATION_LISTE:
					switch(HIWORD(lParam))
					{
						case LBN_SELCHANGE:
							index=SendDlgItemMessage(hWndDlg21,MODIFICATION_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SendDlgItemMessage(hWndDlg21,MODIFICATION_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SetDlgItemText(hWndDlg21,MODIFICATION_NOM,Nom);
							}
							break;
						case LBN_DBLCLK:
							index=SendDlgItemMessage(hWndDlg21,MODIFICATION_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SetDlgItemText(hWndDlg21,MODIFICATION_NOM,Nom);
								SendDlgItemMessage(hWndDlg21,MODIFICATION_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SendMessage(hWndDlg21,WM_COMMAND,MODIFICATION_OK,0L);
							}
							break;
					}
					break;
				case MODIFICATION_OK:
            	{
					GetDlgItemText(hWndDlg21,MODIFICATION_NOM,Nom,20);
					e=ListeEtat;
                    Trouve=FALSE;
					while( e )
					{
						if( !strcmp(e->Nom,Nom) )
						{
                        	Trouve=TRUE;
							break;
						}
						e=e->suivant;
					}
					if( Trouve==TRUE )
                    {
						if( !strcmp(e->Utilisateur,Utilisateur) || !strcmp(Utilisateur,"administrateur") )
                        {
							strcpy(Nom,e->Nom);
							DialogBox(hInst,MAKEINTRESOURCE(DIALOG_ETAT_MODIFICATION_CHOISIE),hWnd,dlgprcModifierEtatChoisi);
							EndDialog(hWndDlg21,TRUE);
						}
						else
						{
							MessageBox(hWndDlg21,"Cet état ne vous appartient pas !","Modification",MB_OK);
						}
                    }
					else
					{
						MessageBox(hWndDlg21,"Modification Annulée !!!","Modification",MB_OK);
					}
				}
					break;
				case MODIFICATION_ANNULER:
					EndDialog(hWndDlg21,FALSE);
					break;
			}
			break;
		default:
			break;
	}
	return(NULL);
}

BOOL CALLBACK ModifierEtatChoisiDlgProc(HWND hWndDlg22,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			CheckDlgButton(hWndDlg22,VMR,0);
			CheckDlgButton(hWndDlg22,VMP,0);
			CheckDlgButton(hWndDlg22,MMR,0);
			CheckDlgButton(hWndDlg22,MMP,0);
			CheckDlgButton(hWndDlg22,CDR,0);
			CheckDlgButton(hWndDlg22,CDP,0);
			CheckDlgButton(hWndDlg22,EV,0);
			in=ListeIndicateur;
			while( in )
			{
				SendDlgItemMessage(hWndDlg22,LISTE_GAUCHE,LB_ADDSTRING,0,(LONG)in->Nom);
				in=in->suivant;
			}
			for( i=0 ; i<NB_INDICATEUR ; i++ )
			{
				if( e->Indicateur[i].Nom[0]==0 )
				{
					break;
				}
			}
			idroite=i;           
            sprintf(ch,"idroite=%d",idroite);
            //MessageBox(hWndDlg22,ch,"DEBUG",MB_OK);
			SetDlgItemText(hWndDlg22,MODIFICATION_CHOISIE_NOM,Nom);
			e=ListeEtat;
            Trouve=FALSE;
			while( e )
			{
				if( !strcmp(e->Nom,Nom) )
				{
                	Trouve=TRUE;
					break;
				}
				e=e->suivant;
			}
			if( Trouve==TRUE )
			{
				for( i=0 ; i<NB_INDICATEUR ; i++ )
				{
					if( e->Indicateur[i].Nom[0]!=0 )
						SendDlgItemMessage(hWndDlg22,LISTE_DROITE,LB_ADDSTRING,0,(LONG)e->Indicateur[i].Nom);
                }
			}
			else
			{
				MessageBox(hWndDlg22,"Trouve vaut FALSE !","Erreur",MB_OK);
			}
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg22,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case LISTE_GAUCHE:
					switch(HIWORD(lParam))
					{
						case LBN_DBLCLK:
							index=SendDlgItemMessage(hWndDlg22,LISTE_GAUCHE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SendDlgItemMessage(hWndDlg22,LISTE_GAUCHE,LB_GETTEXT,index,(LONG)Nom);
								if( idroite>NB_INDICATEUR-1 )
								{
   	   	   	    					sprintf(ch,"Le nombre d'indicateurs sélectionnés ne doit être supérieur à %d.",NB_INDICATEUR); 
									MessageBox(hWndDlg22,ch,"Erreur",MB_OK);
									break;
								}
								else
								{
									Trouve=FALSE;
									for( i=0 ; i<NB_INDICATEUR ; i++ )
									{
										if( !strcmp(e->Indicateur[i].Nom,Nom) )
										{
											Trouve=TRUE;
											break;
										}
									}
									if( Trouve==FALSE )
									{
										if( IsDlgButtonChecked(hWndDlg22,VMR) )
											e->Indicateur[idroite].Options[0]='1';
										else
											e->Indicateur[idroite].Options[0]='0';
										if( IsDlgButtonChecked(hWndDlg22,VMP) )
											e->Indicateur[idroite].Options[1]='1';
										else
											e->Indicateur[idroite].Options[1]='0';
										if( IsDlgButtonChecked(hWndDlg22,MMR) )
											e->Indicateur[idroite].Options[2]='1';
										else
											e->Indicateur[idroite].Options[2]='0';
										if( IsDlgButtonChecked(hWndDlg22,MMP) )
											e->Indicateur[idroite].Options[3]='1';
										else
											e->Indicateur[idroite].Options[3]='0';
										if( IsDlgButtonChecked(hWndDlg22,CDR) )
											e->Indicateur[idroite].Options[4]='1';
										else
											e->Indicateur[idroite].Options[4]='0';
										if( IsDlgButtonChecked(hWndDlg22,CDP) )
											e->Indicateur[idroite].Options[5]='1';
										else
											e->Indicateur[idroite].Options[5]='0';
										if( IsDlgButtonChecked(hWndDlg22,EV) )
											e->Indicateur[idroite].Options[6]='1';
										else
											e->Indicateur[idroite].Options[6]='0';
										if( !strcmp(e->Indicateur[idroite].Options,"0000000") )
										{
											MessageBox(hWndDlg22,"Vous devez sélectionner une ou plusieurs options parmis les 7 proposées !","Erreur",MB_OK);
                                        	break;
										}
										strcpy(e->Indicateur[idroite].Nom,Nom);
										SendDlgItemMessage(hWndDlg22,LISTE_DROITE,LB_ADDSTRING,0,(LONG)Nom);
										idroite++;
									}
									else
									{
										MessageBox(hWndDlg22,"Cet indicateur existe déjà !","Erreur",MB_OK);
									}
								}
							}
							break;
					}
					break;
				case LISTE_DROITE:
					switch(HIWORD(lParam))
					{
						case LBN_DBLCLK:
							Trouve=FALSE;
							index=SendDlgItemMessage(hWndDlg22,LISTE_DROITE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
							{
								SendDlgItemMessage(hWndDlg22,LISTE_DROITE,LB_GETTEXT,index,(LONG)Nom);
								for( i=index ; i<NB_INDICATEUR-1 ; i++ )
								{
									e->Indicateur[i]=e->Indicateur[i+1];
								}
								e->Indicateur[i].Nom[0]=0;
								e->Indicateur[i].Options[0]=0;
								idroite--;
								if( idroite<0 )
									idroite=0;
								SendDlgItemMessage(hWndDlg22,LISTE_DROITE,LB_DELETESTRING,index,0L);
							}
							break;
						case LBN_SELCHANGE:
							Trouve=FALSE;
							index=SendDlgItemMessage(hWndDlg22,LISTE_DROITE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
							{
								SendDlgItemMessage(hWndDlg22,LISTE_DROITE,LB_GETTEXT,index,(LONG)Nom);
								CheckDlgButton(hWndDlg22,VMR,0);
								CheckDlgButton(hWndDlg22,VMP,0);
								CheckDlgButton(hWndDlg22,MMR,0);
								CheckDlgButton(hWndDlg22,MMP,0);
								CheckDlgButton(hWndDlg22,CDR,0);
								CheckDlgButton(hWndDlg22,CDP,0);
								CheckDlgButton(hWndDlg22,EV,0);
								if( e->Indicateur[index].Options[0]=='1' )
									CheckDlgButton(hWndDlg22,VMR,1);
								else
									CheckDlgButton(hWndDlg22,VMR,0);
								if( e->Indicateur[index].Options[1]=='1' )
									CheckDlgButton(hWndDlg22,VMP,1);
								else
									CheckDlgButton(hWndDlg22,VMP,0);
								if( e->Indicateur[index].Options[2]=='1' )
									CheckDlgButton(hWndDlg22,MMR,1);
								else
									CheckDlgButton(hWndDlg22,MMR,0);
								if( e->Indicateur[index].Options[3]=='1' )
									CheckDlgButton(hWndDlg22,MMP,1);
								else
									CheckDlgButton(hWndDlg22,MMP,0);
								if( e->Indicateur[index].Options[4]=='1' )
									CheckDlgButton(hWndDlg22,CDR,1);
								else
									CheckDlgButton(hWndDlg22,CDR,0);
								if( e->Indicateur[index].Options[5]=='1' )
									CheckDlgButton(hWndDlg22,CDP,1);
								else
									CheckDlgButton(hWndDlg22,CDP,0);
								if( e->Indicateur[index].Options[6]=='1' )
									CheckDlgButton(hWndDlg22,EV,1);
								else
									CheckDlgButton(hWndDlg22,EV,0);
							}
							else
							{
								MessageBox(hWndDlg22,"Trouve vaut FALSE !","Erreur",MB_OK);
							}
							break;
					}
					break;
				case VMP:
					CheckDlgButton(hWndDlg22,VMP,!IsDlgButtonChecked(hWndDlg22,VMP));
					break;
				case VMR:
					CheckDlgButton(hWndDlg22,VMR,!IsDlgButtonChecked(hWndDlg22,VMR));
					break;
				case MMP:
					CheckDlgButton(hWndDlg22,MMP,!IsDlgButtonChecked(hWndDlg22,MMP));
					break;
				case MMR:
					CheckDlgButton(hWndDlg22,MMR,!IsDlgButtonChecked(hWndDlg22,MMR));
					break;
				case CDP:
					CheckDlgButton(hWndDlg22,CDP,!IsDlgButtonChecked(hWndDlg22,CDP));
					break;
				case CDR:
					CheckDlgButton(hWndDlg22,CDR,!IsDlgButtonChecked(hWndDlg22,CDR));
					break;
				case EV:
					CheckDlgButton(hWndDlg22,EV,!IsDlgButtonChecked(hWndDlg22,EV));
					break;
				case MODIFICATION_OK:
				{
					GetDlgItemText(hWndDlg22,MODIFICATION_CHOISIE_NOM,e->Nom,20);
					if( strlen(e->Nom)==0 )
					{
						MessageBox(hWndDlg22,"Le nom de l'état n'est pas rempli !","Erreur",MB_OK);
						break;
					}
					strcpy(e->Utilisateur,Utilisateur);
					MessageBox(hWndDlg22,"Modification effectuée !","Modification",MB_OK);
					EndDialog(hWndDlg22,TRUE);
				}
					break;
				case MODIFICATION_ANNULER:
                	EndDialog(hWndDlg22,FALSE);
					break;
               }
			break;
		default:
			break;
	}
	return(NULL);
}


BOOL CALLBACK SupprimerEtatDlgProc(HWND hWndDlg3,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			e=ListeEtat;
			while( e )
			{
				SendDlgItemMessage(hWndDlg3,SUPPRESSION_LISTE,LB_ADDSTRING,0,(LONG)e->Nom);
				e=e->suivant;
            }
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg3,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case SUPPRESSION_LISTE:
					switch(HIWORD(lParam))
					{
						case LBN_SELCHANGE:
							index=SendDlgItemMessage(hWndDlg3,SUPPRESSION_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
							{
								SendDlgItemMessage(hWndDlg3,SUPPRESSION_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SetDlgItemText(hWndDlg3,SUPPRESSION_NOM,Nom);
							}
							break;
						case LBN_DBLCLK:
							index=SendDlgItemMessage(hWndDlg3,SUPPRESSION_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SetDlgItemText(hWndDlg3,SUPPRESSION_NOM,Nom);
								SendDlgItemMessage(hWndDlg3,SUPPRESSION_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SendMessage(hWndDlg3,WM_COMMAND,SUPPRESSION_OK,0L);
							}
							break;
					}
					break;
				case SUPPRESSION_OK:
					GetDlgItemText(hWndDlg3,MODIFICATION_NOM,Nom,20);
					Trouve=FALSE;
					esuppr==NULL;
					eprec=NULL;
					e=ListeEtat;
					while( e )
					{
						if( !strcmp(e->Nom,Nom) )
						{
							esuppr=e;
                            Trouve=TRUE;
							break;
						}
                        eprec=e;
						e=e->suivant;
					}
                    if( Trouve==TRUE )
					{
						if( !strcmp(e->Utilisateur,Utilisateur) || !strcmp(Utilisateur,"administrateur") )
						{
							sprintf(ch,"Suppression de %s ?",Nom);
							n=MessageBox(hWndDlg3,ch,"Suppression",MB_OKCANCEL);
							if( n==IDCANCEL )
								break;
							if( eprec==NULL )
								ListeEtat=esuppr->suivant;
							else
								eprec->suivant=esuppr->suivant;
							MessageBox(hWndDlg3,"Suppression effectuée !","Suppression",MB_OK);
							EndDialog(hWndDlg3,TRUE);
						}
						else
						{
							MessageBox(hWndDlg3,"Cet état ne vous appartient pas !","Suppression",MB_OK);
                        }
					}
					else
					{
						MessageBox(hWndDlg3,"Suppression Annulée !!!","Suppression",MB_OK);
					}
					break;
				case SUPPRESSION_ANNULER:
            		EndDialog(hWndDlg3,FALSE);
					break;
			}
			break;
		default:
			break;
	}
	return(NULL);
}

       
BOOL CALLBACK ListeEtatDlgProc(HWND hWndDlg4,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			e=ListeEtat;
			while( e )
			{
				SendDlgItemMessage(hWndDlg4,LISTE_LISTE,LB_ADDSTRING,0,(LONG)e->Nom);
				e=e->suivant;
            }
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg4,FALSE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case LISTE_LISTE:
					switch(HIWORD(lParam))
					{
						case LBN_SELCHANGE:
							index=SendDlgItemMessage(hWndDlg4,LISTE_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SendDlgItemMessage(hWndDlg4,LISTE_LISTE,LB_GETTEXT,index,(LONG)Nom);
								e=ListeEtat;
                                Trouve=FALSE;
								while( e )
								{
									if( !strcmp(e->Nom,Nom) )
									{
										Trouve=TRUE;
										break;
                                    }
									e=e->suivant;
								}
								if( Trouve==TRUE )
                                {
									SetDlgItemText(hWndDlg4,LISTE_NOM,e->Nom);
									SetDlgItemText(hWndDlg4,UTILISATEUR,e->Utilisateur);
								}
								else
								{
									MessageBox(hWndDlg4,"Liste Annulée !!!","Liste",MB_OK);
			       	            }
							}
							break;
					}
					break;
				case LISTE_SORTIR:
					EndDialog(hWndDlg4,FALSE);
					break;
			}
			break;
		default:
			break;
	}
	return(NULL);
}




//--------------------


void CreerSection2(HWND hWndDlg1,char *Nom,char *NomResp,char *MotDePasse)
{
	struct Section *UneSection=(struct Section *)malloc(1*sizeof(struct Section));
	struct Section *s;
	if( UneSection==NULL )
	{
		MessageBox(hWndDlg1,"Allocation mémoire impossible !","Erreur",MB_OK);
		return;
    }
	strcpy(UneSection->Nom,Nom);
	strcpy(UneSection->NomResp,NomResp);
    strcpy(UneSection->MotDePasse,MotDePasse);
	UneSection->suivant=NULL;
	if( DerniereSection()==NULL )
	{
		ListeSection=UneSection;
		return;
	}
	s=DerniereSection();
	s->suivant=UneSection;
}


void CreerGroupe2(HWND hWndDlg1,char *Nom,char *NomResp,char *NomSection,char *MotDePasse)
{
	struct Groupe *UnGroupe=(struct Groupe *)malloc(1*sizeof(struct Groupe));
    struct Groupe *g;
	if( UnGroupe==NULL )
	{
		MessageBox(hWndDlg1,"Allocation mémoire impossible !","Erreur",MB_OK);
		return;
    }
	strcpy(UnGroupe->Nom,Nom);
	strcpy(UnGroupe->NomResp,NomResp);
	strcpy(UnGroupe->NomSection,NomSection);
	strcpy(UnGroupe->MotDePasse,MotDePasse);
	UnGroupe->suivant=NULL;
	if( DernierGroupe()==NULL )
	{
		ListeGroupe=UnGroupe;
		return;
	}
	g=DernierGroupe();
	g->suivant=UnGroupe;
}


struct Section *DerniereSection(void)
{
	s=ListeSection;
	if( s==NULL )
    	return(s);
	while( s )
	{
		sprec=s;
		s=s->suivant;
	}
	return(sprec);
}

struct Groupe *DernierGroupe(void)
{
	g=ListeGroupe;
	if( g==NULL )
    	return(g);
	while( g )
	{
		gprec=g;
		g=g->suivant;
	}
	return(gprec);
}


int NombreSection(void)
{
	n=0;
    s=ListeSection;
	while( s )
	{
		n++;
		s=s->suivant;
	}
	return(n);
}

int NombreGroupe(void)
{
	n=0;
	g=ListeGroupe;
	while( g )
	{
		n++;
		g=g->suivant;
	}
	return(n);
}



BOOL CALLBACK CentreParamDlgProc(HWND hWndDlg,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			SetDlgItemText(hWndDlg,CENTRE_NOM,Centre.Nom);
			SetDlgItemText(hWndDlg,CENTRE_RUE,Centre.Rue);
			SetDlgItemText(hWndDlg,CENTRE_CP,Centre.CP);
			SetDlgItemText(hWndDlg,CENTRE_VILLE,Centre.Ville);
			SetDlgItemText(hWndDlg,CENTRE_NOM_RESP,Centre.NomResp);
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case CENTRE_OK:
					GetDlgItemText(hWndDlg,CENTRE_NOM,Centre.Nom,20);
					if( strlen(Centre.Nom)==0 )
					{
						MessageBox(hWndDlg,"Le nom du centre n'est pas rempli !","Erreur",MB_OK);
						break;
					}
					GetDlgItemText(hWndDlg,CENTRE_RUE,Centre.Rue,20);
					GetDlgItemText(hWndDlg,CENTRE_CP,Centre.CP,20);
					GetDlgItemText(hWndDlg,CENTRE_VILLE,Centre.Ville,20);
					GetDlgItemText(hWndDlg,CENTRE_NOM_RESP,Centre.NomResp,20);
                    EndDialog(hWndDlg,TRUE);
					break;
				case CENTRE_ANNULER:
                	EndDialog(hWndDlg,FALSE);
					break;
            }
			break;
		default:
			break;
	}
	return(NULL);
}



BOOL CALLBACK UtilisateurDlgProc(HWND hWndDlg8,UINT Message,WPARAM wParam,LPARAM lParam)
{
	char Utilisateur2[20];
	struct Section *s;
	struct Groupe *g;
	switch(Message)
	{
		case WM_INITDIALOG:
			SetDlgItemText(hWndDlg8,UTILISATEUR_NOM,"");
			SetDlgItemText(hWndDlg8,UTILISATEUR_MOT_DE_PASSE,"");
			CheckRadioButton(hWndDlg8,SECTION,AUTRE,SECTION);
			SendDlgItemMessage(hWndDlg8,UTILISATEUR_LISTE,LB_RESETCONTENT,0,0L);
			s=ListeSection;
			while( s )
			{
				SendDlgItemMessage(hWndDlg8,UTILISATEUR_LISTE,LB_ADDSTRING,0,(LONG)s->Nom);
				s=s->suivant;
			}
			strcpy(Type,"Section");
			return(TRUE);
		case WM_CLOSE:
			if( debut==1 )
      	     {
				EndDialog(hWndDlg8,FALSE);
				PostQuitMessage(0);
				break;
			}
			else
				SendMessage(hWndDlg8,WM_COMMAND,UTILISATEUR_OK,0L);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case UTILISATEUR_LISTE:
					switch(HIWORD(lParam))
					{
						case LBN_SELCHANGE:
							index=SendDlgItemMessage(hWndDlg8,UTILISATEUR_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SendDlgItemMessage(hWndDlg8,UTILISATEUR_LISTE,LB_GETTEXT,index,(LONG)Utilisateur2);
								SetDlgItemText(hWndDlg8,UTILISATEUR_NOM,Utilisateur2);
							}
							break;
						case LBN_DBLCLK:
							index=SendDlgItemMessage(hWndDlg8,UTILISATEUR_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SetDlgItemText(hWndDlg8,UTILISATEUR_NOM,Utilisateur2);
								SendDlgItemMessage(hWndDlg8,UTILISATEUR_LISTE,LB_GETTEXT,index,(LONG)Utilisateur2);
								SendMessage(hWndDlg8,WM_COMMAND,UTILISATEUR_OK,0L);
							}
							break;
					}
					break;
				case SECTION:
					CheckRadioButton(hWndDlg8,SECTION,AUTRE,SECTION);
					SendDlgItemMessage(hWndDlg8,UTILISATEUR_LISTE,LB_RESETCONTENT,0,0L);
					if( ListeSection==NULL )
						SetDlgItemText(hWndDlg8,UTILISATEUR_NOM," ");
					else
						SetDlgItemText(hWndDlg8,UTILISATEUR_NOM,ListeSection->Nom);
					s=ListeSection;
					while( s )
					{
						SendDlgItemMessage(hWndDlg8,UTILISATEUR_LISTE,LB_ADDSTRING,0,(LONG)s->Nom);
						s=s->suivant;
					}
					strcpy(Type,"Section");
					break;
				case GROUPE:
					CheckRadioButton(hWndDlg8,SECTION,AUTRE,GROUPE);
					SendDlgItemMessage(hWndDlg8,UTILISATEUR_LISTE,LB_RESETCONTENT,0,0L);
					if( ListeGroupe==NULL )
						SetDlgItemText(hWndDlg8,UTILISATEUR_NOM," ");
					else
						SetDlgItemText(hWndDlg8,UTILISATEUR_NOM,ListeGroupe->Nom);
					g=ListeGroupe;
					while( g )
					{
						SendDlgItemMessage(hWndDlg8,UTILISATEUR_LISTE,LB_ADDSTRING,0,(LONG)g->Nom);
						g=g->suivant;
					}
					strcpy(Type,"Groupe");
					break;
				case CPE:
					CheckRadioButton(hWndDlg8,SECTION,AUTRE,CPE);
					SetDlgItemText(hWndDlg8,UTILISATEUR_NOM,Centre.Nom);
					SendDlgItemMessage(hWndDlg8,UTILISATEUR_LISTE,LB_RESETCONTENT,0,0L);
					SendDlgItemMessage(hWndDlg8,UTILISATEUR_LISTE,LB_ADDSTRING,0,(LONG)Centre.Nom);
					strcpy(Type,"CPE");
					break;
				case AUTRE:
					CheckRadioButton(hWndDlg8,SECTION,AUTRE,AUTRE);
					SetDlgItemText(hWndDlg8,UTILISATEUR_NOM,"administrateur");
					SendDlgItemMessage(hWndDlg8,UTILISATEUR_LISTE,LB_RESETCONTENT,0,0L);
					SendDlgItemMessage(hWndDlg8,UTILISATEUR_LISTE,LB_ADDSTRING,0,(LONG)"administrateur");
					strcpy(Type,"Autre");
					break;
				case UTILISATEUR_OK:
                    strcpy(LeType,Type);
					GetDlgItemText(hWndDlg8,UTILISATEUR_NOM,Utilisateur2,20);
					GetDlgItemText(hWndDlg8,UTILISATEUR_MOT_DE_PASSE,MotDePasse,20);
					if( !strcmp(Utilisateur2,"administrateur") )
					{
						strcpy(Type,"Autre");
                    }
					if( strlen(MotDePasse)==0 )
					{
						if( !strcmp(Type,"Groupe") || !strcmp(Type,"Section") )
                        {
							MessageBox(hWndDlg8,"Vous avez oublié de mentionner un mot de passe","Erreur",MB_OK);
							break;
						}
					}
					if( !strcmp(Type,"Section") )
					{
						s=ListeSection;
						Trouve=FALSE;
						while( s )
						{
							if( !strcmp(Utilisateur2,s->Nom) )
							{
								Trouve=TRUE;
                                break;
							}
							s=s->suivant;
						}
						if( Trouve==FALSE )
						{
							MessageBox(hWndDlg8,"Section non identifiée !!!","Erreur",MB_OK);
							SetDlgItemText(hWndDlg8,UTILISATEUR_MOT_DE_PASSE,"");
							break;
						}
                        else
						{
							if( !strcmp(s->MotDePasse,MotDePasse) )
                            {
								//sprintf(ch,"Section :%s",Utilisateur2);
								//MessageBox(hWndDlg8,ch,"Utilisateur",MB_OK);
								EnableMenuItem(menu,PARAMETRAGE,MF_GRAYED);
								EnableMenuItem(menu,SECTION_CREATION,MF_GRAYED);
								EnableMenuItem(menu,SECTION_MODIFICATION,MF_GRAYED);
								EnableMenuItem(menu,SECTION_SUPPRESSION,MF_GRAYED);
								EnableMenuItem(menu,SECTION_LISTE,MF_ENABLED);
								EnableMenuItem(menu,GROUPE_CREATION,MF_ENABLED);
								EnableMenuItem(menu,GROUPE_MODIFICATION,MF_ENABLED);
								EnableMenuItem(menu,GROUPE_SUPPRESSION,MF_ENABLED);
								EnableMenuItem(menu,GROUPE_LISTE,MF_ENABLED);
								EnableMenuItem(menu,1000,MF_GRAYED);
                                strcpy(Utilisateur,Utilisateur2);
								EndDialog(hWndDlg8,TRUE);
                            }
							else
							{
								MessageBox(hWndDlg8,"L'accès est réservé aux personnes qui possedent un mot de passe !","Erreur",MB_OK);
								SetDlgItemText(hWndDlg8,UTILISATEUR_MOT_DE_PASSE,"");
							}

              				break;
						}
					}
					if( !strcmp(Type,"Groupe") )
					{
						g=ListeGroupe;
                        Trouve=FALSE;
						while( g )
						{
							if( !strcmp(Utilisateur2,g->Nom) )
							{
								Trouve=TRUE;
                                break;
							}
							g=g->suivant;
						}
						if( Trouve==FALSE )
						{
							MessageBox(hWndDlg8,"Groupe non identifié !!!","Erreur",MB_OK);
							SetDlgItemText(hWndDlg8,UTILISATEUR_MOT_DE_PASSE,"");
							break;
						}
                        else
						{
							if( !strcmp(g->MotDePasse,MotDePasse) )
                            {
								//sprintf(ch,"Groupe :%s",Utilisateur2);
								//MessageBox(hWndDlg8,ch,"Utilisateur",MB_OK);
								EnableMenuItem(menu,PARAMETRAGE,MF_GRAYED);
								EnableMenuItem(menu,SECTION_CREATION,MF_GRAYED);
								EnableMenuItem(menu,SECTION_MODIFICATION,MF_GRAYED);
								EnableMenuItem(menu,SECTION_SUPPRESSION,MF_GRAYED);
								EnableMenuItem(menu,SECTION_LISTE,MF_ENABLED);
								EnableMenuItem(menu,GROUPE_CREATION,MF_GRAYED);
								EnableMenuItem(menu,GROUPE_MODIFICATION,MF_GRAYED);
								EnableMenuItem(menu,GROUPE_SUPPRESSION,MF_GRAYED);
								EnableMenuItem(menu,GROUPE_LISTE,MF_ENABLED);
								EnableMenuItem(menu,1000,MF_GRAYED);
								strcpy(Utilisateur,Utilisateur2);
								EndDialog(hWndDlg8,TRUE);
							}
							else
							{
								MessageBox(hWndDlg8,"L'accès est réservé aux personnes qui possedent un mot de passe !","Erreur",MB_OK);
								SetDlgItemText(hWndDlg8,UTILISATEUR_MOT_DE_PASSE,"");
							}
							break;
						}
					}
					if( !strcmp(Type,"CPE") )
					{
						if( !strcmp(Utilisateur2,Centre.Nom) )
						{
							//MessageBox(hWndDlg8,"CPE identifié",Utilisateur2,MB_OK);
							EnableMenuItem(menu,PARAMETRAGE,MF_GRAYED);
							EnableMenuItem(menu,SECTION_CREATION,MF_ENABLED);
							EnableMenuItem(menu,SECTION_MODIFICATION,MF_ENABLED);
							EnableMenuItem(menu,SECTION_SUPPRESSION,MF_ENABLED);
							EnableMenuItem(menu,SECTION_LISTE,MF_ENABLED);
							EnableMenuItem(menu,GROUPE_CREATION,MF_ENABLED);
							EnableMenuItem(menu,GROUPE_MODIFICATION,MF_ENABLED);
							EnableMenuItem(menu,GROUPE_SUPPRESSION,MF_ENABLED);
							EnableMenuItem(menu,GROUPE_LISTE,MF_ENABLED);
							EnableMenuItem(menu,1000,MF_GRAYED);
							strcpy(Utilisateur,Utilisateur2);
							EndDialog(hWndDlg8,TRUE);
							break;
						}
						else
						{
							MessageBox(hWndDlg8,"CPE non identifié !!!","Erreur",MB_OK);
							SetDlgItemText(hWndDlg8,UTILISATEUR_MOT_DE_PASSE,"");
						}
                    }
					if( !strcmp(Type,"Autre") )
					{
						if( !strcmp(Utilisateur2,"administrateur") )
						{
							MessageBox(hWndDlg8,"Vous avez tous les droits !",Utilisateur2,MB_OK);
							EnableMenuItem(menu,PARAMETRAGE,MF_ENABLED);
							EnableMenuItem(menu,SECTION_CREATION,MF_ENABLED);
							EnableMenuItem(menu,SECTION_MODIFICATION,MF_ENABLED);
							EnableMenuItem(menu,SECTION_SUPPRESSION,MF_ENABLED);
							EnableMenuItem(menu,SECTION_LISTE,MF_ENABLED);
							EnableMenuItem(menu,GROUPE_CREATION,MF_ENABLED);
							EnableMenuItem(menu,GROUPE_MODIFICATION,MF_ENABLED);
							EnableMenuItem(menu,GROUPE_SUPPRESSION,MF_ENABLED);
							EnableMenuItem(menu,GROUPE_LISTE,MF_ENABLED);
							EnableMenuItem(menu,1000,MF_ENABLED);
							strcpy(Utilisateur,Utilisateur2);
							EndDialog(hWndDlg8,TRUE);
							break;
						}
						else
						{
							MessageBox(hWndDlg8,"Autre utilisateur non identifié !!!","Erreur",MB_OK);
							SetDlgItemText(hWndDlg8,UTILISATEUR_MOT_DE_PASSE,"");
						}
					}
					break;
				case UTILISATEUR_ANNULER:
                strcpy(Type,LeType);
 				if( debut==1 )
				{
					EndDialog(hWndDlg8,FALSE);
					PostQuitMessage(0);
				}
				else
                {
					EndDialog(hWndDlg8,FALSE);
				}
				break;
               }
			break;
		default:
			break;
	}
	return(NULL);
}


BOOL CALLBACK MotDePasseDlgProc(HWND hWndDlg,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			SetDlgItemText(hWndDlg,UTILISATEUR,Utilisateur);
			SetDlgItemText(hWndDlg,MOT_DE_PASSE,"");
			return(TRUE);
		case WM_CLOSE:
			SendMessage(hWndDlg,WM_COMMAND,MOT_DE_PASSE_OK,0L);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case MOT_DE_PASSE_OK:
					GetDlgItemText(hWndDlg,UTILISATEUR,ch,20);
					GetDlgItemText(hWndDlg,MOT_DE_PASSE,MotDePasse,20);
					if( strcmp(Utilisateur,ch) )
					{
						MessageBox(hWndDlg,"Vous ne pouvez changer que votre mot de passe !","Erreur",MB_OK);
						break;
					}
                    if( strcmp(Type,"Groupe") && strcmp(Type,"Section") )
						MessageBox(hWndDlg,"Changement de mot de passe uniquement pour les utilisateurs de types Groupe et Section !","Erreur",MB_OK);
					if( !strcmp(Type,"Groupe") )
					{
						Trouve=FALSE;
						g=ListeGroupe;
						while( g )
						{
							if( !strcmp(g->Nom,Utilisateur) )
							{
								Trouve=TRUE;
								break;
							}
							g=g->suivant;
						}
						if( Trouve==TRUE )
						{
							n=MessageBox(hWndDlg,"Le mot de passe va être modifié ?","Confirmation",MB_OKCANCEL);
							if( n==IDOK )
                            {
								strcpy(g->MotDePasse,MotDePasse);
								EndDialog(hWndDlg,TRUE);
							}
						}
						else
							MessageBox(hWndDlg,"Trouve vaut FALSE !","Erreur de l'application",MB_OK);
					}
					if( !strcmp(Type,"Section") )
					{
						Trouve=FALSE;
						s=ListeSection;
						while( s )
						{
							if( !strcmp(s->Nom,Utilisateur) )
							{
								Trouve=TRUE;
								break;
							}
							s=s->suivant;
						}
						if( Trouve==TRUE )
						{
							n=MessageBox(hWndDlg,"Le mot de passe va être modifié ?","Confirmation",MB_OKCANCEL);
							if( n==IDOK )
                            {
								strcpy(s->MotDePasse,MotDePasse);
								EndDialog(hWndDlg,TRUE);
							}
						}
						else
							MessageBox(hWndDlg,"Trouve vaut FALSE !","Erreur de l'application",MB_OK);
					}
					break;
				case MOT_DE_PASSE_ANNULER:
					EndDialog(hWndDlg,FALSE);
					break;
               }
			break;
		default:
			break;
	}
	return(NULL);
}


BOOL CALLBACK CreerSectionDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			SetDlgItemText(hWndDlg1,CREATION_NOM,"");
			SetDlgItemText(hWndDlg1,CREATION_NOM_RESP,"");
            return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg1,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case CREATION_OK:
				{
					struct Section UneSection;
					GetDlgItemText(hWndDlg1,CREATION_NOM,UneSection.Nom,20);
					if( strlen(UneSection.Nom)==0 )
					{
						MessageBox(hWndDlg1,"Le nom de la section n'est pas rempli !","Erreur",MB_OK);
						break;
					}
					GetDlgItemText(hWndDlg1,CREATION_NOM_RESP,UneSection.NomResp,20);
					GetDlgItemText(hWndDlg1,CREATION_MOT_DE_PASSE,UneSection.MotDePasse,20);
					if( strlen(UneSection.MotDePasse)==0 )
					{ 
						MessageBox(hWndDlg1,"Le mot de passe n'est pas rempli !","Erreur",MB_OK);
						break;
                    }
					Trouve=FALSE;
					s=ListeSection;
					while( s )
					{
						if( !strcmp(s->Nom,UneSection.Nom) )
						{
							Trouve=TRUE;
							break;
						}
                        s=s->suivant;
					}
					if( Trouve==TRUE )
					{
						MessageBox(hWndDlg1,"Cette section existe déjà !","Erreur",MB_OK);
						break;
					}
					else
                    {
						CreerSection2(hWndDlg1,UneSection.Nom,UneSection.NomResp,UneSection.MotDePasse);
						EndDialog(hWndDlg1,TRUE);
                    }
				}
					break;
				case CREATION_ANNULER:
                	EndDialog(hWndDlg1,FALSE);
					break;
            }
			break;
		default:
			break;
	}
	return(NULL);
}


BOOL CALLBACK ModifierSectionDlgProc(HWND hWndDlg21,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			s=ListeSection;
			while( s )
			{
				SendDlgItemMessage(hWndDlg21,MODIFICATION_LISTE,LB_ADDSTRING,0,(LONG)s->Nom);
				s=s->suivant;
			}
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg21,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case MODIFICATION_LISTE:
					switch(HIWORD(lParam))
					{
						case LBN_SELCHANGE:
							index=SendDlgItemMessage(hWndDlg21,MODIFICATION_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SendDlgItemMessage(hWndDlg21,MODIFICATION_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SetDlgItemText(hWndDlg21,MODIFICATION_NOM,Nom);
							}
							break;
						case LBN_DBLCLK:
							index=SendDlgItemMessage(hWndDlg21,MODIFICATION_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SetDlgItemText(hWndDlg21,MODIFICATION_NOM,Nom);
								SendDlgItemMessage(hWndDlg21,MODIFICATION_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SendMessage(hWndDlg21,WM_COMMAND,MODIFICATION_OK,0L);
							}
							break;
					}
					break;
				case MODIFICATION_OK:
                {
					GetDlgItemText(hWndDlg21,MODIFICATION_NOM,Nom,20);
					s=ListeSection;
                    Trouve=FALSE;
					while( s )
					{
						if( !strcmp(s->Nom,Nom) )
						{
                        	Trouve=TRUE;
							break;
						}
						s=s->suivant;
					}
					if( Trouve==TRUE )
                    {
						strcpy(Nom,s->Nom);
						strcpy(NomResp,s->NomResp);
						DialogBox(hInst,MAKEINTRESOURCE(DIALOG_SECTION_MODIFICATION_CHOISIE),hWnd,dlgprcModifierSectionChoisie);
						EndDialog(hWndDlg21,TRUE);
                    }
					else
					{
						MessageBox(hWndDlg21,"Modification Annulée !!!","Modification",MB_OK);
					}
				}
					break;
				case MODIFICATION_ANNULER:
                	EndDialog(hWndDlg21,FALSE);
					break;
			}
			break;
		default:
			break;
	}
	return(NULL);
}

BOOL CALLBACK ModifierSectionChoisieDlgProc(HWND hWndDlg22,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			SetDlgItemText(hWndDlg22,MODIFICATION_CHOISIE_NOM,Nom);
			SetDlgItemText(hWndDlg22,MODIFICATION_CHOISIE_NOM_RESP,NomResp);
            return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg22,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case MODIFICATION_CHOISIE_OK:
					GetDlgItemText(hWndDlg22,MODIFICATION_CHOISIE_NOM,NouveauNom,20);
					GetDlgItemText(hWndDlg22,MODIFICATION_CHOISIE_NOM_RESP,NouveauNomResp,20);
					s=ListeSection;
                    Trouve=FALSE;
					while( s )
					{
						if( !strcmp(s->Nom,Nom) )
						{
                        	Trouve=TRUE;
							break;
						}
						s=s->suivant;
					}
					if( Trouve==TRUE )
                    {
						strcpy(s->Nom,NouveauNom);
						strcpy(s->NomResp,NouveauNomResp);
						EndDialog(hWndDlg22,TRUE);
						MessageBox(hWndDlg22,"Modification effectuée !","Modification",MB_OK);
                    }
					else
					{
						MessageBox(hWndDlg22,"Modification Annulée !!!","Modification",MB_OK);
                    }
					break;
				case MODIFICATION_CHOISIE_ANNULER:
                	EndDialog(hWndDlg22,FALSE);
					break;
            }
			break;
		default:
			break;
	}
	return(NULL);
}


BOOL CALLBACK SupprimerSectionDlgProc(HWND hWndDlg3,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			s=ListeSection;
			while( s )
			{
				SendDlgItemMessage(hWndDlg3,SUPPRESSION_LISTE,LB_ADDSTRING,0,(LONG)s->Nom);
				s=s->suivant;
            }
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg3,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case SUPPRESSION_LISTE:
					switch(HIWORD(lParam))
					{
						case LBN_SELCHANGE:
							index=SendDlgItemMessage(hWndDlg3,SUPPRESSION_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SendDlgItemMessage(hWndDlg3,SUPPRESSION_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SetDlgItemText(hWndDlg3,SUPPRESSION_NOM,Nom);
							}
							break;
						case LBN_DBLCLK:
							index=SendDlgItemMessage(hWndDlg3,SUPPRESSION_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SetDlgItemText(hWndDlg3,SUPPRESSION_NOM,Nom);
								SendDlgItemMessage(hWndDlg3,SUPPRESSION_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SendMessage(hWndDlg3,WM_COMMAND,SUPPRESSION_OK,0L);
							}
							break;
					}
					break;
				case SUPPRESSION_OK:
					GetDlgItemText(hWndDlg3,MODIFICATION_NOM,Nom,20);
                    sprintf(ch,"Suppression de %s ?",Nom); 
					n=MessageBox(hWndDlg3,ch,"Suppression",MB_OKCANCEL);
					if( n==IDCANCEL )
						break;
					Trouve=FALSE;
					sprec=NULL;
					s=ListeSection;
					while( s )
					{
						if( !strcmp(s->Nom,Nom) )
						{
							ssuppr=s;
                            Trouve=TRUE;
							break;
						}
                        sprec=s;
						s=s->suivant;
					}
					if( Trouve==TRUE )
                    {
						if( sprec==NULL )
							ListeSection=ssuppr->suivant;
						else
							sprec->suivant=ssuppr->suivant;
						MessageBox(hWndDlg3,"Suppression effectuée !","Suppression",MB_OK);
						EndDialog(hWndDlg3,TRUE);
					}
					else
					{
						MessageBox(hWndDlg3,"Suppression Annulée !!!","Suppression",MB_OK);
					}
					break;
				case SUPPRESSION_ANNULER:
                	EndDialog(hWndDlg3,FALSE);
					break;
			}
			break;
		default:
			break;
	}
	return(NULL);
}

       
BOOL CALLBACK ListeSectionDlgProc(HWND hWndDlg4,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			s=ListeSection;
			while( s )
			{
				SendDlgItemMessage(hWndDlg4,LISTE_LISTE,LB_ADDSTRING,0,(LONG)s->Nom);
				s=s->suivant;
            }
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg4,FALSE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case LISTE_LISTE:
					switch(HIWORD(lParam))
					{
						case LBN_SELCHANGE:
							index=SendDlgItemMessage(hWndDlg4,LISTE_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SendDlgItemMessage(hWndDlg4,LISTE_LISTE,LB_GETTEXT,index,(LONG)Nom);
								s=ListeSection;
                                Trouve=FALSE;
								while( s )
								{
									if( !strcmp(s->Nom,Nom) )
									{
                                    	Trouve=TRUE;
										break;
                                    }
									s=s->suivant;
								}
								if( Trouve==TRUE )
                                {
									SetDlgItemText(hWndDlg4,LISTE_NOM,s->Nom);
									SetDlgItemText(hWndDlg4,LISTE_NOM_RESP,s->NomResp);
								}
								else
								{
									MessageBox(hWndDlg4,"Liste Annulée !!!","Liste",MB_OK);
			       	                }

							}
							break;
					}
					break;
				case LISTE_SORTIR:
					EndDialog(hWndDlg4,FALSE);
					break;
			}
			break;
		default:
			break;
	}
	return(NULL);
}



BOOL CALLBACK CreerGroupeDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			SetDlgItemText(hWndDlg1,CREATION_NOM,"");
			SetDlgItemText(hWndDlg1,CREATION_NOM_RESP,"");
			SetDlgItemText(hWndDlg1,CREATION_MOT_DE_PASSE,"");
			s=ListeSection;
			if( ListeSection!=NULL )
				SetDlgItemText(hWndDlg1,CREATION_NOM_SECTION,s->Nom);
			else
				SetDlgItemText(hWndDlg1,CREATION_NOM_SECTION,"");

			while( s )
			{
				SendDlgItemMessage(hWndDlg1,CREATION_NOM_SECTION,CB_ADDSTRING,0,(LONG)s->Nom);
				s=s->suivant;
            }
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg1,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case CREATION_NOM_SECTION:
					switch(HIWORD(lParam))
					{
						case LBN_SELCHANGE:
							index=SendDlgItemMessage(hWndDlg1,CREATION_NOM_SECTION,CB_GETCURSEL,NULL,NULL);
							if( index!=CB_ERR )
                            {
								SendDlgItemMessage(hWndDlg1,CREATION_NOM_SECTION,CB_GETLBTEXT,index,(LONG)UnGroupe.NomSection);
							}
                    }
					break;
				case CREATION_OK:
				{
					struct Groupe UnGroupe;
                    GetDlgItemText(hWndDlg1,CREATION_NOM,UnGroupe.Nom,20);
					if( strlen(UnGroupe.Nom)==0 )
					{
						MessageBox(hWndDlg1,"Le nom du groupe n'est pas rempli !","Erreur",MB_OK);
						break;
					}
					GetDlgItemText(hWndDlg1,CREATION_NOM_RESP,UnGroupe.NomResp,20);
					GetDlgItemText(hWndDlg1,CREATION_NOM_SECTION,UnGroupe.NomSection,20);
					GetDlgItemText(hWndDlg1,CREATION_MOT_DE_PASSE,UnGroupe.MotDePasse,20);
					strcpy(Nom,UnGroupe.NomSection);
					s=ListeSection;
                    Trouve=FALSE;
					while( s )
					{
						if( !strcmp(s->Nom,Nom) )
						{
							Trouve=TRUE;
							break;
						}
						s=s->suivant;
					}
					if( Trouve==FALSE )
					{
						sprintf(ch,"La section %s n'existe pas !!!",Nom);
						MessageBox(hWndDlg1,ch,"Erreur",MB_OK);
					}
					else
					{
						Trouve=FALSE;
						g=ListeGroupe;
						while( g )
						{
							if( !strcmp(g->Nom,UnGroupe.Nom) )
							{
								Trouve=TRUE;
								break;
							}
   	                     g=g->suivant;
						}
						if( Trouve==TRUE )
						{
							MessageBox(hWndDlg1,"Ce groupe existe déjà !","Erreur",MB_OK);
							break;
						}
						else
						{
							if( strlen(UnGroupe.MotDePasse)==0 )
                            {
								MessageBox(hWndDlg1,"Le mot de passe n'est pas rempli !","Erreur",MB_OK);
								break;
							}
							CreerGroupe2(hWndDlg1,UnGroupe.Nom,UnGroupe.NomResp,UnGroupe.NomSection,UnGroupe.MotDePasse);
							EndDialog(hWndDlg1,TRUE);
                        }
					}
					break;
				}
					break;
				case CREATION_ANNULER:
                	EndDialog(hWndDlg1,FALSE);
					break;
            }
			break;
		default:
			break;
	}
	return(NULL);
}


BOOL CALLBACK ModifierGroupeDlgProc(HWND hWndDlg21,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			g=ListeGroupe;
			while( g )
			{
				SendDlgItemMessage(hWndDlg21,MODIFICATION_LISTE,LB_ADDSTRING,0,(LONG)g->Nom);
				g=g->suivant;
			}
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg21,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case MODIFICATION_LISTE:
					switch(HIWORD(lParam))
					{
						case LBN_SELCHANGE:
							index=SendDlgItemMessage(hWndDlg21,MODIFICATION_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SendDlgItemMessage(hWndDlg21,MODIFICATION_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SetDlgItemText(hWndDlg21,MODIFICATION_NOM,Nom);
							}
							break;
						case LBN_DBLCLK:
							index=SendDlgItemMessage(hWndDlg21,MODIFICATION_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SetDlgItemText(hWndDlg21,MODIFICATION_NOM,Nom);
								SendDlgItemMessage(hWndDlg21,MODIFICATION_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SendMessage(hWndDlg21,WM_COMMAND,MODIFICATION_OK,0L);
							}
							break;
					}
					break;
				case MODIFICATION_OK:
				{
					GetDlgItemText(hWndDlg21,MODIFICATION_NOM,Nom,20);
					g=ListeGroupe;
                    Trouve=FALSE;
					while( g )
					{
						if( !strcmp(g->Nom,Nom) )
						{
                        	Trouve=TRUE;
							break;
						}
						g=g->suivant;
					}
					if( Trouve==TRUE )
               		{
						strcpy(Nom,g->Nom);
						strcpy(NomResp,g->NomResp);
						strcpy(NomSection,g->NomSection);
						DialogBox(hInst,MAKEINTRESOURCE(DIALOG_GROUPE_MODIFICATION_CHOISI),hWnd,dlgprcModifierGroupeChoisi);
						EndDialog(hWndDlg21,TRUE);
                    }
					else
					{
						MessageBox(hWndDlg21,"Modification Annulée !!!","Modification",MB_OK);
					}
				}
					break;
				case MODIFICATION_ANNULER:
                	EndDialog(hWndDlg21,FALSE);
					break;
			}
			break;
		default:
			break;
	}
	return(NULL);
}

BOOL CALLBACK ModifierGroupeChoisiDlgProc(HWND hWndDlg22,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			SetDlgItemText(hWndDlg22,MODIFICATION_CHOISIE_NOM,Nom);
			SetDlgItemText(hWndDlg22,MODIFICATION_CHOISIE_NOM_RESP,NomResp);
			SetDlgItemText(hWndDlg22,MODIFICATION_CHOISIE_NOM_SECTION,NomSection);
			s=ListeSection;
			while( s )
			{
				SendDlgItemMessage(hWndDlg22,MODIFICATION_CHOISIE_NOM_SECTION,CB_ADDSTRING,0,(LONG)s->Nom);
				s=s->suivant;
            }
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg22,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				/*
				case MODIFICATION_CHOISIE_NOM_SECTION:
					switch(HIWORD(lParam))
					{
						case LBN_SELCHANGE:
							index=SendDlgItemMessage(hWndDlg22,MODIFICATION_CHOISIE_NOM_SECTION,CB_GETCURSEL,NULL,NULL);
							if( index!=CB_ERR )
                            {
								SendDlgItemMessage(hWndDlg22,MODIFICATION_CHOISIE_NOM_SECTION,CB_GETLBTEXT,index,(LONG)UnGroupe.NomSection);
							}
                    }
					break;
                */
				case MODIFICATION_CHOISIE_OK:
					GetDlgItemText(hWndDlg22,MODIFICATION_CHOISIE_NOM,NouveauNom,20);
					GetDlgItemText(hWndDlg22,MODIFICATION_CHOISIE_NOM_RESP,NouveauNomResp,20);
					GetDlgItemText(hWndDlg22,MODIFICATION_CHOISIE_NOM_SECTION,NouveauNomSection,20);
					s=ListeSection;
                    Trouve=FALSE;
					while( s )
					{
						if( !strcmp(s->Nom,NouveauNomSection) )
						{
							Trouve=TRUE;
							break;
						}
						s=s->suivant;
					}
					if( Trouve==FALSE )
					{
						sprintf(ch,"La section %s n'existe pas !!!",NouveauNomSection);
						MessageBox(hWndDlg22,ch,"Erreur",MB_OK);
					    break;
					}
					else
					{
						Trouve=FALSE;
						g=ListeGroupe;
						while( g )
						{
							if( !strcmp(g->Nom,Nom) )
							{
								Trouve=TRUE;
								break;
							}
							g=g->suivant;
						}
						if( Trouve==TRUE )
                        {
							strcpy(g->Nom,NouveauNom);
							strcpy(g->NomResp,NouveauNomResp);
							strcpy(g->NomSection,NouveauNomSection);
							EndDialog(hWndDlg22,TRUE);
							MessageBox(hWndDlg22,"Modification effectuée !","Modification",MB_OK);
						}
						else
						{
							sprintf(ch,"Le groupe %s n'existe pas !!!",NouveauNom);
							MessageBox(hWndDlg22,ch,"Erreur",MB_OK);
                        }
					}
					break;
				case MODIFICATION_CHOISIE_ANNULER:
                	EndDialog(hWndDlg22,FALSE);
					break;
			}
			break;
		default:
			break;
	}
	return(NULL);
}


BOOL CALLBACK SupprimerGroupeDlgProc(HWND hWndDlg3,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			g=ListeGroupe;
			while( g )
			{
				SendDlgItemMessage(hWndDlg3,SUPPRESSION_LISTE,LB_ADDSTRING,0,(LONG)g->Nom);
				g=g->suivant;
            }
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg3,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case SUPPRESSION_LISTE:
					switch(HIWORD(lParam))
					{
						case LBN_SELCHANGE:
							index=SendDlgItemMessage(hWndDlg3,SUPPRESSION_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SendDlgItemMessage(hWndDlg3,SUPPRESSION_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SetDlgItemText(hWndDlg3,SUPPRESSION_NOM,Nom);
							}
							break;
						case LBN_DBLCLK:
							index=SendDlgItemMessage(hWndDlg3,SUPPRESSION_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SetDlgItemText(hWndDlg3,SUPPRESSION_NOM,Nom);
								SendDlgItemMessage(hWndDlg3,SUPPRESSION_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SendMessage(hWndDlg3,WM_COMMAND,SUPPRESSION_OK,0L);
							}
							break;
					}
					break;
				case SUPPRESSION_OK:
					GetDlgItemText(hWndDlg3,MODIFICATION_NOM,Nom,20);
                    sprintf(ch,"Suppression de %s ?",Nom); 
					n=MessageBox(hWndDlg3,ch,"Suppression",MB_OKCANCEL);
					if( n==IDCANCEL )
						break;
					Trouve=FALSE;
					gprec=NULL;
					g=ListeGroupe;
					while( g )
					{
						if( !strcmp(g->Nom,Nom) )
						{
							gsuppr=g;
                            Trouve=TRUE;
							break;
						}
                        gprec=g;
						g=g->suivant;
					}
					if( Trouve==TRUE )
                                        {
						if( gprec==NULL )
							ListeGroupe=gsuppr->suivant;
						else
							gprec->suivant=gsuppr->suivant;
						MessageBox(hWndDlg3,"Suppression effectuée !","Suppression",MB_OK);
						EndDialog(hWndDlg3,TRUE);
					}
					else
					{
						MessageBox(hWndDlg3,"Suppression Annulée !!!","Suppression",MB_OK);
					}
					break;
				case SUPPRESSION_ANNULER:
                	EndDialog(hWndDlg3,FALSE);
					break;
			}
			break;
		default:
			break;
	}
	return(NULL);
}

       
BOOL CALLBACK ListeGroupeDlgProc(HWND hWndDlg4,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			g=ListeGroupe;
			while( g )
			{
				SendDlgItemMessage(hWndDlg4,LISTE_LISTE,LB_ADDSTRING,0,(LONG)g->Nom);
				g=g->suivant;
            }
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg4,FALSE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case LISTE_LISTE:
					switch(HIWORD(lParam))
					{
						case LBN_SELCHANGE:
							index=SendDlgItemMessage(hWndDlg4,LISTE_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SendDlgItemMessage(hWndDlg4,LISTE_LISTE,LB_GETTEXT,index,(LONG)Nom);
								g=ListeGroupe;
                                Trouve=FALSE;
								while( g )
								{
									if( !strcmp(g->Nom,Nom) )
									{
                                    	Trouve=TRUE;
										break;
                                    }
									g=g->suivant;
								}
								if( Trouve==TRUE )
                                {
									SetDlgItemText(hWndDlg4,LISTE_NOM,g->Nom);
									SetDlgItemText(hWndDlg4,LISTE_NOM_RESP,g->NomResp);
									SetDlgItemText(hWndDlg4,LISTE_NOM_SECTION,g->NomSection);
								}
								else
								{
									MessageBox(hWndDlg4,"Liste Annulée !!!","Liste",MB_OK);
			       	            }
							}
							break;
					}
					break;
				case LISTE_SORTIR:
					EndDialog(hWndDlg4,FALSE);
					break;
			}
			break;
		default:
			break;
	}
	return(NULL);
}

void CreerIndicateur2(HWND hWndDlg1,char *Nom,char *Libelle,char *Utilisateur,struct Valeur Valeur[NB_ANNEE])
{
	struct Indicateur *UnIndicateur=(struct Indicateur *)malloc(1*sizeof(struct Indicateur));
 	struct Indicateur *in;
	if( UnIndicateur==NULL )
	{
		MessageBox(hWndDlg1,"Allocation mémoire impossible !","Erreur",MB_OK);
		return;
    }
	strcpy(UnIndicateur->Nom,Nom);
	strcpy(UnIndicateur->Libelle,Libelle);
	strcpy(UnIndicateur->Utilisateur,Utilisateur);
	for( i=0 ; i<NB_ANNEE ; i++ )
	{
		UnIndicateur->Valeur[i]=Valeur[i];
    }
	UnIndicateur->suivant=NULL;
	if( DernierIndicateur()==NULL )
	{
		ListeIndicateur=UnIndicateur;
		return;
	}
	in=DernierIndicateur();
	in->suivant=UnIndicateur;
}

struct Indicateur *DernierIndicateur(void)
{
	in=ListeIndicateur;
	if( in==NULL )
    	return(in);
	while( in )
	{
		inprec=in;
		in=in->suivant;
	}
	return(inprec);
}

int NombreIndicateur(void)
{
	n=0;
    in=ListeIndicateur;
	while( in )
	{
		n++;
		in=in->suivant;
	}
	return(n);
}
BOOL CALLBACK CreerIndicateurDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			SetDlgItemText(hWndDlg1,CREATION_NOM,"");
			SetDlgItemText(hWndDlg1,CREATION_LIBELLE,"");
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg1,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case CREATION_OK:
				{
					struct Indicateur UnIndicateur;
                    struct Valeur Valeur[NB_ANNEE];
                    GetDlgItemText(hWndDlg1,CREATION_NOM,UnIndicateur.Nom,20);
					if( strlen(UnIndicateur.Nom)==0 )
					{
						MessageBox(hWndDlg1,"Le nom de l'indicateur n'est pas rempli !","Erreur",MB_OK);
						break;
					}
					GetDlgItemText(hWndDlg1,CREATION_LIBELLE,UnIndicateur.Libelle,20);
					for( n=0 ; n<20 ; n++ )
                    {
						for( i=0 ; i<12 ; i++ )
						{
		                	Valeur[n].r[i]=0;
							Valeur[n].p[i]=0;
						}
					}
					Trouve=FALSE;
					in=ListeIndicateur;
					while( in )
					{
						if( !strcmp(in->Nom,UnIndicateur.Nom) )
						{
							Trouve=TRUE;
							break;
						}
  	                     in=in->suivant;
					}
					if( Trouve==TRUE )
					{
						MessageBox(hWndDlg1,"Cet indicateur existe déjà !","Erreur",MB_OK);
						break;
					}
					else
		            {
						CreerIndicateur2(hWndDlg1,UnIndicateur.Nom,UnIndicateur.Libelle,Utilisateur,Valeur);
						EndDialog(hWndDlg1,TRUE);
                    }
				}
					break;
				case CREATION_ANNULER:
                	EndDialog(hWndDlg1,FALSE);
					break;
               }
			break;
		default:
			break;
	}
	return(NULL);
}


BOOL CALLBACK ModifierIndicateurDlgProc(HWND hWndDlg21,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			in=ListeIndicateur;
			while( in )
			{
				SendDlgItemMessage(hWndDlg21,MODIFICATION_LISTE,LB_ADDSTRING,0,(LONG)in->Nom);
				in=in->suivant;
			}
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg21,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case MODIFICATION_LISTE:
					switch(HIWORD(lParam))
					{
						case LBN_SELCHANGE:
							index=SendDlgItemMessage(hWndDlg21,MODIFICATION_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SendDlgItemMessage(hWndDlg21,MODIFICATION_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SetDlgItemText(hWndDlg21,MODIFICATION_NOM,Nom);
							}
							break;
						case LBN_DBLCLK:
							index=SendDlgItemMessage(hWndDlg21,MODIFICATION_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SetDlgItemText(hWndDlg21,MODIFICATION_NOM,Nom);
								SendDlgItemMessage(hWndDlg21,MODIFICATION_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SendMessage(hWndDlg21,WM_COMMAND,MODIFICATION_OK,0L);
							}
							break;
					}
					break;
				case MODIFICATION_OK:
                    {
					GetDlgItemText(hWndDlg21,MODIFICATION_NOM,Nom,20);
					in=ListeIndicateur;
                    Trouve=FALSE;
					while( in )
					{
						if( !strcmp(in->Nom,Nom) )
						{
                        	Trouve=TRUE;
							break;
						}
						in=in->suivant;
					}
					if( Trouve==TRUE )
                    {
						if( !strcmp(in->Utilisateur,Utilisateur) || !strcmp(Utilisateur,"administrateur") )
                        {
							strcpy(Nom,in->Nom);
							strcpy(Libelle,in->Libelle);
							DialogBox(hInst,MAKEINTRESOURCE(DIALOG_INDICATEUR_MODIFICATION_CHOISIE),hWnd,dlgprcModifierIndicateurChoisi);
							EndDialog(hWndDlg21,TRUE);
						}
						else
						{
							MessageBox(hWndDlg21,"Cet indicateur ne vous appartient pas !","Suppression",MB_OK);
                        }
                    }
					else
					{
						MessageBox(hWndDlg21,"Modification Annulée !!!","Modification",MB_OK);
					}
				}
					break;
				case MODIFICATION_ANNULER:
					EndDialog(hWndDlg21,FALSE);
					break;
			}
			break;
		default:
			break;
	}
	return(NULL);
}

BOOL CALLBACK ModifierIndicateurChoisiDlgProc(HWND hWndDlg22,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			SetDlgItemText(hWndDlg22,MODIFICATION_CHOISIE_NOM,Nom);
			SetDlgItemText(hWndDlg22,MODIFICATION_CHOISIE_LIBELLE,Libelle);
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg22,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case MODIFICATION_CHOISIE_OK:
					GetDlgItemText(hWndDlg22,MODIFICATION_CHOISIE_NOM,NouveauNom,20);
					GetDlgItemText(hWndDlg22,MODIFICATION_CHOISIE_LIBELLE,NouveauLibelle,20);
					in=ListeIndicateur;
					Trouve=FALSE;
					while( in )
					{
						if( !strcmp(in->Nom,Nom) )
						{
                        	Trouve=TRUE;
							break;
						}
						in=in->suivant;
					}
					if( Trouve==TRUE )
                    {
						strcpy(in->Nom,NouveauNom);
						strcpy(in->Libelle,NouveauLibelle);
						EndDialog(hWndDlg22,TRUE);
						MessageBox(hWndDlg22,"Modification effectuée !","Modification",MB_OK);
                    }
					else
					{
						MessageBox(hWndDlg22,"Modification Annulée !!!","Modification",MB_OK);
                    }
					break;
				case MODIFICATION_CHOISIE_ANNULER:
                	EndDialog(hWndDlg22,FALSE);
					break;
            }
			break;
		default:
			break;
	}
	return(NULL);
}


BOOL CALLBACK SupprimerIndicateurDlgProc(HWND hWndDlg3,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			in=ListeIndicateur;
			while( in )
			{
				SendDlgItemMessage(hWndDlg3,SUPPRESSION_LISTE,LB_ADDSTRING,0,(LONG)in->Nom);
				in=in->suivant;
            }
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg3,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case SUPPRESSION_LISTE:
					switch(HIWORD(lParam))
					{
						case LBN_SELCHANGE:
							index=SendDlgItemMessage(hWndDlg3,SUPPRESSION_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SendDlgItemMessage(hWndDlg3,SUPPRESSION_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SetDlgItemText(hWndDlg3,SUPPRESSION_NOM,Nom);
							}
							break;
						case LBN_DBLCLK:
							index=SendDlgItemMessage(hWndDlg3,SUPPRESSION_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SetDlgItemText(hWndDlg3,SUPPRESSION_NOM,Nom);
								SendDlgItemMessage(hWndDlg3,SUPPRESSION_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SendMessage(hWndDlg3,WM_COMMAND,SUPPRESSION_OK,0L);
							}
							break;
					}
					break;
				case SUPPRESSION_OK:
					GetDlgItemText(hWndDlg3,MODIFICATION_NOM,Nom,20);
					Trouve=FALSE;
					inprec=NULL;
					in=ListeIndicateur;
					while( in )
					{
						if( !strcmp(in->Nom,Nom) )
						{
							insuppr=in;
                            Trouve=TRUE;
							break;
						}
                        inprec=in;
						in=in->suivant;
					}
                    if( Trouve==TRUE )
					{
						if( !strcmp(in->Utilisateur,Utilisateur) || !strcmp(Utilisateur,"administrateur") )
						{
							sprintf(ch,"Suppression de %s ?",Nom);
							n=MessageBox(hWndDlg3,ch,"Suppression",MB_OKCANCEL);
							if( n==IDCANCEL )
								break;
							if( inprec==NULL )
								ListeIndicateur=insuppr->suivant;
							else
								inprec->suivant=insuppr->suivant;
							MessageBox(hWndDlg3,"Suppression effectuée !","Suppression",MB_OK);
							EndDialog(hWndDlg3,TRUE);
						}
						else
						{
							MessageBox(hWndDlg3,"Cet indicateur ne vous appartient pas !","Suppression",MB_OK);
                        }
					}
					else
					{
						MessageBox(hWndDlg3,"Suppression Annulée !!!","Suppression",MB_OK);
					}
					break;
				case SUPPRESSION_ANNULER:
            		EndDialog(hWndDlg3,FALSE);
					break;
			}
			break;
		default:
			break;
	}
	return(NULL);
}

       
BOOL CALLBACK ListeIndicateurDlgProc(HWND hWndDlg4,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			in=ListeIndicateur;
			while( in )
			{
				SendDlgItemMessage(hWndDlg4,LISTE_LISTE,LB_ADDSTRING,0,(LONG)in->Nom);
				in=in->suivant;
            }
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg4,FALSE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case LISTE_LISTE:
					switch(HIWORD(lParam))
					{
						case LBN_SELCHANGE:
							index=SendDlgItemMessage(hWndDlg4,LISTE_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SendDlgItemMessage(hWndDlg4,LISTE_LISTE,LB_GETTEXT,index,(LONG)Nom);
								in=ListeIndicateur;
                                Trouve=FALSE;
								while( in )
								{
									if( !strcmp(in->Nom,Nom) )
									{
                                    	Trouve=TRUE;
										break;
                                    }
									in=in->suivant;
								}
								if( Trouve==TRUE )
                                {
									SetDlgItemText(hWndDlg4,LISTE_NOM,in->Nom);
									SetDlgItemText(hWndDlg4,LISTE_LIBELLE,in->Libelle);
									SetDlgItemText(hWndDlg4,LISTE_UTILISATEUR,in->Utilisateur);
								}
								else
								{
									MessageBox(hWndDlg4,"Liste Annulée !!!","Liste",MB_OK);
			       	            }

							}
							break;
					}
					break;
				case LISTE_SORTIR:
					EndDialog(hWndDlg4,FALSE);
					break;
			}
			break;
		default:
			break;
	}
	return(NULL);
}


BOOL CALLBACK ChoixIndicateurDlgProc(HWND hWndDlg,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			in=ListeIndicateur;
			while( in )
			{
				if( !strcmp(Utilisateur,in->Utilisateur) )
					SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_ADDSTRING,0,(LONG)in->Nom);
				in=in->suivant;
			}
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case INDICATEUR_LISTE:
					switch(HIWORD(lParam))
					{
						case LBN_SELCHANGE:
							index=SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SetDlgItemText(hWndDlg,INDICATEUR_NOM,Nom);
							}
							break;
						case LBN_DBLCLK:
							index=SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SetDlgItemText(hWndDlg,INDICATEUR_NOM,Nom);
								SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SendMessage(hWndDlg,WM_COMMAND,OK,0L);
							}
							break;
					}
					break;
				case OK:
                {
					GetDlgItemText(hWndDlg,INDICATEUR_NOM,Nom,20);
					in=ListeIndicateur;
                    Trouve=FALSE;
					while( in )
					{
						if( !strcmp(in->Nom,Nom) )
						{
                        	Trouve=TRUE;
							break;
						}
						in=in->suivant;
					}
					if( Trouve==TRUE )
					{
						if( !strcmp(in->Utilisateur,Utilisateur) || !strcmp(Utilisateur,"administrateur") )
                        {
							EndDialog(hWndDlg,TRUE);
							DialogBox(hInst,MAKEINTRESOURCE(DIALOG_INDICATEUR_SAISIE),hWnd,dlgprcSaisieIndicateur);
						}
						else
						{
							MessageBox(hWndDlg,"Cet indicateur ne vous appartient pas !","Erreur",MB_OK);
						}
    				}
					else
					{
						MessageBox(hWndDlg,"Saisie Annulée !!!","Saisie",MB_OK);
					}
				}
					break;
				case ANNULER:
                	EndDialog(hWndDlg,FALSE);
					break;
			}
			break;
		default:
			break;
	}
	return(NULL);
}

BOOL CALLBACK Choix2IndicateurDlgProc(HWND hWndDlg,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
            CheckRadioButton(hWndDlg,TOUS,MES,TOUS);
			in=ListeIndicateur;
			while( in )
			{
				SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_ADDSTRING,0,(LONG)in->Nom);
				in=in->suivant;
			}
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case TOUS:
					CheckRadioButton(hWndDlg,TOUS,MES,TOUS);
					SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_RESETCONTENT,0,0L);
					in=ListeIndicateur;
					while( in )
					{
						SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_ADDSTRING,0,(LONG)in->Nom);
						in=in->suivant;
   	   	    		}
					break;
				case MES:
					CheckRadioButton(hWndDlg,TOUS,MES,MES);
					SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_RESETCONTENT,0,0L);
					in=ListeIndicateur;
					while( in )
					{
						if( !strcmp(Utilisateur,in->Utilisateur) )
							SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_ADDSTRING,0,(LONG)in->Nom);
						in=in->suivant;
   	   	    		}
					break;
				case INDICATEUR_LISTE:
					switch(HIWORD(lParam))
					{
						case LBN_SELCHANGE:
							index=SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SetDlgItemText(hWndDlg,INDICATEUR_NOM,Nom);
							}
							break;
						case LBN_DBLCLK:
							index=SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SetDlgItemText(hWndDlg,INDICATEUR_NOM,Nom);
								SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SendMessage(hWndDlg,WM_COMMAND,OK,0L);
							}
							break;
					}
					break;
				case OK:
                {
					GetDlgItemText(hWndDlg,INDICATEUR_NOM,Nom,20);
					in=ListeIndicateur;
                    Trouve=FALSE;
					while( in )
					{
						if( !strcmp(in->Nom,Nom) )
						{
                        	Trouve=TRUE;
							break;
						}
						in=in->suivant;
					}
					if( Trouve==TRUE )
					{
						//if( !strcmp(in->Utilisateur,Utilisateur) || !strcmp(Utilisateur,"administrateur") )
                        //{
							EndDialog(hWndDlg,TRUE);
							DialogBox(hInst,MAKEINTRESOURCE(DIALOG_INDICATEUR_VISUALISATION),hWnd,dlgprcVisualisationIndicateur);
						//}
						//else
						//{
						//	MessageBox(hWndDlg,"Cet indicateur ne vous appartient pas !","Erreur",MB_OK);
						//}
    				}
					else
					{
						MessageBox(hWndDlg,"Visualisation Annulée !!!","Visualisation",MB_OK);
					}
				}
					break;
				case ANNULER:
                	EndDialog(hWndDlg,FALSE);
					break;
			}
			break;
		default:
			break;
	}
	return(NULL);
}


BOOL CALLBACK SaisieIndicateurDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			for( i=1 ; i<13 ; i++ )
			{
				SetDlgItemText(hWndDlg1,i," ");
			}
			for( i=101 ; i<113 ; i++ )
			{
				SetDlgItemText(hWndDlg1,i," ");
			}
			in=ListeIndicateur;
            Trouve=FALSE;
			while( in )
			{
				if( !strcmp(in->Nom,Nom) )
				{
                      	Trouve=TRUE;
					break;
				}
				in=in->suivant;
			}
			if( Trouve==FALSE )
			{
				MessageBox(hWndDlg1,"Saisie Annulée !!!","Saisie",MB_OK);
            	break;
            }
			SetDlgItemText(hWndDlg1,ANNEE,"1994");
			for( i=1 ; i<13 ; i++ )
			{
				sprintf(ch,"%.2f",in->Valeur[4].r[i-1]);
				SetDlgItemText(hWndDlg1,i,ch);
			}
			for( i=101 ; i<113 ; i++ )
			{
				sprintf(ch,"%.2f",in->Valeur[4].p[i-101]);
				SetDlgItemText(hWndDlg1,i,ch);
			}
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg1,TRUE);
			break;
		case WM_VSCROLL :
			GetDlgItemText(hWndDlg1,ANNEE,Annee,20);
			n=atoi(Annee);
			switch(wParam)
			{
				case SB_LINEUP:
					if( n>1990 && n<2010 )
					{
                        n--;
						// sauvegarde des valeurs de l'année courante
						sprintf(Annee,"%d",n);
						SetDlgItemText(hWndDlg1,ANNEE,Annee);
						for( i=1 ; i<13 ; i++ )
						{
							GetDlgItemText(hWndDlg1,i,r,20);
                            in->Valeur[n-PREMIERE_ANNEE+1].r[i-1]=atof(r);
						}
						for( i=101 ; i<113 ; i++ )
						{
							GetDlgItemText(hWndDlg1,i,p,20);
							in->Valeur[n-PREMIERE_ANNEE+1].p[i-101]=atof(p);
						}
						// affichage des valeurs de l'année précédante
						for( i=1 ; i<13 ; i++ )
						{
							sprintf(ch,"%.2f",in->Valeur[n-PREMIERE_ANNEE].r[i-1]);
							SetDlgItemText(hWndDlg1,i,ch);
						}
						for( i=101 ; i<113 ; i++ )
						{
							sprintf(ch,"%.2f",in->Valeur[n-PREMIERE_ANNEE].p[i-101]);
							SetDlgItemText(hWndDlg1,i,ch);
						}
                    }
					else
                    {
						MessageBox(hWndDlg1,"Vous ne pouvez pas descendre en dessous de cette date !","Erreur",MB_OK);
					}
					break;
				case SB_LINEDOWN:
					if( n>=1990 && n<2009 )
					{
						n++;
						sprintf(Annee,"%d",n);
						SetDlgItemText(hWndDlg1,ANNEE,Annee);
						// sauvegarde des valeurs de l'année courante
						for( i=1 ; i<13 ; i++ )
						{
							GetDlgItemText(hWndDlg1,i,r,20);
							in->Valeur[n-PREMIERE_ANNEE-1].r[i-1]=atof(r);
						}
						for( i=101 ; i<113 ; i++ )
						{
							GetDlgItemText(hWndDlg1,i,p,20);
							in->Valeur[n-PREMIERE_ANNEE-1].p[i-101]=atof(p);
						}
						// affichage des valeurs de l'année suivante
						for( i=1 ; i<13 ; i++ )
						{
							sprintf(ch,"%.2f",in->Valeur[n-PREMIERE_ANNEE].r[i-1]);
							SetDlgItemText(hWndDlg1,i,ch);
						}
						for( i=101 ; i<113 ; i++ )
						{
							sprintf(ch,"%.2f",in->Valeur[n-PREMIERE_ANNEE].p[i-101]);
							SetDlgItemText(hWndDlg1,i,ch);
						}
					}
					else
                    {
						MessageBox(hWndDlg1,"Vous ne pouvez pas monter au dessus de cette date !","Erreur",MB_OK);
                    }
					break;
			}
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case OK:
				{
					GetDlgItemText(hWndDlg1,ANNEE,Annee,20);
					if( !(atoi(Annee)>=1990 && atoi(Annee)<2010) )
					{
						sprintf(ch,"Les années doivent être comprises entre %d et %d",PREMIERE_ANNEE,PREMIERE_ANNEE+NB_ANNEE);
						MessageBox(hWndDlg1,ch,"Année",MB_OK);
						break;
					}
					else
					{
						n=atoi(Annee)-PREMIERE_ANNEE;
						for( i=1 ; i<13 ; i++ )
						{
							GetDlgItemText(hWndDlg1,i,r,20);
                            in->Valeur[n].r[i-1]=atof(r);
						}
						for( i=101 ; i<113 ; i++ )
						{
							GetDlgItemText(hWndDlg1,i,p,20);
							in->Valeur[n].p[i-101]=atof(p);
						}
						EndDialog(hWndDlg1,TRUE);
                    }
				}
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

BOOL CALLBACK VisualisationIndicateurDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			in=ListeIndicateur;
            Trouve=FALSE;
			while( in )
			{
				if( !strcmp(in->Nom,Nom) )
				{
                      	Trouve=TRUE;
					break;
				}
				in=in->suivant;
			}
			if( Trouve==FALSE )
			{
				MessageBox(hWndDlg1,"Visualisation Annulée !!!","Visualisation",MB_OK);
            	break;
            }
			SetDlgItemText(hWndDlg1,ANNEE,"1994");
			for( i=1 ; i<13 ; i++ )
			{
				sprintf(ch,"%.2f",in->Valeur[4].r[i-1]);
				SetDlgItemText(hWndDlg1,i,ch);
			}
			for( i=101 ; i<113 ; i++ )
			{
				sprintf(ch,"%.2f",in->Valeur[4].p[i-101]);
				SetDlgItemText(hWndDlg1,i,ch);
			}
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg1,TRUE);
			break;
		case WM_VSCROLL :
			GetDlgItemText(hWndDlg1,ANNEE,Annee,20);
			n=atoi(Annee);
			switch(wParam)
			{
				case SB_LINEUP:
					if( n>1990 && n<2010 )
					{
						n--;
						sprintf(Annee,"%d",n);
						SetDlgItemText(hWndDlg1,ANNEE,Annee);
						// affichage des valeurs de l'année précédante
						for( i=1 ; i<13 ; i++ )
						{
							sprintf(ch,"%.2f",in->Valeur[n-PREMIERE_ANNEE].r[i-1]);
							SetDlgItemText(hWndDlg1,i,ch);
						}
						for( i=101 ; i<113 ; i++ )
						{
							sprintf(ch,"%.2f",in->Valeur[n-PREMIERE_ANNEE].p[i-101]);
							SetDlgItemText(hWndDlg1,i,ch);
						}
                    }
					else
                    {
						MessageBox(hWndDlg1,"Vous ne pouvez pas descendre en dessous de cette date !","Erreur",MB_OK);
					}
					break;
				case SB_LINEDOWN:
					if( n>=1990 && n<2009 )
					{
						n++;
						sprintf(Annee,"%d",n);
						SetDlgItemText(hWndDlg1,ANNEE,Annee);
						// affichage des valeurs de l'année suivante
						for( i=1 ; i<13 ; i++ )
						{
							sprintf(ch,"%.2f",in->Valeur[n-PREMIERE_ANNEE].r[i-1]);
							SetDlgItemText(hWndDlg1,i,ch);
						}
						for( i=101 ; i<113 ; i++ )
						{
							sprintf(ch,"%.2f",in->Valeur[n-PREMIERE_ANNEE].p[i-101]);
							SetDlgItemText(hWndDlg1,i,ch);
						}
					}
					else
                    {
						MessageBox(hWndDlg1,"Vous ne pouvez pas monter au dessus de cette date !","Erreur",MB_OK);
                    }
					break;
			}
            break;
		case WM_COMMAND:
			switch(wParam)
			{
				case OK:
				{
					EndDialog(hWndDlg1,TRUE);
                }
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

void DrawBitmap(HDC hdc,HBITMAP hBitmap,short xStart,short yStart)
{
	BITMAP bm;
	HDC hdcMem;
	DWORD dwSize;
	POINT ptSize, ptOrg;

	hdcMem=CreateCompatibleDC(hdc);
	SelectObject(hdcMem,hBitmap);
	SetMapMode(hdcMem,GetMapMode(hdc));
	GetObject(hBitmap,sizeof(BITMAP),(LPSTR) &bm);
	ptSize.x=bm.bmWidth;
	ptSize.y=bm.bmHeight;
	DPtoLP(hdc,&ptSize,1);
	ptOrg.x=0;
	ptOrg.y=0;
	DPtoLP(hdcMem,&ptOrg,1);
	BitBlt(hdc,xStart,yStart,ptSize.x,ptSize.y,hdcMem,ptOrg.x,ptOrg.y,SRCCOPY);
	DeleteDC(hdcMem);
}


BOOL CALLBACK IntroDlgProc(HWND hWndDlg,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			return(TRUE);
        case WM_PAINT:
			BeginPaint(hWndDlg,&ps);
            EndPaint(hWndDlg,&ps);
			hdc=GetDC(hWndDlg);
			GetClientRect(hWndDlg,&rect);
			hBitmap=LoadBitmap(hInst,"BITMAP_1");
			DrawBitmap(hdc,hBitmap,10,10);
			ReleaseDC(hWndDlg,hdc);
        	break;
		case WM_CLOSE:
			if( debut==1 )
			{
				EndDialog(hWndDlg,TRUE);
				PostQuitMessage(0);
			}
			else
				EndDialog(hWndDlg,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case INTRO_OK:
					EndDialog(hWndDlg,TRUE);
					if( debut==1 )
						DialogBox(hInst,MAKEINTRESOURCE(DIALOG_UTILISATEUR),hWnd,dlgprcUtilisateur);
					break;
			   }
			break;
		default:
			break;
	}
	return(NULL);
}


BOOL CALLBACK Choix3IndicateurDlgProc(HWND hWndDlg,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			in=ListeIndicateur;
			while( in )
			{
				SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_ADDSTRING,0,(LONG)in->Nom);
				in=in->suivant;
			}
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg,TRUE);
			break;
		case WM_COMMAND:
			switch(wParam)
			{
				case INDICATEUR_LISTE:
					switch(HIWORD(lParam))
					{
						case LBN_SELCHANGE:
							index=SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SetDlgItemText(hWndDlg,INDICATEUR_NOM,Nom);
							}
							break;
						case LBN_DBLCLK:
							index=SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_GETCURSEL,NULL,NULL);
							if( index!=LB_ERR )
                            {
								SetDlgItemText(hWndDlg,INDICATEUR_NOM,Nom);
								SendDlgItemMessage(hWndDlg,INDICATEUR_LISTE,LB_GETTEXT,index,(LONG)Nom);
								SendMessage(hWndDlg,WM_COMMAND,OK,0L);
							}
							break;
					}
					break;
				case OK:
                {
					GetDlgItemText(hWndDlg,INDICATEUR_NOM,Nom,20);
					in=ListeIndicateur;
                    Trouve=FALSE;
					while( in )
					{
						if( !strcmp(in->Nom,Nom) )
						{
							Trouve=TRUE;
							break;
						}
						in=in->suivant;
					}
					if( Trouve==TRUE )
					{
						if( !strcmp(in->Utilisateur,Utilisateur) || !strcmp(Utilisateur,"administrateur") )
                        {
							EndDialog(hWndDlg,TRUE);
							DialogBox(hInst,MAKEINTRESOURCE(DIALOG_INDICATEUR_EPURATION),hWnd,dlgprcEpurationIndicateur);
						}
						else
						{
							MessageBox(hWndDlg,"Cet indicateur ne vous appartient pas !","Erreur",MB_OK);
						}
    				}
					else
					{
						MessageBox(hWndDlg,"Epuration Annulée !!!","Epuration",MB_OK);
					}
				}
					break;
				case ANNULER:
                	EndDialog(hWndDlg,FALSE);
					break;
			}
			break;
		default:
			break;
	}
	return(NULL);
}


BOOL CALLBACK EpurationIndicateurDlgProc(HWND hWndDlg1,UINT Message,WPARAM wParam,LPARAM lParam)
{
	switch(Message)
	{
		case WM_INITDIALOG:
			sprintf(ch,"%d",1990);
			SetDlgItemText(hWndDlg1,DEPUIS,ch);
			sprintf(ch,"%d",2009);
			SetDlgItemText(hWndDlg1,JUSQUA,ch);
			return(TRUE);
		case WM_CLOSE:
			EndDialog(hWndDlg1,TRUE);
			break;
		case WM_VSCROLL:
		{
			WORD num;
			num=GetWindowWord(HIWORD(lParam),GWW_ID);
			switch(num)
			{
				case HBDEPUIS:
					switch(wParam)
					{
						case SB_LINEUP:
							GetDlgItemText(hWndDlg1,DEPUIS,Annee,20);
							n=atoi(Annee);
							if( n>1990 && n<2010 )
							{
								n--;
								sprintf(Annee,"%d",n);
								SetDlgItemText(hWndDlg1,DEPUIS,Annee);
                            }
							else
           		    		{
								MessageBox(hWndDlg1,"Vous ne pouvez pas descendre en dessous de cette date !","Erreur",MB_OK);
							}
                            break;
						case SB_LINEDOWN:
							GetDlgItemText(hWndDlg1,DEPUIS,Annee,20);
							n=atoi(Annee);
							if( n>=1990 && n<2009 )
							{
								n++;
								sprintf(Annee,"%d",n);
								SetDlgItemText(hWndDlg1,DEPUIS,Annee);
							}
							else
	  		                {
								MessageBox(hWndDlg1,"Vous ne pouvez pas monter au dessus de cette date !","Erreur",MB_OK);
							}
							break;
					}
					break;
				case HBJUSQUA:
					switch(wParam)
					{
						case SB_LINEUP:
							GetDlgItemText(hWndDlg1,JUSQUA,Annee,20);
							n=atoi(Annee);
							if( n>1990 && n<2010 )
							{
								n--;
								sprintf(Annee,"%d",n);
								SetDlgItemText(hWndDlg1,JUSQUA,Annee);
                            }
							else
           		    		{
								MessageBox(hWndDlg1,"Vous ne pouvez pas descendre en dessous de cette date !","Erreur",MB_OK);
							}
                            break;
						case SB_LINEDOWN:
							GetDlgItemText(hWndDlg1,JUSQUA,Annee,20);
							n=atoi(Annee);
							if( n>=1990 && n<2009 )
							{
								n++;
								sprintf(Annee,"%d",n);
								SetDlgItemText(hWndDlg1,JUSQUA,Annee);
							}
							else
	  		                {
								MessageBox(hWndDlg1,"Vous ne pouvez pas monter au dessus de cette date !","Erreur",MB_OK);
							}
							break;
					}
					break;
			}
			break;
        }
		case WM_COMMAND:
			switch(wParam)
			{
				case OK:
					GetDlgItemText(hWndDlg1,DEPUIS,Depuis,20);
                    n1=atoi(Depuis);
					GetDlgItemText(hWndDlg1,JUSQUA,Jusqua,20);
					n2=atoi(Jusqua);
					if( n1>n2 )
                    {
						MessageBox(hWndDlg1,"Veuillez recommencer !","Erreur, ordre des années",MB_OK);
						break;
					}
					if( MessageBox(hWndDlg1,"Voulez-vous confirmer ?","Confirmation",MB_OKCANCEL)==IDOK )
                    {
						for( i=n1 ; i<n2+1 ; i++ )
   	                	{
							for( n=0 ; n<12 ; n++ )
							{
								in->Valeur[i-1990].r[n]=0;
								in->Valeur[i-1990].p[n]=0;
							}
						}
						MessageBox(hWndDlg1,"Epuration effectuée !","Epuration",MB_OK);
						EndDialog(hWndDlg1,TRUE);
					}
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

void Charger(void)
{
	// centre
	hCentre=OpenFile("centre.dat",&OfStruct,OF_READ | OF_SHARE_DENY_WRITE );
	if( hCentre==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !","CENTRE.DAT",MB_OK);
		PostQuitMessage(0);
	}
    if( read(hCentre,&Centre,sizeof(struct Centre))==0 )
    {
		MessageBox(hWnd,"Lecture impossible !","CENTRE.DAT",MB_OK);
		PostQuitMessage(0);
	}
 	if( close(hCentre)==-1 )
	{
		MessageBox(hWnd,"Fermeture impossible !","CENTRE.DAT",MB_OK);
		PostQuitMessage(0);
	}

    // section
	hSection=OpenFile("section.dat",&OfStruct,OF_READ | OF_SHARE_DENY_WRITE );
	if( hSection==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !","SECTION.DAT",MB_OK);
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
		MessageBox(hWnd,"Fermeture impossible !","SECTION.DAT",MB_OK);
		PostQuitMessage(0);
	}

    // groupe
	hGroupe=OpenFile("groupe.dat",&OfStruct,OF_READ | OF_SHARE_DENY_WRITE );
	if( hGroupe==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !","GROUPE.DAT",MB_OK);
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
		MessageBox(hWnd,"Fermeture impossible !","GROUPE.DAT",MB_OK);
		PostQuitMessage(0);
	}

    // indicateur
	hIndicateur=OpenFile("indic.dat",&OfStruct,OF_READ | OF_SHARE_DENY_WRITE );
	if( hIndicateur==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !","INDIC.DAT",MB_OK);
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
		MessageBox(hWnd,"Fermeture impossible !","INDIC.DAT",MB_OK);
		PostQuitMessage(0);
	}

	// etat
	hEtat=OpenFile("etat.dat",&OfStruct,OF_READ | OF_SHARE_DENY_WRITE );
	if( hEtat==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !","ETAT.DAT",MB_OK);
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
		MessageBox(hWnd,"Fermeture impossible !","ETAT.DAT",MB_OK);
		PostQuitMessage(0);
	}
}

void Sauver(void)
{
	// centre
	strcpy(ch,chemin);
	strcat(ch,"\\centre.dat");
	hCentre=OpenFile(ch,&OfStruct,OF_CREATE | OF_SHARE_EXCLUSIVE );
	if( hCentre==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !",ch,MB_OK);
		PostQuitMessage(0);
	}
	if( write(hCentre,&Centre,sizeof(struct Centre))<sizeof(struct Centre) )
	{
		MessageBox(hWnd,"Ecriture impossible !",ch,MB_OK);
		PostQuitMessage(0);
	}
	if( close(hCentre)==-1 )
	{
		MessageBox(hWnd,"Fermeture impossible !",ch,MB_OK);
		PostQuitMessage(0);
	}

    //section
	strcpy(ch,chemin);
	strcat(ch,"\\section.dat");
	hSection=OpenFile(ch,&OfStruct,OF_CREATE | OF_SHARE_EXCLUSIVE );
	if( hSection==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !",ch,MB_OK);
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
		MessageBox(hWnd,"Fermeture impossible !",ch,MB_OK);
		PostQuitMessage(0);
	}

    // groupe
	strcpy(ch,chemin);
	strcat(ch,"\\groupe.dat");
	hGroupe=OpenFile(ch,&OfStruct,OF_CREATE | OF_SHARE_EXCLUSIVE );
	if( hGroupe==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !",ch,MB_OK);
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
		MessageBox(hWnd,"Fermeture impossible !",ch,MB_OK);
		PostQuitMessage(0);
	}

	// indicateur
	strcpy(ch,chemin);
	strcat(ch,"\\indic.dat");
	hIndicateur=OpenFile(ch,&OfStruct,OF_CREATE | OF_SHARE_EXCLUSIVE );
	if( hIndicateur==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !",ch,MB_OK);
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
		MessageBox(hWnd,"Fermeture impossible !",ch,MB_OK);
		PostQuitMessage(0);
	}

   	// etat
	strcpy(ch,chemin);
	strcat(ch,"\\etat.dat");
	hEtat=OpenFile(ch,&OfStruct,OF_CREATE | OF_SHARE_EXCLUSIVE );
	if( hEtat==-1 )
	{
		MessageBox(hWnd,"Ouverture impossible !",ch,MB_OK);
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
		MessageBox(hWnd,"Fermeture impossible !",ch,MB_OK);
		PostQuitMessage(0);
	}
}

void CreerEtat2(HWND hWndDlg1,char *Nom,char *Utilisateur,struct Indic Indicateur[NB_INDICATEUR])
{
	struct Etat *UnEtat=(struct Etat *)malloc(1*sizeof(struct Etat));
	struct Etat *ee;
	if( UnEtat==NULL )
	{
		MessageBox(hWndDlg1,"Allocation mémoire impossible !","Erreur",MB_OK);
		return;
    }
	strcpy(UnEtat->Nom,Nom);
	strcpy(UnEtat->Utilisateur,Utilisateur);
	for( i=0 ; i<NB_INDICATEUR ; i++ )
 	{
		UnEtat->Indicateur[i]=Indicateur[i];
    }
	UnEtat->suivant=NULL;
	if( DernierEtat()==NULL )
	{
		ListeEtat=UnEtat;
		return;
	}
	ee=DernierEtat();
	ee->suivant=UnEtat;
}

struct Etat *DernierEtat(void)
{
	e=ListeEtat;
	if( e==NULL )
    	return(e);
	while( e )
	{
		eprec=e;
		e=e->suivant;
	}
	return(eprec);
}

int NombreEtat(void)
{
	n=0;
    e=ListeEtat;
	while( e )
	{
		n++;
		e=e->suivant;
	}
	return(n);
}








