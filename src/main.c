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
printf("\n");
// Test de bitboard
    // BB bb = 0ULL;
    // set_bit(bb, e5);
    // print_bitboard(bb);
    
//Test de echiquier
    // parse_fen(position_de_depart);
    // print_echiquier();
    generer_bb_pas_colonne();
    print_bitboard(pas_colonne_a);
    print_bitboard(pas_colonne_ab);
    print_bitboard(pas_colonne_h);
    print_bitboard(pas_colonne_hg);
    parse_fen(position_kiwipete);
    print_echiquier();

printf("\n");

}