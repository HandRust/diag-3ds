#include "ui.h"

int etat[5];
bool anglais;

int main(void)
{
	ui_init();
	ptmuInit();
	cfguInit();

	u8 langueConsole = CFG_LANGUAGE_EN;
	CFGU_GetSystemLanguage(&langueConsole);
	anglais = langueConsole != CFG_LANGUAGE_FR;

	int choix = 0;
	while (aptMainLoop())
	{
		int r = menuGraphique(choix);
		if (r < 0) break;
		if (r == 5) { afficherBilan(); continue; }
		choix = r;

		if      (r == 0) testBoutons();
		else if (r == 1) testTactile();
		else if (r == 2) testCouleurs();
		else if (r == 3) testInfos();
		else             testSon();

		if (r != 3)      // les infos systeme ne se notent pas
		{
			const char *noms[5] = {
				T("Boutons et sticks", "Buttons and sticks"),
				T("Ecran tactile", "Touch screen"),
				T("Couleurs d'ecran", "Screen colors"), "",
				T("Son", "Sound") };
			int v = demanderVerdict(noms[r]);
			if (v) etat[r] = v;
		}
	}

	cfguExit();
	ptmuExit();
	ui_quitter();
	return 0;
}
