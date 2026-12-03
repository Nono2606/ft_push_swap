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

> **À compléter** : décrire l'algorithme choisi (par exemple tri par chunks de
> taille ~√n : on envoie dans `b` les éléments d'un chunk de rangs, puis on
> remonte à chaque fois le maximum de `b`), la justification et l'argument de
> complexité (nombre de chunks, coût de chaque chunk, borne totale, espace).

### Adaptive (`--adaptive`, par défaut)

La stratégie est choisie d'après le désordre mesuré au départ, avec les
seuils imposés par le sujet :

| Désordre | Régime | Méthode utilisée | Borne |
|----------|--------|------------------|-------|
| < 0,2 | Faible | *à compléter* (ex. tri par sélection) | O(n²) |
| 0,2 ≤ d < 0,5 | Moyen | *à compléter* (ex. chunks) | O(n√n) |
| ≥ 0,5 | Élevé | *à compléter* (ex. radix) | O(n log n) |

> **À compléter** : justification des seuils (pourquoi 0,2 et 0,5 conviennent
> à nos algorithmes, éventuellement avec des mesures du `--bench`), techniques
> internes de chaque régime et argument de complexité en temps et en espace.
> Mentionner aussi les cas particuliers (pile déjà triée, tris dédiés pour 3 et
> 5 éléments) s'ils sont utilisés.

## Performances visées

| Taille | Passable | Bon | Excellent |
|--------|----------|-----|-----------|
| 100 nombres aléatoires | < 2000 | < 1500 | < 700 |
| 500 nombres aléatoires | < 12000 | < 8000 | < 5500 |

*Résultats mesurés (à compléter) :*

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

> À adapter aux fichiers réels du dépôt.

## Contributions

| Membre | Contributions |
|--------|---------------|
| nhussene | *rank.c, sort_simple.c, sort_complex.c, push_swap_utils, ainsi que la verification et la relecture des scripts fait par vsimonpi. Norminette ainsi que les tests ont princpalement etait fait par moi* |
| vsimonpi | *à compléter* |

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