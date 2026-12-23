# Jeu des Petits Chevaux (Ludo) — C11 & SDL2 avec IA Heuristique

[![Build C / SDL2](https://github.com/thestf/petits-chevaux-sdl2/actions/workflows/ci.yml/badge.svg)](https://github.com/thestf/petits-chevaux-sdl2/actions/workflows/ci.yml)
![Langage](https://img.shields.io/badge/Langage-C11-00599C?logo=c&logoColor=white)
![Graphisme](https://img.shields.io/badge/Rendu-SDL2_Proc%C3%A9dural-1F2937)
![Plateforme](https://img.shields.io/badge/Plateforme-Linux_%7C_WSL-06B6D4)

Implémentation modulaire complète en **langage C (C11)** et **SDL2** du jeu de plateau **Les Petits Chevaux / Ludo** jusqu'à 4 joueurs, combinant rendu vectoriel procédural sans assets externes, machine à états finis tour par tour, détection de clics par *Mouse Picking* (hitboxes) et **adversaires pilotés par une IA heuristique**.

> **Contexte académique & équipe** : Projet logiciel réalisé dans le cadre du module **Algorithmique & Programmation C** du cycle ingénieur **IESE** (*Informatique et Électronique des Systèmes Embarqués*) à **Polytech Grenoble (Grenoble INP - UGA)** — rendu le `29/05/2026`.
> - **Équipe (3 élèves-ingénieurs)** : **Bassirima SANOGO** · **Amani ZERAMDINI** · **Exaucé MATEUS**
> - **Dépôt collaboratif initial (GitLab)** : [`gitlab.com/ex4ugamer-group/ex4ugamer-project`](https://gitlab.com/ex4ugamer-group/ex4ugamer-project)
> - **Ce dépôt GitHub** : version packagée avec `Makefile` C11 strict, pipeline d'intégration continue **GitHub Actions**, correctifs du moteur heuristique IA et documentation technique complète.

---

## Aperçu du gameplay & de l'interface SDL2

<p align="center">
  <img src="assets/gameplay_demo.gif" width="460" alt="Démonstration animée d'une partie des Petits Chevaux sous SDL2 (humain & IA)" />
</p>

<details>
<summary><strong>Voir le détail de la surbrillance des coups légaux (tour joueur humain)</strong></summary>
<br />
<p align="center">
  <img src="assets/board_highlight.png" width="440" alt="Capture SDL2 montrant l'anneau du joueur actif, le dé central à 6 et le double anneau jaune/blanc autour des pions jouables" />
</p>
</details>

- **Rendu 100 % procédural (`688 × 688 px`)** : aucune texture bitmap ni police externe requise à l'exécution — plateau `15 × 15`, écuries, escaliers finaux (`1` à `6`), étoiles des cases immunisées, flèches directionnelles, dé central et pions ombrés en pseudo-3D sont tracés géométriquement via l'API `SDL_Renderer`.
- **Guidage visuel temps réel** :
  - **Halo d'écurie** indiquant la couleur ayant la main (`dessiner_joueur_actif`).
  - **Double anneau blanc/jaune** mettant en évidence uniquement les pions jouables selon le tirage du dé (`dessiner_pions_jouables`).
  - **Titre de fenêtre dynamique** guidant l'action attendue (*lancer du dé*, *sélection d'un pion*, *réflexion de l'IA*, *fin de partie*).
- **Modes flexibles (`0` à `4` joueurs humains, `FA1` / `FA2`)** : les places restantes sont automatiquement attribuées à l'IA (le mode `0` lance une partie intégrale opposant **4 IA**).

---

## Cahier des charges & Matrice de validation

L'intégralité des fonctions principales (`FP1`–`FP7`), des fonctions avancées (`FA1`–`FA2`) et de la contrainte technique (`FC1`) définies au cahier des charges a été implémentée et validée :

| Réf. | Exigence fonctionnelle / technique | Module(s) C associé(s) | Statut |
| :---: | :--- | :--- | :---: |
| **`FP1`** | **Règles de base & écuries** : sortie stricte sur un `6` et droit de relancer le dé | `logique.c`, `grille.c` | ✅ Validé |
| **`FP2`** | **Affichage graphique du plateau** : circuit principal, écuries et 4 colonnes d'arrivée (`1` à `6`) | `plateau.c`, `amani.c` | ✅ Validé |
| **`FP3`** | **Déplacement des pions** : avancement des 4 pions par joueur et mise à jour graphique | `logique.c`, `grille.c`, `click.c` | ✅ Validé |
| **`FP4`** | **Collisions & captures** : renvoi du pion adverse à son écurie en cas de prise sur case non protégée | `logique.c` (`gerer_collision`) | ✅ Validé |
| **`FP5`** | **Cases immunisées (étoiles)** : protection contre la capture et blocage d'accès adverse (`8, 21, 34, 47`) | `logique.c` (`est_case_immunisee`, `est_mouvement_bloque`) | ✅ Validé |
| **`FP6`** | **Fin de parcours exacte** : nombre exact requis au dé pour atteindre la marche finale (`58`) et gagner | `logique.c` (`avancer_pion`, `a_gagne`) | ✅ Validé |
| **`FP7`** | **Lancer de dé aléatoire** : tirage pseudo-aléatoire (`1` à `6`) et rendu visuel central | `logique.c` (`lancer_de`), `amani.c` (`dessiner_de`) | ✅ Validé |
| **`FA1`** | **Mode multijoueur local** : configuration dynamique de `0` à `4` joueurs humains | `grille.c`, `initialiser_jeu` | ✅ Validé |
| **`FA2`** | **IA heuristique** : sélection automatique du meilleur pion selon une fonction de score tactique | `logique.c` (`tour_ia`, `evaluer_coup`) | ✅ Validé |
| **`FC1`** | **Contrainte technologique** : développement modulaire en **C** avec rendu 2D sous **SDL2** | Ensemble du projet | ✅ Validé |

---

## Organisation d'équipe, Planification & Workflow Git

### 1. Répartition des rôles au sein de l'équipe

| Membre | Rôle principal | Périmètre développé |
| :--- | :--- | :--- |
| **Bassirima SANOGO** | Logique du jeu & IA heuristique | Cases immunisées (`FP5`), générateur aléatoire de dé (`FP7`), moteur de décision IA (`FA2` : `tour_ia`, `evaluer_coup`) et rédaction du rapport technique |
| **Amani ZERAMDINI** | Interface graphique SDL2 & Interactions | Rendu vectoriel du plateau (`FP2`), affichage du dé (`FP7`), surbrillance UI (`amani.c`) et *Mouse Picking* (`click.c`, `FP3`) |
| **Exaucé MATEUS** | Moteur de règles & Collisions | Sortie d'écurie et relance (`FP1`), déplacements (`FP3`), détection des captures (`FP4`) et conditions exactes de fin de parcours (`FP6`) |

### 2. Planification en 4 phases (Diagramme de Gantt : `27 avril – 28 mai 2026`)

1. **Phase 1 (`27/04 – 12/05`) — Spécifications & Socle** : analyse du cahier des charges, définition des structures de données (`Pion`, `Joueur`, `Case`), règles de base (`FP1`), cases immunisées (`FP5`) et rendu du plateau SDL2 (`FP2`).
2. **Phase 2 (`12/05 – 18/05`) — Dynamique & UI** : logique de déplacement (`FP3`), tirage et rendu du dé (`FP7`), halo de tour actif et surbrillance des pions jouables (`amani.c`).
3. **Phase 3 (`18/05 – 26/05`) — Règles complètes, Mouse Picking & IA** : captures (`FP4`), ascension finale au nombre exact (`FP6`), sélection souris par hitboxes (`click.c`), multijoueur local (`FA1`) et IA heuristique (`FA2`).
4. **Phase 4 (`26/05 – 28/05`) — Intégration & Validation** : tests d'intégration graphique/logique, recette complète sur la grille `FP1–FA2` et documentation finale.

### 3. Gestion de version collaborative

Le développement initial sur GitLab s'est appuyé sur une **politique stricte de branches par fonctionnalité/membre** : chaque évolution faisait l'objet d'une **Merge Request revue et validée par au moins un autre membre** avant fusion sur `main`, garantissant la stabilité de l'intégration entre les modules graphiques et le moteur logique.

---

## Architecture logicielle & Algorithmes clés

Le code source est découpé en **5 modules C** aux responsabilités découplées *(un fichier `main.c` initial dédié aux tests console du moteur logique sans interface a été retiré une fois la boucle SDL2 unifiée dans `grille.c`)* :

```text
petits-chevaux-sdl2/
├── grille.c      # Point d'entrée (main), boucle d'événements SDL2 et machine à états (EtatJeu)
├── logique.c/.h  # Structures de données, règles (FP1–FP7) et moteur IA heuristique (FA2)
├── plateau.c/.h  # Tables de coordonnées (LUT 52 cases + 4×6 marches) et rendu vectoriel SDL2
├── amani.c/.h    # Superpositions UI : dé central 1–6, halo joueur actif, surbrillance des pions
├── click.c/.h    # Mouse Picking : conversion grille -> pixels, hitboxes 33×33 px et clics souris
├── Makefile      # Compilation C11 stricte (-Wall -Wextra -O2) via sdl2-config
└── assets/       # Captures et démonstration animée générées depuis le moteur SDL2
```

### 1. Structures de données principales (`logique.h`)

```c
typedef struct {
    int id;                 // Indice du pion dans l'équipe (0..3)
    int position;           // Case sur le circuit (0..51) ou marche d'escalier (1..6)
    int est_dans_ecuries;   // 1 si en écurie, 0 sinon
    int est_Fini;           // 1 si arrivé exactement sur la marche finale (58)
    int cases_parcourues;   // Progression cumulée (0..52 sur circuit, 53..58 en escalier)
    Couleur couleur;        // ROUGE, BLEU, VERT ou JAUNE
} Pion;

typedef struct {
    Couleur couleur;
    Pion pions[4];
    int aRejoue;
    int EstIA;              // 0 = joueur humain, 1 = piloté par tour_ia()
    char pseudo[20];
} Joueur;

typedef struct {
    int id_case;
    int est_immunisee;      // 1 sur les 4 cases étoiles (8, 21, 34, 47)
    int occupee_par;
    Couleur est_couleur;
} Case;
```

### 2. Machine à états du tour de jeu (`grille.c`)

La boucle principale orchestre l'alternance entre joueurs humains et IA à travers quatre états déterministes (`EtatJeu`) :

```text
                     ┌──────────────────────────┐
                     │      ATTENTE_LANCER      │◄─────────────────────┐
                     └─────┬──────────────┬─────┘                      │
        Joueur humain      │              │ Joueur IA                  │
      (ESPACE / ENTRÉE)    ▼              ▼ (temporisation + dé)       │
             ┌───────────────────┐  ┌─────────────────┐                │
             │ ATTENTE_CLIC_PION │  │     TOUR_IA     │                │
             └─────────┬─────────┘  └────────┬────────┘                │
      Clic valide sur  │                     │ Évaluation heuristique  │
       pion jouable    └──────────┬──────────┘ & déplacement           │
                                  ▼                                    │
                        [4 pions arrivés ?] ── Non (rejoue si dé = 6) ─┘
                                  │ Oui
                                  ▼
                         ┌────────────────┐
                         │   FIN_PARTIE   │
                         └────────────────┘
```

### 3. Modélisation du parcours & règles (`logique.c`)

- **Topologie du parcours** : circuit circulaire commun de `52` cases (`NB_CASES_CIRCUIT`, indices `0..51`), prolongé par `4` colonnes d'arrivée colorées de `6` marches chacune (`cases_parcourues` de `53` à `58`, la marche `58` exigeant un tirage exact `FP6` pour valider `est_Fini = 1`).
- **Sortie d'écurie & relance (`FP1`)** : un tirage de `6` autorise la sortie d'un pion sur sa case de départ (`ROUGE: 50`, `VERT: 11`, `JAUNE: 24`, `BLEU: 37`, si aucun pion allié ne l'occupe déjà) et accorde un lancer supplémentaire.
- **Cases immunisées (`FP5`)** : les cases étoiles `8`, `21`, `34` et `47` protègent leur occupant contre toute capture et bloquent le stationnement adverse (`est_mouvement_bloque`).
- **Collisions & captures (`FP4`)** : hors cases immunisées et hors escalier final, atteindre une case occupée par un pion adverse actif renvoie celui-ci dans son écurie (`gerer_collision`).

### 4. Moteur de décision de l'IA (`tour_ia` & `evaluer_coup` — `FA2`)

À chaque tour automatique, `tour_ia()` extrait d'abord les coups légaux via `get_pions_jouables()`, initialise la recherche à `INT_MIN` (garantissant le choix du coup le moins pénalisant même lorsque toutes les options sont sous menace), puis évalue chaque pion candidat avec `evaluer_coup()` en séparant strictement le circuit commun (`0..51`) de l'escalier final protégé (`53..58`) :

| Situation / Critère tactique évalué | Impact sur le score | Rôle dans la décision de l'IA |
| :--- | :---: | :--- |
| Arrivée exacte sur la marche finale (`cases_futures == 58`) | **`+120`** | Priorité absolue : sécurise définitivement un pion / gagne la partie |
| Sortie d'écurie sur un `6` | **`+100`** *(± bonus/malus départ)* | Déploie un nouveau pion sur le circuit (+ `+80` si capture sur case de départ) |
| Entrée ou avancée dans l'escalier final (`53..57`) | **`+60 + 5 × marche`** | Met le pion totalement à l'abri des captures et le rapproche du but |
| Capture d'un pion adverse actif sur case non immunisée | **`+80`** | Élimine un adversaire détecté dynamiquement sur la case cible |
| Arrivée sur case étoile immunisée (`8, 21, 34, 47`) | **`+50`** | Place le pion sur un refuge inattaquable |
| Fuite d'une case actuellement menacée | **`+15`** | Encourage à mettre hors de portée un pion suivi à `1..6` cases par un ennemi |
| Progression sur le circuit (`cases_futures / 5`) | **`+0` à `+10`** | Favorise l'avancement du pion le plus proche de son escalier final |
| Exposition à une menace directe à l'arrivée (`1..6` cases devant un ennemi) | **`-20`** | Pénalise l'arrêt sur une case non protégée à portée d'un jet de dé adverse |

### 5. Rendu géométrique & *Mouse Picking* (`plateau.c`, `amani.c`, `click.c`)

- **Tables de correspondance globales (`LUT`)** : `cases_col[52]`, `cases_lig[52]`, `escalier_col[4][6]` et `escalier_lig[4][6]` projettent directement l'état logique d'un pion vers sa cellule sur la grille `15 × 15` (`CASE = 43 px`, marges `OX = OY = 19 px`).
- **Anti-chevauchement & hitboxes** : les 4 pions d'une même couleur reçoivent un décalage quadrantal (`±5 px` en `x` et `y`), repris à l'identique par `pixel_pion()` dans `click.c` avec une zone de clic de `33 × 33 px` (`HITBOX = CASE - 10`).

---

## Stratégie de tests, Défis résolus & Perspectives

### Validation en 3 niveaux
1. **Tests unitaires** : vérification isolée des briques de `logique.c` (tirage du dé, sortie d'écurie, collisions, immunité, séparation circuit/escalier et sélection par score négatif/positif de `evaluer_coup` sous `AddressSanitizer` & `UBSan`).
2. **Tests d'intégration** : validation de la cohérence entre le moteur logique (`logique.c`), les tables de coordonnées (`plateau.c`), la surbrillance (`amani.c`), le *Mouse Picking* (`click.c`) et la machine à états (`grille.c`).
3. **Compilation stricte & CI** : build vérifié sans avertissement (`-std=c11 -Wall -Wextra -Werror -Wpedantic`) et exécuté automatiquement à chaque push via **GitHub Actions** (`.github/workflows/ci.yml`), complété par des simulations complètes **4 IA** jusqu'à la victoire.

### Pistes d'évolution identifiées
- **IA par arbre de recherche** : extension de l'heuristique à 1 coup vers un algorithme **Expectiminimax** (intégrant les probabilités des tirages de dé `1/6` sur plusieurs plis).
- **Multijoueur en réseau** : architecture client/serveur par sockets TCP/UDP pour jouer à distance.
- **Animations & audio** : interpolation fluide case par case lors des déplacements et effets sonores via `SDL2_mixer`.
- **Persistance** : sauvegarde et rechargement d'une partie en cours sur disque.

---

## Prérequis, Compilation & Exécution

### Dépendances (Linux / Ubuntu / Debian / WSL)

```bash
sudo apt update
sudo apt install build-essential libsdl2-dev
```

### Compilation via `Makefile`

```bash
make
```

*(Équivalent direct sans Make : `gcc -std=c11 -Wall -Wextra -O2 grille.c logique.c plateau.c amani.c click.c -o jeu_petits_chevaux $(sdl2-config --cflags --libs) -lm`)*

### Exécution

```bash
./jeu_petits_chevaux
```

Au lancement dans le terminal, saisir le **nombre de joueurs humains (`0` à `4`)** :
- `1` : **1 joueur humain (Rouge)** contre **3 adversaires IA** (Bleu, Vert, Jaune).
- `2` à `4` : multijoueur local (complété par l'IA si `< 4`).
- `0` : démonstration automatique opposant **4 IA**.

### Commandes en jeu

| Entrée | Action |
| :--- | :--- |
| `ESPACE` ou `ENTRÉE` | Lancer le dé lorsque c'est le tour d'un joueur humain |
| `Clic gauche` | Sélectionner l'un des pions jouables mis en surbrillance |
| `ÉCHAP` (ou fermer la fenêtre) | Quitter proprement l'application et libérer le contexte SDL2 |
