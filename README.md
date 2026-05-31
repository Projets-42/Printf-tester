*Cette activité a été créée dans le cadre du programme 42 par Victor.*

# Printf tester

## Description

`Printf-tester` est un programme de test conçu pour vérifier le comportement
d'une implémentation de `ft_printf`.

Son objectif est de comparer, pour une série de formats et d'arguments, la
sortie produite par la fonction standard C `printf` avec celle produite par la
fonction testée. Le tester compare aussi les valeurs de retour, car `printf` et
`ft_printf` doivent renvoyer le nombre de caractères affichés.

Pour faire cette comparaison avec des arguments variadiques déjà préparés, le
tester utilise `vprintf` côté fonction standard, et `ft_vprintf` côté projet
testé.

Les conversions testées sont :

| Spécificateur | Sortie testée |
| --- | --- |
| `%c` | Un caractère |
| `%s` | Une chaîne de caractères |
| `%p` | Une adresse de pointeur en hexadécimal |
| `%d` | Un entier décimal signé |
| `%i` | Un entier décimal signé |
| `%u` | Un entier décimal non signé |
| `%x` | Un entier hexadécimal non signé, en minuscules |
| `%X` | Un entier hexadécimal non signé, en majuscules |
| `%f` | Un nombre flottant décimal |
| `%%` | Un signe pourcentage |

Les tests couvrent aussi plusieurs options de formatage : flags, largeur de
champ, précision, largeur et précision dynamiques avec `*`, ainsi que certains
cas limites comme les valeurs nulles, `INT_MIN`, `INT_MAX` ou les pointeurs
nuls.

Ce tester utilise directement la fonction suivante :

```c
int ft_vprintf(const char *format, va_list *arg);
```

Cette fonction n'est pas demandée par le sujet officiel de `ft_printf`. Elle a
été ajoutée dans ce projet pour permettre au tester de transmettre une
`va_list` déjà initialisée à l'implémentation testée. Si vous voulez utiliser ce
tester sur votre propre projet `ft_printf`, vous devrez donc créer une fonction
équivalente à `ft_vprintf` dans votre bibliothèque, ou adapter le tester à votre
interface.

## Instructions

Compiler le tester :

```sh
make
```

Cette commande compile d'abord la bibliothèque `libftprintf.a` située dans le
dossier parent, puis crée l'exécutable `tester`.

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
make c        # lance les tests de %c
make s        # lance les tests de %s
make p        # lance les tests de %p
make d        # lance les tests de %d
make i        # lance les tests de %i
make u        # lance les tests de %u
make x        # lance les tests de %x
make X        # lance les tests de %X
make f        # lance les tests de %f
make percent  # lance les tests de %%
```

Il est aussi possible d'appeler directement l'exécutable avec le spécificateur
voulu :

```sh
./tester d
./tester x
./tester %
```

Supprimer les fichiers objets :

```sh
make clean
```

Supprimer les fichiers objets, l'exécutable, la bibliothèque compilée dans le
dossier parent et les logs :

```sh
make fclean
```

Recompiler depuis zéro :

```sh
make re
```

Après l'exécution, le tester crée deux fichiers de log si nécessaire :

| Fichier | Contenu |
| --- | --- |
| `SUCCED_LOG.txt` | Tests réussis |
| `FAILED_LOG.txt` | Tests échoués |

Chaque entrée de log indique le format testé, les arguments utilisés, la sortie
de `printf`, la sortie de `ft_vprintf`, ainsi que les deux valeurs de retour.

## Algorithme et structures de données

Le tester est organisé autour de la fonction `ft_tester`, qui reçoit un format
et une liste d'arguments variadiques, puis exécute le même test en deux étapes.

1. La sortie standard est redirigée vers un pipe.
2. Le tester appelle `vprintf` avec une copie de la liste d'arguments. Cette
   fonction est la version variadique de `printf` qui reçoit directement une
   `va_list`.
3. La sortie produite par `printf` est lue dans un buffer.
4. La sortie standard est redirigée vers un second pipe.
5. Le tester appelle `ft_vprintf` avec une autre copie de la liste d'arguments.
   Elle joue le même rôle que `vprintf`, mais pour l'implémentation de
   `ft_printf` testée.
6. La sortie produite par `ft_vprintf` est lue dans un second buffer.
7. Les deux buffers, leurs tailles et les valeurs de retour sont comparés.
8. Le résultat du test est écrit dans `SUCCED_LOG.txt` ou `FAILED_LOG.txt`.

Cette approche permet de tester le comportement réel d'affichage sans modifier
l'implémentation de `ft_printf`. Les pipes servent à capturer exactement ce qui
aurait été écrit sur la sortie standard.

Les arguments variadiques sont dupliqués avec `va_copy`, car une `va_list` est
consommée lorsqu'elle est parcourue. Le tester utilise donc plusieurs copies :
une pour `vprintf`, une pour `ft_vprintf`, et une dernière pour écrire les
arguments dans les logs.

La structure `t_tester_format` sert uniquement à relire le format au moment de
l'écriture des logs :

```c
typedef struct s_tester_format
{
    int  width_is_star;
    int  star_width;
    int  precision_is_star;
    int  star_precision;
    char specifier;
}   t_tester_format;
```

Elle mémorise les largeurs et précisions dynamiques passées avec `*`, ainsi que
le spécificateur final. Cela permet d'afficher clairement les arguments utilisés
pendant le test, même lorsque certains arguments ne sont pas des valeurs à
imprimer mais des paramètres de formatage.

Les tests sont séparés par conversion dans le dossier `tests/`. Chaque fichier
appelle `ft_tester` avec une série de formats représentatifs. Cette séparation
rend le tester plus simple à compléter : pour ajouter de nouveaux cas, il suffit
d'ajouter des appels dans le fichier correspondant, ou de créer un nouveau
fichier de test si une nouvelle conversion est prise en charge.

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
    └── fonctions utilitaires utilisées par le tester et les logs
```

## Ressources

- `man 3 printf`
- `man 3 stdarg`
- `man 2 pipe`
- `man 2 dup`
- `man 2 dup2`
- `man 2 read`
- `man 2 write`
- Documentation de la GNU C Library : fonctions de sortie formatée
- cppreference : `printf`, `vprintf`, `stdarg.h`

## Utilisation de l'IA

L'IA a été utilisée pour relire les exigences du sujet PDF, vérifier les
sections obligatoires du `README.md`, et aider à formuler une description claire
du fonctionnement du tester. Elle n'a pas été utilisée comme remplacement de la
compréhension du code : le fonctionnement de `va_list`, des pipes, de `dup2` et
de la comparaison avec `printf` doit rester compris, testé et défendu par
l'étudiant pendant l'évaluation.
