#include "../include/negamax.h"


int communicate();


/***************************************\
 ========================================
 
            ALGORITHME NEGAMAX
 
 ========================================
\***************************************/


int meilleur_coup = 0, tmp_meilleur_coup = 0;
int ply = 0;
long long nb_noeuds_parcourus = 0;
long long nb_noeuds_eval = 0;



int negamax(int alpha, int beta, int profondeur) {
    nb_noeuds_parcourus++;

    //cas d'initialisation sans tenir compte de pat ou mat
    if (profondeur == 0) {
        nb_noeuds_eval++;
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
        // permet de trouver quel roi regarder (noir / blanc)
        int idx_roi = (trait == blancs) ? K : k;
        // bitboard du roi concerné
        BB roi_bb = echiquier[idx_roi];
        int case_roi = -1;

        // on vide le bitboard du roi pour trouver sa position
        while (roi_bb) {
            case_roi = ls1b_index(roi_bb);
            pop_bit(roi_bb, case_roi);
        }
        // si le roi est attaqué par 1-trait ==> mat, sinon pat
        if (case_roi >= 0 && case_attaquee(case_roi, 1 - trait)) {
            return -VALEUR_MAT;
        }

        return 0;
    }
    // si on est à la racine de l'arbre de recherche, on stocke le meilleur coup trouvé
    if (alpha == -VALEUR_MAX && beta == VALEUR_MAX && meilleur_coup != 0) {
        tmp_meilleur_coup = meilleur_coup;
    }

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
        printf("profondeur %d :\n score %d,\n Nombre de noeuds parcourus %lld,\n Nombre de noeuds évalués %lld,\n temps écoulé %ld ms,\n meilleur coup ", prof, score, nb_noeuds_parcourus, nb_noeuds_eval, end_time - start_time);
        afficher_coup(meilleur_coup);
        printf("\n");
    }
}