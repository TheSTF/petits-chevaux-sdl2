#include "plateau.h"
#include <SDL2/SDL.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// =======================================================================
// LE GPS GLOBAL POUR TOUT LE PROGRAMME
// =======================================================================

const int cases_col[52] = {
    6,  6,  6,  6,  6,  5,  4,  3,  2,  1,  0,  0,  0,
    1,  2,  3,  4,  5,  6,  6,  6,  6,  6,  6,  7,  8,
    8,  8,  8,  8,  8,  9, 10, 11, 12, 13, 14, 14, 14,
   13, 12, 11, 10,  9,  8,  8,  8,  8,  8,  8,  7,  6
};

const int cases_lig[52] = {
   13, 12, 11, 10,  9,  8,  8,  8,  8,  8,  8,  7,  6,
    6,  6,  6,  6,  6,  5,  4,  3,  2,  1,  0,  0,  0,
    1,  2,  3,  4,  5,  6,  6,  6,  6,  6,  6,  7,  8,
    8,  8,  8,  8,  8,  9, 10, 11, 12, 13, 14, 14, 14
};

const int escalier_col[4][6] = {
    { 7,  7,  7,  7,  7,  7},
    {13, 12, 11, 10,  9,  8},
    { 1,  2,  3,  4,  5,  6},
    { 7,  7,  7,  7,  7,  7}
};

const int escalier_lig[4][6] = {
    {13, 12, 11, 10,  9,  8},
    { 7,  7,  7,  7,  7,  7},
    { 7,  7,  7,  7,  7,  7},
    { 1,  2,  3,  4,  5,  6}
};

// =======================================================================

static SDL_Color SDL_ROUGE = {235,  30,  40, 255};
static SDL_Color SDL_VERT  = { 20, 170,  40, 255};
static SDL_Color SDL_BLEU  = { 40,  70, 200, 255};
static SDL_Color SDL_JAUNE = {245, 215,   0, 255};
static SDL_Color BLANC     = {255, 255, 255, 255};
static SDL_Color NOIR      = { 20,  20,  20, 255};
static SDL_Color GRIS      = {120, 120, 120, 255};

static void set_color(SDL_Renderer *r, SDL_Color c) {
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
}

static void case_rect(SDL_Renderer *r, int col, int lig, SDL_Color c) {
    SDL_Rect rect;
    rect.x = OX + col * CASE;
    rect.y = OY + lig * CASE;
    rect.w = CASE;
    rect.h = CASE;
    set_color(r, c);
    SDL_RenderFillRect(r, &rect);
    set_color(r, NOIR);
    SDL_RenderDrawRect(r, &rect);
}

static void triangle_fill(SDL_Renderer *r, int x1, int y1, int x2, int y2, int x3, int y3, SDL_Color c) {
    set_color(r, c);
    int minY = y1, maxY = y1;
    if (y2 < minY) minY = y2;
    if (y3 < minY) minY = y3;
    if (y2 > maxY) maxY = y2;
    if (y3 > maxY) maxY = y3;

    for (int y = minY; y <= maxY; y++) {
        int inter[3], n = 0;
        int xs[3] = {x1, x2, x3};
        int ys[3] = {y1, y2, y3};
        for (int i = 0; i < 3; i++) {
            int j = (i + 1) % 3;
            int xa = xs[i], ya = ys[i];
            int xb = xs[j], yb = ys[j];
            if ((ya <= y && y < yb) || (yb <= y && y < ya))
                inter[n++] = xa + (y - ya) * (xb - xa) / (yb - ya);
        }
        if (n == 2) {
            int xmin = inter[0] < inter[1] ? inter[0] : inter[1];
            int xmax = inter[0] > inter[1] ? inter[0] : inter[1];
            SDL_RenderDrawLine(r, xmin, y, xmax, y);
        }
    }
}

