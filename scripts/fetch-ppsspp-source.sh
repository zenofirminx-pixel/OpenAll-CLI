#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
DEST="$ROOT/third_party/ppsspp"
if [[ -e "$DEST/.git" ]]; then
  git -C "$DEST" fetch --tags origin
  git -C "$DEST" checkout v2.0
  git -C "$DEST" submodule update --init --recursive
else
  mkdir -p "$(dirname "$DEST")"
  git clone --branch v2.0 --depth 1 --recurse-submodules https://github.com/hrydgard/ppsspp.git "$DEST"
fi
printf '\nPPSSPP source downloaded at: %s\n' "$DEST"
printf 'Source retrieval is not engine integration. Review GPL obligations and implement/test the X PSP platform adapters before enabling game launch.\n'
