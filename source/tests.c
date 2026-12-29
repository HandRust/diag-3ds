#include <stdio.h>
#include "ui.h"

static void dessinerStick(float cx, circlePosition p)
{
	float dx = p.dx * 40 / 156.0f, dy = -p.dy * 40 / 156.0f;
	if (dx > 40) dx = 40;
	if (dx < -40) dx = -40;
	if (dy > 40) dy = 40;
	if (dy < -40) dy = -40;
	C2D_DrawCircleSolid(cx, 85, 0, 55, BLANC);
	C2D_DrawCircleSolid(cx, 85, 0, 3, GRIS);
	C2D_DrawCircleSolid(cx + dx, 85 + dy, 0, 11, ROUGE);
}

void testBoutons(void)
{
	static const u32 codes[14] = { KEY_L, KEY_ZL, KEY_ZR, KEY_R,
		KEY_A, KEY_B, KEY_X, KEY_Y,
		KEY_DUP, KEY_DDOWN, KEY_DLEFT, KEY_DRIGHT,
		KEY_START, KEY_SELECT };
	const char *noms[14] = { "L", "ZL", "ZR", "R",
		"A", "B", "X", "Y",
		T("Haut", "Up"), T("Bas", "Down"), T("Gauche", "Left"), T("Droite", "Right"),
		"START", "SELECT" };
	char s[64];

	bool neuf = false;          // le C-Stick n'existe que sur les modeles "New"
	APT_CheckNew3DS(&neuf);
	bool cstick = neuf && R_SUCCEEDED(irrstInit());

	while (aptMainLoop())
	{
		hidScanInput();
		u32 tenu = hidKeysHeld();
		if ((tenu & KEY_START) && (tenu & KEY_SELECT)) break;
		if (retour_touche()) break;

		circlePosition stick;
		hidCircleRead(&stick);

		ui_debut();
		ui_haut(FOND);
		titre(T("Boutons et stick", "Buttons and stick"));
		for (int i = 0; i < 14; i++)
		{
			if (!neuf && (codes[i] == KEY_ZL || codes[i] == KEY_ZR)) continue;
			float x = 22 + (i % 4) * 91;
			float y = 66 + (i / 4) * 42;
			rond(x, y, 83, 32, 10, (tenu & codes[i]) ? VERT : BLANC);
			texte(noms[i], x + 41, y + 7, 0.6f, NOIR);
		}

		circlePosition c = { 0, 0 };
		if (cstick)
		{
			irrstScanInput();
			irrstCstickRead(&c);
		}

		ui_bas(FOND);
		dessinerStick(cstick ? 90 : 160, stick);
		texte("Stick", cstick ? 90 : 160, 150, 0.5f, BLANC);
		if (cstick)
		{
			dessinerStick(230, c);
			texte("C-Stick", 230, 150, 0.5f, BLANC);
		}
		snprintf(s, sizeof(s), "X : %d   Y : %d", stick.dx, stick.dy);
		texte(s, 160, 6, 0.5f, BLANC);
		texte(T("ou START + SELECT", "or START + SELECT"), 160, 173, 0.45f, BLANC);
		bouton_retour();
		ui_fin();
	}

	if (cstick) irrstExit();
}

#define MAX_POINTS 1500

void testTactile(void)
{
	static struct { u16 x, y; bool suite; } points[MAX_POINTS];
	int nombre = 0;
	bool appuye = false;
	char s[64];
	snprintf(s, sizeof(s), "%s", T("Touche l'ecran du bas", "Touch the bottom screen"));

	while (aptMainLoop())
	{
		hidScanInput();
		u32 presse = hidKeysDown();
		if (presse & KEY_B) return;
		if (presse & KEY_X) nombre = 0;

		if (hidKeysHeld() & KEY_TOUCH)
		{
			touchPosition p;
			hidTouchRead(&p);
			snprintf(s, sizeof(s), "Position  X : %d   Y : %d", p.px, p.py);
			bool nouveau = !appuye || nombre == 0 ||
				points[nombre - 1].x != p.px || points[nombre - 1].y != p.py;
			if (nouveau && nombre < MAX_POINTS)
			{
				points[nombre].x = p.px;
				points[nombre].y = p.py;
				points[nombre].suite = appuye && nombre > 0;
				nombre++;
			}
			appuye = true;
		}
		else appuye = false;

		ui_debut();
		ui_haut(FOND);
		titre(T("Ecran tactile", "Touch screen"));
		rond(50, 80, 300, 90, 18, BLANC);
		texte(T("Dessine sur l'ecran du bas", "Draw on the bottom screen"), 200, 98, 0.65f, NOIR);
		texte(s, 200, 130, 0.65f, ROUGE);
		texte(T("X : effacer      B : retour", "X : clear      B : back"), 200, 200, 0.6f, BLANC);

		ui_bas(BLANC);
		for (int i = 0; i < nombre; i++)
		{
			if (points[i].suite)
				C2D_DrawLine(points[i - 1].x, points[i - 1].y, FOND,
				             points[i].x, points[i].y, FOND, 4, 0);
			else
				C2D_DrawCircleSolid(points[i].x, points[i].y, 0, 2, FOND);
		}
		ui_fin();
	}
}

