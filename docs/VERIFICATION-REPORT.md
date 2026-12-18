# Rapport de vérification de la livraison

Date : 18 décembre 2026

## Réussi
- Configuration CMake du cœur C++ autonome.
- Compilation C++17 de `xcore` et `xcore_tests` avec GNU C++ 14.2.
- Exécution CTest : `1/1` test passé.
- Assertions de cohérence des sources PC/Android : import PC avec validateur partagé, stockage QSettings, sélecteur SAF Android et permission persistante.
- Vérification du contenu de l'archive source et exclusion des dossiers de build/cache.

## Non exécuté / bloqué
- Application PC complète : configuration bloquée car Qt6 Widgets (`Qt6Config.cmake`) n'est pas installé dans l'environnement. Aucun exécutable PC ne peut donc être déclaré généré ou testé.
- APK Android : non construit. Aucun Android SDK/NDK (`ANDROID_HOME`/`ANDROID_SDK_ROOT`) ni commande `gradle` n'est disponible dans l'environnement. Le `gradlew` livré est un lanceur vers Gradle système, pas le wrapper JAR standard.
- Exécution graphique et tests UI : non réalisés faute de runtime Qt/Android.
- Intégration PPSSPP : bloquée par l'échec DNS lors du clonage du dépôt GitHub amont. Aucun code PPSSPP n'a été copié ni compilé.
- Aucun test de jeu commercial/homebrew PSP, vidéo, audio, commandes ou sauvegardes moteur n'a été exécuté.

## Conclusion

Cette livraison est une base de bibliothèque/import avec cœur de validation C++ testé, et non une version d'émulation PSP stable. La bibliothèque peut cataloguer les fichiers; le lancement PSP est explicitement indisponible jusqu'à l'intégration réelle de PPSSPP et des adaptateurs de plateforme.
