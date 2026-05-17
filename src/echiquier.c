#include "../include/echiquier.h"


/*******************************************************************************\
 ===============================================================================
 
            Définition des variables de représentation de l'échiquier 
 
 ===============================================================================
\*******************************************************************************/


BB echiquier[12] = {0ULL};

BB occupations[3] = {0ULL};

// 0 = blancs
// 1 = noirs
// 2 = mixte
int trait = 0;

// état actuel des droits de roque
int roque = petit_roque_blanc | grand_roque_blanc | petit_roque_noir | grand_roque_noir;

// identifiant de la case prenable "en passant"
int enpassant = no_sq;

//Coups et demis coups
int halfmove = 0;
int fullmove = 1;


/*******************************************************************************\
 ===============================================================================
 
            Variables d'indiçage et d'affichage des cases
 
 ===============================================================================
\*******************************************************************************/


// squares string values
char *square_to_coordonnees[64] = {
    "a8", "b8", "c8", "d8", "e8", "f8", "g8", "h8",
    "a7", "b7", "c7", "d7", "e7", "f7", "g7", "h7",
    "a6", "b6", "c6", "d6", "e6", "f6", "g6", "h6",
    "a5", "b5", "c5", "d5", "e5", "f5", "g5", "h5",
    "a4", "b4", "c4", "d4", "e4", "f4", "g4", "h4",
    "a3", "b3", "c3", "d3", "e3", "f3", "g3", "h3",
    "a2", "b2", "c2", "d2", "e2", "f2", "g2", "h2",
    "a1", "b1", "c1", "d1", "e1", "f1", "g1", "h1"
};


/*******************************************************************************\
 ===============================================================================
 
            Variables d'indiçage et d'affichage des pièces
 
 ===============================================================================
\*******************************************************************************/


char *pieces_unicode[12] = {"♟︎", "♞", "♝", "♜", "♛", "♚", "♙", "♘", "♗", "♖", "♕", "♔"};

int char_piece[] = {
    ['P'] = P,
    ['N'] = N,
    ['B'] = B,
    ['R'] = R,
    ['Q'] = Q,
    ['K'] = K,
    ['p'] = p,
    ['n'] = n,
    ['b'] = b,
    ['r'] = r,
    ['q'] = q,
    ['k'] = k
};

// pour communication avec l'interface UCI
int piece_char[] = {
    [P] = 'P',
    [N] = 'N',
    [B] = 'B',
    [R] = 'R',
    [Q] = 'Q',
    [K] = 'K',
    [p] = 'p',
    [n] = 'n',
    [b] = 'b',
    [r] = 'r',
    [q] = 'q',
    [k] = 'k'
};


/*******************************************************************************\
 ===============================================================================
 
            Fonctions utilitaires, affichage de l'échiquier
 
 ===============================================================================
\*******************************************************************************/


int presence_sq(int square) {

    for (int piece = 0; piece < 12; piece++) {
        if (echiquier[piece] & (1ULL << square))
            return piece;
    }

    return -1;
}
                

void print_echiquier() {

    printf("\n");

    for (int rank = 0; rank < 8; rank++) {

        printf(" %d  ", 8 - rank);

        for (int file = 0; file < 8; file++) {

            int square = rank * 8 + file;
            int piece = presence_sq(square);

            if (piece != -1)
                printf("%s ", pieces_unicode[piece]);
            else
                printf(". ");
        }

        printf("\n");
    }

    printf("\n    a b c d e f g h\n\n");

    // infos supplémentaires
    printf("%-12s : %s\n", "Trait aux", trait == blancs ? "blancs" : "noirs");

    if (enpassant != no_sq)
        printf("%-12s : %s\n", "En passant", enpassant != no_sq ? square_to_coordonnees[enpassant] : "-");
    else
        printf("%-12s : %s\n", "En passant", "-");



    printf("%-12s : ", "Roque");
    if (roque & petit_roque_blanc) printf("K");
    if (roque & grand_roque_blanc) printf("Q");
    if (roque & petit_roque_noir)  printf("k");
    if (roque & grand_roque_noir)  printf("q");
    if (roque == 0) printf("-");
    printf("\n");
    // score de l'échiquier
    printf("%-12s : %d\n", "Evaluation", eval());
    

    printf("\n");
}


