*Cette activité a été créée dans le cadre du programme 42 par Victor*

# Printf Tester

## Description

Le projet **Printf Tester** est un programme de tests conçu pour vérifier le comportement de `ft_printf` en le comparant directement à la fonction standard `printf`.

L'objectif principal est de pouvoir lancer rapidement une grande quantité de tests, repérer les différences d'affichage, vérifier les valeurs de retour et obtenir des logs lisibles en cas d'erreur.

Ce tester n'a pas pour but de remplacer la correction officielle du projet.  
Il sert surtout d'outil personnel pour gagner du temps pendant le développement, détecter les régressions et tester les cas limites plus facilement.

La fonction principale utilisée par les fichiers de tests est :

```c
int ft_tester(char type_test, const char *format, ...);
```

Elle prend un type de test, une chaîne de format et les arguments associés, puis compare le résultat obtenu avec `printf` et avec `ft_printf`.

---

## Fonctionnalités

### Comparaison automatique

Pour chaque test, le tester compare :

`printf` : la fonction standard de la libc

`ft_printf` : la fonction recodée dans le projet

Le test est considéré comme réussi uniquement si :

- la sortie affichée est identique ;
- la taille de sortie est identique ;
- la valeur de retour est identique.

Si une différence est détectée, le test est marqué comme échoué et les détails sont écrits dans un fichier de log.

### Conversions testées

Le tester peut être utilisé pour vérifier les conversions principales du projet `printf` :

`%c` : caractères

`%s` : chaînes de caractères

`%p` : pointeurs

`%d` : entiers signés

`%i` : entiers signés

`%u` : entiers non signés

`%x` : hexadécimal en minuscules

`%X` : hexadécimal en majuscules

`%%` : caractère `%`

`%f` : conversion flottante personnelle, si elle est présente dans le projet

### Gestion des formats

Le tester permet également de vérifier plusieurs éléments de formatage :

`+` : signe toujours affiché

`-` : alignement à gauche

`0` : remplissage avec des zéros

` ` : espace avant les nombres positifs

`#` : forme alternative

`width` : largeur minimale

`.` : précision

`*` : largeur ou précision passée en argument

Ces cas sont utiles pour vérifier le comportement exact de `ft_printf`, surtout lorsque plusieurs flags sont combinés.

---

## Utilisation

### Compilation

Le tester se compile avec le Makefile du projet.

Commande principale :

```bash
make
```

Selon l'organisation du projet, cette commande doit compiler `ft_printf`, les fichiers du tester et générer un exécutable de test.

Commandes généralement disponibles :

`make` : compile le projet

`make all` : équivalent à `make`

`make clean` : supprime les fichiers objets

`make fclean` : supprime les fichiers objets, l'exécutable et les fichiers générés

`make re` : recompile entièrement le projet

Flags de compilation recommandés :

`-Wall`

`-Wextra`

`-Werror`

Compilateur utilisé :

`cc`

---

## Lancer les tests

Après compilation, lancer l'exécutable du tester :

```bash
./tester
```

Le programme exécute les séries de tests définies dans les fichiers `ft_test_*.c`.

Chaque fonction de test est généralement dédiée à une conversion précise.  
Par exemple :

```c
ft_test_s();
```

permet de lancer les tests liés à la conversion `%s`.

À la fin d'une série, le tester affiche un résumé du nombre de tests réussis et échoués :

```text
%s
SUCCED TESTS : 262
FAILED TESTS : 0
```

Le nombre exact dépend de la conversion testée et du nombre de cas présents dans le fichier.

---

## Fichiers de logs

Le tester génère deux fichiers de logs :

```text
SUCCED_LOG.txt
FAILED_LOG.txt
```

### `SUCCED_LOG.txt`

Ce fichier contient les tests réussis.

Il permet de garder une trace des cas déjà validés, mais il peut devenir assez long si beaucoup de tests sont lancés.

### `FAILED_LOG.txt`

Ce fichier contient les tests échoués.

C'est le fichier le plus important à consulter lorsqu'un test ne passe pas.

Pour chaque échec, le log indique :

