#!/bin/bash
# Kjoeres paa Pi-en, fra mappa med koden
set -e
cd "$(dirname "$(readlink -f "$0")")"
make
D=/opt/retropie/configs/ports/fjordrally; R=$HOME/RetroPie/roms/ports; ES=/etc/emulationstation/es_systems.cfg
mkdir -p "$D" "$R"
printf 'fjordrally = "%s/fjordrally"\ndefault = "fjordrally"\n' "$PWD" > "$D/emulators.cfg"
printf '#!/bin/bash\n"/opt/retropie/supplementary/runcommand/runcommand.sh" 0 _PORT_ "fjordrally" ""\n' > "$R/Fjordrally.sh"
chmod +x "$R/Fjordrally.sh"
if ! grep -q '<name>ports</name>' "$ES"; then
  [ -e "$ES.foer-fjordrally" ] || sudo cp -p "$ES" "$ES.foer-fjordrally"
  T=$(mktemp)
  python3 - "$ES" "$R" > "$T" <<'PY'
import sys
s=open(sys.argv[1]).read(); e='''  <system>
    <name>ports</name>
    <fullname>Ports</fullname>
    <path>%s</path>
    <extension>.sh .SH</extension>
    <command>bash %%ROM%%</command>
    <platform>pc</platform>
    <theme>ports</theme>
  </system>
</systemList>'''%sys.argv[2]
assert s.count('</systemList>')==1
sys.stdout.write(s.replace('</systemList>',e))
PY
  python3 -c 'import sys,xml.dom.minidom as m;m.parse(sys.argv[1])' "$T"
  sudo sh -c 'cat "$1" > "$2"' _ "$T" "$ES"; rm "$T"
fi
echo "Installert. Start EmulationStation paa nytt."
