#ifndef NEGAMAX_H
#define NEGAMAX_H


#include "eval.h"
#include "coups.h"
#include "perft.h"
#include "uci.h"


#define UCI 0

#define VALEUR_MAX 50000
#define VALEUR_MAT 49000

int communicate();


/***************************************\
 ========================================
 
            ALGORITHME NEGAMAX
 
 ========================================
\***************************************/


extern int meilleur_coup, tmp_meilleur_coup;
extern int ply;
extern long long nb_noeuds_parcourus;
extern long long nb_noeuds_eval;

/**
 * @brief algorithme de recherche de coup optimal pour le moteur d'échecs, basé sur l'algorithme Minimax avec élagage alpha-beta.
 *
 * @param alpha valeur alpha pour l'élagage
 * @param beta valeur beta pour l'élagage
 * @param profondeur profondeur de recherche
 */
int negamax(int alpha, int beta, int profondeur);

/**
 * @brief Fonction qui lance la recherche du meilleur coup à partir de la position actuelle, pour une profondeur donnée.
 *
 * @param profondeur profondeur de recherche max
 */
void recherche_meilleur_coup(int profondeur);


#endif