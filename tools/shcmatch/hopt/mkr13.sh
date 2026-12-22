#!/usr/bin/env bash
# The real SHC 5.1 R13 in the hyb layout, at $SHCWORK/hopt/rel/shc-v5.1r13: 5.0r32's bin with every file of the
# 5.1r13 archive's bin laid over it (lowercased). $SHCWORK/hyb/shc-v5.1r13 is not R13: fetch.sh's copy loop stops at
# the archive's bin/include folder, so every phase after it (shc.exe, shcfrt ... shctil) stays 5.0r32's.
set -euo pipefail
W=${SHCWORK:-$HOME/shcmatch-work}; d=$W/hopt/rel/shc-v5.1r13
rm -rf "$d"; mkdir -p "$d"; cp -r "$W/sdk/shc-v5.0r32/bin" "$d/bin"
for f in "$W"/sdk/shc-v5.1r13/bin/*; do [ -f "$f" ] && cp "$f" "$d/bin/$(basename "$f" | tr 'A-Z' 'a-z')"; done
[ -d "$W/sdk/shc-v5.1r13/bin/include" ] && cp -r "$W/sdk/shc-v5.1r13/bin/include" "$d/bin/"
strings -n6 "$d/bin/shcgen.exe" | grep -m1 'Ver\. *5'
