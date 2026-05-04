#ifndef BITBOARD_H
#define BITBOARD_H


#include <stdio.h>

// 0 = blancs
// 1 = noirs

/*******************************************************************************\
 ===============================================================================
 
            Définition du type bitboard et de ses macros
 
 ===============================================================================
\*******************************************************************************/


#define BB unsigned long long
#define get_bit(bb, square) ((bb) & (1ULL << (square)) ? 1 : 0)
#define set_bit(bb, square) ((bb) |= (1ULL << (square)))
#define pop_bit(bb, square) (get_bit((bb), (square)) ? (bb) ^= (1ULL << (square)) : 0)

/**
 * @brief Print le bitboard
 *
 * @param bb bit board à afficher 
 */
void print_bitboard(BB bb);

/**
 * @brief Print les indices des cases du bb
 *
 * @param bb bit board à afficher 
 */
void print_cases_bitboard(BB bb);

/**
 * @brief Donne combien de cases sont actives
 * Ex: si bb = 0...0101010 il y a 3 pièces
 *
 * @param bb bit board à traiter 
 */
int nb_bits(BB bb);

/**
 * @brief Donne l’index du bit à 1 le plus à droite
(Least Significant 1 Bit)
 *
 * @param bb bit board à traiter 
 */
int ls1b_index(BB bb);


#endif