#!/usr/bin/env bash
# Download Hitachi SHC releases (decomp.me compiler archive) and wibo into $SHCWORK/dl, check them against
# SHA256SUMS, and lay out one toolchain folder per release in $SHCWORK/hyb/<release>/bin.
# SHA256SUMS holds hashes recorded on 2026-12-09 at first download; the archive publishes none of its own,
# so a mismatch means the file changed since then.
# Each hyb folder is the SHC 5.0r32 tool set with that release's own files laid over it, because some archives
# lack the linker or elf2bin that tools/fcmp.py needs.
# Run in WSL or Linux x86_64. usage: bash tools/shcmatch/fetch.sh
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
W="${SHCWORK:-$HOME/shcmatch-work}"
mkdir -p "$W/dl" "$W/sdk" "$W/hyb"
cd "$W/dl"
base=https://github.com/decompme/compilers/releases/download/compilers
[ -f wibo-x86_64 ] || curl -fsSL -o wibo-x86_64 https://github.com/decompals/wibo/releases/download/1.1.0/wibo-x86_64
while read -r h f; do
  case "$f" in shc-*) [ -f "$f" ] || curl -fsSL -o "$f" "$base/$f";; esac
done < "$HERE/SHA256SUMS"
sha256sum -c "$HERE/SHA256SUMS"
install -m755 wibo-x86_64 "$W/wibo"
for t in shc-v*.tar.gz; do
  n="${t%.tar.gz}"; rm -rf "$W/sdk/$n"; mkdir -p "$W/sdk/$n"; tar xzf "$t" -C "$W/sdk/$n"
done
for d in "$W"/sdk/shc-v*; do
  v="$(basename "$d")"; rm -rf "$W/hyb/$v"; mkdir -p "$W/hyb/$v"
  cp -r "$W/sdk/shc-v5.0r32/bin" "$W/hyb/$v/bin"
  # some archives (5.1r01, 5.1r08) use UPPERCASE names; lowercase them so they replace the base files
  # instead of sitting next to them (the compiler would then call the base's helper tools: a mix of two releases)
  for f in "$d"/bin/*; do [ -f "$f" ] || continue; cp "$f" "$W/hyb/$v/bin/$(basename "$f" | tr 'A-Z' 'a-z')"; done   # skip folders (bin/include in 5.1r13 stopped the loop under set -e)
  [ -d "$d/include" ] && cp -r "$d/include" "$W/hyb/$v/"
done
echo "ready: $W (wibo + $(ls "$W/hyb" | wc -l) releases)"
