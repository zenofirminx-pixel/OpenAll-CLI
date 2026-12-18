# Toolchains de compilation

Cette archive fournit les scripts et configurations du projet, pas les SDK complets.

| Cible | Outils épinglés / requis | Préparation |
|---|---|---|
| PC Linux | CMake 3.22+, Ninja, C++17, Qt6 Widgets | `scripts/build-pc-linux.sh` (Ubuntu/Debian) |
| PC Windows | Visual Studio 2022 C++, CMake, Qt6 Widgets MSVC x64 | Workflow `build-pc.yml` ou commandes README |
| Android | JDK 17, Gradle 8.7, SDK Platform 35, Build Tools 35.0.0, NDK 27.2.12479018, CMake 3.22.1 | `scripts/build-android.sh` après installation des Command-line Tools |

Les outils natifs ne sont pas copiés dans le ZIP : ils occupent plusieurs gigaoctets, dépendent de l'OS/architecture et doivent être installés selon leurs licences. Les scripts échouent explicitement si les prérequis fondamentaux (Android Studio/SDK command-line tools ou SDK root) ne sont pas présents.

Ces modifications rendent la préparation et les builds reproductibles ; elles ne constituent pas une intégration de PPSSPP. Le moteur PSP reste absent à ce stade.
