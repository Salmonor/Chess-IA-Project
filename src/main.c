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




generer_masques_d_attaque_statiques();
parse_fen(position_de_depart);
/*******************************************************\
 ========================================================
 
            Tests de masques d'attaque
 
 ========================================================
\******************************************************/
//parse_fen(position_kiwipete);

//generer_masques_d_attaque_statiques();
//print_bitboard(attaques_cavaliers[e4]);

//BB bloqueurs = 0ULL;
//set_bit(bloqueurs, g6);
//set_bit(bloqueurs, c6);
//set_bit(bloqueurs, c2);
//set_bit(bloqueurs, f3);
//print_bitboard(masque_d_attaque_dynamique_fou(e4, bloqueurs));

/*******************************************************\
 ========================================================
 
            Tests de génération de coups et d'exécution de coups
 
 ========================================================
\******************************************************/

/* generer_masques_d_attaque_statiques();
parse_fen(position_de_depart);
coups *coups_possibles = (coups*)(malloc(sizeof(coups)));
generer_coups(coups_possibles);
afficher_coups(coups_possibles);
int coup;
for (int i = 0; i < coups_possibles->nb_coups; i++) {
coup = coups_possibles->tab_coups[i];
afficher_coup(coup);
copie_echiquier();
if (!executer_coup(coup)){
	continue;
}
print_echiquier();
restauration_echiquier();
}    */



/*******************************************************\
 ========================================================
 
            Tests de perft
 
 ========================================================
\******************************************************/

//parse_fen(position_de_depart);
//print_echiquier();
//exec_perft(2);

//generer_masques_d_attaque_statiques();
//parse_fen(position_kiwipete);
//print_echiquier();
//exec_perft(4);

//parse_fen(DebugPosition4_Noir);
//print_echiquier();
//exec_perft(5);

/*******************************************************\
 ========================================================
 
            Tests d'eval negamax et recherche de meilleur coup
 
 ========================================================
\******************************************************/

//parse_fen(position_de_depart);
//print_echiquier();

//parse_fen(position_kiwipete);
//print_echiquier();

//generer_masques_d_attaque_statiques();
//parse_fen(position_kiwipete);
//print_echiquier();
//recherche_meilleur_coup(4);

/*******************************************************\
 ========================================================
 
            Tests de parse_position et main_uci
 
 ========================================================
\*******************************************************/



// parse_position( "position startpos");
// print_echiquier();
// parse_position( "position startpos moves e2e4 e7e5 f1d3");
// print_echiquier();
// parse_position( "position fen r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1 moves e2a6 e8g8");
// print_echiquier();
//parse_position( "position fen 8/1pk1b1RP/p1p5/2PP4/8/8/P3rpp1/1KR5 b - - 0 47");
//parse_position( "position fen 8/1pk1b1RP/p1p5/2PP4/8/8/pppppppp/1KR5 b - - 0 47   moves a2a1q");


//printf("%d\n", get_coup_str("g7g8P"));
//printf("%d\n", get_coup_str("h7h8Q"));
//print_echiquier();

main_uci();

}