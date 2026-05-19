#include "../include/coups.h"



/*******************************************************************************\
 ===============================================================================
 
            Exécution des coups
 
 ===============================================================================
\*******************************************************************************/


int case_attaquee(int square, int couleur) {
    // couleur: 0 = blancs, 1 = noirs
    // Vérifier si une case est attaquée par les pièces de la couleur donnée
    
    // Indices des pièces dans echiquier[]
    // Blancs: P=0, N=1, B=2, R=3, Q=4, K=5
    // Noirs: p=6, n=7, b=8, r=9, q=10, k=11
    //int start_idx = couleur == 0 ? P : p;
    
    // 1. Vérifier les attaques de pions
    // Les pions adverses attaquent cette case
    BB attaques_pion = attaques_pions[1 - couleur][square];  // inverse car attaque par l'autre couleur
    if (attaques_pion & echiquier[couleur == 0 ? P : p]) {
        return 1;
    }
/* La syntaxe (couleur == 0 ? B : b) est un opérateur ternaire qui choisit entre B et b en fonction de la valeur de couleur
cela correspond au code suivant :
            if (couleur == 0) {
                return B;
            } else {
                return b;
            }
    */

    // 2. Vérifier les attaques de cavaliers
    BB attaques_cavalier = attaques_cavaliers[square];
    if (attaques_cavalier & echiquier[couleur == 0 ? N : n]) {
        return 1;
    }
    
    // 3. Vérifier les attaques de roi
    BB attaques_roi = attaques_rois[square];
    if (attaques_roi & echiquier[couleur == 0 ? K : k]) {
        return 1;
    }
    
    // 4. Vérifier les attaques de fous/tours/dame (lignes et diagonales)
    // Pour les attaques de fou (diagonales)
    BB attaques_fou = masque_d_attaque_dynamique_fou(square, occupations[mixte]);
    if (attaques_fou & (echiquier[couleur == 0 ? B : b] | echiquier[couleur == 0 ? Q : q])) {
        return 1;
    }
    
    // Pour les attaques de tour (lignes droites)
    BB attaques_tour = masque_d_attaque_dynamique_tour(square, occupations[mixte]);
    if (attaques_tour & (echiquier[couleur == 0 ? R : r] | echiquier[couleur == 0 ? Q : q])) {
        return 1;
    }
    
    return 0;
}

const int droits_roque[64] = {
    7, 15, 15, 15,  3, 15, 15, 11,
   15, 15, 15, 15, 15, 15, 15, 15,
   15, 15, 15, 15, 15, 15, 15, 15,
   15, 15, 15, 15, 15, 15, 15, 15,
   15, 15, 15, 15, 15, 15, 15, 15,
   15, 15, 15, 15, 15, 15, 15, 15,
   15, 15, 15, 15, 15, 15, 15, 15,
   13, 15, 15, 15, 12, 15, 15, 14
};

