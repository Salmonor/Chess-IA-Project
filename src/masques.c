#include "../include/masques.h"
#include "../include/bitboards.h"
#include "../include/echiquier.h"


/*******************************************************************************\
 ===============================================================================
 
            Définition des masques de d'attaque de chaque type de pièce
 
 ===============================================================================
\*******************************************************************************/


// =========================== ATTAQUES STATIQUES ============================

BB attaques_pions[2][64]; // matrice de bitboards d'attaques de pions, indexée par couleur et par case (ya 128 BB en gros)
BB attaques_cavaliers[64];
BB attaques_rois[64];

BB pas_colonne_a;
BB pas_colonne_ab;
BB pas_colonne_h;
BB pas_colonne_hg;
BB pas_ligne_1;
BB pas_ligne_8;
BB pas_ligne_12;
BB pas_ligne_78;

void generer_bb_pas_colonne() {
    pas_colonne_a=0ULL;
    pas_colonne_ab=0ULL;
    pas_colonne_h=0ULL;
    pas_colonne_hg = 0ULL;
    pas_ligne_1 = 0ULL;
    pas_ligne_8 = 0ULL;
    pas_ligne_12 = 0ULL;
    pas_ligne_78 = 0ULL;

    for (int square = a8; square!=no_sq; square++){
        // masque colonne a
        if (square%8!=0){
            set_bit(pas_colonne_a,square);
        } 
        //masque colonnes ab
        if ((square%8!=0)&&(square%8!=1)){
            set_bit(pas_colonne_ab,square);
        } 
        //masque colonne h
        if (square%8!=7){
            set_bit(pas_colonne_h,square);
        }
        //masque colonnes hg
        if ((square%8!=7)&&(square%8!=6)){
            set_bit(pas_colonne_hg,square);
        } 
        if (square/8!=0){
            set_bit(pas_ligne_8,square);
        }
        if (square/8!=7){
            set_bit(pas_ligne_1,square);
        }
        if ((square/8!=0)&&(square/8!=1)){
            set_bit(pas_ligne_78,square);
        }
        if ((square/8!=6)&&(square/8!=7)){
            set_bit(pas_ligne_12,square);}

    }
}

void generer_attaques_pion() {
    //Initialisation des bitboards d'attaques de pions à 0
    for (int square = 0; square < 64; square++) {
        attaques_pions[0][square] = 0ULL;
        attaques_pions[1][square] = 0ULL;
    }
    
    // Attaques en diagonale des pions blancs (couleur 0)
    // Blancs : attaquent vers le bas (square - 7, square - 9)
    // Pas depuis la rangée 0 (pas_ligne_8 = pas rangée 8)
    for (int square = 0; square < 64; square++) {
        BB bit = 1ULL << square;
        
        // Attaque diagonale haute-droite (square - 9)
        // Pas en colonne h ET pas en rangée 0
        if ((bit & pas_colonne_h) && (bit & pas_ligne_8)) {
            set_bit(attaques_pions[0][square], square - 7);
        }
        
        // Attaque diagonale haute-gauche (square - 7)
        // Pas en colonne a ET pas en rangée 0
        if ((bit & pas_colonne_a) && (bit & pas_ligne_8)) {
            set_bit(attaques_pions[0][square], square - 9);
        }
    }
    
    // Attaques en diagonale des pions noirs (couleur 1)
    // Noirs : attaquent vers le haut (square + 7, square + 9)
    // Pas depuis la rangée 7 (pas_ligne_1 = pas rangée 1)
    for (int square = 0; square < 64; square++) {
        BB bit = 1ULL << square;
        
        // Attaque diagonale basse-gauche (square + 7)
        // Pas en colonne a ET pas en rangée 7
        if ((bit & pas_colonne_a) && (bit & pas_ligne_1)) {
            set_bit(attaques_pions[1][square], square + 7);
        }
        
        // Attaque diagonale basse-droite (square + 9)
        // Pas en colonne h ET pas en rangée 7
        if ((bit & pas_colonne_h) && (bit & pas_ligne_1)) {
            set_bit(attaques_pions[1][square], square + 9);
        }
    }
}

void generer_attaques_cavalier() {

    for (int square = 0; square < 64; square++) {
        attaques_cavaliers[square] = 0ULL;
        BB bit = 1ULL << square;

        if ((bit & pas_colonne_a) & pas_ligne_78) //haut haut - gauche
            set_bit(attaques_cavaliers[square], square - 17);

        if ((bit & pas_colonne_a) & pas_ligne_12)
            set_bit(attaques_cavaliers[square], square + 15); //bas bas - gauche

        if ((bit & pas_colonne_h) & pas_ligne_78)
            set_bit(attaques_cavaliers[square], square - 15); // haut haut - droite

        if ((bit & pas_colonne_h) & pas_ligne_12)
            set_bit(attaques_cavaliers[square], square + 17); // bas bas - droite

        if ((bit & pas_colonne_ab) & pas_ligne_8)
            set_bit(attaques_cavaliers[square], square - 10); // haut - gauche gauche

        if ((bit & pas_colonne_hg) & pas_ligne_8)
            set_bit(attaques_cavaliers[square], square - 6); // haut - droite droite

        if ((bit & pas_colonne_ab) & pas_ligne_1)
            set_bit(attaques_cavaliers[square], square + 6); // bas - gauche gauche

        if ((bit & pas_colonne_hg) & pas_ligne_1)
            set_bit(attaques_cavaliers[square], square + 10); // bas - droite droite
    }
}


