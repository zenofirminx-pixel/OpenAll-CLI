#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"

if ! command -v cmake >/dev/null 2>&1 || ! command -v c++ >/dev/null 2>&1 || ! pkg-config --exists Qt6Widgets 2>/dev/null; then
  if command -v apt-get >/dev/null 2>&1; then
    echo "Installation des dépendances PC (CMake, Ninja, compilateur C++, Qt6 Widgets)…"
    sudo apt-get update
    sudo apt-get install -y cmake ninja-build g++ qt6-base-dev pkg-config
  else
    echo "Dépendances manquantes. Installe CMake, Ninja, un compilateur C++17 et Qt6 Widgets." >&2
    exit 2
  fi
fi
cmake -S "$ROOT/pc" -B "$ROOT/build/pc" -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build "$ROOT/build/pc" --parallel
ctest --test-dir "$ROOT/build/pc" --output-on-failure
printf '\nBuild PC terminé : %s\n' "$ROOT/build/pc/XEmulateur"
