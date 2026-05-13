#ifndef ECHIQUIER_H
#define ECHIQUIER_H


#include <stdio.h>
#include <string.h>

#include "bitboards.h"

// forward declaration of eval
int eval();

// positions de l'échiquier en notation FEN (voir https://www.chessprogramming.org/Perft_Results)
#define echiquier_vide "8/8/8/8/8/8/8/8 b - -"
#define position_de_depart "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"
#define position_kiwipete "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1"
#define position_test1 "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1"
#define position_test2 "r3k2r/8/8/8/8/8/8/R3K2R b KQkq - 0 1"
#define position_testPionDiagonale "2n2rk1/PPb3p1/3pp3/5pPp/8/8/2PPPP1P/RNBQKBNR w - h6 0 1"
#define position_testKiwi "5rk1/8/8/8/8/8/PPPPPPPP/R3K2R w KQ - 0 1"

#define position_test_Roque_Blanc "6k1/8/8/8/8/8/8/R3K3 w Q - 0 1"
#define DebugPosition4_Noir "r2q1rk1/pP1p2pp/Q4n2/bbp1p3/Np6/1B3NBn/pPPP1PPP/R3K2R b KQ - 0 1 "
#define DebugPosition4_Blanc "r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1"
#define DebugPosition3 "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1 "
#define DebugPosition5 "rnbq1k1r/pp1Pbppp/2p5/8/2B5/8/PPP1NnPP/RNBQK2R w KQ - 1 8  "

/*******************************************************************************\
 ===============================================================================
 
            Déclaration des variables de représentation de l'échiquier 
 
 ===============================================================================
\*******************************************************************************/


