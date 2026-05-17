#include "../include/eval.h"


const int valeur_piece[12] = {
    100,               // valeur d'un pion blanc
    320,               // valeur d'un cavalier blanc
    330,               // valeur d'un fou blanc
    500,               // valeur d'une tour blanche
    900,               // valeur d'une dame blanche
    20000,             // valeur d'un roi blanc
    -100,              // valeur d'un pion noir
    -320,              // valeur d'un cavalier noir
    -330,              // valeur d'un fou noir
    -500,              // valeur d'une tour noire
    -900,              // valeur d'une dame noire
    -20000             // valeur d'un roi noir
};

const int score_pos_pion[64] = {
    0,  0,  0,  0,  0,  0,  0,  0,
   50, 50, 50, 50, 50, 50, 50, 50,
   10, 10, 20, 30, 30, 20, 10, 10,
    5,  5, 10, 25, 25, 10,  5,  5,
    0,  0,  0, 20, 20,  0,  0,  0,
    5, -5,-10,  0,  0,-10, -5,  5,
    5, 10, 10,-20,-20, 10, 10,  5,
    0,  0,  0,  0,  0,  0,  0,  0 
};

const int score_pos_cavalier[64] = {
  -50,-40,-30,-30,-30,-30,-40,-50,
  -40,-20,  0,  0,  0,  0,-20,-40,
  -30,  0, 10, 15, 15, 10,  0,-30,
  -30,  5, 15, 20, 20, 15,  5,-30,
  -30,  0, 15, 20, 20, 15,  0,-30,
  -30,  5, 10, 15, 15, 10,  5,-30,
  -40,-20,  0,  5,  5,  0,-20,-40,
  -50,-40,-30,-30,-30,-30,-40,-50
};

const int score_pos_fou[64] = {
  -20,-10,-10,-10,-10,-10,-10,-20,
  -10,  0,  0,  0,  0,  0,  0,-10,
  -10,  0,  5, 10, 10,  5,  0,-10,
  -10,  5,  5, 10, 10,  5,  5,-10,
  -10,  0, 10, 10, 10, 10,  0,-10,
  -10, 10, 10, 10, 10, 10, 10,-10,
  -10,  5,  0,  0,  0,  0,  5,-10,
  -20,-10,-10,-10,-10,-10,-10,-20,
};

const int score_pos_tour[64] = {
    0,  0,  0,  0,  0,  0,  0,  0,
    5, 10, 10, 10, 10, 10, 10,  5,
   -5,  0,  0,  0,  0,  0,  0, -5,
   -5,  0,  0,  0,  0,  0,  0, -5,
   -5,  0,  0,  0,  0,  0,  0, -5,
   -5,  0,  0,  0,  0,  0,  0, -5,
   -5,  0,  0,  0,  0,  0,  0, -5,
    0,  0,  0,  5,  5,  0,  0,  0 
};

const int score_pos_dame[64] = {
  -20,-10,-10, -5, -5,-10,-10,-20,
  -10,  0,  0,  0,  0,  0,  0,-10,
  -10,  0,  5,  5,  5,  5,  0,-10,
   -5,  0,  5,  5,  5,  5,  0, -5,
    0,  0,  5,  5,  5,  5,  0, -5,
  -10,  5,  5,  5,  5,  5,  0,-10,
  -10,  0,  5,  0,  0,  0,  0,-10,
  -20,-10,-10, -5, -5,-10,-10,-20
};

const int score_pos_roi[64] = {
  -30,-40,-40,-50,-50,-40,-40,-30,
  -30,-40,-40,-50,-50,-40,-40,-30,
  -30,-40,-40,-50,-50,-40,-40,-30,
  -30,-40,-40,-50,-50,-40,-40,-30,
  -20,-30,-30,-40,-40,-30,-30,-20,
  -10,-20,-20,-20,-20,-20,-20,-10,
   20, 20,  0,  0,  0,  0, 20, 20,
   20, 30, 10,  0,  0, 10, 30, 20
};

const int square_mirroir[64] = {
   a1, b1, c1, d1, e1, f1, g1, h1,
   a2, b2, c2, d2, e2, f2, g2, h2,
   a3, b3, c3, d3, e3, f3, g3, h3,
   a4, b4, c4, d4, e4, f4, g4, h4,
   a5, b5, c5, d5, e5, f5, g5, h5,
   a6, b6, c6, d6, e6, f6, g6, h6,
   a7, b7, c7, d7, e7, f7, g7, h7,
   a8, b8, c8, d8, e8, f8, g8, h8
};

int eval() {
    int score_materiel=0;
    int score_positionnel=0;
    int score=0;
    const int *score_pos[6] = {
        score_pos_pion,
        score_pos_cavalier,
        score_pos_fou,
        score_pos_tour,
        score_pos_dame,
        score_pos_roi
    };

    for (int piece_id = 0; piece_id < 12; piece_id++) {
        BB bb = echiquier[piece_id];

        while (bb) { // tant que le bitboard n'est pas vide
          
            int square = ls1b_index(bb); //indice du prochain bit non nul
            bb &= bb - 1; // on retire le bit précédent

            score_materiel += valeur_piece[piece_id]; // score_matériel

            if (piece_id < 6) { // pièces blanches
                score_positionnel += score_pos[piece_id][square];
            } else { // pièces noires
                int square_miroir = square_mirroir[square];
                score_positionnel -= score_pos[piece_id - 6][square_miroir];
            }
        }
    }
    
    //inversion du score
    
    score = score_materiel + score_positionnel;
    if (trait == noirs) {
        score = -score;
    }

    return score;
}