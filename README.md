*This activity has been created as part of the 42 curriculum by nhussene, vsimonpi.*

# push_swap

## Description

**push_swap** trie une pile d'entiers en utilisant deux piles, `a` et `b`, et
un jeu d'opérations limité. Le programme affiche sur la sortie standard la
plus petite liste d'opérations qu'il trouve pour que `a` soit triée en ordre
croissant (le plus petit nombre au sommet), `b` étant vide au départ et à la
fin.

L'objectif pédagogique est de découvrir la **complexité algorithmique**, mesurée
ici en **nombre d'opérations push_swap générées** (et non en complexité d'un
tri classique sur tableau). Le binaire embarque quatre stratégies :

| Stratégie | Option | Complexité (en opérations) |
|-----------|--------|----------------------------|
| Simple | `--simple` | O(n²) |
| Medium | `--medium` | O(n√n) |
| Complex | `--complex` | O(n log n) |
| Adaptive (par défaut) | `--adaptive` | choisie selon le désordre |

### Les opérations

| Opération | Effet |
|-----------|-------|
| `sa` / `sb` / `ss` | Échange les deux premiers éléments de `a` / `b` / des deux piles |
| `pa` | Prend le sommet de `b` et le met au sommet de `a` |
| `pb` | Prend le sommet de `a` et le met au sommet de `b` |
| `ra` / `rb` / `rr` | Rotation vers le haut (le premier devient le dernier) |
| `rra` / `rrb` / `rrr` | Rotation vers le bas (le dernier devient le premier) |

## Instructions

### Compilation

```bash
make         # compile ./push_swap (cc -Wall -Wextra -Werror, sans relink)
make clean   # supprime les fichiers objets
make fclean  # supprime les objets et l'exécutable
make re      # recompile entièrement
```

La libft est copiée dans le dossier `libft/` et compilée par le Makefile.

### Exécution

```bash
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <entiers...>
```

Le premier argument est le sommet de la pile `a`. Exemples :

```bash
./push_swap 2 1 3 6 5 8
./push_swap --simple 5 4 3 2 1
ARG="4 67 3 87 23"; ./push_swap --complex $ARG | ./checker_linux $ARG
./push_swap --bench $ARG 2> bench.txt | ./checker_linux $ARG
```

Comportement :

- sans argument, rien n'est affiché ;
- en cas d'erreur (argument non entier, hors limites d'un `int`, doublon),
  le programme affiche `Error` suivi d'un `\n` sur la **sortie d'erreur** ;
- sans sélecteur, la stratégie `--adaptive` est utilisée ;
- chaque sélecteur fonctionne pour toute taille d'entrée et tout désordre.

### Mode benchmark (`--bench`)

Écrit sur **stderr** uniquement, après le tri :

```
[bench] disorder: 49.93%
[bench] strategy: Adaptive / O(n√n)
[bench] total_ops: 7997
[bench] sa: 0 sb: 0 ss: 0 pa: 500 pb: 500
[bench] ra: 4840 rb: 1098 rr: 0 rra: 0 rrb: 1059 rrr: 0
```

## Algorithmes

### Mesure du désordre

Mesuré **avant toute opération** :

```
désordre = inversions / paires
inversions = nombre de paires (i < j) avec a[i] > a[j]
paires     = n(n-1)/2
```

0 = pile triée, 1 = pile inversée. Le calcul est en O(n²) en temps (hors
opérations push_swap) et O(1) en espace. Les comparaisons avec les seuils
sont faites en **entiers** (`inversions * 100 < pourcentage * paires`), ce qui
évite toute erreur d'arrondi liée aux flottants ; l'affichage en pourcentage à
deux décimales est lui aussi calculé en entiers.

### Indexation par rangs

