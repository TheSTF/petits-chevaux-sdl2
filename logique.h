#ifndef LOGIQUE_H
#define LOGIQUE_H

#define NB_CASES_CIRCUIT 52

typedef enum {
    ROUGE,
    BLEU,
    VERT,
    JAUNE,
    AUCUNE
} Couleur;

typedef struct {
    int id;
    int position;
    int est_dans_ecuries;
    int est_Fini;
    int cases_parcourues;
    Couleur couleur;
} Pion;

typedef struct {
    Couleur couleur;
    Pion pions[4];
    int aRejoue;
    int EstIA;
    char pseudo[20];
} Joueur;

typedef struct {
    int id_case;
    int est_immunisee;
    int occupee_par;
    Couleur est_couleur;
} Case;

// --- Fonctions de base ---
void de_init(void);
int  lancer_de(void);
void initialiser_jeu(Joueur joueurs[], Case plateau[], int nb_joueur);

// --- Mécaniques de jeu ---
void gerer_collision(Pion *pion_actif, Joueur joueurs[], Case plateau[]);
int  est_mouvement_bloque(int position_cible, Couleur ma_couleur, Joueur joueurs[], Case plateau[]);
int  tenter_sortie_ecurie(Pion *p, int resultat_de);
void avancer_pion(Pion *p, int resultat_de);
int  est_case_immunisee(Case cases[], int id_case);
int  est_bloque_par_allie(Joueur *j, int position_cible, int cible_en_escalier);
int  a_gagne(Joueur *j);

// --- Fonctions IA & Évaluation ---
void tour_ia(Joueur *j, int *resulat_de, Case cases[], int nb_joueurs, Joueur joueurs[]);
int  get_pions_jouables(Joueur *j, int valeur_de, int pions_jouables[4], Case plateau[], Joueur joueurs[]);
int  evaluer_coup(Joueur *j, int idx_pion, int valeur_de, Case plateau[], int nb_joueurs, Joueur joueurs[]);

#endif