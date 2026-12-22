#!/bin/sh
set -eu
cd "$(dirname "$0")"
dir=$(pwd -P)
test -x "$dir/HoursOfHoldem"
test -f "$dir/owl.png"
apps=${XDG_DATA_HOME:-"$HOME/.local/share"}/applications
mkdir -p "$apps"
entry="$apps/hours-of-holdem.desktop"
execdir=$(printf '%s' "$dir" | sed 's/[%]/%%/g;s/["`$]/\\&/g')
cat > "$entry" <<END
[Desktop Entry]
Type=Application
Name=Hours Of Hold’em
Comment=Play Texas Hold’em against ten computer opponents
Exec="$execdir/HoursOfHoldem"
Icon=$dir/owl.png
Terminal=false
Categories=Game;CardGame;
Keywords=Poker;Holdem;Cards;
END
if command -v update-desktop-database >/dev/null; then update-desktop-database "$apps"; fi
echo "Installed $entry"
