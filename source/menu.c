#include "ui.h"

static const char *noms[2][5] = {
	{ "Boutons et stick", "Ecran tactile", "Couleurs d'ecran",
	  "Infos systeme", "Test du son" },
	{ "Buttons and stick", "Touch screen", "Screen colors",
	  "System info", "Sound test" } };

// Renvoie le numero du test choisi (0 a 4), ou -1 pour quitter
int menuGraphique(int choix)
{
	while (aptMainLoop())
	{
		hidScanInput();
		u32 presse = hidKeysDown();

		if (presse & KEY_START) return -1;
		if (presse & KEY_DOWN) choix = (choix + 1) % 5;
		if (presse & KEY_UP)   choix = (choix + 4) % 5;
		if (presse & KEY_A)    return choix;
		if (presse & KEY_Y)    return 5;          // bilan
		if (presse & KEY_X)    anglais = !anglais; // FR <-> EN

		if (presse & KEY_TOUCH)
		{
			touchPosition p;
			hidTouchRead(&p);
			for (int i = 0; i < 5; i++)
				if (p.px >= 20 && p.px < 300 &&
				    p.py >= 6 + i * 46 && p.py < 46 + i * 46)
					return i;
		}

		ui_debut();
		ui_haut(FOND);
		rond(50, 50, 300, 110, 20, BLANC);
		texte("DIAG 3DS", 200, 66, 1.4f, ROUGE);
		texte(T("Teste ta console", "Test your console"), 200, 122, 0.7f, NOIR);
		texte(T("A : valider   Y : bilan   START : quitter",
		        "A : select   Y : report   START : quit"), 200, 195, 0.55f, BLANC);
		texte(T("X : English", "X : Francais"), 200, 217, 0.5f, JAUNE);

		ui_bas(FOND);
		for (int i = 0; i < 5; i++)
		{
			float y = 6 + i * 46;
			if (i == choix) rond(14, y - 3, 292, 46, 14, BLANC);
			rond(20, y, 280, 40, 12, i == choix ? JAUNE : BLANC);
			texte(noms[anglais][i], 160, y + 9, 0.7f, NOIR);
			if (etat[i])     // pastille verte ou rouge
				C2D_DrawCircleSolid(280, y + 20, 0.5f, 8, etat[i] == 1 ? VERT : ROUGE);
		}
		ui_fin();
	}
	return -1;
}
