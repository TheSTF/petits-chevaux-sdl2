#include "amani.h"
#include "plateau.h"
#include "logique.h"
#include <SDL2/SDL.h>


extern const int cases_col[52];
extern const int cases_lig[52];
extern const int escalier_col[4][6];
extern const int escalier_lig[4][6];

static SDL_Color tab_couleurs[4] = {
    {235,  30,  40, 255},
    { 40,  70, 200, 255},
    { 20, 170,  40, 255},
    {245, 215,   0, 255}
};

static void cercle_ui(SDL_Renderer *r, int cx, int cy, int rayon, SDL_Color c) {
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
    for (int dy = -rayon; dy <= rayon; dy++) {
        for (int dx = -rayon; dx <= rayon; dx++) {
            if (dx * dx + dy * dy <= rayon * rayon) {
                SDL_RenderDrawPoint(r, cx + dx, cy + dy);
            }
        }
    }
}

static void anneau(SDL_Renderer *r, int cx, int cy, int rayon, int ep, SDL_Color c) {
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
    int ri = rayon - ep;
    for (int dy = -rayon; dy <= rayon; dy++) {
        for (int dx = -rayon; dx <= rayon; dx++) {
            int d2 = dx * dx + dy * dy;
            if (d2 <= rayon * rayon && d2 >= ri * ri) {
                SDL_RenderDrawPoint(r, cx + dx, cy + dy);
            }
        }
    }
}

void dessiner_de(SDL_Renderer *r, int valeur) {
    int cx = OX + 7 * CASE + CASE / 2;
    int cy = OY + 7 * CASE + CASE / 2;
    int t  = CASE - 6;
    SDL_Rect rect = {cx - t / 2, cy - t / 2, t, t};
    
    SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
    SDL_RenderFillRect(r, &rect);
    SDL_SetRenderDrawColor(r, 30, 30, 30, 255);
    SDL_RenderDrawRect(r, &rect);
    
    if (valeur <= 0) return;

    SDL_Color noir = {20, 20, 20, 255};
    int d = t / 4, rp = 3;
    int pts[6][6][2] = {
        {{0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}},
        {{-d, -d}, {d, d}, {0, 0}, {0, 0}, {0, 0}, {0, 0}},
        {{-d, -d}, {0, 0}, {d, d}, {0, 0}, {0, 0}, {0, 0}},
        {{-d, -d}, {d, -d}, {-d, d}, {d, d}, {0, 0}, {0, 0}},
        {{-d, -d}, {d, -d}, {0, 0}, {-d, d}, {d, d}, {0, 0}},
        {{-d, -d}, {d, -d}, {-d, 0}, {d, 0}, {-d, d}, {d, d}}
    };
    int nb[6] = {1, 2, 3, 4, 5, 6};
    
    for (int i = 0; i < nb[valeur - 1]; i++) {
        cercle_ui(r, cx + pts[valeur - 1][i][0], cy + pts[valeur - 1][i][1], rp, noir);
    }
}

void dessiner_joueur_actif(SDL_Renderer *r, int tour) {
    int cc[4] = {0, 9, 0, 9};
    int cl[4] = {9, 9, 0, 0};
    int c  = tour % 4;
    int cx = OX + (cc[c] + 3) * CASE;
    int cy = OY + (cl[c] + 3) * CASE;
    SDL_Color blanc = {255, 255, 255, 255};
    
    anneau(r, cx, cy, CASE * 2 + 8, 4, blanc);
    anneau(r, cx, cy, CASE * 2 + 3, 3, tab_couleurs[c]);
}

void dessiner_pions_jouables(SDL_Renderer *r, Joueur joueurs[], int id_j, int jouables[], int nb) {
    SDL_Color blanc = {255, 255, 255, 255};
    SDL_Color jaune = {255, 255, 100, 255};
    int c = (int)joueurs[id_j].couleur;
    int cc[4] = {0, 9, 0, 9};
    int cl[4] = {9, 9, 0, 0};
    int ecart = (int)(CASE * 1.1);
    int bx = OX + (cc[c] + 3) * CASE;
    int by = OY + (cl[c] + 3) * CASE;
    int ecu[4][2] = {
        {bx - ecart, by - ecart}, {bx + ecart, by - ecart},
        {bx - ecart, by + ecart}, {bx + ecart, by + ecart}
    };

    for (int i = 0; i < nb; i++) {
        int p = jouables[i];
        int px, py;

        if (joueurs[id_j].pions[p].est_dans_ecuries) {
            px = ecu[p][0];
            py = ecu[p][1];
        } else {
            Pion *pp = &joueurs[id_j].pions[p];
            int col, lig;
            
            if (pp->cases_parcourues > 52) {
                int m = pp->cases_parcourues - 53;
                if (m < 0) m = 0; 
                if (m > 5) m = 5;
                col = escalier_col[c][m];
                lig = escalier_lig[c][m];
            } else {
                col = cases_col[pp->position];
                lig = cases_lig[pp->position];
            }
            
            int offx[4] = {-5, 5, -5, 5};
            int offy[4] = {-5, -5, 5, 5};
            px = OX + col * CASE + CASE / 2 + offx[p];
            py = OY + lig * CASE + CASE / 2 + offy[p];
        }
        
        anneau(r, px, py, CASE / 2 - 2, 3, blanc);
        anneau(r, px, py, CASE / 2 - 6, 2, jaune);
    }
}