int executer_coup(int coup) {
    // Sauvegarder l'état de l'échiquier
    copie_echiquier();
    
    // Extraire les informations du coup
    int depart = get_coup_square_depart(coup);
    int arrivee = get_coup_square_arrivee(coup);
    int idx_piece = get_coup_piece(coup);
    int promotion = get_coup_promotion(coup);
    int est_prise = get_coup_prise(coup);
    int est_double = get_coup_double(coup);
    int est_enpassant = get_coup_enpassant(coup);
    int est_roque = get_coup_roque(coup);
    
    // Couleur du joueur qui joue
    int couleur = trait;
    int couleur_autre = 1 - couleur;
    
 
    // Retirer la pièce de sa case de départ
    pop_bit(echiquier[idx_piece], depart);
    
    // Gérer la capture (prise ou en passant)
    if (est_prise) {
        // Trouver quelle pièce est sur la case d'arrivée
        for (int i = 0; i < 12; i++) {
            if (get_bit(echiquier[i], arrivee)) {
                pop_bit(echiquier[i], arrivee);
                break;
            }
        }
    }
    
    // Gérer la capture en passant
    if (est_enpassant) {
        int capture_square = (couleur == 0) ? arrivee + 8 : arrivee - 8;
        int idx_pion_adverse = (couleur == 0) ? p : P;
        pop_bit(echiquier[idx_pion_adverse], capture_square);
    }
    
    // Placer la pièce sur la case d'arrivée (ou pièce de promotion)
    if (promotion != 0) {
        // Piece de promotion: cavalier=1, fou=2, tour=3, dame=4
        int idx_promotion;
        if (couleur == 0) {
            idx_promotion = promotion;  // N, B, R, Q
        } else {
            idx_promotion = promotion + 6;  // n, b, r, q
        }
        set_bit(echiquier[idx_promotion], arrivee);
    } else {
        set_bit(echiquier[idx_piece], arrivee);
    }
    
    // Gérer le roque
    if (est_roque) {
        if (couleur == 0) {
            // Roque blanc
            if (arrivee == g1) {
                // Il faut check pour chaque pièce noir si son masque d'attaque intercèpte le
                //déplacement du roi blanc dans ce cas le coup est illégal

                if (case_attaquee(e1, couleur_autre) || case_attaquee(f1, couleur_autre) || case_attaquee(g1, couleur_autre)) {
                restauration_echiquier();
                return 0;}
            

                // Petit roque blanc
                pop_bit(echiquier[R], h1);
                set_bit(echiquier[R], f1);
            } else if (arrivee == c1) {
                if (case_attaquee(e1, couleur_autre) || case_attaquee(c1, couleur_autre) || case_attaquee(d1, couleur_autre)) {
                restauration_echiquier();
                return 0;}
                // Grand roque blanc
                pop_bit(echiquier[R], a1);
                set_bit(echiquier[R], d1);
            }
        } else {
            // Roque noir
            if (arrivee == g8) {
                // Il faut check pour chaque pièce blanche si son masque d'attaque intercèpte le
                //déplacement du roi noir dans ce cas le coup est illégal
                if (case_attaquee(e8, couleur_autre) || case_attaquee(g8, couleur_autre) || case_attaquee(f8, couleur_autre)) {
                restauration_echiquier();
                return 0;}
                // Petit roque noir
                pop_bit(echiquier[r], h8);
                set_bit(echiquier[r], f8);
            } else if (arrivee == c8) {
                if (case_attaquee(e8, couleur_autre) || case_attaquee(c8, couleur_autre) || case_attaquee(d8, couleur_autre)) {
                restauration_echiquier();
                return 0;}
                // Grand roque noir
                pop_bit(echiquier[r], a8);
                set_bit(echiquier[r], d8);
            }
        }
    }
    
    // Mettre à jour les occupations
    occupations[blancs] = 0;
    occupations[noirs] = 0;
    for (int i = 0; i < 6; i++) {
        occupations[blancs] |= echiquier[i];
        occupations[noirs] |= echiquier[i + 6];
    }
    occupations[mixte] = occupations[blancs] | occupations[noirs];
    
    // Mettre à jour les droits de roque
    roque &= droits_roque[depart];
    roque &= droits_roque[arrivee];
    
    // Mettre à jour le trait
    trait = couleur_autre;

    // Mettre à jour la case en passant
    if (est_double) {
        // Double push pion : la case en passant est entre départ et arrivée
        enpassant = (couleur == 0) ? depart - 8 : depart + 8;
    } else {
        enpassant = no_sq;
    }

    // Mettre à jour les compteurs de demi-coup et de coup complet
    if (est_prise || idx_piece == P || idx_piece == p) {
        halfmove = 0;
    } else {
        halfmove++;
    }

    if (couleur == noirs) {
        fullmove++;
    }
    
    // Vérifier si le coup met notre propre roi en échec
    // Trouver la case du roi
    int idx_roi = (couleur == 0) ? K : k;
    BB roi_bb = echiquier[idx_roi];
    int case_roi = -1;
    while (roi_bb) {
        case_roi = ls1b_index(roi_bb);
        pop_bit(roi_bb, case_roi);
    }
    
    // Si notre roi est en échec par l'adversaire, le coup est illegal
    if (case_roi >= 0 && case_attaquee(case_roi, couleur_autre)) {
        restauration_echiquier();
        return 0;
    }
    
    return 1;
}

