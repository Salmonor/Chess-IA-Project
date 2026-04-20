# Projet IN104 (2026) - Programmation d’une IA pour le jeu d'échecs en C



-Bonjour
- Ce dépôt git sert de structure à partir de laquelle vous programmerez votre moteur d'échecs en C à l'aide des fiches 1 à 8.

- Le répertoire ``src`` contient le code source de ce projet. C'est au sein des fichiers source (``.c``) que vous définirez certaines des variables du moteur déclarées dans les fichiers en-tête (``.h``) du répertoire ``include`` et que vous implémenterez les différentes fonctions déclarées dans ces fichiers en-tête.

- Vous testerez les fonctionnalités que vous implémenterez au fur et à mesure de votre avancement à l'aide du point d'entrée (fonction ``main()``) situé dans le fichier ``main.c``

- Pour compiler votre code, vous utiliserez le fichier ``makefile``, au sein duquel vous éditerez les lignes ``16`` et ``17`` afin de produire des exécutables correspondant à vos noms et prénoms. Il vous faudra aussi éditer les lignes ``12`` et ``13`` du fichier ``uci.h``.

- Préalablement à la compilation, il vous faudra créer à la racine du projet les répertoires ``bin/`` et ``obj/``, puis dans le répertoire ``obj/``, les répertoires ``windows/`` et ``linux/``.

- Pour compiler, à la racine du projet, exécuter : ``make DEBUG=1 && bin/NOYON_TAALBI_linux`` (le flag DEBUG pourra être omis lors des phases de test afin d'améliorer les performances du moteur d'échecs).

## Pré-requis pour la compilation

- ``gcc``, à installer avec la commande ``sudo apt-get install gcc`` sur Ubuntu par exemple.
- ``x86_64-w64-mingw32-gcc``, à installer avec la commande ``sudo apt-get install gcc-mingw-w64`` sur Ubuntu par exemple.