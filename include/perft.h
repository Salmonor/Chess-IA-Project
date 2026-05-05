#ifndef PERFT_H
#define PERFT_H


#include <stdlib.h>

#ifdef WIN64
    #include <windows.h>
#else
    # include <sys/time.h>
#endif

#include "coups.h"


// obtenir le temps actuel en milisecondes
int get_time_ms();

extern long nb_feuilles;

/**
 * @brief Fonction récursive qui permet de parcourir en profondeur l’arbre du jeu, et compte chaque feuille atteinte
pour la profondeur voulue.
 *
 * @param profondeur profondeur courante 
 */
void perft(int profondeur);

/**
 * @brief Permet de
lancer le test de performance avec une profondeur d’entrée donnée, et affiche
ses résultats.
 *
 * @param profondeur profondeur max
 */
void test_perft(int profondeur);

/**
 * @brief Permet d’obtenir des résultats plus détaillés du test de performance, en affichant
le résultat du test Perft après exécution de chaque coup légal disponible dans la position actuelle. 
 *
 * @param profondeur profondeur max
 */
void exec_perft(int profondeur);


#endif