/*
                            PIECES BLANCHES


        Pions                 Cavaliers               Fous
        
  8  0 0 0 0 0 0 0 0    8  0 0 0 0 0 0 0 0    8  0 0 0 0 0 0 0 0
  7  0 0 0 0 0 0 0 0    7  0 0 0 0 0 0 0 0    7  0 0 0 0 0 0 0 0
  6  0 0 0 0 0 0 0 0    6  0 0 0 0 0 0 0 0    6  0 0 0 0 0 0 0 0
  5  0 0 0 0 0 0 0 0    5  0 0 0 0 0 0 0 0    5  0 0 0 0 0 0 0 0
  4  0 0 0 0 0 0 0 0    4  0 0 0 0 0 0 0 0    4  0 0 0 0 0 0 0 0
  3  0 0 0 0 0 0 0 0    3  0 0 0 0 0 0 0 0    3  0 0 0 0 0 0 0 0
  2  1 1 1 1 1 1 1 1    2  0 0 0 0 0 0 0 0    2  0 0 0 0 0 0 0 0
  1  0 0 0 0 0 0 0 0    1  0 1 0 0 0 0 1 0    1  0 0 1 0 0 1 0 0

     a b c d e f g h       a b c d e f g h       a b c d e f g h


         Tours                 Reine                 Roi

  8  0 0 0 0 0 0 0 0    8  0 0 0 0 0 0 0 0    8  0 0 0 0 0 0 0 0
  7  0 0 0 0 0 0 0 0    7  0 0 0 0 0 0 0 0    7  0 0 0 0 0 0 0 0
  6  0 0 0 0 0 0 0 0    6  0 0 0 0 0 0 0 0    6  0 0 0 0 0 0 0 0
  5  0 0 0 0 0 0 0 0    5  0 0 0 0 0 0 0 0    5  0 0 0 0 0 0 0 0
  4  0 0 0 0 0 0 0 0    4  0 0 0 0 0 0 0 0    4  0 0 0 0 0 0 0 0
  3  0 0 0 0 0 0 0 0    3  0 0 0 0 0 0 0 0    3  0 0 0 0 0 0 0 0
  2  0 0 0 0 0 0 0 0    2  0 0 0 0 0 0 0 0    2  0 0 0 0 0 0 0 0
  1  1 0 0 0 0 0 0 1    1  0 0 0 1 0 0 0 0    1  0 0 0 0 1 0 0 0

     a b c d e f g h       a b c d e f g h       a b c d e f g h


                            PIECES NOIRES


        Pions                 Cavaliers              Fous
        
  8  0 0 0 0 0 0 0 0    8  0 1 0 0 0 0 1 0    8  0 0 1 0 0 1 0 0
  7  1 1 1 1 1 1 1 1    7  0 0 0 0 0 0 0 0    7  0 0 0 0 0 0 0 0
  6  0 0 0 0 0 0 0 0    6  0 0 0 0 0 0 0 0    6  0 0 0 0 0 0 0 0
  5  0 0 0 0 0 0 0 0    5  0 0 0 0 0 0 0 0    5  0 0 0 0 0 0 0 0
  4  0 0 0 0 0 0 0 0    4  0 0 0 0 0 0 0 0    4  0 0 0 0 0 0 0 0
  3  0 0 0 0 0 0 0 0    3  0 0 0 0 0 0 0 0    3  0 0 0 0 0 0 0 0
  2  0 0 0 0 0 0 0 0    2  0 0 0 0 0 0 0 0    2  0 0 0 0 0 0 0 0
  1  0 0 0 0 0 0 0 0    1  0 0 0 0 0 0 0 0    1  0 0 0 0 0 0 0 0

     a b c d e f g h       a b c d e f g h       a b c d e f g h


         Tours                 Reines                 Roi

  8  1 0 0 0 0 0 0 1    8  0 0 0 1 0 0 0 0    8  0 0 0 0 1 0 0 0
  7  0 0 0 0 0 0 0 0    7  0 0 0 0 0 0 0 0    7  0 0 0 0 0 0 0 0
  6  0 0 0 0 0 0 0 0    6  0 0 0 0 0 0 0 0    6  0 0 0 0 0 0 0 0
  5  0 0 0 0 0 0 0 0    5  0 0 0 0 0 0 0 0    5  0 0 0 0 0 0 0 0
  4  0 0 0 0 0 0 0 0    4  0 0 0 0 0 0 0 0    4  0 0 0 0 0 0 0 0
  3  0 0 0 0 0 0 0 0    3  0 0 0 0 0 0 0 0    3  0 0 0 0 0 0 0 0
  2  0 0 0 0 0 0 0 0    2  0 0 0 0 0 0 0 0    2  0 0 0 0 0 0 0 0
  1  0 0 0 0 0 0 0 0    1  0 0 0 0 0 0 0 0    1  0 0 0 0 0 0 0 0

     a b c d e f g h       a b c d e f g h       a b c d e f g h



                 BITBOARDS D'OCCUPATION DE L'ECHIQUIER


   Occupation blanche     Occupation noire     Toutes Occupations

  8  0 0 0 0 0 0 0 0    8  1 1 1 1 1 1 1 1    8  1 1 1 1 1 1 1 1
  7  0 0 0 0 0 0 0 0    7  1 1 1 1 1 1 1 1    7  1 1 1 1 1 1 1 1
  6  0 0 0 0 0 0 0 0    6  0 0 0 0 0 0 0 0    6  0 0 0 0 0 0 0 0
  5  0 0 0 0 0 0 0 0    5  0 0 0 0 0 0 0 0    5  0 0 0 0 0 0 0 0
  4  0 0 0 0 0 0 0 0    4  0 0 0 0 0 0 0 0    4  0 0 0 0 0 0 0 0
  3  0 0 0 0 0 0 0 0    3  0 0 0 0 0 0 0 0    3  0 0 0 0 0 0 0 0
  2  1 1 1 1 1 1 1 1    2  0 0 0 0 0 0 0 0    2  1 1 1 1 1 1 1 1
  1  1 1 1 1 1 1 1 1    1  0 0 0 0 0 0 0 0    1  1 1 1 1 1 1 1 1



                             ECHIQUIER COMPLET

                        8  ♜ ♞ ♝ ♛ ♚ ♝ ♞ ♜
                        7  ♟︎ ♟︎ ♟︎ ♟︎ ♟︎ ♟︎ ♟︎ ♟︎
                        6  .  .  .  .  .  . .  .
                        5  .  .  .  .  .  . .  .
                        4  .  .  .  .  .  . .  .
                        3  .  .  .  .  .  . .  .
                        2  ♙ ♙ ♙ ♙ ♙ ♙ ♙ ♙
                        1  ♖ ♘ ♗ ♕ ♔ ♗ ♘ ♖

                           a  b  c  d  e f  g  h

*/

