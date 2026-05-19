#include "../include/negamax.h"


int communicate();


/***************************************\
 ========================================
 
            ALGORITHME NEGAMAX
 
 ========================================
\***************************************/


int meilleur_coup = 0, tmp_meilleur_coup = 0;
int ply = 0; // profondeur actuelle dans l'arbre de recherche
long long nb_noeuds_parcourus = 0;
long long nb_noeuds_eval = 0;


 int negamax(int alpha, int beta, int profondeur) {
    nb_noeuds_parcourus++;
    ply++;

    //cas d'initialisation sans tenir compte de pat ou mat
    if (profondeur == 0) {
        nb_noeuds_eval++;
        ply--;
        return eval();
    }
    // initialisation des variables et génération des coups possibles
    coups coups_possibles;
    generer_coups(&coups_possibles);

    int valeur = -VALEUR_MAX;
    int meilleur_coup = 0;
    int coup_legal = 0;


    for (int i = 0; i < coups_possibles.nb_coups; i++) {
        int coup = coups_possibles.tab_coups[i];
        // on vérifie si le coup est légal
        copie_echiquier();
        if (!executer_coup(coup)) {
            restauration_echiquier();
            continue;
        }
        // le coup est légal
        coup_legal = 1;

        // Partie récursive 
        int score = -negamax(-beta, -alpha, profondeur - 1);
        restauration_echiquier();

        if (score > valeur) {
            valeur = score;
            meilleur_coup = coup;
        }
        // troncature en alpha
        if (valeur > alpha) {
            alpha = valeur;
        }

        if (alpha >= beta) {
            break;
        }
    }

    //traitement pat ou mat : coup_legal est toujours à 0, aucun coup légal de trouvé
    if (!coup_legal) {
        nb_noeuds_eval++;
        
        int idx_roi = (trait == blancs) ? K : k;
        BB roi_bb = echiquier[idx_roi];
        int case_roi = -1;

        // on vide le bitboard du roi pour trouver sa position
        while (roi_bb) {
            case_roi = ls1b_index(roi_bb);
            pop_bit(roi_bb, case_roi);
        }
        ply--;
        // si le roi est attaqué par 1-trait ==> mat, sinon pat
        if (case_roi >= 0 && case_attaquee(case_roi, 1 - trait)) {
            return -VALEUR_MAT;
        }
        return 0;
    }
    
    if (ply == 1 && meilleur_coup != 0) {
            tmp_meilleur_coup = meilleur_coup;
        }
    ply--;
    return valeur;
}

void recherche_meilleur_coup(int profondeur) {
    tmp_meilleur_coup = 0;
    meilleur_coup = 0;

    for (int prof = 1; prof <= profondeur; prof++) {
        nb_noeuds_parcourus = 0;
        nb_noeuds_eval = 0;

        long start_time = get_time_ms();
        int score = negamax(-VALEUR_MAX, VALEUR_MAX, prof);
        meilleur_coup = tmp_meilleur_coup;
        long end_time = get_time_ms();

        printf("Meilleur coup (profondeur %d) : ", prof);
        afficher_coup_simple(meilleur_coup);
        printf("\n");

        printf("Score : %d\n", score);
        printf("Nombre de noeuds parcourus : %lld\n", nb_noeuds_parcourus);
        printf("Nombre de noeuds évalués : %lld\n", nb_noeuds_eval);
        printf("Temps de calcul : %ld ms\n\n", end_time - start_time);
    }
}