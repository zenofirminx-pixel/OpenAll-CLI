#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
: "${ANDROID_SDK_ROOT:=${ANDROID_HOME:-}}"
if [[ -z "$ANDROID_SDK_ROOT" ]]; then
  echo "Définis ANDROID_SDK_ROOT après installation d'Android Studio/SDK." >&2
  exit 2
fi
export ANDROID_SDK_ROOT
"$ROOT/scripts/setup-android-sdk.sh"
cd "$ROOT/android"
./gradlew --version
./gradlew --no-daemon clean assembleDebug
printf '\nAPK généré : %s\n' "$ROOT/android/app/build/outputs/apk/debug/app-debug.apk"
