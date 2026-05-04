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
                printf(" %2d ",case_courante);
            else
                printf(" %2d ",case_courante);
        }

        printf("\n");
    }

    printf("\n     a   b   c   d   e   f   g   h  \n");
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
                printf(" 1 ");
            else
                printf(" 0 ");
        }

        printf("\n");
    }

    printf("\n    a  b  c  d  e  f  g  h \n");
    printf("\n");
}

int nb_bits(BB bb) {
    int count = 0;
    while (bb) {
        // bb & (bb - 1) enlève le bit le plus à droite
        bb &= (bb - 1);
        count++;
    }
    return count;
}

int ls1b_index(BB bb) {
    if (bb == 0) {
        return -1;
    }
    
    // Methode simple : utiliser nb_bits pour compter les bits avant le LS1B
    // bb & -bb isole le bit le plus à droite
    return nb_bits((bb & -bb) - 1);
}

// int main()
// {
//     BB bb = 0ULL;
//     set_bit(bb, e5);
//     print_bitboard(bb);
//     return 0;
//}