/*******************************************************************************\
 ===============================================================================
 
            Parsing d'une position de l'échiquier en notation FEN
 
 ===============================================================================
\*******************************************************************************/



void parse_fen(char *fen) {

    // reset
    memset(echiquier, 0ULL, sizeof(echiquier));
    memset(occupations, 0ULL, sizeof(occupations));

    trait = 0;
    roque = 0;
    enpassant = no_sq;
    halfmove = 0;
    fullmove = 1;

    int square = 0;

    // 1. parsing des pièces
    while (*fen && *fen != ' ') {

        if (*fen >= 'a' && *fen <= 'z' || *fen >= 'A' && *fen <= 'Z') {
            int piece = char_piece[(int)*fen];
            echiquier[piece] |= (1ULL << square);
            square++;
        }

        else if (*fen >= '1' && *fen <= '8') {
            square += *fen - '0';
        }

        else if (*fen == '/') {
            // nouvelle rangée → rien à faire
        }

        fen++;
    }

    fen++; // skip espace

    // 2. trait
    if (*fen == 'w') {
        trait = blancs;
    } else if (*fen == 'b') {
        trait = noirs;
    }

    // Avancer jusqu'à l'espace après le trait
    while (*fen && *fen != ' ') fen++;
    fen++; // skip espace

    // 3. roque
    if (*fen != '-') {
        while (*fen != ' ') {
            switch (*fen) {
                case 'K': roque |= petit_roque_blanc; break;
                case 'Q': roque |= grand_roque_blanc; break;
                case 'k': roque |= petit_roque_noir; break;
                case 'q': roque |= grand_roque_noir; break;
            }
            fen++;
        }
        fen++; // skip espace après les drapeaux de roque
    } else {
        fen += 2; // skip "- "
    }

    // 4. en passant
    if (*fen != '-') {
        int file = fen[0] - 'a';
        int rank = fen[1] - '0';
        enpassant = (8 - rank) * 8 + file;
        fen += 2;
    } else {
        enpassant = no_sq;
        fen++; // skip "-"
    }

    // skip espace avant les compteurs
    if (*fen == ' ') fen++;

    // 5. coups et demis-coups
    if (*fen) {
        sscanf(fen, "%d %d", &halfmove, &fullmove); //sscanf lit les deux entiers et avance le pointeur fen
        while (*fen && *fen != ' ') fen++;
    }

    // 6. occupations
    for (int piece = P; piece <= K; piece++)
        occupations[blancs] |= echiquier[piece];

    for (int piece = p; piece <= k; piece++)
        occupations[noirs] |= echiquier[piece];

    occupations[mixte] = occupations[blancs] | occupations[noirs];
}

/*******************************************************************************\
 ===============================================================================
 
            Parsing inverse d'une position de l'échiquier en notation FEN
 
 ===============================================================================
\*******************************************************************************/

void inverse_parse_fen(char *fen) {
    // 1. placement des pièces
    for (int rank = 0; rank < 8; rank++) {
        int empty_count = 0;

        for (int file = 0; file < 8; file++) {
            int square = rank * 8 + file;
            int piece = presence_sq(square);

            if (piece != -1) {
                if (empty_count > 0) {
                    *fen++ = '0' + empty_count;
                    empty_count = 0;
                }

                *fen++ = piece_char[piece];
            } else {
                empty_count++;
            }
        }

        if (empty_count > 0) {
            *fen++ = '0' + empty_count;
        }

        if (rank < 7) {
            *fen++ = '/';
        }
    }

    *fen++ = ' ';

    // 2. trait
    *fen++ = (trait == blancs) ? 'w' : 'b';
    *fen++ = ' ';

    // 3. droits de roque
    if (roque & petit_roque_blanc) *fen++ = 'K';
    if (roque & grand_roque_blanc) *fen++ = 'Q';
    if (roque & petit_roque_noir) *fen++ = 'k';
    if (roque & grand_roque_noir) *fen++ = 'q';

    if (roque == 0) {
        *fen++ = '-';
    }

    *fen++ = ' ';

    // 4. case en passant
    if (enpassant != no_sq) {
        *fen++ = 'a' + (enpassant % 8);
        *fen++ = '0' + (8 - (enpassant / 8));
    } else {
        *fen++ = '-';
    }

    *fen++ = ' ';

    // 5. halfmove et fullmove à lire depuis les variables globales
    fen += sprintf(fen, "%d %d", halfmove, fullmove);

}