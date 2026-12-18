# Intégration du moteur PSP — X PSP

## Source amont identifiée

Le moteur candidat est **PPSSPP**, projet C++ multiplateforme publié sous licence GPL-2.0-or-later :

- Dépôt officiel : https://github.com/hrydgard/ppsspp
- Documentation de développement : https://www.ppsspp.org/docs/development/getting-started/
- Guide de compilation : https://github.com/hrydgard/ppsspp/wiki/build-instructions

La documentation amont demande un clone récursif (`git clone --recurse-submodules`) et l'initialisation des sous-modules. Le moteur est une base C++/CMake avec de nombreux composants et dépendances. Il ne suffit pas de copier quelques fichiers ni d'appeler un binaire externe.

## État de cette archive

Cette livraison refond les interfaces Android et PC et remplace l'identité graphique par X PSP. **Le code source PPSSPP n'est pas inclus et aucun lancement de jeu n'est revendiqué.** L'environnement de cette génération ne permet pas de récupérer et de construire de manière vérifiée l'ensemble du dépôt amont et de ses sous-modules. Le moteur ne doit donc pas être considéré comme intégré.

## Travail d'intégration requis

1. Récupérer le dépôt officiel avec tous ses sous-modules et épingler une révision précise.
2. Auditer les dépendances et obligations de redistribution GPL-2.0-or-later.
3. Construire le noyau PPSSPP dans une bibliothèque native adaptée à Android et au desktop.
4. Définir l'adaptateur X PSP pour le cycle de vie, les URI SAF Android, le rendu Vulkan/OpenGL, l'audio, les entrées tactiles/manettes et les sauvegardes.
5. Relier les surfaces Android et la fenêtre PC aux callbacks du moteur.
6. Valider avec des logiciels homebrew et des tests automatisés avant d'activer le bouton Jouer.

**Important :** le frontend PC Qt de X PSP est uniquement l'interface hôte. La documentation PPSSPP actuelle indique que Qt n'est plus le frontend pris en charge par PPSSPP ; Qt ne doit pas être présenté comme un backend du moteur.

## Récupérer les sources pour la prochaine étape

Sur une machine avec Git et un accès réseau, lancer `scripts/fetch-ppsspp-source.sh`. Le script récupère le tag v2.0 et ses sous-modules dans `third_party/ppsspp/`. Cette étape télécharge uniquement les sources : elle ne modifie pas les frontends et n'active pas l'émulation.
