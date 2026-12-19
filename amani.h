#ifndef AMANI_H
#define AMANI_H

#include <SDL2/SDL.h>
#include "logique.h"
#include "plateau.h"

void dessiner_de(SDL_Renderer *r, int valeur);
void dessiner_joueur_actif(SDL_Renderer *r, int tour);
void dessiner_pions_jouables(SDL_Renderer *r, Joueur joueurs[], int id_j, int jouables[], int nb);

#endif