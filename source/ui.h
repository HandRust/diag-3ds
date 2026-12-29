// Outils graphiques communs a tous les ecrans
#pragma once
#include <3ds.h>
#include <citro2d.h>

#define RGB(r, g, b) ((u32)(r) | ((u32)(g) << 8) | ((u32)(b) << 16) | 0xFF000000u)
#define FOND   RGB(30, 90, 200)
#define BLANC  RGB(255, 255, 255)
#define NOIR   RGB(30, 30, 40)
#define JAUNE  RGB(255, 205, 40)
#define ROUGE  RGB(225, 50, 60)
#define VERT   RGB(70, 200, 100)
#define GRIS   RGB(210, 215, 225)

void ui_init(void);
void ui_quitter(void);
void ui_debut(void);              // debut d'une image
void ui_haut(u32 couleur);        // dessiner sur l'ecran du haut
void ui_bas(u32 couleur);         // dessiner sur l'ecran du bas
void ui_fin(void);                // fin de l'image

void rond(float x, float y, float l, float h, float r, u32 c);
void texte(const char *s, float x, float y, float taille, u32 c);   // centre sur x
void titre(const char *s);                                          // bandeau du haut
void bouton_retour(void);                                           // bas de l'ecran tactile
bool retour_touche(void);

int  menuGraphique(int choix);
void testBoutons(void);
void testTactile(void);
void testCouleurs(void);
void testInfos(void);
void testSon(void);
void afficherBilan(void);
int  demanderVerdict(const char *nom);   // 1 = OK, 2 = a verifier

// resultat de chaque ligne du menu : 0 = pas teste, 1 = OK, 2 = a verifier
extern int etat[5];

extern bool anglais;                       // false = francais, true = anglais
#define T(fr, en) (anglais ? (en) : (fr))
