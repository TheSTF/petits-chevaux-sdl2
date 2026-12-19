#ifndef CLICK_H
#define CLICK_H

#include "logique.h"

int trouver_pion_clique(int mouse_x, int mouse_y, Joueur *j, int de);
int gerer_clic_joueur(int mouse_x, int mouse_y, int tour_joueur, Joueur joueurs[], Case plateau[], int de);

#endif