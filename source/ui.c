#include "ui.h"

static C3D_RenderTarget *haut, *bas;
static C2D_TextBuf tampon;

void ui_init(void)
{
	gfxInitDefault();
	C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
	C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
	C2D_Prepare();
	haut = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
	bas  = C2D_CreateScreenTarget(GFX_BOTTOM, GFX_LEFT);
	tampon = C2D_TextBufNew(1024);
}

void ui_quitter(void)
{
	C2D_TextBufDelete(tampon);
	C2D_Fini();
	C3D_Fini();
	gfxExit();
}

void ui_debut(void)
{
	C2D_TextBufClear(tampon);
	C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
}

void ui_haut(u32 couleur)
{
	C2D_TargetClear(haut, couleur);
	C2D_SceneBegin(haut);
}

void ui_bas(u32 couleur)
{
	C2D_TargetClear(bas, couleur);
	C2D_SceneBegin(bas);
}

void ui_fin(void)
{
	C3D_FrameEnd(0);
}

void rond(float x, float y, float l, float h, float r, u32 c)
{
	C2D_DrawRectSolid(x + r, y, 0, l - 2 * r, h, c);
	C2D_DrawRectSolid(x, y + r, 0, l, h - 2 * r, c);
	C2D_DrawCircleSolid(x + r,     y + r,     0, r, c);
	C2D_DrawCircleSolid(x + l - r, y + r,     0, r, c);
	C2D_DrawCircleSolid(x + r,     y + h - r, 0, r, c);
	C2D_DrawCircleSolid(x + l - r, y + h - r, 0, r, c);
}

void texte(const char *s, float x, float y, float taille, u32 c)
{
	C2D_Text t;
	C2D_TextParse(&t, tampon, s);
	C2D_TextOptimize(&t);
	C2D_DrawText(&t, C2D_WithColor | C2D_AlignCenter,
	             x, y, 0.5f, taille, taille, c);
}

void titre(const char *s)
{
	rond(20, 10, 360, 40, 14, BLANC);
	texte(s, 200, 18, 0.8f, ROUGE);
}

void bouton_retour(void)
{
	rond(90, 195, 140, 36, 12, JAUNE);
	texte(T("Retour", "Back"), 160, 203, 0.65f, NOIR);
}

bool retour_touche(void)
{
	if (!(hidKeysDown() & KEY_TOUCH)) return false;
	touchPosition p;
	hidTouchRead(&p);
	return p.px >= 90 && p.px < 230 && p.py >= 195 && p.py < 231;
}
