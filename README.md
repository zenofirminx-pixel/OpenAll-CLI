# X-Emulateur V4 — base stable (pré-intégration du moteur)

Deux frontends sont présents : Android (Kotlin/Compose + bibliothèque SAF) et PC Linux/desktop (C++17 + Qt 6). La logique C++ commune valide les conteneurs de jeux et expose explicitement l'état du moteur.

> **État important : PPSSPP n'est PAS intégré dans cette archive.** Le code initial contenait un faux moteur : `LoadGame()` acceptait presque n'importe quelle chaîne, `SaveState()` renvoyait toujours `true` et aucune instruction PSP n'était exécutée. Cette version retire ces affirmations trompeuses. Elle fournit une base de bibliothèque/import et un cœur d'intégration honnête, mais ne peut pas encore lancer de jeu PSP.

## Fonctionnalités disponibles

- PC : import réel via sélecteur de fichiers, bibliothèque persistée via `QSettings`, recherche, retrait et détails.
- Android : import via Storage Access Framework, autorisation persistante de lecture et bibliothèque persistée.
- C++ partagé : contrôle d'existence/lecture, validation d'extension et en-tête CSO/PBP, états explicites et erreurs.
- Tests CTest pour la validation de base.

## Indisponible

Émulation Allegrex/MIPS, VFPU, JIT, GPU PSP, audio, Media Engine, timing/interruption, système de fichiers PSP, commandes reliées au moteur, états de sauvegarde, rendu de jeu et synchronisation des commandes. Les contrôles et paramètres d'émulation ne sont pas annoncés comme fonctionnels.

## Compilation PC (Linux)

Dépendances : CMake 3.22+, compilateur C++17, Qt 6 Widgets.

```sh
cmake -S pc -B build/pc -DCMAKE_BUILD_TYPE=Release
cmake --build build/pc --parallel
ctest --test-dir build/pc --output-on-failure
./build/pc/XEmulateur
```

## Compilation Android

Ouvrir le dossier `android/` dans Android Studio avec Android SDK 35 et NDK/CMake installés, puis compiler la variante `debug`. En ligne de commande, si le wrapper Gradle est complet :

```sh
cd android
./gradlew assembleDebug
```

Le ZIP d'origine ne contient pas le JAR `gradle-wrapper.jar`; le wrapper fourni peut donc ne pas fonctionner hors Android Studio. Le projet dépend aussi du téléchargement des plugins et bibliothèques Maven.

## Intégration PPSSPP : prochaine étape requise

Référence amont : https://github.com/hrydgard/ppsspp

La bonne approche n'est pas de lancer l'exécutable externe. Il faut intégrer le code source PPSSPP en tant que dépendance CMake/submodule avec ses sous-modules, puis construire un adaptateur frontend X-Emulateur autour de ses API Core/NativeApp, des callbacks vidéo/audio/input et des interfaces de fichiers. Les deux frontends devront appeler la même couche d'adaptation, avec des backends de plateforme distincts. Le portage implique aussi la gestion des ressources/assets PPSSPP et de ses dépendances natives.

Le clone amont n'a pas pu être récupéré pendant cette intervention (résolution DNS GitHub indisponible). Aucun code PPSSPP n'est donc inclus et aucune intégration n'est revendiquée.

## Licence

Voir [LICENSE-NOTE.md](LICENSE-NOTE.md). Aucun jeu, BIOS ou firmware propriétaire n'est inclus.

## Installation automatique des outils de compilation

Les SDK/compilateurs ne sont pas embarqués dans le ZIP : Qt6, Android SDK et NDK sont des toolchains volumineuses, dépendantes du système d'exploitation et soumises à leurs propres licences. Le dépôt contient maintenant des scripts de préparation et de compilation pour installer/vérifier les composants requis.

### PC Linux (Ubuntu/Debian)

```bash
chmod +x scripts/*.sh
./scripts/build-pc-linux.sh
```

Le script installe via `apt` CMake, Ninja, g++, pkg-config et Qt6 Widgets si nécessaire, configure CMake, compile et lance CTest. Il nécessite `sudo` pour installer les paquets. Sur les autres distributions, installe les mêmes dépendances avec le gestionnaire de paquets correspondant.

### PC Windows

Installer Visual Studio 2022 (charge de travail « Développement Desktop en C++ »), CMake et Qt 6.7+ avec le kit MSVC 64 bits. Puis configurer `CMAKE_PREFIX_PATH` vers le dossier Qt du kit et lancer :

```powershell
cmake -S pc -B build/pc -A x64 -DCMAKE_PREFIX_PATH="C:/Qt/6.7.3/msvc2022_64"
cmake --build build/pc --config Release --parallel
```

Le workflow GitHub Actions `build-pc.yml` compile également une cible Windows.

### Android (Linux, macOS ou Windows)

1. Installer Android Studio et, dans SDK Manager, Android SDK Platform 35 ainsi que Android SDK Command-line Tools (latest).
2. Définir `ANDROID_SDK_ROOT` (ex. `~/Android/Sdk` sous Linux).
3. Sous Linux/macOS :

```bash
./scripts/build-android.sh
```

Le script installe les licences/composants nécessaires via `sdkmanager` (platform-tools, API 35, Build Tools 35, NDK 27.2.12479018 et CMake 3.22.1), puis génère `android/app/build/outputs/apk/debug/app-debug.apk`. Sous Windows, depuis `android/` : `gradlew.bat assembleDebug` après installation des composants avec Android Studio.

Le script `android/gradlew` est un bootstrapper : il utilise Gradle local s'il existe, sinon télécharge Gradle 8.7 dans le cache utilisateur. Une connexion Internet est donc requise au premier lancement. Les dépendances Android/Compose sont téléchargées par Gradle.

## Identité visuelle et icônes

L'application dispose maintenant d'une icône X-Emulateur dédiée :
- Android : icônes launcher historiques par densité et icône adaptative Android 8+ (foreground/background), déclarées dans le manifeste.
- PC Qt6 : icône de fenêtre et d'application intégrée aux ressources Qt (`.qrc`), plus fichiers `.ico` Windows et PNG Linux.
- Ressource maître : `shared/branding/x-emulateur-icon-1024.png` ; variante vectorielle : `shared/icons/app-icon.svg`.
- Entrée de bureau Linux : `pc/resources/x-emulateur.desktop`.
