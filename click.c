#include "click.h"
#include "plateau.h"
#include "logique.h"
#include <stdio.h>


extern const int cases_col[52];
extern const int cases_lig[52];
extern const int escalier_col[4][6];
extern const int escalier_lig[4][6];


static const int offx[4] = {-5,  5, -5,  5};
static const int offy[4] = {-5, -5,  5,  5};

// Taille de la zone de clic
#define HITBOX (CASE - 10)

static int pixel_pion(Joueur *j, int p, int *cx_out, int *cy_out, int de) {
    Pion *pion = &j->pions[p];
    int c = (int)j->couleur;

    if (pion->est_Fini == 1) return 0;

    if (pion->est_dans_ecuries == 1) {
        if (de != 6) return 0; 
        
        int cc[4] = {0, 9, 0, 9};
        int cl[4] = {9, 9, 0, 0};
        int centre_x = OX + (cc[c] + 3) * CASE;
        int centre_y = OY + (cl[c] + 3) * CASE;
        int ecart = (int)(CASE * 1.1);

        int pos[4][2] = {
            {centre_x - ecart, centre_y - ecart},
            {centre_x + ecart, centre_y - ecart},
            {centre_x - ecart, centre_y + ecart},
            {centre_x + ecart, centre_y + ecart}
        };

        *cx_out = pos[p][0];
        *cy_out = pos[p][1];
        return 1; 
    }
    
    int col, lig;
    if (pion->cases_parcourues > 52) {
        int marche = pion->cases_parcourues - 53; 
        if (marche < 0) marche = 0;
        if (marche > 5) marche = 5;
        col = escalier_col[c][marche];
        lig = escalier_lig[c][marche];
    } else {
        if (pion->position < 0 || pion->position >= 52) return 0;
        col = cases_col[pion->position];
        lig = cases_lig[pion->position];
    }

    *cx_out = OX + col * CASE + CASE / 2 + offx[p];
    *cy_out = OY + lig * CASE + CASE / 2 + offy[p];
    return 1;
}

int trouver_pion_clique(int mouse_x, int mouse_y, Joueur *j, int de) {
    int demi = HITBOX / 2;
    
    for (int p = 0; p < 4; p++) {
        int cx, cy;
        
        if (pixel_pion(j, p, &cx, &cy, de)) {
            if (mouse_x >= cx - demi && mouse_x <= cx + demi &&
                mouse_y >= cy - demi && mouse_y <= cy + demi) {
                return p;
            }
        }
    }
    return -1; 
}

static int pion_peut_bouger(Joueur *j, int p, int de, Joueur joueurs[], Case plateau[]) {
    Pion *pion = &j->pions[p];
    
    if (pion->est_Fini == 1) return 0;

    if (pion->est_dans_ecuries == 1) {
        int case_depart = (j->couleur == ROUGE) ? 50 : (j->couleur == VERT) ? 11 : (j->couleur == JAUNE) ? 24 : 37;
        return (de == 6 && est_bloque_par_allie(j, case_depart, 0) == 0) ? 1 : 0;
    }

    int cases_futures = pion->cases_parcourues + de;

    if (cases_futures <= 52) {
        int pos_theorique = (pion->position + de) % 52;
        return (est_mouvement_bloque(pos_theorique, j->couleur, joueurs, plateau) == 0 &&
                est_bloque_par_allie(j, pos_theorique, 0) == 0) ? 1 : 0;
    } else if (cases_futures <= 58) {
        return (est_bloque_par_allie(j, cases_futures - 52, 1) == 0) ? 1 : 0;
    }
    return 0;
}

int gerer_clic_joueur(int mouse_x, int mouse_y, int tour_joueur, Joueur joueurs[], Case plateau[], int de) {
    Joueur *j = &joueurs[tour_joueur];

    int id_pion = trouver_pion_clique(mouse_x, mouse_y, j, de);
    if (id_pion == -1) return 0; 

    if (!pion_peut_bouger(j, id_pion, de, joueurs, plateau)) {
        printf("[CLIC] Action impossible pour le pion %d avec un de de %d.\n", id_pion, de);
        return 0;
    }

    Pion *pion = &j->pions[id_pion];

    if (pion->est_dans_ecuries == 1) {
        tenter_sortie_ecurie(pion, de);
        printf("[CLIC] Le pion %d sort de l'ecurie !\n", id_pion);
    } else {
        avancer_pion(pion, de);
        printf("[CLIC] Le pion %d avance.\n", id_pion);
    }

    gerer_collision(pion, joueurs, plateau);
    
    return 1; 
}