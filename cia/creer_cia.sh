#!/bin/sh
# Fabrique diag.cia. A lancer depuis MSYS2 : sh creer_cia.sh
cd "$(dirname "$0")" || exit 1
for f in makerom.exe bannertool.exe ../diag.elf ../icon.png; do
	[ -f "$f" ] || { echo "Il manque : $f"; exit 1; }
done
# banniere 3D si banner.cgfx existe, sinon l'image
if [ -f banner.cgfx ]; then
	./bannertool.exe makebanner -ci banner.cgfx -a banner.wav -o banner.bnr || exit 1
	DRAPEAUX="visible,extendedbanner"
else
	./bannertool.exe makebanner -i banner.png -a banner.wav -o banner.bnr || exit 1
	DRAPEAUX="visible"
fi
./bannertool.exe makesmdh -s "Diag 3DS" -l "Teste ta console" -p "HandRust" -i ../icon.png -f "$DRAPEAUX" -o icon.icn &&
./makerom.exe -f cia -o diag.cia -target t -exefslogo -elf ../diag.elf -rsf diag.rsf -icon icon.icn -banner banner.bnr &&
echo "OK : diag.cia est pret"
