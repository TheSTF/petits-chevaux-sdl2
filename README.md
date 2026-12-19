# Jeu des Petits Chevaux (Ludo) — C11 & SDL2 avec IA Heuristique

[![Build C / SDL2](https://github.com/thestf/petits-chevaux-sdl2/actions/workflows/ci.yml/badge.svg)](https://github.com/thestf/petits-chevaux-sdl2/actions/workflows/ci.yml)
![Langage](https://img.shields.io/badge/Langage-C11-00599C?logo=c&logoColor=white)
![Graphisme](https://img.shields.io/badge/Rendu-SDL2_Proc%C3%A9dural-1F2937)
![Plateforme](https://img.shields.io/badge/Plateforme-Linux_%7C_WSL-06B6D4)

Implémentation modulaire complète en **langage C (C11)** et **SDL2** du jeu de plateau **Les Petits Chevaux / Ludo** jusqu'à 4 joueurs, combinant rendu vectoriel procédural sans assets externes, machine à états finis tour par tour, détection de clics par hitboxes et **adversaires pilotés par une IA heuristique**.

> **Contexte & attribution** : Projet logiciel collaboratif co-développé en équipe à **Polytech Grenoble (Grenoble INP - UGA)** dans le cadre du cycle ingénieur **IESE** (*Informatique et Électronique des Systèmes Embarqués*, 2026). Ce dépôt présente une version packagée proprement (`Makefile`, intégration continue GitHub Actions et documentation technique).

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

- **Rendu 100 % procédural (`688 × 688 px`)** : aucune texture bitmap ni police externe requise à l'exécution — plateau `15 × 15`, écuries, escaliers finaux, étoiles des cases immunisées, flèches directionnelles, dé central et pions ombrés en pseudo-3D sont tracés géométriquement via l'API `SDL_Renderer`.
- **Guidage visuel temps réel** :
  - **Halo d'écurie** indiquant la couleur ayant la main (`dessiner_joueur_actif`).
  - **Double anneau blanc/jaune** mettant en évidence uniquement les pions jouables selon le tirage du dé (`dessiner_pions_jouables`).
  - **Titre de fenêtre dynamique** guidant l'action attendue (*lancer du dé*, *sélection d'un pion*, *réflexion de l'IA*, *fin de partie*).
- **Modes flexibles (`0` à `4` joueurs humains)** : les places restantes sont automatiquement attribuées à l'IA (le mode `0` lance une simulation intégrale **4 IA**).

---

## Architecture logicielle modulaire

Le code source est découpé en **5 modules C** aux responsabilités découplées :

```text
petits-chevaux-sdl2/
├── grille.c      # Point d'entrée (main), boucle d'événements SDL2 et machine à états (EtatJeu)
├── logique.c/.h  # Moteur de règles, collisions, cases immunisées, escaliers et IA heuristique
├── plateau.c/.h  # Tables de coordonnées (LUT 52 cases + 4×6 marches) et rendu vectoriel SDL2
├── amani.c/.h    # Superpositions UI : dé central 1–6, halo joueur actif, surbrillance des pions
├── click.c/.h    # Conversion grille -> pixels, hitboxes 33×33 px et validation des clics souris
├── Makefile      # Compilation C11 stricte (-Wall -Wextra -O2) via sdl2-config
└── assets/       # Captures et démonstration animée générées depuis le moteur SDL2
```

### 1. Machine à états du tour de jeu (`grille.c`)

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

### 2. Modélisation du parcours & règles (`logique.c`)

- **Topologie du circuit** : parcours circulaire principal de `52` cases (`NB_CASES_CIRCUIT`), suivi d'un escalier coloré propre à chaque joueur de `6` marches (`cases_parcourues` de `53` à `58`, la marche `58` marquant l'arrivée définitive `est_Fini = 1`).
- **Sortie d'écurie & relance** : un tirage de `6` permet de sortir un pion sur sa case de départ (`ROUGE: 50`, `VERT: 11`, `JAUNE: 24`, `BLEU: 37`, sous réserve qu'elle ne soit pas déjà occupée par un pion allié) et accorde un lancer supplémentaire.
- **Cases immunisées (étoiles)** : les cases `8`, `21`, `34` et `47` protègent leur occupant contre toute capture et bloquent l'accès aux pions adverses (`est_mouvement_bloque`).
- **Collisions & captures** : hors cases immunisées et hors escalier final, atteindre une case occupée par un pion adverse renvoie celui-ci dans son écurie (`gerer_collision`).

### 3. Moteur de décision de l'IA (`tour_ia` & `evaluer_coup`)

À chaque tour automatique, l'IA filtre d'abord ses coups légaux (`get_pions_jouables`), puis attribue un score heuristique à chaque pion candidat via `evaluer_coup` avant d'exécuter le meilleur mouvement :

| Critère tactique évalué | Impact sur le score | Rôle dans la prise de décision |
| :--- | :---: | :--- |
| Sortie d'écurie sur un `6` | **`+100`** | Priorité maximale pour déployer ses pions sur le circuit |
| Capture d'un pion adverse | **`+80`** | Favorise l'élimination d'un adversaire sur case non protégée |
| Arrivée sur case étoile immunisée | **`+50`** | Sécurise le pion sur un refuge inattaquable (`8, 21, 34, 47`) |
| Avancement du pion (`cases_parcourues / 5`) | **`+0` à `+11`** | Encourage à rapprocher le pion le plus avancé de l'escalier final |
| Exposition à une menace directe (adversaire à `1..6` cases derrière) | **`-20`** | Pénalise l'arrêt à portée immédiate d'un jet de dé adverse |

### 4. Rendu géométrique & détection de clics (`plateau.c`, `amani.c`, `click.c`)

- **Tables de correspondance globales (`LUT`)** : `cases_col[52]`, `cases_lig[52]`, `escalier_col[4][6]` et `escalier_lig[4][6]` assurent une correspondance directe entre l'indice logique d'un pion et sa cellule sur la grille `15 × 15` (`CASE = 43 px`, marges `OX = OY = 19 px`).
- **Anti-chevauchement & hitboxes** : les 4 pions d'une même équipe possèdent un léger décalage quadrantal (`±5 px` en `x` et `y`), repris à l'identique par `pixel_pion()` dans `click.c` avec une boîte englobante de `33 × 33 px` (`HITBOX = CASE - 10`) pour garantir une sélection précise à la souris.

---

## Prérequis & compilation

### Dépendances (Linux / Ubuntu / Debian / WSL)

Seuls un compilateur C (`gcc` ou `clang`) et les en-têtes de développement **SDL2** sont nécessaires :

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

---

## Commandes en jeu

| Entrée | Action |
| :--- | :--- |
| `ESPACE` ou `ENTRÉE` | Lancer le dé lorsque c'est le tour d'un joueur humain |
| `Clic gauche` | Sélectionner l'un des pions jouables mis en surbrillance |
| `ÉCHAP` (ou fermer la fenêtre) | Quitter proprement l'application et libérer le contexte SDL2 |
