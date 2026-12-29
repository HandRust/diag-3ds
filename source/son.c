#include <string.h>
#include <math.h>
#include "ui.h"

#define FREQ 22050
#define N (FREQ / 2)          // un bip d'une demi-seconde

static ndspWaveBuf tampon;

static void jouer(s16 *son, float gauche, float droite)
{
	float volume[12] = { 0 };
	volume[0] = gauche;
	volume[1] = droite;
	ndspChnWaveBufClear(0);
	ndspChnSetMix(0, volume);
	memset(&tampon, 0, sizeof(tampon));
	tampon.data_vaddr = son;
	tampon.nsamples = N;
	ndspChnWaveBufAdd(0, &tampon);
}

void testSon(void)
{
	s16 *son = NULL;
	bool ok = R_SUCCEEDED(ndspInit());
	if (ok)
	{
		son = linearAlloc(N * sizeof(s16));
		if (!son) { ndspExit(); ok = false; }
	}
	if (ok)
	{
		for (int i = 0; i < N; i++)
			son[i] = 12000 * sinf(2 * M_PI * 440 * i / FREQ);
		DSP_FlushDataCache(son, N * sizeof(s16));
		ndspSetOutputMode(NDSP_OUTPUT_STEREO);
		ndspChnReset(0);
		ndspChnSetRate(0, FREQ);
		ndspChnSetFormat(0, NDSP_FORMAT_MONO_PCM16);
	}

	int images = 0, cote = 0;   // 1 = gauche, 2 = droite, 3 = les deux

	while (aptMainLoop())
	{
		hidScanInput();
		u32 presse = hidKeysDown();
		if ((presse & KEY_B) || retour_touche()) break;

		int demande = 0;
		if (presse & KEY_LEFT)  demande = 1;
		if (presse & KEY_RIGHT) demande = 2;
		if (presse & KEY_A)     demande = 3;
		if (ok && demande)
		{
			jouer(son, (demande & 1) ? 1 : 0, (demande & 2) ? 1 : 0);
			cote = demande;
			images = 30;        // allume la case une demi-seconde
		}
		if (images > 0) images--;
		else cote = 0;

		ui_debut();
		ui_haut(FOND);
		titre(T("Test du son", "Sound test"));
		rond(40, 75, 150, 100, 18, (cote & 1) ? VERT : BLANC);
		rond(210, 75, 150, 100, 18, (cote & 2) ? VERT : BLANC);
		texte(T("GAUCHE", "LEFT"), 115, 112, 0.8f, NOIR);
		texte(T("DROITE", "RIGHT"), 285, 112, 0.8f, NOIR);
		texte(ok ? T("Fleches : un cote      A : les deux",
		             "Arrows : one side      A : both")
		         : T("Son indisponible (dspfirm.cdc ?)",
		             "Sound unavailable (dspfirm.cdc ?)"), 200, 200, 0.6f, BLANC);

		ui_bas(FOND);
		texte(T("B : retour", "B : back"), 160, 150, 0.55f, BLANC);
		bouton_retour();
		ui_fin();
	}

	if (ok)
	{
		ndspChnWaveBufClear(0);
		ndspExit();
		linearFree(son);
	}
}