- la conversion testée ;
- le format utilisé ;
- les arguments envoyés ;
- la sortie de `printf` ;
- la valeur de retour de `printf`;
- la sortie de `ft_printf` ;
- la valeur de retour de `ft_printf`.

Exemple de lecture :

```text
%s : TEST FAILED
FORMAT        : |%10.3s|
ARGUMENT(S)   : |Hello42|
PRINTF()      : |       Hel|
RETURN VALUE  : 10
FT_PRINT()    : |Hel|
RETURN VALUE  : 3
```

Dans cet exemple, `ft_printf` n'a pas respecté la largeur minimale du format.

---

## Ajouter un test

Pour ajouter un test, il suffit d'appeler `ft_tester` dans le fichier correspondant à la conversion.

Exemple simple :

```c
count += ft_tester('s', "%s", "Hello42");
```

Exemple avec une largeur :

```c
count += ft_tester('s', "%10s", "Hello42");
```

Exemple avec une précision :

```c
count += ft_tester('s', "%.3s", "Hello42");
```

Exemple avec `*` :

```c
count += ft_tester('s', "%*.*s", 10, 3, "Hello42");
```

Le premier argument correspond au type de test affiché dans les logs.

Par exemple :

```c
ft_tester('s', "%s", "Hello42");
```

affichera un test associé à `%s`.

Après avoir ajouté des tests, il faut penser à mettre à jour le total utilisé pour calculer le nombre de tests échoués :

```c
ft_putnbr_fd(262 - count, 1);
```

Si le nombre total de tests n'est pas mis à jour, le résumé affiché à la fin ne correspondra plus au nombre réel de tests exécutés.

---

## Conseils d'utilisation

### Nettoyer les logs avant un nouveau lancement

Les logs sont ajoutés à la fin des fichiers existants.  
Avant de relancer une série complète, il est donc conseillé de supprimer les anciens logs :

```bash
rm -f SUCCED_LOG.txt FAILED_LOG.txt
```

Cela permet d'éviter de mélanger les anciens résultats avec les nouveaux.

### Commencer par les logs d'échec

Lorsqu'un problème apparaît, il est préférable de lire d'abord :

```bash
cat FAILED_LOG.txt
```

ou :

```bash
less FAILED_LOG.txt
```

Le fichier `SUCCED_LOG.txt` est utile pour vérifier les cas validés, mais il est moins important pendant le debug.

### Tester par conversion

Pendant le développement, il est plus simple de tester une seule conversion à la fois.

Par exemple, si la conversion `%s` pose problème, il vaut mieux lancer seulement `ft_test_s()` plutôt que toutes les conversions.  
Cela rend les logs plus courts et les erreurs plus faciles à comprendre.

---

## Limitations connues

Ce tester compare le comportement de `ft_printf` avec celui de `printf` sur la machine utilisée.

Certains comportements peuvent varier légèrement selon l'environnement, notamment pour :

- l'affichage des pointeurs `NULL` ;
- certains cas non définis ou invalides ;
- les formats volontairement incomplets ;
- la conversion `%f`, si elle est ajoutée comme extension personnelle.

Le tester est donc surtout fiable pour les formats valides et les cas attendus par le sujet du projet.

Il faut également faire attention à la taille du buffer interne utilisé pour capturer les sorties.  
Les tests produisant une très grande sortie peuvent dépasser cette limite et ne sont pas le cas d'utilisation principal du tester.

---

## Ressources

Documentation utile pour comprendre les comportements testés :

- `man 3 printf`
- `man 3 stdarg`
- `man 2 pipe`
- `man 2 dup`
- `man 2 dup2`
- `man 2 read`
- `man 2 write`
- documentation sur les fonctions variadiques en C
- documentation sur les fichiers de logs et les redirections de sortie

### Utilisation de l'IA

L'IA a été utilisée comme outil d'explication et d'accompagnement, notamment pour :

- reformuler les explications pour les orienter vers l'utilisation du tester ;
- identifier les sections utiles pour expliquer le lancement, les logs et l'ajout de nouveaux tests.