/** 
* @brief Tableau de bitboards pour chaque type de pièce de l'échiquier
* Par exemple : echiquier[0] = P (pion blanc), ... echiquier[11] = k (roi noir)
*/ 
extern BB echiquier[12];

extern BB occupations[3];

// 0 = blancs
// 1 = noirs
// 2 = mixte
enum {blancs, noirs, mixte};
extern int trait;

// encodage des droits de roque

/*

   bin    dec
    
   0001    1  petit roque blanc possible
   0010    2  grand roque blanc possible
   0100    4  petit roque noir possible
   1000    8  grand roque noir possible

   exemples

   1111       noirs et blancs peuvent roquer
   1001       petit roque blanc possible, 
              grand roque noir possible

*/

enum {
    petit_roque_blanc = 1,
    grand_roque_blanc = 2,
    petit_roque_noir  = 4,
    grand_roque_noir  = 8,
};

// état actuel des droits de roque
extern int roque;

// identifiant de la case prenable "en passant"
extern int enpassant;

// compteurs FEN
extern int halfmove;
extern int fullmove;


/*******************************************************************************\
 ===============================================================================
 
            Variables d'indiçage et d'affichage des cases
 
 ===============================================================================
\*******************************************************************************/


// squares index values
enum {
    a8, b8, c8, d8, e8, f8, g8, h8,
    a7, b7, c7, d7, e7, f7, g7, h7,
    a6, b6, c6, d6, e6, f6, g6, h6,
    a5, b5, c5, d5, e5, f5, g5, h5,
    a4, b4, c4, d4, e4, f4, g4, h4,
    a3, b3, c3, d3, e3, f3, g3, h3,
    a2, b2, c2, d2, e2, f2, g2, h2,
    a1, b1, c1, d1, e1, f1, g1, h1, no_sq
};

// squares string values
extern char *square_to_coordonnees[64];


/*******************************************************************************\
 ===============================================================================
 
            Variables d'indiçage et d'affichage des pièces
 
 ===============================================================================
\*******************************************************************************/


enum {P, N, B, R, Q, K, p, n, b, r, q, k};

extern char *pieces_unicode[12];

extern int char_piece[];

// pour communication avec l'interface UCI
extern int piece_char[];


/*******************************************************************************\
 ===============================================================================
 
            Fonctions utilitaires, affichage de l'échiquier
 
 ===============================================================================
\*******************************************************************************/

/**
 * @brief Renvoie la pièce qui occupe la case d'entrée
 *
 * @param square case d'entrée 
 */
int presence_sq(int square);


/**
 * @brief Affiche l'échiquier avec les pièces.
 *
 * @param void 
 */
void print_echiquier();


/*******************************************************************************\
 ===============================================================================
 
            Parsing d'une position de l'échiquier en notation FEN
 
 ===============================================================================
\*******************************************************************************/

/**
 * @brief Initialise l’échiquier à partir d’une chaîne FEN.
 *
 * @param fen Chaîne décrivant la position au format FEN.
 */
void parse_fen(char *fen);

/**
 * @brief Renvoie la position FEN de l’échiquier actuel.
 *
 * @param fen Chaîne de caractères où la position FEN sera stockée.
 */
void inverse_parse_fen(char *fen);

#endif