/*******************************************************************************\
 ===============================================================================
 
            Liste des coups possibles et ses fonctions
 
 ===============================================================================
\*******************************************************************************/


void ajouter_coup(coups *coups, int coup) {
    if (coups -> nb_coups < MAX_COUPS) {
        coups -> tab_coups[coups->nb_coups] = coup;
        coups -> nb_coups++;
    }
}

void afficher_coup(int coup) {
    int depart = get_coup_square_depart(coup);
    int arrivee = get_coup_square_arrivee(coup);
    int promotion = get_coup_promotion(coup);
    int prise = get_coup_prise(coup);
    int doub = get_coup_double(coup);
    int enpassant = get_coup_enpassant(coup);
    int roque = get_coup_roque(coup);

    // Notation algébrique
    char col_depart = 'a' + (depart % 8);
    char row_depart = '8' - (depart / 8);
    char col_arrivee = 'a' + (arrivee % 8);
    char row_arrivee = '8' - (arrivee / 8);

    printf("%c%c%c%c  ", col_depart, row_depart, col_arrivee, row_arrivee);

    // Promotion
    if (promotion == 0) printf("      -            ");
    else {
        switch (promotion) {
            case 1: printf("      n       "); break;
            case 2: printf("      b       "); break;
            case 3: printf("      r       "); break;
            case 4: printf("      q       "); break;
            default: printf("      ?    "); break;
        }
        printf("     ");
    }

    // Prise
    printf("%-5s   ", prise ? "oui" : "non");
    // Double
    printf("%-5s    ", doub ? "oui" : "non");
    // Enpassant
    printf("%-5s          ", enpassant ? "oui" : "non");
    // Roque
    printf("%s\n", roque ? "oui" : "non");
}
/*

*/
void afficher_coup_simple(int coup) {
    int depart = get_coup_square_depart(coup);
    int arrivee = get_coup_square_arrivee(coup);
    int promotion = get_coup_promotion(coup);
    int prise = get_coup_prise(coup);
    int doub = get_coup_double(coup);
    int enpassant = get_coup_enpassant(coup);
    int roque = get_coup_roque(coup);

    // Notation algébrique
    char col_depart = 'a' + (depart % 8);
    char row_depart = '8' - (depart / 8);
    char col_arrivee = 'a' + (arrivee % 8);
    char row_arrivee = '8' - (arrivee / 8);

    printf("%c%c%c%c  ", col_depart, row_depart, col_arrivee, row_arrivee);
}

void afficher_coups(coups *coups) {
    printf("coup\tpromotion\tprise\tdouble\tenpassant\troque\n");
    for (int i = 0; i < coups->nb_coups; i++) {
        afficher_coup(coups->tab_coups[i]);
    }
    printf("\n");
    printf("nombre total de coups : %d\n", coups->nb_coups);
}


/*******************************************************************************\
 ===============================================================================
 
            Génération des coups possibles
 
 ===============================================================================
\*******************************************************************************/

