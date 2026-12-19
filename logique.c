#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "logique.h"

#define NB_CASES_CIRCUIT 52

void de_init(void) {
    srand(time(NULL));
}

int lancer_de(void) {
    return rand() % 6 + 1;
}

int est_case_immunisee(Case cases[], int id_case) {
    if (id_case < 0 || id_case >= NB_CASES_CIRCUIT) return 0;
    return cases[id_case].est_immunisee;
}

int tenter_sortie_ecurie(Pion *p, int resultat_de) {
    if (p->est_dans_ecuries == 1 && resultat_de == 6) {
        p->est_dans_ecuries = 0; 
        p->cases_parcourues = 0;
        switch (p->couleur) {
            case ROUGE: p->position = 50; break;
            case VERT:  p->position = 11; break;
            case JAUNE: p->position = 24; break;
            case BLEU:  p->position = 37; break;
            default:    break;
        }
        return 1;
    }
    return 0;
}

void avancer_pion(Pion *p, int resultat_de) {
    if (p->est_dans_ecuries == 0 && p->est_Fini == 0) {
        int cases_futures = p->cases_parcourues + resultat_de;

        if (cases_futures <= 52) {
            p->cases_parcourues = cases_futures;
            p->position = (p->position + resultat_de) % 52;
        } 
        else if (cases_futures > 52 && cases_futures <= 58) {
            p->cases_parcourues = cases_futures;
            p->position = cases_futures - 52; 
            if (p->cases_parcourues == 58) {
                p->est_Fini = 1;
            }
        }
    }
}

void tour_ia(Joueur *j, int *resulat_de, Case cases[], int nb_joueurs, Joueur joueurs[]) {
    int pions_jouables[4];
    int nb = get_pions_jouables(j, *resulat_de, pions_jouables, cases, joueurs);

    if (nb == 0) return;

    int meilleur = pions_jouables[0];
    int meilleur_score = -1;

    for (int i = 0; i < nb; i++) {
        int idx = pions_jouables[i];
        int score = evaluer_coup(j, idx, *resulat_de, cases, nb_joueurs, joueurs);

        if (score > meilleur_score) {
            meilleur_score = score;
            meilleur = idx;
        }
    }
    
    if (j->pions[meilleur].est_dans_ecuries == 1) {
        tenter_sortie_ecurie(&j->pions[meilleur], *resulat_de);
        printf("-> L'IA sort intelligemment le pion %d de son ecurie !\n", meilleur);
    } else {
        avancer_pion(&j->pions[meilleur], *resulat_de);
        if (j->pions[meilleur].cases_parcourues > 52) {
            printf("-> L'IA avance le pion %d sur la MARCHE %d de l'ESCALIER FINAL !\n", meilleur, j->pions[meilleur].position);
        } else {
            printf("-> L'IA avance le pion %d jusqu'a la CASE %d du plateau.\n", meilleur, j->pions[meilleur].position);
        }
    }
    
    gerer_collision(&j->pions[meilleur], joueurs, cases);
}

int get_pions_jouables(Joueur *j, int valeur_de, int pions_jouables[4], Case plateau[], Joueur joueurs[]) {
    int nb = 0;
    int case_depart = (j->couleur == ROUGE) ? 50 : (j->couleur == VERT) ? 11 : (j->couleur == JAUNE) ? 24 : 37;

    for (int p = 0; p < 4; p++) {
        Pion *pion = &j->pions[p];
        if (pion->est_Fini) continue;

        if (pion->est_dans_ecuries) {
            if (valeur_de == 6 && est_bloque_par_allie(j, case_depart, 0) == 0) pions_jouables[nb++] = p;
            continue;
        }

        int cases_futures = pion->cases_parcourues + valeur_de;
        
        if (cases_futures <= 52) {
            int position_theorique = (pion->position + valeur_de) % 52;
            if (est_mouvement_bloque(position_theorique, j->couleur, joueurs, plateau) == 0 &&
                est_bloque_par_allie(j, position_theorique, 0) == 0) {
                pions_jouables[nb++] = p;
            }
        } else if (cases_futures <= 58) {
            int position_theorique = cases_futures - 52;
            if (est_bloque_par_allie(j, position_theorique, 1) == 0) {
                pions_jouables[nb++] = p;
            }
        }
    }
    return nb;
}

