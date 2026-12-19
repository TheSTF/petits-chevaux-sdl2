#ifndef PLATEAU_H
#define PLATEAU_H

#include "logique.h"
#include <SDL2/SDL.h>

#define TAILLE   650
#define CASE     43
#define OX       19
#define OY       19


extern const int cases_col[52];
extern const int cases_lig[52];
extern const int escalier_col[4][6];
extern const int escalier_lig[4][6];

void dessiner_plateau(SDL_Renderer *renderer);
void dessiner_pions_ecurie(SDL_Renderer *renderer, Joueur joueurs[]);
void pion_3d(SDL_Renderer *r, int cx, int cy, SDL_Color c);

#endif