void pion_3d(SDL_Renderer *r, int cx, int cy, SDL_Color c) {
    int rayon = CASE / 2 - 5; 
    SDL_Color gris_ombre = {60, 60, 60, 255}; 
    
    for (int dy = -rayon; dy <= rayon; dy++) {
        for (int dx = -rayon; dx <= rayon; dx++) {
            if (dx*dx + dy*dy <= rayon * rayon) {
                set_color(r, gris_ombre);
                SDL_RenderDrawPoint(r, cx + dx + 2, cy + dy + 2); 
            }
        }
    }

    SDL_Color bordure = { (c.r/2), (c.g/2), (c.b/2), 255 };
    for (int dy = -rayon; dy <= rayon; dy++) {
        for (int dx = -rayon; dx <= rayon; dx++) {
            if (dx*dx + dy*dy <= rayon * rayon) {
                set_color(r, bordure);
                SDL_RenderDrawPoint(r, cx + dx, cy + dy);
            }
        }
    }

    int rayon_interieur = rayon - 2;
    for (int dy = -rayon_interieur; dy <= rayon_interieur; dy++) {
        for (int dx = -rayon_interieur; dx <= rayon_interieur; dx++) {
            if (dx*dx + dy*dy <= rayon_interieur * rayon_interieur) {
                set_color(r, c);
                SDL_RenderDrawPoint(r, cx + dx, cy + dy);
            }
        }
    }

    int rayon_reflet = rayon / 3;
    int decalage_reflet = rayon / 2;
    for (int dy = -rayon_reflet; dy <= rayon_reflet; dy++) {
        for (int dx = -rayon_reflet; dx <= rayon_reflet; dx++) {
            if (dx*dx + dy*dy <= rayon_reflet * rayon_reflet) {
                set_color(r, BLANC);
                SDL_RenderDrawPoint(r, cx + dx - decalage_reflet + 1, cy + dy - decalage_reflet + 1);
            }
        }
    }
}

static void fleche(SDL_Renderer *r, int col, int lig, int dir, SDL_Color c) {
    int x = OX + col * CASE, y = OY + lig * CASE;
    int cx = x + CASE/2, cy = y + CASE/2, m = 8;
    if      (dir == 0) triangle_fill(r, cx, y+m,      x+m, y+CASE-m, x+CASE-m, y+CASE-m, c);
    else if (dir == 1) triangle_fill(r, cx, y+CASE-m, x+m, y+m,      x+CASE-m, y+m,      c);
    else if (dir == 2) triangle_fill(r, x+m, cy,      x+CASE-m, y+m, x+CASE-m, y+CASE-m, c);
    else               triangle_fill(r, x+CASE-m, cy, x+m, y+m,      x+m,      y+CASE-m, c);
}

static void etoile(SDL_Renderer *r, int col, int lig) {
    int cx = OX + col*CASE + CASE/2;
    int cy = OY + lig*CASE + CASE/2;
    int r1 = CASE/2 - 5, r2 = CASE/4 - 1;
    SDL_Point p[10];
    for (int i = 0; i < 10; i++) {
        double a = -M_PI/2.0 + i * M_PI/5.0;
        int rr = (i%2==0) ? r1 : r2;
        p[i].x = cx + (int)(rr * cos(a));
        p[i].y = cy + (int)(rr * sin(a));
    }
    set_color(r, GRIS);
    for (int i = 0; i < 10; i++) {
        int j = (i+1)%10;
        SDL_RenderDrawLine(r, p[i].x, p[i].y, p[j].x, p[j].y);
    }
}

static void ecurie(SDL_Renderer *r, int col, int lig, SDL_Color fond) {
    SDL_Rect rf;
    rf.x = OX + col*CASE; rf.y = OY + lig*CASE;
    rf.w = 6*CASE;        rf.h = 6*CASE;
    set_color(r, fond); SDL_RenderFillRect(r, &rf);
    set_color(r, NOIR); SDL_RenderDrawRect(r, &rf);

    SDL_Rect rb;
    rb.x = OX + (col+1)*CASE; rb.y = OY + (lig+1)*CASE;
    rb.w = 4*CASE;            rb.h = 4*CASE;
    set_color(r, BLANC); SDL_RenderFillRect(r, &rb);
    set_color(r, NOIR);  SDL_RenderDrawRect(r, &rb);
}

