# Gestion-d-une-bibliotheque-universitaire

*Les livres et les emprunts sont sauvegardés dans deux fichiers binaires.*

## Fichier source

- `gestion_bibliotheque.c`

## Compilation et exécution

```
gcc gestion_bibliotheque.c -o gestion_bibliotheque
./gestion_bibliotheque
```

Bibliothèques utilisées : `stdio.h`, `stdlib.h`, `string.h`.

## Structures utilisées

```c
typedef struct { int j; int m; int a; } Date;

typedef enum { EN_COURS = 1, RENDU } Etat;

typedef struct {
    int code;
    char titre[100];
    char auteur[100];
    int annee;
    int nbExemplaires;   // exemplaires disponibles
} Livre;

typedef struct {
    int numero;
    int codeLivre;
    char nomEtudiant[100];
    Date dateEmprunt;
    Date dateRetour;     // date de retour prévue
    Etat etat;           // EN_COURS ou RENDU
} Emprunt;
```

## Fonctionnalités

| Choix | Fonctionnalité |
|-------|----------------|
| 1 | Ajouter un livre |
| 2 | Afficher tous les livres |
| 3 | Rechercher un livre par code ou par titre |
| 4 | Modifier les informations d'un livre |
| 5 | Supprimer un livre |
| 6 | Emprunter un livre |
| 7 | Retourner un livre |
| 8 | Afficher les livres disponibles |
| 9 | Afficher les emprunts en cours |
| 0 | Quitter |

## Fonctionnement

- **Emprunt** : le livre doit exister et avoir au moins un exemplaire disponible. Le numéro d'emprunt est généré automatiquement. Le nombre d'exemplaires disponibles diminue de 1.
- **Retour** : on donne le numéro de l'emprunt. L'état passe à `RENDU` et le nombre d'exemplaires disponibles augmente de 1.
- **Recherche par titre** : on peut saisir une partie du titre, sans tenir compte des majuscules et minuscules.
- **Dates** : saisies sous la forme `jj/mm/aaaa` et vérifiées (mois, nombre de jours, années bissextiles). La date de retour prévue ne peut pas être avant la date d'emprunt.
- **Suppression** : un livre qui a un emprunt en cours ne peut pas être supprimé. Le code d'un livre ne peut pas être modifié.

## Sauvegarde

- `livres.bin` : la liste des livres.
- `emprunts.bin` : la liste des emprunts (en cours et rendus).
- Les fichiers sont créés automatiquement, mis à jour après chaque modification et chargés au démarrage.

## Limites

- Maximum 100 livres et 500 emprunts (`MAX_LIVRES` et `MAX_EMPRUNTS`).
- Les champs texte sont limités à 99 caractères.
- Les dates sont saisies par l'utilisateur (le programme n'utilise pas la date du système).
- Si un livre est supprimé, ses anciens emprunts déjà rendus restent dans le fichier des emprunts.
