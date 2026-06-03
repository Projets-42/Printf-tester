*This activity has been created as part of the 42 curriculum by vhorel.*

# Printf-tester

## Description

`Printf-tester` est un programme de test conçu pour vérifier le comportement
d'une implémentation de `ft_printf`.

Son objectif est de comparer automatiquement la sortie produite par
l'implémentation testée avec celle de la fonction standard `printf`. Pour chaque
cas, le tester compare aussi la valeur de retour, car `ft_printf` doit renvoyer
le nombre de caractères écrits.

Le tester est prévu pour être placé dans le dépôt du projet `ft_printf`, dans un
dossier séparé. Il compile la bibliothèque `libftprintf.a` située dans le
dossier parent, puis lance une série de tests par conversion.

Repo GitHub du tester :

```text
git@github.com:Projets-42/Printf-tester.git
```

## Fonctionnalités

Les conversions testées sont :

| Conversion | Description |
| --- | --- |
| `%c` | Teste l'affichage d'un caractère. |
| `%s` | Teste l'affichage d'une chaîne de caractères. |
| `%p` | Teste l'affichage d'une adresse de pointeur. |
| `%d` | Teste l'affichage d'un entier décimal signé. |
| `%i` | Teste l'affichage d'un entier décimal signé. |
| `%u` | Teste l'affichage d'un entier décimal non signé. |
| `%x` | Teste l'affichage hexadécimal minuscule. |
| `%X` | Teste l'affichage hexadécimal majuscule. |
| `%f` | Teste l'affichage d'un nombre flottant. |
| `%%` | Teste l'affichage du signe pourcentage. |

Les tests couvrent notamment :

- les flags `-`, `0`, `#`, espace et `+` ;
- la largeur de champ ;
- la précision introduite par `.` ;
- la largeur et la précision dynamiques avec `*` ;
- les valeurs limites comme `INT_MIN`, `INT_MAX` et `UINT_MAX` ;
- les chaînes `NULL`, les chaînes vides et les caractères nuls ;
- les pointeurs valides et les pointeurs nuls ;
- les formats contenant plusieurs conversions.

## Pré-requis

Le tester appelle la fonction suivante :

```c
int	ft_vprintf(const char *format, va_list *arg);
```

Cette fonction n'est pas demandée par l'énoncé officiel de `ft_printf`. Elle est
utilisée ici pour transmettre une `va_list` déjà initialisée à l'implémentation
testée, comme `vprintf` le fait pour la bibliothèque standard.

Pour utiliser ce tester, le projet `ft_printf` testé doit donc fournir
`ft_vprintf`, ou bien le tester doit être adapté pour appeler une autre
interface.

## Instructions

Compiler le tester :

```sh
make
```

La commande compile d'abord la bibliothèque `libftprintf.a` dans le dossier
parent, puis crée l'exécutable `tester`.

Lancer tous les tests :

```sh
./tester
```

ou :

```sh
make a
```

Lancer les tests d'une conversion précise :

```sh
make c
make s
make p
make d
make i
make u
make x
make X
make f
make percent
```

Il est aussi possible d'appeler directement l'exécutable avec le spécificateur
voulu :

```sh
./tester c
./tester d
./tester x
./tester %
```

Supprimer les fichiers objets :

```sh
make clean
```

Supprimer les fichiers objets, l'exécutable, la bibliothèque compilée dans le
dossier parent et les fichiers de log :

```sh
make fclean
```

Recompiler entièrement le tester :

```sh
make re
```

## Résultats et logs

À chaque lancement, les anciens fichiers de log sont supprimés. Le tester crée
ensuite des logs selon le résultat des tests :

| Fichier | Contenu |
| --- | --- |
| `SUCCED_LOG.txt` | Détail des tests réussis. |
| `FAILED_LOG.txt` | Détail des tests échoués. |

Chaque entrée de log indique :

- la conversion testée ;
- le format utilisé ;
- les arguments passés ;
- la sortie de `printf` ;
- la sortie de `ft_vprintf` ;
- les deux valeurs de retour.

Ces informations permettent d'identifier rapidement si l'erreur vient de la
sortie affichée, du nombre de caractères retourné ou d'un cas particulier de
formatage.