void testCouleurs(void)
{
	static const u32 couleurs[5] = { RGB(255, 0, 0), RGB(0, 255, 0),
		RGB(0, 0, 255), RGB(255, 255, 255), RGB(0, 0, 0) };
	const char *noms[5] = { T("Rouge", "Red"), T("Vert", "Green"),
		T("Bleu", "Blue"), T("Blanc", "White"), T("Noir", "Black") };
	int i = 0;

	while (aptMainLoop())
	{
		hidScanInput();
		u32 presse = hidKeysDown();
		if ((presse & KEY_B) || retour_touche()) return;
		if (presse & KEY_A) i = (i + 1) % 5;

		ui_debut();
		ui_haut(couleurs[i]);

		ui_bas(FOND);
		rond(40, 30, 240, 100, 18, BLANC);
		texte(noms[i], 160, 46, 1.0f, ROUGE);
		texte(T("A : couleur suivante", "A : next color"), 160, 92, 0.6f, NOIR);
		texte(T("B : retour", "B : back"), 160, 150, 0.55f, BLANC);
		bouton_retour();
		ui_fin();
	}
}

static void ligne(float y, const char *nom, const char *valeur)
{
	rond(40, y, 320, 34, 10, BLANC);
	texte(nom, 130, y + 7, 0.65f, NOIR);
	texte(valeur, 270, y + 7, 0.65f, ROUGE);
}

void testInfos(void)
{
	static const char *modeles[6] = { "3DS", "3DS XL", "New 3DS",
	                                  "2DS", "New 3DS XL", "New 2DS XL" };
	char batterie_s[16], curseur_s[16];

	while (aptMainLoop())
	{
		hidScanInput();
		if ((hidKeysDown() & KEY_B) || retour_touche()) return;

		u8 modele = 0, batterie = 0, charge = 0;
		CFGU_GetSystemModel(&modele);
		PTMU_GetBatteryLevel(&batterie);
		PTMU_GetBatteryChargeState(&charge);
		snprintf(batterie_s, sizeof(batterie_s), "%d / 5", batterie);
		snprintf(curseur_s, sizeof(curseur_s), "%d %%",
		         (int)(osGet3DSliderState() * 100));

		ui_debut();
		ui_haut(FOND);
		titre(T("Infos systeme", "System info"));
		ligne(64,  T("Modele", "Model"), modele < 6 ? modeles[modele] : "?");
		ligne(104, T("Batterie", "Battery"), batterie_s);
		ligne(144, T("En charge", "Charging"), charge ? T("oui", "yes") : T("non", "no"));
		if (modele == 3 || modele == 5)     // 2DS et New 2DS XL
			ligne(184, T("Affichage", "Display"), "2D");
		else
			ligne(184, T("Curseur 3D", "3D slider"), curseur_s);

		ui_bas(FOND);
		texte(T("B : retour", "B : back"), 160, 150, 0.55f, BLANC);
		bouton_retour();
		ui_fin();
	}
}

int demanderVerdict(const char *nom)
{
	while (aptMainLoop())
	{
		hidScanInput();
		u32 presse = hidKeysDown();
		if (presse & KEY_A) return 1;
		if (presse & KEY_B) return 2;
		if (presse & KEY_TOUCH)
		{
			touchPosition p;
			hidTouchRead(&p);
			if (p.py >= 80 && p.py < 140)
			{
				if (p.px >= 20 && p.px < 150)  return 1;
				if (p.px >= 170 && p.px < 300) return 2;
			}
		}

		ui_debut();
		ui_haut(FOND);
		titre(nom);
		rond(50, 80, 300, 80, 18, BLANC);
		texte(T("Tout fonctionne ?", "Everything works?"), 200, 105, 0.9f, NOIR);

		ui_bas(FOND);
		rond(20, 80, 130, 60, 14, VERT);
		rond(170, 80, 130, 60, 14, ROUGE);
		texte("A : OK", 85, 99, 0.7f, NOIR);
		texte(T("B : Probleme", "B : Problem"), 235, 99, 0.6f, BLANC);
		ui_fin();
	}
	return 0;
}

void afficherBilan(void)
{
	static const int lignes[4] = { 0, 1, 2, 4 };
	const char *noms[4] = { T("Boutons", "Buttons"), T("Tactile", "Touch"),
		T("Ecrans", "Screens"), T("Son", "Sound") };
	const char *verdicts[3] = { T("Pas teste", "Not tested"), "OK",
		T("A verifier", "Check it") };

	while (aptMainLoop())
	{
		hidScanInput();
		if ((hidKeysDown() & KEY_B) || retour_touche()) return;

		ui_debut();
		ui_haut(FOND);
		titre(T("Bilan", "Report"));
		for (int i = 0; i < 4; i++)
			ligne(64 + i * 40, noms[i], verdicts[etat[lignes[i]]]);

		ui_bas(FOND);
		texte(T("B : retour", "B : back"), 160, 150, 0.55f, BLANC);
		bouton_retour();
		ui_fin();
	}
}