void generer_attaques_roi() {

    for (int i = 0; i < 64; i++) {
        attaques_rois[i] = 0ULL;
    }

    for (int square = 0; square < 64; square++) {

        BB bit = 1ULL << square;

        // bas
        if (square <= 55)
            set_bit(attaques_rois[square], square + 8);

        // haut
        if (square >= 8)
            set_bit(attaques_rois[square], square - 8);

        // droite
        if (bit & pas_colonne_h)
            set_bit(attaques_rois[square], square + 1);

        // gauche
        if (bit & pas_colonne_a)
            set_bit(attaques_rois[square], square - 1);

        // bas droite
        if ((bit & pas_colonne_h) && square <= 55)
            set_bit(attaques_rois[square], square + 9);

        // bas gauche
        if ((bit & pas_colonne_a) && square <= 55)
            set_bit(attaques_rois[square], square + 7);

        // haut droite
        if ((bit & pas_colonne_h) && square >= 8)
            set_bit(attaques_rois[square], square - 7);

        // haut gauche
        if ((bit & pas_colonne_a) && square >= 8)
            set_bit(attaques_rois[square], square - 9);
    }
}


void generer_masques_d_attaque_statiques() {
    generer_bb_pas_colonne();
    generer_attaques_pion();
    generer_attaques_cavalier();
    generer_attaques_roi();
}

// =========================== ATTAQUES DYNAMIQUES ============================

BB masque_d_attaque_dynamique_fou(int square, BB bloqueurs) {
    BB attaques = 0ULL;
    
    // Directions du fou : +9 (bas-droite), +7 (bas-gauche), -7 (haut-droite), -9 (haut-gauche)
    const int directions[4] = {9, 7, -7, -9};
    // Filtres : cases depuis lesquelles on peut se déplacer dans chaque direction
    // +9,+7 vont vers le bas (rangée diminue), -7,-9 vont vers le haut (rangée augmente)
    const BB filtre_col[4] = {
        pas_colonne_h & pas_ligne_1,  // +9 : pas colonne h, pas ligne 8
        pas_colonne_a & pas_ligne_1,  // +7 : pas colonne a, pas ligne 8
        pas_colonne_h & pas_ligne_8,  // -7 : pas colonne h, pas ligne 1
        pas_colonne_a & pas_ligne_8   // -9 : pas colonne a, pas ligne 1
    };
    
    for (int d = 0; d < 4; d++) {
        int case_courante = square;
        BB bit = 1ULL << case_courante;
        
        // Tant qu'on peut avancer depuis la case courante
        while (bit & filtre_col[d]) {
            // Avancer d'une case dans la direction
            case_courante += directions[d];
            bit = 1ULL << case_courante;
            
            // Ajouter cette case aux attaques
            set_bit(attaques, case_courante);
            
            // Si un bloqueur est sur cette case, s'arrêter (mais on l'inclut quand même)
            if (bloqueurs & bit) break;
        }
    }
    
    return attaques;
}

BB masque_d_attaque_dynamique_tour(int square, BB bloqueurs) {
    BB attaques = 0ULL;
    
    // Directions de la tour : +8 (haut), -8 (bas), +1 (droite), -1 (gauche)
    const int directions[4] = {8, -8, 1, -1};
    // Filtres : cases depuis lesquelles on peut se déplacer dans chaque direction
    // +8,-8 : vertical (lignes), +1,-1 : horizontal (colonnes)
    const BB filtre_col[4] = {
        pas_ligne_1,   // +8 : vers le haut, pas ligne 1
        pas_ligne_8,   // -8 : vers le bas, pas ligne 8
        pas_colonne_h, // +1 : vers la droite, pas colonne h
        pas_colonne_a  // -1 : vers la gauche, pas colonne a
    };
    
    for (int d = 0; d < 4; d++) {
        int case_courante = square;
        BB bit = 1ULL << case_courante;
        
        // Tant qu'on peut avancer depuis la case courante
        while (bit & filtre_col[d]) {
            // Avancer d'une case dans la direction
            case_courante += directions[d];
            bit = 1ULL << case_courante;
            
            // Ajouter cette case aux attaques
            set_bit(attaques, case_courante);
            
            // Si un bloqueur est sur cette case, s'arrêter (mais on l'inclut quand même)
            if (bloqueurs & bit) break;
        }
    }
    
    return attaques;
}

BB masque_d_attaque_dynamique_dame(int square, BB bloqueurs) {
    // La dame = fou + tour
    return (masque_d_attaque_dynamique_fou(square, bloqueurs) |
           masque_d_attaque_dynamique_tour(square, bloqueurs));
}
