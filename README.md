# Diag 3DS

*Outil de diagnostic pour la famille Nintendo 3DS — [English below](#english)*

![icone](icon.png)

## Fonctions
- Test des boutons, du stick et du C-Stick (modèles New)
- Test de l'écran tactile
- Test des couleurs de l'écran du haut
- Informations système : modèle, batterie, charge
- Test du son gauche / droite
- Bilan « OK / à vérifier »
- Français et anglais (X dans le menu)

## Installation
Une console modifiée est nécessaire. Fichiers disponibles dans les *Releases*.
- `diag.3dsx` : copier dans le dossier `3ds` de la carte SD, puis lancer via le Homebrew Launcher.
- `diag.cia` : installer avec un gestionnaire de titres comme FBI.

Le test du son nécessite `sdmc:/3ds/dspfirm.cdc`, à extraire de votre propre console.

Testé sur New 2DS XL. Les autres modèles restent à vérifier.

## Compiler
Avec devkitPro (groupe `3ds-dev`) : `make`. Pour le CIA, placer `makerom` et `bannertool` dans `cia/`, puis `sh cia/creer_cia.sh`.

## Crédits
Créé par HandRust, avec une grande partie du code générée avec l'aide d'une IA (Claude).

---

## English
Diagnostic tool for the Nintendo 3DS family.

**Features:** buttons, Circle Pad and C-Stick (New models), touch screen, top screen colors, system info, left/right sound test, "OK / check it" report, French and English (X in the menu).

**Install (modded console required):** copy `diag.3dsx` to the `3ds` folder of the SD card and start it from the Homebrew Launcher, or install `diag.cia` with a title manager such as FBI. The sound test needs `sdmc:/3ds/dspfirm.cdc`, dumped from your own console.

Tested on a New 2DS XL only.

**Build:** with devkitPro (`3ds-dev`), run `make`. For the CIA, put `makerom` and `bannertool` in `cia/`, then run `sh cia/creer_cia.sh`.

**Credits:** made by HandRust, with much of the code generated with AI assistance (Claude).
