# X PSP — PlayStation Portable Emulator

X PSP propose deux frontends avec une identité commune : Android (Kotlin + Jetpack Compose) et PC (C++17 + Qt 6). La maquette approuvée est maintenant traduite en écrans applicatifs : accueil, bibliothèque, fiche de jeu, paramètres, commandes, favoris et à propos.

## Fonctionnalités disponibles

- Identité X PSP et icône officielle X bleu/blanc sur fond noir avec contour lumineux bleu.
- Android : import de fichiers ISO/CSO/PBP par Storage Access Framework, permission persistante et bibliothèque locale.
- PC : import ISO/CSO/PBP, recherche, bibliothèque persistée et fiche de détails.
- Écrans de paramètres et de commandes visuelles.
- Version de l'application affichée dans les paramètres, pas accolée au nom X PSP.
- Ressources d'icône Android par densité, adaptive icon, PNG/ICO PC et SVG utilisant la même icône approuvée.

## Limite moteur

**Le moteur PPSSPP n'est pas inclus dans cette archive.** L'import et l'organisation de la bibliothèque fonctionnent, mais le lancement et l'émulation réelle ne sont pas disponibles. Le bouton de lecture est volontairement désactivé. Voir [docs/ENGINE-INTEGRATION.md](docs/ENGINE-INTEGRATION.md).

Le dépôt amont existe : https://github.com/hrydgard/ppsspp. Son intégration nécessite le code source complet, les sous-modules, les dépendances, un adaptateur Android/desktop et des tests. Cette archive ne prétend pas avoir fait ce travail.

## Compilation Android

Ouvrir `android/` dans Android Studio avec Android SDK 35, NDK 27.2.12479018 et CMake 3.22.1. L'identifiant d'application est `com.xpsp.app`.

## Compilation PC

Dépendances : CMake 3.22+, compilateur C++17 et Qt 6 Widgets.

```sh
cmake -S pc -B build/pc -DCMAKE_BUILD_TYPE=Release
cmake --build build/pc --parallel
```

## Licence

Le frontend de ce dépôt conserve ses licences d'origine. PPSSPP est un projet séparé GPL-2.0-or-later et n'est pas embarqué ici. Voir `LICENSE-NOTE.md`.
