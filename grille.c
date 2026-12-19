#include <SDL2/SDL.h>
#include "plateau.h"
#include "logique.h"
#include "click.h" 
#include "amani.h"
#include <stdio.h>

typedef enum {
    ATTENTE_LANCER,
    ATTENTE_CLIC_PION,
    TOUR_IA,
    FIN_PARTIE
} EtatJeu;

#define WINDOW_WIDTH  688
#define WINDOW_HEIGHT 688
#define WINDOW_TITLE  "Jeu des Petits Chevaux"

// Déclaration externe des coordonnées (définies une seule fois dans plateau.c)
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

void dessiner_pions_plateau(SDL_Renderer *renderer, Joueur joueurs[]) {
    for (int j = 0; j < 4; j++) {
        int c = (int)joueurs[j].couleur;
        if (c < 0 || c > 3) continue;

        for (int p = 0; p < 4; p++) {
            Pion *pion = &joueurs[j].pions[p];
            if (pion->est_dans_ecuries == 1 || pion->est_Fini == 1) continue;

            int col, lig;
            if (pion->cases_parcourues > 52) {
                int marche = pion->cases_parcourues - 53;
                if (marche < 0) marche = 0;
                if (marche > 5) marche = 5;
                col = escalier_col[c][marche];
                lig = escalier_lig[c][marche];
            } else {
                int pos = pion->position;
                if (pos < 0 || pos >= 52) continue;
                col = cases_col[pos];
                lig = cases_lig[pos];
            }

            int offx[4] = {-5,  5, -5,  5};
            int offy[4] = {-5, -5,  5,  5};
            int cx = OX + col * CASE + CASE / 2 + offx[p];
            int cy = OY + lig * CASE + CASE / 2 + offy[p];

            pion_3d(renderer, cx, cy, tab_couleurs[c]);
        }
    }
}

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
    int nb_j = -1;
    printf("--- BIENVENUE DANS LES PETITS CHEVAUX ---\n");
    printf("Combien y a t'il de joueurs humains ? (0 a 4) : ");
    
    while (nb_j < 0 || nb_j > 4) {
        if (scanf("%d", &nb_j) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            nb_j = -1;
        }
    }
    int c_clavier;
    while ((c_clavier = getchar()) != '\n' && c_clavier != EOF);

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("Erreur SDL_Init : %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        WINDOW_TITLE,
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH, WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN
    );
    if (!window) { SDL_Quit(); return 1; }

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) { SDL_DestroyWindow(window); SDL_Quit(); return 1; }

    Joueur joueurs[4];
    Case   plateau[NB_CASES_CIRCUIT];
    de_init();
    initialiser_jeu(joueurs, plateau, nb_j);

    int running     = 1;
    int tour_joueur = 0;
    EtatJeu etat_actuel = ATTENTE_LANCER; 
    int de_actuel   = 0; 
    
    int pions_jouables[4] = {0};
    int nb_jouables = 0;
    
    SDL_Event event;

    while (running) {
        
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = 0;
            if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) running = 0;

            if (etat_actuel == ATTENTE_LANCER && joueurs[tour_joueur].EstIA == 0) {
                if (event.type == SDL_KEYDOWN && (event.key.keysym.sym == SDLK_SPACE || event.key.keysym.sym == SDLK_RETURN)) {
                    
                    de_actuel = lancer_de();
                    printf("\n=== JOUEUR %d (Humain) | De : %d ===\n", tour_joueur, de_actuel);

                    nb_jouables = get_pions_jouables(&joueurs[tour_joueur], de_actuel, pions_jouables, plateau, joueurs);

                    if (nb_jouables > 0) {
                        etat_actuel = ATTENTE_CLIC_PION; 
                        printf("-> A toi de jouer ! Clique sur un pion.\n");
                    } else {
                        printf("-> Aucun mouvement possible ! Tour passe.\n");
                        
                        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
                        SDL_RenderClear(renderer);
                        dessiner_plateau(renderer);
                        dessiner_joueur_actif(renderer, tour_joueur); 
                        dessiner_pions_ecurie(renderer, joueurs);
                        dessiner_pions_plateau(renderer, joueurs);
                        dessiner_de(renderer, de_actuel);
                        SDL_RenderPresent(renderer);
                        
                        SDL_Delay(1200);
                        
                        if (de_actuel == 6) {
                             printf(">>> Mais c'est un 6, tu gardes la main !\n");
                        } else {
                             tour_joueur = (tour_joueur + 1) % 4;
                        }
                        etat_actuel = ATTENTE_LANCER; 
                    }
                }
            }

            if (etat_actuel == ATTENTE_CLIC_PION && event.type == SDL_MOUSEBUTTONDOWN) {
                if (event.button.button == SDL_BUTTON_LEFT) {
                    
                    int clic_reussi = gerer_clic_joueur(event.button.x, event.button.y, tour_joueur, joueurs, plateau, de_actuel);
                    
                    if (clic_reussi == 1) {
                        nb_jouables = 0;
                        
                        if (a_gagne(&joueurs[tour_joueur])) {
                            printf("*** TU AS GAGNE LA PARTIE ! ***\n");
                            etat_actuel = FIN_PARTIE;
                        } else {
                            if (de_actuel == 6) {
                                printf(">>> Tu as fait un 6, rejoue !\n");
                            } else {
                                tour_joueur = (tour_joueur + 1) % 4;
                            }
                            etat_actuel = ATTENTE_LANCER; 
                        }
                    }
                }
            }
        } 

        if (etat_actuel == ATTENTE_LANCER && joueurs[tour_joueur].EstIA == 1) {
            SDL_Delay(800); 
            de_actuel = lancer_de();
            printf("\n=== JOUEUR %d (IA) | De : %d ===\n", tour_joueur, de_actuel);
            etat_actuel = TOUR_IA; 
        }

        if (etat_actuel == TOUR_IA) {
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_RenderClear(renderer);
            dessiner_plateau(renderer);
            dessiner_joueur_actif(renderer, tour_joueur); 
            dessiner_pions_ecurie(renderer, joueurs);
            dessiner_pions_plateau(renderer, joueurs);
            dessiner_de(renderer, de_actuel);
            SDL_RenderPresent(renderer);
            
            SDL_Delay(1200); 
            
            tour_ia(&joueurs[tour_joueur], &de_actuel, plateau, 4, joueurs);
            
            if (a_gagne(&joueurs[tour_joueur])) {
                printf("*** L'IA %d A GAGNE ! ***\n", tour_joueur);
                etat_actuel = FIN_PARTIE;
            } else {
                if (de_actuel == 6) {
                    printf(">>> 6 ! L'IA %d rejoue !\n", tour_joueur);
                } else {
                    tour_joueur = (tour_joueur + 1) % 4;
                }
                etat_actuel = ATTENTE_LANCER;
            }
            SDL_Delay(800); 
        }

        if (joueurs[tour_joueur].EstIA == 1) {
            SDL_SetWindowTitle(window, "Jeu des Petits Chevaux - L'ordinateur reflechit...");
        } else if (etat_actuel == ATTENTE_LANCER) {
            SDL_SetWindowTitle(window, "Jeu des Petits Chevaux - Appuie sur ESPACE ou ENTREE pour lancer le de !");
        } else if (etat_actuel == ATTENTE_CLIC_PION) {
            SDL_SetWindowTitle(window, "Jeu des Petits Chevaux - Clique sur un pion en surbrillance !");
        } else if (etat_actuel == FIN_PARTIE) {
            SDL_SetWindowTitle(window, "Jeu des Petits Chevaux - PARTIE TERMINEE !");
        }

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderClear(renderer);

        dessiner_plateau(renderer);
        dessiner_joueur_actif(renderer, tour_joueur); 
        dessiner_pions_ecurie(renderer, joueurs);
        dessiner_pions_plateau(renderer, joueurs);
        
        if (de_actuel > 0) {
            dessiner_de(renderer, de_actuel);    
        }
        
        if (etat_actuel == ATTENTE_CLIC_PION && nb_jouables > 0) {
            dessiner_pions_jouables(renderer, joueurs, tour_joueur, pions_jouables, nb_jouables);
        }          

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}