#include "../include/bitboards.h"
#include "../include/echiquier.h"

/*******************************************************************************\
 ===============================================================================
 
            Fonctions utilitaires de manipulation de bitboard
 
 ===============================================================================
\*******************************************************************************/

void print_cases_bitboard(BB bb)
{
    for (int i = 0; i < 8; i++)
    {
        printf("%d  ", 8 - i);

        for (int j = 0; j < 8; j++)
        {
            int case_courante = i * 8 + j;

            if (get_bit(bb, case_courante))
                printf(" %d ",case_courante);
            else
                printf(" %d ",case_courante);
        }

        printf("\n");
    }

    printf("\n   a b c d e f g h\n");
}

void print_bitboard(BB bb)
{
    for (int i = 0; i < 8; i++)
    {
        printf("%d  ", 8 - i);

        for (int j = 0; j < 8; j++)
        {
            int case_courante = i * 8 + j;

            if (get_bit(bb, case_courante))
                printf("1 ");
            else
                printf("0 ");
        }

        printf("\n");
    }

    printf("\n   a b c d e f g h\n");
}

int nb_bits(BB bb) {
    // à implémenter
    return 0;
}

int ls1b_index(BB bb) {
    // à implémenter
    return 0;
}

// int main()
// {
//     BB bb = 0ULL;
//     set_bit(bb, e5);
//     print_bitboard(bb);
//     return 0;
// }