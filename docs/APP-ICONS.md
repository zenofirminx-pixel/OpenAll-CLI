# Icônes X-Emulateur V4

L'identité d'application est partagée entre les éditions.

- `shared/branding/x-emulateur-icon-1024.png` : image source 1024×1024.
- `shared/icons/app-icon.svg` : source vectorielle.
- Android : `mipmap-mdpi` à `mipmap-xxxhdpi` pour les lanceurs anciens, plus `mipmap-anydpi-v26/ic_launcher.xml` et son premier plan adaptatif.
- PC : `pc/resources/XEmulateur.qrc` embarque l'icône PNG dans le binaire Qt. `x-emulateur.ico` est fourni pour les environnements Windows et `x-emulateur.desktop`/PNG pour Linux.

L'icône Android est déclarée via `android:icon` et `android:roundIcon`. L'édition PC applique la même icône à `QApplication` et à la fenêtre principale.
