#include <stdio.h>
#include <stdlib.h>
#include "../include/bitboards.h"
#include "../include/echiquier.h"
#include "../include/masques.h"
#include "../include/coups.h"
#include "../include/perft.h"
#include "../include/eval.h"
#include "../include/negamax.h"
#include "../include/uci.h"


int main() {
// Déclarer la structure pour les coups possibles
coups coups_possibles;

BB bba = 0b00100;
printf("%d\n",ls1b_index(bba));

generer_masques_d_attaque_statiques();

// generer_masques_d_attaque_statiques();
// set_bit(echiquier[p], h4);
// print_bitboard(echiquier[p]);
// print_bitboard(attaques_pions[1][h4]);

printf("Test : \n");
// Test de bitboard
    BB bb = 0ULL;
    // print_bitboard(pas_colonne_h & pas_ligne_1);
    // print_bitboard(pas_colonne_a & pas_ligne_1);
    // print_bitboard(pas_colonne_h & pas_ligne_8);
    // print_bitboard(pas_colonne_a & pas_ligne_8);

    // set_bit(bb, e5);
    // print_bitboard(bb);
    
//Test de echiquier
    // parse_fen(position_de_depart);
    // print_echiquier();
//     generer_bb_pas_colonne();
//     print_bitboard(pas_colonne_a);
//     print_bitboard(pas_colonne_ab);
//     print_bitboard(pas_colonne_h);
//     print_bitboard(pas_colonne_hg);
//     parse_fen(position_kiwipete);
//     print_echiquier();

// printf("\n");

// Test ls1b
//     BB test = 0b10110000;
//     int index = ls1b_index(test);
//     printf("LS1B index: %d\n", index); // Devrait afficher 4

//     generer_masques_d_attaque_statiques();
// parse_fen(position_bug1);
//     print_echiquier();
//     parse_fen(position_bug2);
//     print_echiquier();
//     parse_fen(position_bug3);
//     print_echiquier();
// generer_coups(&coups_possibles);
// afficher_coups(&coups_possibles);


// int coup;
// for (int i = 0; i < coups_possibles.nb_coups; i++) {
// coup = coups_possibles.tab_coups[i];
// afficher_coup(coup);
// copie_echiquier();
// if (!executer_coup(coup))
// continue;
// print_echiquier();
// restauration_echiquier();
// }    

//     generer_masques_d_attaque_statiques();
// parse_fen(position_bug);
//     print_echiquier();
// generer_coups(&coups_possibles);
// afficher_coups(&coups_possibles);


generer_masques_d_attaque_statiques();
parse_fen(position_kiwipete);
print_echiquier();
exec_perft(2);

// test inverse_parse_fen
char fen[100];  
inverse_parse_fen(fen);
printf("Position FEN générée : %s\n", fen); // Devrait afficher la position de départ en FEN

test_perft_txt(2);


// //Test masque d'attaque cavalier en f7:
// set_bit(echiquier[N], f7);
// print_bitboard(echiquier[N]);
// print_bitboard(attaques_cavaliers[f7]);
// print_bitboard(attaques_cavaliers[f6]);


printf("Position Kiwi");
parse_fen(position_kiwipete);
print_echiquier();

printf("Position Kiwi1");
parse_fen(DebugKiwi1);
print_echiquier();

// printf("Position Kiwi2");
// parse_fen(DebugKiwi2);
// print_echiquier();
// parse_fen(DebugKiwi3);
// print_echiquier();
// parse_fen(DebugKiwi4);
// print_echiquier();
}