#!/usr/bin/env bash
set -euo pipefail
SDK="${ANDROID_SDK_ROOT:-${ANDROID_HOME:-}}"
if [[ -z "$SDK" ]]; then
  echo "ANDROID_SDK_ROOT n'est pas défini. Installe Android Studio (SDK Manager), puis définis ANDROID_SDK_ROOT." >&2
  echo "Exemple : export ANDROID_SDK_ROOT=\"$HOME/Android/Sdk\"" >&2
  exit 2
fi
SDKMANAGER="$SDK/cmdline-tools/latest/bin/sdkmanager"
if [[ ! -x "$SDKMANAGER" ]]; then
  echo "sdkmanager introuvable : $SDKMANAGER" >&2
  echo "Dans Android Studio > SDK Manager > SDK Tools, installe Android SDK Command-line Tools (latest)." >&2
  exit 2
fi
yes | "$SDKMANAGER" --licenses >/dev/null || true
"$SDKMANAGER" "platform-tools" "platforms;android-35" "build-tools;35.0.0" "ndk;27.2.12479018" "cmake;3.22.1"
echo "SDK Android configuré. SDK=$SDK"