Avant les tris, chaque valeur est remplacée par son **rang** (0 pour le plus
petit, n-1 pour le plus grand), calculé en O(n²) avec un tableau temporaire
(les rangs ne peuvent pas être écrits en place, sinon les comparaisons
suivantes seraient faussées). Les rangs conservent l'ordre relatif des
valeurs : trier les rangs revient à trier les valeurs d'origine, et la sortie
(la liste d'opérations) est la même. Cela permet aussi d'utiliser des
opérations bit à bit (radix) sans se soucier des nombres négatifs.

### Simple : tri par sélection (`--simple`, O(n²))

À chaque tour, on cherche le minimum de `a` et sa position, on le monte au
sommet avec `ra` ou `rra` (le sens le plus court, selon que la position est
avant ou après la moitié), puis `pb`. Quand `a` est triée, on remonte tout `b`
avec `pa`. Les minimums sont poussés dans l'ordre croissant, donc le dernier
poussé (le plus grand de `b`) est le premier remonté, et chaque `pa` le place
au-dessus : `a` finit croissante.

- **Argument de complexité** : n tours, chacun coûtant au plus n/2 rotations
  plus 1 `pb`, puis n `pa` : au plus ~n²/2 + 2n opérations, soit O(n²).
- **Espace** : O(n) (la pile `b` peut contenir jusqu'à n éléments).

### Complex : radix LSD binaire (`--complex`, O(n log n))

Sur les rangs, pour chaque bit de 0 à `max_bits - 1` (où `max_bits` est le
nombre de bits de `n - 1`) :

1. on parcourt exactement les éléments présents au début de la passe : bit à
   `1` → `ra` (reste dans `a`), bit à `0` → `pb` ;
2. on remonte tout `b` avec `pa`.

La passe est stable, donc après la dernière passe `a` est triée.

- **Argument de complexité** : `⌈log₂ n⌉` passes, chacune coûtant au plus
  n (`ra`/`pb`) + n (`pa`) opérations : au plus 2n⌈log₂ n⌉, soit O(n log n).
- **Espace** : O(n).

### Medium (`--medium`, O(n√n))

Tri par **paquets de rangs** (chunks), en deux phases.

**Taille d'un paquet** : `k = 2 × ⌈√n⌉`, calculée sans `sqrt` (on cherche le
plus petit `c` tel que `c × c ≥ n`). Cela donne des paquets de 20 pour 100
nombres et de 46 pour 500. Nous avons mesuré `√n`, `2√n` et `3√n` :

| Taille des paquets | 100 nombres (moyenne) | 500 nombres (moyenne) |
|--------------------|-----------------------|-----------------------|
| √n | 787 | 7425 |
| **2√n** (retenu) | **645** | **5779** |
| 3√n | 645 | 5806 |

**Phase 1 : vider `a` dans `b`, paquet par paquet.** On regarde le sommet de
`a` :

- s'il appartient au paquet en cours (rang `< limite`), `pb` ; s'il est dans la
  petite moitié du paquet (rang `< limite - k/2`), `rb` l'envoie en bas de `b` ;
- sinon, `ra` pour passer au suivant.

Quand `b` contient tout le paquet, la limite avance de `k`. À la fin, `b` est
« pseudo-trié » : les grands rangs de chaque paquet sont vers le haut, les
petits vers le bas, donc le maximum restant est toujours proche d'un bord de
`b`. Sans ce `rb`, il faudrait environ 1 500 opérations de plus pour 500
nombres.

**Phase 2 : tout ramener dans `a`.** Grâce aux rangs, le maximum de `b` vaut
toujours `size_b - 1`. On cherche sa position, on le monte au sommet par le
chemin le plus court (`rb` s'il est dans la moitié haute, `rrb` sinon), puis
`pa`. On ramène toujours le plus grand restant, donc `a` se reconstruit triée.

- **Argument de complexité** : il y a `n / k ≈ √n / 2` paquets. Pour chaque
  paquet, tous ses éléments sont trouvés en au plus un tour complet de `a`
  (au plus n `ra`), soit au plus `(n / k) × n = O(n√n)` rotations, plus au plus
  2 opérations (`pb`, `rb`) par élément. En phase 2, chaque maximum est situé
  dans la zone de son paquet, près d'un bord : il faut de l'ordre de k
  rotations, plus un `pa`, soit environ `n × k = O(n√n)`. Total : **O(n√n)**.
- **Espace** : O(n) pour la pile `b`, O(1) en plus.
- **Mesures** (listes aléatoires, `--medium`) : 100 nombres, moyenne 646 et
  maximum 687 ; 500 nombres, moyenne 5 786 et maximum 5 997.

### Adaptive (`--adaptive`, par défaut)

La stratégie est choisie d'après le désordre mesuré au départ, avec les
seuils imposés par le sujet :

| Désordre | Régime | Méthode utilisée | Borne |
|----------|--------|------------------|-------|
| < 0,2 | Faible | *à compléter* (ex. tri par sélection) | O(n²) |
| 0,2 ≤ d < 0,5 | Moyen | medium chunk| O(n√n) |
| ≥ 0,5 | Élevé | *à compléter* (ex. radix) | O(n log n) |

**Fonctionnement.** Le désordre est calculé juste après le parsing, avant
toute opération. La fonction `sort_stack` choisit alors la méthode :

1. avec une option forcée (`--simple`, `--medium`, `--complex`), la méthode
   est celle demandée ;
2. en Adaptive, `sort_selector` compare le désordre aux seuils, en entiers
   (`inversions × 100 < seuil × paires`) ;
3. le choix est rangé dans le champ `sign` **avant** de vérifier si la pile
   est déjà triée, pour que le bench affiche toujours la bonne complexité ;
4. si la pile est déjà triée, aucune opération n'est affichée ;
5. sinon, la méthode choisie est lancée.

**Pourquoi ces méthodes pour ces seuils.**

- **Désordre faible (< 0,2)** : la pile est presque triée. Pour le tri par
  sélection, le minimum se trouve alors le plus souvent au sommet ou tout
  près : il y a peu de rotations, et le coût se rapproche de `2n` (n `pb` puis
  n `pa`). La borne reste O(n²) dans le pire cas.
- **Désordre moyen (0,2 à 0,5)** : la sélection ferait trop de rotations, mais
  le désordre n'est pas maximal. Les chunks donnent un bon compromis en
  O(n√n).
- **Désordre élevé (≥ 0,5)** : le radix coûte toujours au plus `2n⌈log₂ n⌉`
  opérations, quel que soit le désordre. C'est la méthode la plus sûre quand la
  pile est très mélangée.

**Complexité de l'aiguillage** : O(n²) en temps pour le calcul du désordre
(sans aucune opération push_swap), O(1) en espace ; la complexité en
opérations est celle de la méthode choisie.

**Cas particuliers** :

- pile déjà triée : 0 opération (le bench s'affiche quand même) ;
- un seul nombre : 0 paire, donc un désordre de 0 et 0 opération ;
- options sans nombre (`./push_swap --bench`) : rien n'est affiché.


## Performances visées

| Taille | Passable | Bon | Excellent |
|--------|----------|-----|-----------|
| 100 nombres aléatoires | < 2000 | < 1500 | < 700 |
| 500 nombres aléatoires | < 12000 | < 8000 | < 5500 |

*Résultats mesurés :*

| Resultat | 3 nombres | 5 nombres | 100 nombres | 500 nombres |
|-----------|-------------|-------------|-------------|-------------|
| `Min:` | 1 | 1 | 629 | 5618 |
| `Max:` | 2 | 10 | 1084 | 6784 |
| `Avg:` | 1 | 8 | 952 | 6307 |

## Structure du projet

```
.
├── Makefile
├── libft/
├── push_swap.h
└── *.c      # parsing, opérations, désordre, rangs, stratégies
```

## Contributions

| Membre | Contributions |
|--------|---------------|
| nhussene | *rank.c, sort_simple.c, sort_complex.c, push_swap_utils, ainsi que la verification et la relecture des scripts fait par vsimonpi. Norminette ainsi que les tests ont princpalement etait fait par moi* |
| vsimonpi | les 11 opérations (swap.c, push.c, rotate.c, rev_rotate.c), le parsing et la gestion des erreurs (errors.c, options.c, check.c, parse.c), disorder.c, sort_medium.c, bench.c.
## Resources

- Sujet du projet push_swap (cursus 42)
- Notation grand O et complexité algorithmique
- Tri par sélection, tri radix (LSD), tri par blocs (chunks)
- Comptage des inversions d'un tableau

**Utilisation de l'IA** :
l'IA a servi à relire notre code et à signaler des erreurs de logique et des cas
limites (lectures hors tableau, conditions de boucle, rangs), à expliquer les
opérations bit à bit du radix, à proposer des jeux de tests (main de test,
permutations) et à rédiger ce README. Le code des algorithmes a été écrit,
testé et est compris par les deux membres du groupe.