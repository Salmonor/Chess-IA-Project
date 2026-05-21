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


generer_masques_d_attaque_statiques();
//     generer_masques_d_attaque_statiques();
// parse_fen(position_testKiwi);
//     print_echiquier();
// generer_coups(&coups_possibles);
// afficher_coups(&coups_possibles);


// int coup;
// for (int i = 0; i < coups_possibles.nb_coups; i++) {
// coup = coups_possibles.tab_coups[i];
// afficher_coup(coup);
// copie_echiquier();
// // if (!executer_coup(coup))
// // continue;
// print_echiquier();
// restauration_echiquier();
// }    

//     generer_masques_d_attaque_statiques();
// parse_fen(position_testKiwi);
//     print_echiquier();
// generer_coups(&coups_possibles);
// afficher_coups(&coups_possibles);

// printf("Test Roque Blanc\n:");

//     generer_masques_d_attaque_statiques();
// parse_fen(position_test_Roque_Blanc);
//     print_echiquier();
// generer_coups(&coups_possibles);
// afficher_coups(&coups_possibles);


//parse_fen(DebugPosition4_Noir);
//print_echiquier();
//exec_perft(5);


//parse_fen(DebugPosition4_Blanc);
//print_echiquier();
//exec_perft(5);

//char fen[100];  
//inverse_parse_fen(fen);
//printf("Position FEN générée : %s\n", fen); // Devrait afficher la position de départ en FEN

// test_perft_txt(3);


// //Test masque d'attaque cavalier en f7:
// set_bit(echiquier[N], f7);
// print_bitboard(echiquier[N]);
// print_bitboard(attaques_cavaliers[f7]);
// print_bitboard(attaques_cavaliers[f6]);


// printf("Position Kiwi");
// parse_fen(position_kiwipete);
// print_echiquier();

// printf("Position Kiwi1");
// parse_fen(DebugKiwi1);
// print_echiquier();

// printf("Position Kiwi2");
// parse_fen(DebugKiwi2);
// print_echiquier();
// parse_fen(DebugKiwi3);
// print_echiquier();
// parse_fen(DebugKiwi4);
// print_echiquier();

// parse_fen(position_kiwipete);
// print_echiquier();
// recherche_meilleur_coup(4);

// //parse_position( "position startpos");
// //print_echiquier();
// parse_position( "position startpos moves e2e4 e7e5 f1d3");
// print_echiquier();
parse_position( "position fen r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1 moves e5d7");
//main_uci();

}