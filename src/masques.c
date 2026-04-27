#include "../include/masques.h"
#include "../include/bitboards.h"
#include "../include/echiquier.h"


/*******************************************************************************\
 ===============================================================================
 
            Définition des masques de d'attaque de chaque type de pièce
 
 ===============================================================================
\*******************************************************************************/


// =========================== ATTAQUES STATIQUES ============================

BB attaques_pions[2][64];
BB attaques_cavaliers[64];
BB attaques_rois[64];

BB pas_colonne_a;
BB pas_colonne_ab;
BB pas_colonne_h;
BB pas_colonne_hg;

void generer_bb_pas_colonne() {
    BB pas_colonne_a=0ULL;
    BB pas_colonne_ab=0ULL;
    BB pas_colonne_h=0ULL;
    BB pas_colonne_hg = 0ULL;
    for (int square = a8; square!=no_sq; square++){
        if (square%8!=0){
            set_bit(pas_colonne_a,square);
        } 
        if ((square%8!=0)&&(square%8!=1)){
            set_bit(pas_colonne_ab,square);
        } 
        if (square%8!=7){
            set_bit(pas_colonne_h,square);
        }
        if ((square%8!=7)&&(square%8!=6)){
            set_bit(pas_colonne_hg,square);
        } 
    }

}

void generer_attaques_pion() {
    // à implémenter
}

void generer_attaques_cavalier() {
    //
}

void generer_attaques_roi() {
    // à implémenter
}

void generer_masques_d_attaque_statiques() {
    // à implémenter
}

// =========================== ATTAQUES DYNAMIQUES ============================

BB masque_d_attaque_dynamique_fou(int square, BB bloqueurs) {
    // à implémenter
    return 0ULL;
}

BB masque_d_attaque_dynamique_tour(int square, BB bloqueurs) {
    // à implémenter
    return 0ULL;
}

BB masque_d_attaque_dynamique_dame(int square, BB bloqueurs) {
    // à implémenter
    return 0ULL;
}