## Structure du projet

```text
Printf-tester/
├── Makefile
├── README.md
├── main.c
├── ft_tester.c
├── ft_parse_tester_format.c
├── ft_tester.h
├── tests/
│   ├── ft_test_c.c
│   ├── ft_test_s.c
│   ├── ft_test_p.c
│   ├── ft_test_d.c
│   ├── ft_test_i.c
│   ├── ft_test_u.c
│   ├── ft_test_x.c
│   ├── ft_test_X.c
│   ├── ft_test_f.c
│   └── ft_test_percent.c
└── utils/
    └── Fonctions utilitaires utilisées par le tester et les logs.
```

## Algorithme et structures de données

Le tester repose sur la fonction `ft_tester`. Elle reçoit un format et des
arguments variadiques, puis exécute deux affichages séparés : un avec
`vprintf`, l'autre avec `ft_vprintf`.

Le déroulement d'un test est le suivant :

1. Deux pipes sont créés pour capturer les sorties.
2. La sortie standard est sauvegardée avec `dup`.
3. Une première copie de la `va_list` est envoyée à `vprintf`.
4. La sortie de `printf` est capturée dans un buffer.
5. Une deuxième copie de la `va_list` est envoyée à `ft_vprintf`.
6. La sortie de `ft_vprintf` est capturée dans un second buffer.
7. Les deux buffers, leurs tailles et les valeurs de retour sont comparés.
8. Le résultat est écrit dans le fichier de log correspondant.

Les listes d'arguments sont dupliquées avec `va_copy`, car une `va_list` est
consommée lorsqu'elle est parcourue. Le tester utilise donc plusieurs copies :
une pour `vprintf`, une pour `ft_vprintf` et une pour afficher les arguments
dans les logs.

La structure `t_tester_format` est utilisée pour relire le format lors de
l'écriture des logs :

```c
typedef struct s_tester_format
{
	int		width_is_star;
	int		star_width;
	int		precision_is_star;
	int		star_precision;
	char	specifier;
}	t_tester_format;
```

Elle mémorise les largeurs et précisions dynamiques passées avec `*`, ainsi que
le spécificateur final. Cela permet d'afficher clairement les arguments
réellement utilisés par le test, y compris ceux qui servent uniquement au
formatage.

Les tests sont séparés par conversion dans le dossier `tests/`. Cette
organisation rend le tester simple à compléter : pour ajouter un cas, il suffit
d'ajouter un appel à `ft_tester` dans le fichier correspondant.

## Utilité du tester

Le tester sert de filet de vérification pendant le développement de
`ft_printf`. Il permet de lancer rapidement un grand nombre de cas et de repérer
les écarts avec `printf` sans écrire un programme de test différent à chaque
modification.

Il reste toutefois un outil d'aide. Il ne remplace pas les tests manuels, la
lecture du sujet ni la capacité à expliquer son implémentation pendant
l'évaluation.

## Contraintes techniques

- Le tester est écrit en C.
- La compilation se fait avec `cc`, `-Wall`, `-Wextra` et `-Werror`.
- Le `Makefile` fournit les règles `all`, `clean`, `fclean` et `re`.
- Le tester compile la bibliothèque `libftprintf.a` située dans le dossier
  parent.
- Les sorties sont capturées avec `pipe`, `dup`, `dup2` et `read`.
- Les arguments variadiques sont manipulés avec `va_start`, `va_copy`,
  `va_arg` et `va_end`.

## Ressources

- `man 3 printf`
- `man 3 vprintf`
- `man 3 stdarg`
- `man 2 pipe`
- `man 2 dup`
- `man 2 dup2`
- `man 2 read`
- `man 2 write`
- Documentation de la GNU C Library sur les sorties formatées
- cppreference : `printf`, `vprintf` et `stdarg.h`

### Utilisation de l'IA

L'IA a été utilisée pour relire les exigences du sujet mais elle
n'a pas été utilisée comme substitut à la compréhension du code : chaque choix
d'implémentation doit pouvoir être expliqué, testé et défendu pendant
l'évaluation.
