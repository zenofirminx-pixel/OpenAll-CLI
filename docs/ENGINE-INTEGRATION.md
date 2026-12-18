# Architecture cible pour l'intégration PPSSPP

## Résultat de l'étude documentaire

La documentation de développement PPSSPP décrit un émulateur C++ HLE : le système PSP est simulé au niveau de ses interfaces logicielles. Le CPU Allegrex est exécuté via interprétation et recompilation dynamique/JIT selon l'architecture hôte. Le projet utilise CMake et dépend de sous-modules (dont bibliothèques natives et assets). Le projet amont fournit des frontends natifs et ses propres couches d'abstraction ; la documentation de build actuelle indique que Qt n'est plus supporté comme frontend PPSSPP. X-Emulateur peut conserver Qt 6 pour son interface PC, mais doit relier cette UI à un adaptateur natif PPSSPP, pas supposer que Qt est un backend du moteur.

## Architecture recommandée

```text
Android Compose ── SAF / Surface / AudioTrack / GameController
        │ JNI
        ▼
XEmu Frontend API (interface C stable, cycle de vie, événements)
        │
        ├── Adaptateur Android (surface EGL/Vulkan, audio, input, fichiers)
        └── Adaptateur desktop (surface Vulkan/OpenGL, audio, SDL/Qt host, input)
        │
        ▼
PPSSPP Core (source upstream + sous-modules + assets)
        ├── Core / HLE / CoreTiming / SaveState
        ├── MIPS interpreter + JIT + VFPU
        ├── GPU command processing / backends graphiques
        ├── Audio / sceAudio
        ├── FileSystems / ISO, CSO, PBP loaders
        └── contrôles, configuration, sérialisation
```

L'interface commune doit exposer `initialize`, `load`, `run/pause/resume/stop`, `renderSurfaceChanged`, `setButton`, `setAnalog`, `saveState`, `loadState`, `setAudioFocus` et `shutdown`. Les objets graphiques et audio doivent rester détenus par le thread et le contexte de plateforme appropriés. Les URI Android SAF doivent être exposées au VFS du moteur via un provider/descripteur, pas converties arbitrairement en chemin POSIX.

## Plan d'intégration concret

1. Ajouter PPSSPP comme submodule Git épinglé à un commit/tag audité, avec `--recurse-submodules`. Ne pas importer uniquement un binaire.
2. Auditer `CMakeLists.txt`, `android/`, `Common/`, `Core/`, `GPU/`, `UI/`, les sous-modules et les assets du commit sélectionné.
3. Définir des options CMake de frontend pour éviter de construire le frontend SDL de bureau dans l'APK et éviter de construire les couches Android dans le binaire Linux.
4. Écrire l'adaptateur X-Emulateur au-dessus des API publiques/maintenues de PPSSPP. Ne pas lier des symboles internes au hasard : fixer une révision et tester l'API.
5. Brancher surfaces et événements de cycle de vie Android, et fenêtre/contextes desktop. Vérifier perte/restauration de surface, pause arrière-plan, audio focus et manettes.
6. Connecter l'import SAF et les chemins PC au VFS/Loaders PPSSPP. Ajouter tests de détection, démarrage, arrêt et sauvegardes avec homebrew PSP redistribuable.
7. Construire les deux cibles, vérifier les licences de chaque dépendance et assets, fournir les sources correspondantes et scripts de construction avec toute distribution GPL.

## Limite de cette livraison

Le dépôt PPSSPP n'a pas pu être cloné ici : l'environnement d'exécution ne résolvait pas `github.com`. Il n'était donc pas possible d'explorer les fichiers source upstream au-delà des sources/documentations publiques accessibles via l'index web, de sélectionner un commit, ni d'intégrer et compiler le moteur. Aucun composant Allegrex, VFPU, GPU, audio ou HLE PPSSPP n'est inclus dans ce ZIP.