void dessiner_plateau(SDL_Renderer *renderer) {
    set_color(renderer, BLANC);
    SDL_RenderClear(renderer);

    ecurie(renderer, 0, 0, SDL_VERT);
    ecurie(renderer, 9, 0, SDL_JAUNE);
    ecurie(renderer, 0, 9, SDL_ROUGE);
    ecurie(renderer, 9, 9, SDL_BLEU);

    for (int l = 0; l < 6; l++)
        for (int c = 6; c < 9; c++)
            case_rect(renderer, c, l, BLANC);
    for (int l = 9; l < 15; l++)
        for (int c = 6; c < 9; c++)
            case_rect(renderer, c, l, BLANC);
    for (int l = 6; l < 9; l++)
        for (int c = 0; c < 6; c++)
            case_rect(renderer, c, l, BLANC);
    for (int l = 6; l < 9; l++)
        for (int c = 9; c < 15; c++)
            case_rect(renderer, c, l, BLANC);

    for (int l = 1; l <= 5; l++)  case_rect(renderer, 7, l, SDL_JAUNE);
    for (int c = 1; c <= 5; c++)  case_rect(renderer, c, 7, SDL_VERT);
    for (int c = 9; c <= 13; c++) case_rect(renderer, c, 7, SDL_BLEU);
    for (int l = 9; l <= 13; l++) case_rect(renderer, 7, l, SDL_ROUGE);

    case_rect(renderer, 8,  1, SDL_JAUNE);
    case_rect(renderer, 1,  6, SDL_VERT);
    case_rect(renderer, 13, 8, SDL_BLEU);
    case_rect(renderer, 6, 13, SDL_ROUGE);

    etoile(renderer, 6, 2);
    etoile(renderer, 12, 6);
    etoile(renderer, 2, 8);
    etoile(renderer, 8, 12);

    fleche(renderer, 7,  0, 1, SDL_JAUNE);
    fleche(renderer, 0,  7, 3, SDL_VERT);
    fleche(renderer, 14, 7, 2, SDL_BLEU);
    fleche(renderer, 7, 14, 0, SDL_ROUGE);

    int xg = OX + 6*CASE, xd = OX + 9*CASE;
    int yh = OY + 6*CASE, yb = OY + 9*CASE;
    int cx = OX + 7*CASE + CASE/2;
    int cy = OY + 7*CASE + CASE/2;
    triangle_fill(renderer, xg, yh, xg, yb, cx, cy, SDL_VERT);
    triangle_fill(renderer, xg, yh, xd, yh, cx, cy, SDL_JAUNE);
    triangle_fill(renderer, xd, yh, xd, yb, cx, cy, SDL_BLEU);
    triangle_fill(renderer, xg, yb, xd, yb, cx, cy, SDL_ROUGE);

    for (int l = 6; l < 9; l++) {
        for (int c = 6; c < 9; c++) {
            SDL_Rect rect;
            rect.x = OX + c*CASE; rect.y = OY + l*CASE;
            rect.w = CASE;        rect.h = CASE;
            set_color(renderer, NOIR);
            SDL_RenderDrawRect(renderer, &rect);
        }
    }
}

void dessiner_pions_ecurie(SDL_Renderer *renderer, Joueur joueurs[]) {
    SDL_Color tab_couleurs[4] = {
        {235,  30,  40, 255}, 
        { 40,  70, 200, 255}, 
        { 20, 170,  40, 255}, 
        {245, 215,   0, 255}  
    };

    int coins[4][2] = {
        {0, 9}, 
        {9, 9}, 
        {0, 0}, 
        {9, 0}  
    };

    for (int j = 0; j < 4; j++) {
        int c = (int)joueurs[j].couleur;
        if (c < 0 || c > 3) continue;

        int col = coins[c][0];
        int lig = coins[c][1];

        int centre_x = OX + col * CASE + 3 * CASE;
        int centre_y = OY + lig * CASE + 3 * CASE;
        int ecart    = (int)(CASE * 1.1);

        int pos[4][2] = {
            {centre_x - ecart, centre_y - ecart},
            {centre_x + ecart, centre_y - ecart},
            {centre_x - ecart, centre_y + ecart},
            {centre_x + ecart, centre_y + ecart}
        };

        for (int p = 0; p < 4; p++) {
            if (joueurs[j].pions[p].est_dans_ecuries == 1) {
                pion_3d(renderer, pos[p][0], pos[p][1], tab_couleurs[c]);
            }
        }
    }
}