int evaluer_coup(Joueur *j, int idx_pion, int valeur_de, Case cases[], int nb_joueurs, Joueur joueurs[]) {
    Pion *p = &j->pions[idx_pion];
    int score = 0;

    if (p->est_dans_ecuries && valeur_de == 6) return 100;

    int future_pos = (p->position + valeur_de) % NB_CASES_CIRCUIT;

    if (!cases[future_pos].est_immunisee && cases[future_pos].occupee_par != -1 && cases[future_pos].est_couleur != j->couleur) {
        score += 80;
    }

    if (cases[future_pos].est_immunisee) {
        score += 50;
    }

    score += p->cases_parcourues / 5;

    if (!cases[future_pos].est_immunisee) {
        for (int j2 = 0; j2 < nb_joueurs; j2++) {
            if (joueurs[j2].couleur == j->couleur) continue;
            for (int i = 0; i < 4; i++) {
                Pion *adv = &joueurs[j2].pions[i];
                if (adv->est_dans_ecuries || adv->est_Fini) continue;

                int dist = (future_pos - adv->position + NB_CASES_CIRCUIT) % NB_CASES_CIRCUIT;
                if (dist >= 1 && dist <= 6) {
                    score -= 20; 
                    break;
                }
            }
        }
    }
    return score;
}

void initialiser_jeu(Joueur joueurs[], Case plateau[], int nb_joueur) {
    for (int i = 0; i < 52; i++) {
        plateau[i].id_case = i;
        plateau[i].est_immunisee = 0; 
        plateau[i].occupee_par = -1; 
    }

    plateau[8].est_immunisee  = 1; 
    plateau[21].est_immunisee = 1; 
    plateau[34].est_immunisee = 1; 
    plateau[47].est_immunisee = 1; 

    for (int i = 0; i < 4; i++) {
        joueurs[i].couleur = (Couleur)i;
        joueurs[i].aRejoue = 0;
        joueurs[i].EstIA = (i < nb_joueur) ? 0 : 1;

        for (int p = 0; p < 4; p++) {
            joueurs[i].pions[p].id = p;
            joueurs[i].pions[p].position = 0;
            joueurs[i].pions[p].cases_parcourues = 0;
            joueurs[i].pions[p].est_dans_ecuries = 1; 
            joueurs[i].pions[p].est_Fini = 0;
            joueurs[i].pions[p].couleur = joueurs[i].couleur;
        }
    }
}

int est_bloque_par_allie(Joueur *j, int position_cible, int cible_en_escalier) {
    for (int p = 0; p < 4; p++) {
        if (j->pions[p].est_dans_ecuries == 0 && j->pions[p].est_Fini == 0) {
            int allie_en_escalier = (j->pions[p].cases_parcourues > 52) ? 1 : 0;
            if (j->pions[p].position == position_cible && allie_en_escalier == cible_en_escalier) {
                return 1; 
            }
        }
    }
    return 0; 
}

void gerer_collision(Pion *pion_actif, Joueur joueurs[], Case plateau[]) {
    if (pion_actif->cases_parcourues > 52) return; 

    int position_cible = pion_actif->position;

    if (est_case_immunisee(plateau, position_cible) == 1) return;

    for (int i = 0; i < 4; i++) {
        if (joueurs[i].couleur != pion_actif->couleur) {
            for (int p = 0; p < 4; p++) {
                Pion *pion_adverse = &joueurs[i].pions[p];

                if (pion_adverse->est_dans_ecuries == 0 && 
                    pion_adverse->cases_parcourues <= 52 && 
                    pion_adverse->position == position_cible) {
                    
                    pion_adverse->est_dans_ecuries = 1; 
                    pion_adverse->cases_parcourues = 0; 
                    pion_adverse->position = 0; 
                    
                    printf(">>> COLLISION ! Le pion a mange un adversaire ! <<<\n");
                    return; 
                }
            }
        }
    }
}

int est_mouvement_bloque(int position_cible, Couleur ma_couleur, Joueur joueurs[], Case plateau[]) {
    if (est_case_immunisee(plateau, position_cible) == 0) return 0; 

    for (int i = 0; i < 4; i++) {
        if (joueurs[i].couleur != ma_couleur) {
            for (int p = 0; p < 4; p++) {
                if (joueurs[i].pions[p].est_dans_ecuries == 0 && 
                    joueurs[i].pions[p].cases_parcourues <= 52 && 
                    joueurs[i].pions[p].position == position_cible) {
                    return 1; 
                }
            }
        }
    }
    return 0; 
}

int a_gagne(Joueur *j) {
    int pions_arrives = 0;
    for (int p = 0; p < 4; p++) {
        if (j->pions[p].est_Fini == 1) pions_arrives++;
    }
    return (pions_arrives == 4) ? 1 : 0;
}