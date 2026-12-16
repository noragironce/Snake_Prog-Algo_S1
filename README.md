# Snake — Projet S1 - IMAC 

## 1. Exécution

J'ai testé le jeu sur macOS, avec VS Code et CMake (Clang, C++20). Le projet utilise la librairie terminal_ctrl, récupérée automatiquement par CMake, et les fichiers `random.hpp` et `random.cpp`, récupérés du workshop. Pour jouer, il faut compiler le projet puis lancer `./snake` depuis le dossier `build`. Si le terminal est trop petit pour le plateau choisi, le jeu demande de l'agrandir.

## 2. Organisation du code et choix d'implémentation

### 2.1 Les fichiers

`Position` représente une case, `Board` le plateau et ses murs, et `Snake` le serpent : ses déplacements, ses collisions et le placement de la nourriture et des murs internes. `main.cpp` contient les menus, l'affichage et la boucle de jeu.

### 2.2 Les fichiers `.hpp` et `.cpp`

Comme dans le cours, les `.hpp` contiennent les déclarations et les `.cpp` le code des fonctions. Ce code n'existe qu'à un seul endroit, ce qui évite les doublons quand un `.hpp` est inclus dans plusieurs fichiers. Chaque `.hpp` commence par `#pragma once`, pour éviter qu'il soit inclus plusieurs fois.

### 2.3 Séparation entre logique et affichage

`draw`, `chooseBoard`, `chooseLevel` et `chooseControls` sont dans `main.cpp`, parce qu'elles communiquent avec le joueur. Comme le demande le sujet, la logique du jeu est séparée : `Position`, `Board` et `Snake` calculent, mais n'affichent rien.

### 2.4 Le déplacement du serpent

Le corps du serpent est une liste de positions, avec la tête en premier. Pour avancer, j'ajoute une nouvelle tête au début avec `insert`, que j'ai trouvée sur cppreference car elle n'est pas dans le cours, puis j'enlève la queue avec `pop_back`. S'il mange, je garde la queue, et il grandit. Le demi-tour est interdit : sinon, la tête rentrerait directement dans le corps.

### 2.5 Un affichage sans clignotement

Je dessine le plateau une seule fois au début, puis je ne réécris que les cases qui changent, avec `set_cursor_position` (en ajoutant 1 aux coordonnées, car le terminal commence à 1). `std::flush` force l'affichage à chaque tour.

### 2.6 Autres choix

Comme dans les jeux Snake classiques, le serpent démarre au centre, avec 3 cases, vers la droite. Les noms sont en anglais, comme dans le sujet et terminal_ctrl, et les commentaires en français.

## 3. Améliorations

### 3.1 Les contrôles personnalisables

Un menu permet de choisir les touches : les flèches, ZQSD (clavier AZERTY) ou WASD (clavier QWERTY). Les lettres sont acceptées en minuscule et en majuscule, pour que le jeu marche même avec le verrouillage des majuscules. J'ai testé les trois modes.

**Utilisation :** taper `1` (flèches), `2` (ZQSD) ou `3` (WASD), puis Entrée. Échap permet de quitter la partie.

### 3.2 Les murs internes et les niveaux

Un menu permet de choisir un niveau : Facile (0 mur), Moyen (4 murs), Difficile (8 murs) ou Expert (16 murs). Les murs sont placés au hasard au début de la partie, dans une liste de positions (`std::vector<Position>`) rangée dans `Board`, parce que leur nombre change selon le niveau. J'ai modifié `isWall` pour qu'elle reconnaisse aussi ces murs : comme l'affichage et les collisions l'utilisaient déjà, je n'ai rien eu à changer ailleurs. `spawnWalls` est dans `Snake.cpp`, comme `spawnFood`, parce qu'elle a besoin du serpent pour l'éviter. Je place les murs après le serpent et avant la nourriture, pour que chacun évite ce qui est déjà sur le plateau.

**Utilisation :** taper `1`, `2`, `3` ou `4`, puis Entrée.

## 4. Problèmes rencontrés et solutions

### 4.1 Le serpent figé à l'écran

Avec l'affichage case par case, le serpent restait figé. Avec Jules, nous avons d'abord pensé à une limite du terminal macOS, et j'en ai parlé sur le Discord de la promo. Jules a ensuite trouvé la cause : sans retour à la ligne, l'affichage restait en attente, et il manquait un `std::flush`.

### 4.2 Le terminal trop petit

Sur le grand plateau, deux serpents apparaissaient, décalés d'une ligne : le terminal trop petit faisait défiler l'écran. Maintenant, je mesure le terminal avec `get_terminal_size` avant de dessiner, et je demande au joueur de l'agrandir si besoin.

### 4.3 Le plateau rempli

Quand le serpent remplissait tout le plateau, `spawnFood` ne trouvait plus de case libre et cherchait à l'infini. Maintenant, si le plateau est plein, le joueur a gagné. Je l'ai testé sur un plateau 5×5 temporaire.

### 4.4 Les saisies invalides dans les menus

Comme vu en TD, si la saisie est invalide (lettres, nombres trop grands ou négatifs), `cin.fail()`, `cin.clear()` et `cin.ignore()` permettent de redemander sans faire planter le jeu.

### 4.5 Des niveaux toujours jouables

Le sujet autorise les murs au hasard si la nourriture reste toujours accessible. Or deux murs qui se touchent peuvent enfermer une case, par exemple dans un coin. La fonction `isAvailable` refuse donc un mur si l'une des 8 cases autour est un mur ou un bord. Chaque mur étant isolé, le serpent peut toujours le contourner.

### 4.6 Un départ trop difficile

Sur le petit plateau en Expert, les murs se retrouvaient sur le chemin du serpent dès le départ, et je n'avais pas le temps de réagir. Je ne place donc plus de mur sur la ligne de départ du serpent.