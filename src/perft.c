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


// get time in milliseconds
int get_time_ms() {
    #ifdef WIN64
        return GetTickCount();
    #else
        struct timeval time_value;
        gettimeofday(&time_value, NULL);
        return time_value.tv_sec * 1000 + time_value.tv_usec / 1000;
    #endif
}

long nb_feuilles = 0;

void perft(int profondeur) {
    if (profondeur == 0) {
        nb_feuilles++;
        return;
    }
    coups coups_possibles;
    generer_coups(&coups_possibles);
    for (int i = 0; i < coups_possibles.nb_coups; i++) {
        int coup = coups_possibles.tab_coups[i];
        copie_echiquier();
        if (!executer_coup(coup)){
            continue;}
        perft(profondeur - 1);
        restauration_echiquier();
    }

}

void test_perft(int profondeur) {
// à faire
}

void exec_perft(int profondeur) {
    printf("Test de performance\n:");
    long start_time = get_time_ms();
    nb_feuilles = 0;
    perft(profondeur);
    long end_time = get_time_ms();
    printf("Profondeur : %d, Nombre de feuilles : %ld, Temps écoulé : %ld ms\n",
         profondeur, nb_feuilles, end_time - start_time);
}

void test_perft_txt(int profondeur) {
    static FILE *f = NULL;
    static int profondeur_initiale = -1;

    if (f == NULL) {
        f = fopen("positions_2.txt", "w");
        if (!f) {
            perror("Erreur lors de l'ouverture du fichier");
            return;
        }
        profondeur_initiale = profondeur;
    }
    if (profondeur == 0) {
        char fen[100];
        inverse_parse_fen(fen);
        fprintf(f, "%s\n", fen);
        return;
    }

    coups coups_possibles;
    generer_coups(&coups_possibles);
    for (int i = 0; i < coups_possibles.nb_coups; i++) {
        int coup = coups_possibles.tab_coups[i];
        copie_echiquier();
        if (!executer_coup(coup)) {
            restauration_echiquier();
            continue;}
        test_perft_txt(profondeur - 1);
        restauration_echiquier();}
    if (profondeur == profondeur_initiale) {
        fclose(f);
        f = NULL;
        profondeur_initiale = -1;
    }
}