void generer_coups(coups *coups_possibles) {
    coups_possibles->nb_coups = 0;
    
    int couleur = trait;  // 0 = blanc, 1 = noir
    int couleur_autre = 1 - couleur;
    // Bitboards des pièces du joueur actuel et adverses
    BB pieces_alliés = 0, pieces_adv = 0;
    for (int i = 0; i < 6; i++) {
        pieces_alliés |= echiquier[i + couleur * 6];
        pieces_adv |= echiquier[i + couleur_autre * 6];
    }
    
    BB toutes_pieces = pieces_alliés | pieces_adv;
    
    /*==============================================================================
    =====================================Tours=====================================
    ================================================================================
    */
    //Step 1 : On parcourt les cases où se trouvent les tours du joueur actuel
    //Step 2: Pour chaque tour, on génère les attaques dynamiques en fonction des bloqueurs
    //Step 3: Pour chaque case attaquée, on vérifie si le coup est légal (pas de prise de pièce alliée)
    BB tour_bb = echiquier[(couleur == 0 ? R : r)]; 
    while (tour_bb) {
        int square = ls1b_index(tour_bb);
        pop_bit(tour_bb, square);
        
        // Générer les attaques dynamiques de la tour en fonction des bloqueurs
        BB attaques_tour = masque_d_attaque_dynamique_tour(square, toutes_pieces);
        
        // Parcourir les cases attaquées par cette tour
        for (int target_square = 0; target_square < 64; target_square++) {
            if (get_bit(attaques_tour, target_square)) {
                // Vérifier si la case cible est occupée par une pièce alliée
                if (get_bit(pieces_alliés, target_square)) {
                    continue; // Ne pas générer de coup qui capture une pièce alliée
                }
                
                // Générer le coup (encodez les informations nécessaires dans un int)
                int coup = encoder_coup(square, target_square, /*piece=*/(couleur == 0 ? R : r), /*promotion=*/0,
                    /*prise=*/get_bit(pieces_adv, target_square), /*double=*/0, /*enpassant=*/0, /*roque=*/0);
                
                // On ne vérifie pas si le coup est légal c'est le rôle de executer_coup() de le faire, on génère tous les coups pseudo-légaux
                ajouter_coup(coups_possibles, coup);
            }
        }
    }
    
    /*==============================================================================
    =====================================fou========================================
    ================================================================================
    */
    //Step 1 : On parcourt les cases où se trouvent les fous du joueur actuel
    //Step 2: Pour chaque fou, on génère les attaques dynamiques en fonction des bloqueurs
    //Step 3: Pour chaque case attaquée, on vérifie si le coup est légal (pas de prise de pièce alliée)
    BB fou_bb = echiquier[(couleur == 0 ? B : b)]; 
    while (fou_bb) {
        int square = ls1b_index(fou_bb);
        pop_bit(fou_bb, square);
        
        // Générer les attaques dynamiques du fou en fonction des bloqueurs
        BB attaques_fou = masque_d_attaque_dynamique_fou(square, toutes_pieces);
        
        // Parcourir les cases attaquées par ce fou
        for (int target_square = 0; target_square < 64; target_square++) {
            if (get_bit(attaques_fou, target_square)) {
                // Vérifier si la case cible est occupée par une pièce alliée
                if (get_bit(pieces_alliés, target_square)) {
                    continue; // Ne pas générer de coup qui capture une pièce alliée
                }
                
                // Générer le coup (encodez les informations nécessaires dans un int)
                int coup = encoder_coup(square, target_square, /*piece=*/(couleur == 0 ? B : b), /*promotion=*/0,
                    /*prise=*/get_bit(pieces_adv, target_square), /*double=*/0, /*enpassant=*/0, /*roque=*/0);
                
                // On ne vérifie pas si le coup est légal c'est le rôle de executer_coup() de le faire, on génère tous les coups pseudo-légaux
                ajouter_coup(coups_possibles, coup);
            }
        }
    }
    
    /*==============================================================================
    =====================================Dame=====================================
    ================================================================================
    */
    //Step 1 : On parcourt les cases où se trouve la dame du joueur actuel
    //Step 2: Pour chaque dame, on génère les attaques dynamiques en fonction des bloqueurs
    //Step 3: Pour chaque case attaquée, on vérifie si le coup est légal (pas de prise de pièce alliée)
    BB dame_bb = echiquier[(couleur == 0 ? Q : q)]; 
    while (dame_bb) {
        int square = ls1b_index(dame_bb);
        pop_bit(dame_bb, square);
        
        // Générer les attaques dynamiques de la dame en fonction des bloqueurs
        BB attaques_dame = masque_d_attaque_dynamique_dame(square, toutes_pieces);
        
        // Parcourir les cases attaquées par cette dame
        for (int target_square = 0; target_square < 64; target_square++) {
            if (get_bit(attaques_dame, target_square)) {
                // Vérifier si la case cible est occupée par une pièce alliée
                if (get_bit(pieces_alliés, target_square)) {
                    continue; // Ne pas générer de coup qui capture une pièce alliée
                }
                
                // Générer le coup (encodez les informations nécessaires dans un int)
                int coup = encoder_coup(square, target_square, /*piece=*/(couleur == 0 ? Q : q), /*promotion=*/0,
                    /*prise=*/get_bit(pieces_adv, target_square), /*double=*/0, /*enpassant=*/0, /*roque=*/0);
                
                // On ne vérifie pas si le coup est légal c'est le rôle de executer_coup() de le faire, on génère tous les coups pseudo-légaux
                ajouter_coup(coups_possibles, coup);
            }
        }
    }
    
    /*==============================================================================
    =====================================Cavaliers=================================
    ================================================================================
    */
    //Step 1 : On parcourt les cases où se trouvent les cavaliers du joueur actuel
    //Step 2: Pour chaque cavalier, on génère les attaques statiques
    //Step 3: Pour chaque case attaquée, on vérifie si le coup est légal (pas de prise de pièce alliée)
    BB cavalier_bb = echiquier[(couleur == 0 ? N : n)]; 
    while (cavalier_bb) {
        int square = ls1b_index(cavalier_bb);
        pop_bit(cavalier_bb, square);
        
        // Générer les attaques statiques du cavalier
        BB attaques_cavalier = attaques_cavaliers[square];
        
        // Parcourir les cases attaquées par ce cavalier
        for (int target_square = 0; target_square < 64; target_square++) {
            if (get_bit(attaques_cavalier, target_square)) {
                // Vérifier si la case cible est occupée par une pièce alliée
                if (get_bit(pieces_alliés, target_square)) {
                    continue; // Ne pas générer de coup qui capture une pièce alliée
                }
                
                // Générer le coup (encodez les informations nécessaires dans un int)
                int coup = encoder_coup(square, target_square, /*piece=*/(couleur == 0 ? N : n), /*promotion=*/0,
                    /*prise=*/get_bit(pieces_adv, target_square), /*double=*/0, /*enpassant=*/0, /*roque=*/0);
                
                // On ne vérifie pas si le coup est légal c'est le rôle de executer_coup() de le faire, on génère tous les coups pseudo-légaux
                ajouter_coup(coups_possibles, coup);
            }
        }
    }
    
    /*==============================================================================
    =====================================Roi=====================================
    ================================================================================
    */
    //Step 1 : On parcourt les cases où se trouve le roi du joueur actuel
    //Step 2: Pour chaque roi, on génère les attaques d'attaques statiques
    //Step 3 : On génère les coups de roque (en vérifiant les conditions de roque sur les pièces alliées) et on les ajoute 
    //à la liste des coups possibles (sans vérifier leur légalité, c'est le rôle de executer_coup() de le faire)
    //Step 4: Pour chaque case attaquée, on vérifie si le coup vérifie le friendly fire (pas de prise de pièce alliée )
    // On ne vérifie pas si le coup est légal c'est le rôle de executer_coup() de le faire, on génère tous les coups pseudo-légaux
    BB roi_bb = echiquier[(couleur == 0 ? K : k)]; 
    while (roi_bb) {
        int square = ls1b_index(roi_bb);
        pop_bit(roi_bb, square);
        
        // Générer les attaques statiques du roi
        BB attaques_roi = attaques_rois[square];
        
        // Parcourir les cases attaquées par ce roi
        for (int target_square = 0; target_square < 64; target_square++) {
            if (get_bit(attaques_roi, target_square)) {
                // Vérifier si la case cible est occupée par une pièce alliée
                if (get_bit(pieces_alliés, target_square)) {
                    continue; // Ne pas générer de coup qui capture une pièce alliée
                }
                
                // Générer le coup (encodez les informations nécessaires dans un int)
                int coup = encoder_coup(square, target_square, /*piece=*/(couleur == 0 ? K : k), /*promotion=*/0,
                    /*prise=*/get_bit(pieces_adv, target_square), /*double=*/0, /*enpassant=*/0, /*roque=*/0);
                
                // On ne vérifie pas si le coup est légal c'est le rôle de executer_coup() de le faire, on génère tous les coups pseudo-légaux
                ajouter_coup(coups_possibles, coup);
            }
        }
        
        // Générer les coups de roque
        // Petit roque (côte roi)
        if (couleur == 0) { // Blancs
            if (square == e1 && (roque & 1)) { // Petit roque blanc encore possible
                // Vérifier que les cases entre le roi et la tour sont vides
                if (!get_bit(toutes_pieces, f1) && !get_bit(toutes_pieces, g1)) {
                    int coup_roque = encoder_coup(e1, g1, /*piece=*/(couleur == 0 ? K : k), /*promotion=*/0,
                        /*prise=*/0, /*double=*/0, /*enpassant=*/0, /*roque=*/1);
                    ajouter_coup(coups_possibles, coup_roque);
                }
            }
            if (square == e1 && (roque & 2)) { // Grand roque blanc encore possible
                // Vérifier que les cases entre le roi et la tour sont vides
                if (!get_bit(toutes_pieces, d1) && !get_bit(toutes_pieces, c1) && !get_bit(toutes_pieces, b1)) {
                    int coup_roque = encoder_coup(e1, c1, /*piece=*/(couleur == 0 ? K : k), /*promotion=*/0,
                        /*prise=*/0, /*double=*/0, /*enpassant=*/0, /*roque=*/1);
                    ajouter_coup(coups_possibles, coup_roque);
                }
            }
        } else { // Noirs
            if (square == e8 && (roque & 4)) { // Petit roque noir encore possible
                // Vérifier que les cases entre le roi et la tour sont vides
                if (!get_bit(toutes_pieces, f8) && !get_bit(toutes_pieces, g8)) {
                    int coup_roque = encoder_coup(e8, g8, /*piece=*/(couleur == 0 ? K : k), /*promotion=*/0,
                        /*prise=*/0, /*double=*/0, /*enpassant=*/0, /*roque=*/1);
                    ajouter_coup(coups_possibles, coup_roque);
                }
            }
            if (square == e8 && (roque & 8)) { // Grand roque noir encore possible
                // Vérifier que les cases entre le roi et la tour sont vides
                if (!get_bit(toutes_pieces, d8) && !get_bit(toutes_pieces, c8) && !get_bit(toutes_pieces, b8)) {
                    int coup_roque = encoder_coup(e8, c8, /*piece=*/(couleur == 0 ? K : k), /*promotion=*/0,
                        /*prise=*/0, /*double=*/0, /*enpassant=*/0, /*roque=*/1);
                    ajouter_coup(coups_possibles, coup_roque);
                }
            }
        }
    }
    
    /*==============================================================================
    =====================================Pions=====================================
    ================================================================================
    */
    /* Step 1 : On parcourt les cases où se trouvent les pions du joueur actuel
    Step 2: Pour chaque pion, on va générer les différents cas :
            Cas n°1 : on prend avec le masque d'attaque comme pour les autres pièces.
                    Sous cas 1 : prise normale 
                    Sous cas 2 : prise normale mais sur la ligne_8 (blanc) ou ligne_1 (noir) (promotion à gérer )
                    sous cas 3 : prise en passant (si la case d'arrivée est la case en passant)
            Cas n°2 : on avance d'une case (si la case est vide)
                    Sous cas 1 : avance normale
                    Sous cas 2 : avance normale mais sur la ligne_8 (blanc) ou ligne_1 (noir) (promotion à gérer )
            Cas n°3 : on avance de deux cases (si les deux cases sont vides et que le pion est sur sa ligne de départ)
    Step 3: Pour chaque coup généré, on vérifie si le coup vérifie le friendly fire (pas de prise de pièce alliée ) 
    et on ajoute le coup à la liste des coups possibles (sans vérifier leur légalité) 
    
    */
    BB pion_bb = echiquier[(couleur == 0 ? P : p)]; 
    while (pion_bb) {
        int square = ls1b_index(pion_bb);
        pop_bit(pion_bb, square);
        
        // Masques de promotion (inversés car 0 sur la ligne de promo)
        // Blancs : promotion sur ligne 8 -> ~pas_ligne_1
        // Noirs : promotion sur ligne 1 -> ~pas_ligne_8
        BB masque_promo = (couleur == 0) ? ~pas_ligne_8 : ~pas_ligne_1;
        
        // =====================================Cas n°1 : Prises avec masque d'attaque=====================================
        // Dans notre convention: blancs descendent (-7,-9), noirs montent (+7,+9)
        // Mais attaques_pions[0] contient -7,-9 (haut) et attaques_pions[1] contient +7,+9 (bas)
        // Donc on utilise l'index inversé
        BB attaques_pion = attaques_pions[couleur][square];
        for (int target_square = 0; target_square < 64; target_square++) {
           
            if (get_bit(attaques_pion, target_square)) {
                // Vérifier si la case cible est occupée par une pièce alliée
                
                if (get_bit(pieces_alliés, target_square)) {
                    continue;
                }
                
                // Vérifier si c'est une prise en passant (priorité sur prise normale)
                if (target_square == enpassant) {

                    //On génère le coup enpassant
                    int coup_enpassant = encoder_coup(square, target_square, /*piece=*/(couleur == 0 ? P : p), /*promotion=*/0,
                        /*prise=*/1, /*double=*/0, /*enpassant=*/1, /*roque=*/0);
                    ajouter_coup(coups_possibles, coup_enpassant);
                }
                // Sinon, prise normale seulement si pièce adverse présente
                else if (get_bit(pieces_adv, target_square)) {
                    // Vérifier si promotion (prise sur ligne de promotion)
                    if (get_bit(masque_promo, target_square)) {
                        // Promotion avec prise : cavalier=1, fou=2, tour=3, dame=4
                        for (int promo = 1; promo <= 4; promo++) {
                            int coup = encoder_coup(square, target_square, /*piece=*/(couleur == 0 ? P : p), /*promotion=*/promo,
                                /*prise=*/1, /*double=*/0, /*enpassant=*/0, /*roque=*/0);
                            ajouter_coup(coups_possibles, coup);
                        }
                    } else {
                        // Prise normale
                        int coup = encoder_coup(square, target_square, /*piece=*/(couleur == 0 ? P : p), /*promotion=*/0,
                            /*prise=*/1, /*double=*/0, /*enpassant=*/0, /*roque=*/0);
                        ajouter_coup(coups_possibles, coup);
                    }
                }
            }
        }
        
        // =====================================Cas n°2 : Avance d'une case=====================================
        int direction = (couleur == 0) ? -8 : 8;
        int target_square = square + direction;
        
        if (target_square >= 0 && target_square < 64) {
            // Vérifier si la case est vide
            if (!get_bit(toutes_pieces, target_square)) {
                // Vérifier si promotion (avance sur ligne de promotion)
                if (get_bit(masque_promo, target_square)) {
                    // Promotion : cavalier=1, fou=2, tour=3, dame=4
                    for (int promo = 1; promo <= 4; promo++) {
                        int coup = encoder_coup(square, target_square, /*piece=*/(couleur == 0 ? P : p), /*promotion=*/promo,
                            /*prise=*/0, /*double=*/0, /*enpassant=*/0, /*roque=*/0);
                        ajouter_coup(coups_possibles, coup);
                    }
                } else {
                    // Avance normale
                    int coup = encoder_coup(square, target_square, /*piece=*/(couleur == 0 ? P : p), /*promotion=*/0,
                        /*prise=*/0, /*double=*/0, /*enpassant=*/0, /*roque=*/0);
                    ajouter_coup(coups_possibles, coup);
                }
            }
        }
        
        // =====================================Cas n°3 : Avance de deux cases=====================================
        BB masque_pion_2cases[2] = { ~pas_ligne_12, ~pas_ligne_78 };
        BB bit = 1ULL << square;

        if (bit & masque_pion_2cases[couleur]) {
           
            // Recalculer la case devant pour le double
            int target_double = square + 2 * direction;
            int target_simple = square + direction;
            
            if (!get_bit(toutes_pieces, target_simple) && !get_bit(toutes_pieces, target_double)) {
                // Enregistrer le coup de double avance
                int coup_double = encoder_coup(square, target_double, /*piece=*/(couleur == 0 ? P : p), /*promotion=*/0,
                    /*prise=*/0, /*double=*/1, /*enpassant=*/0, /*roque=*/0);
                ajouter_coup(coups_possibles, coup_double);
            }
        }
    }
}