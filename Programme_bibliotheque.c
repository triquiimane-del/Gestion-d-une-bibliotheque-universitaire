#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIVRES 100
#define MAX_EMPRUNTS 500

// ===== Structures =====
typedef struct {
    int j;
    int m;
    int a;
} Date;

typedef enum {
    EN_COURS = 1,
    RENDU
} Etat;

typedef struct {
    int code;
    char titre[100];
    char auteur[100];
    int annee;
    int nbExemplaires;   // nombre d'exemplaires disponibles
} Livre;

typedef struct {
    int numero;
    int codeLivre;
    char nomEtudiant[100];
    Date dateEmprunt;
    Date dateRetour;     // date de retour prevue
    Etat etat;
} Emprunt;

// ===== Prototypes =====
void viderBuffer();
int lireEntier(int *x);
int lireTexte(char t[]);
int lireDate(Date *d);
int estBissextile(int a);
int joursDansMois(int m, int a);
int dateValide(Date d);
int comparerDates(Date d1, Date d2);
void afficherDate(Date d);
char minuscule(char c);
void enMinuscules(char dest[], char src[]);

int rechercherLivreParCode(Livre tab[], int n, int code);
int rechercherEmprunt(Emprunt tab[], int n, int numero);
int livreEstEmprunte(Emprunt tab[], int n, int code);
int prochainNumero(Emprunt tab[], int n);

void afficherLivre(Livre l);
void ajouterLivre(Livre tab[], int *n);
void afficherLivres(Livre tab[], int n);
void rechercherLivre(Livre tab[], int n);
void modifierLivre(Livre tab[], int n);
void supprimerLivre(Livre tab[], int *n, Emprunt emprunts[], int nbE);
void emprunterLivre(Livre livres[], int nbL, Emprunt emprunts[], int *nbE);
void retournerLivre(Livre livres[], int nbL, Emprunt emprunts[], int nbE);
void afficherLivresDisponibles(Livre tab[], int n);
void afficherEmpruntsEnCours(Emprunt emprunts[], int nbE, Livre livres[], int nbL);

void sauvegarderLivres(Livre tab[], int n);
void sauvegarderEmprunts(Emprunt tab[], int n);
void chargerLivres(Livre tab[], int *n);
void chargerEmprunts(Emprunt tab[], int *n);

// ===== Fonctions de saisie =====

// Vider ce qui reste dans le buffer apres un scanf
void viderBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Lire un entier (retourne 1 si la saisie est correcte, 0 sinon)
int lireEntier(int *x) {
    int r = scanf("%d", x);
    if (r == EOF)
        exit(1);
    viderBuffer();
    return r == 1;
}

// Lire une chaine avec espaces (max 99 caracteres)
int lireTexte(char t[]) {
    int r = scanf(" %99[^\n]", t);
    if (r == EOF)
        exit(1);
    viderBuffer();
    return r == 1;
}

// Lire une date sous la forme jj/mm/aaaa
int lireDate(Date *d) {
    int r = scanf("%d/%d/%d", &d->j, &d->m, &d->a);
    if (r == EOF)
        exit(1);
    viderBuffer();
    if (r != 3 || !dateValide(*d)) {
        printf("Date invalide (format jj/mm/aaaa) !\n");
        return 0;
    }
    return 1;
}

// ===== Fonctions sur les dates =====
int estBissextile(int a) {
    return (a % 4 == 0 && a % 100 != 0) || (a % 400 == 0);
}

int joursDansMois(int m, int a) {
    switch (m) {
        case 2:
            if (estBissextile(a))
                return 29;
            return 28;
        case 4:
        case 6:
        case 9:
        case 11:
            return 30;
        default:
            return 31;
    }
}

int dateValide(Date d) {
    if (d.a < 1900 || d.a > 2200)
        return 0;
    if (d.m < 1 || d.m > 12)
        return 0;
    if (d.j < 1 || d.j > joursDansMois(d.m, d.a))
        return 0;
    return 1;
}

// Retourne <0 si d1 < d2, 0 si egales, >0 si d1 > d2
int comparerDates(Date d1, Date d2) {
    if (d1.a != d2.a)
        return d1.a - d2.a;
    if (d1.m != d2.m)
        return d1.m - d2.m;
    return d1.j - d2.j;
}

void afficherDate(Date d) {
    printf("%02d/%02d/%d", d.j, d.m, d.a);
}

// ===== Fonctions sur les chaines (recherche sans tenir compte de la casse) =====
char minuscule(char c) {
    if (c >= 'A' && c <= 'Z')
        return c + 32;
    return c;
}

void enMinuscules(char dest[], char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = minuscule(src[i]);
        i++;
    }
    dest[i] = '\0';
}

// ===== Fonctions de recherche =====

// Retourne la position du livre ou -1
int rechercherLivreParCode(Livre tab[], int n, int code) {
    int i;
    for (i = 0; i < n; i++) {
        if (tab[i].code == code)
            return i;
    }
    return -1;
}

// Retourne la position de l'emprunt ou -1
int rechercherEmprunt(Emprunt tab[], int n, int numero) {
    int i;
    for (i = 0; i < n; i++) {
        if (tab[i].numero == numero)
            return i;
    }
    return -1;
}

// Retourne 1 si le livre a un emprunt en cours
int livreEstEmprunte(Emprunt tab[], int n, int code) {
    int i;
    for (i = 0; i < n; i++) {
        if (tab[i].codeLivre == code && tab[i].etat == EN_COURS)
            return 1;
    }
    return 0;
}

// Numero du prochain emprunt (plus grand numero + 1)
int prochainNumero(Emprunt tab[], int n) {
    int i, max = 0;
    for (i = 0; i < n; i++) {
        if (tab[i].numero > max)
            max = tab[i].numero;
    }
    return max + 1;
}

// ===== Gestion des livres =====

void afficherLivre(Livre l) {
    printf("Code : %d\n", l.code);
    printf("Titre : %s\n", l.titre);
    printf("Auteur : %s\n", l.auteur);
    printf("Annee de publication : %d\n", l.annee);
    printf("Exemplaires disponibles : %d\n", l.nbExemplaires);
}

// Ajouter un livre
void ajouterLivre(Livre tab[], int *n) {
    Livre l;

    if (*n >= MAX_LIVRES) {
        printf("Bibliotheque pleine !\n");
        return;
    }

    printf("Code du livre : ");
    if (!lireEntier(&l.code)) {
        printf("Code invalide !\n");
        return;
    }

    if (rechercherLivreParCode(tab, *n, l.code) != -1) {
        printf("Code deja utilise !\n");
        return;
    }

    printf("Titre : ");
    if (!lireTexte(l.titre)) {
        printf("Saisie invalide !\n");
        return;
    }

    printf("Auteur : ");
    if (!lireTexte(l.auteur)) {
        printf("Saisie invalide !\n");
        return;
    }

    printf("Annee de publication : ");
    if (!lireEntier(&l.annee) || l.annee < 1 || l.annee > 2100) {
        printf("Annee invalide !\n");
        return;
    }

    printf("Nombre d'exemplaires disponibles : ");
    if (!lireEntier(&l.nbExemplaires) || l.nbExemplaires < 0) {
        printf("Nombre invalide !\n");
        return;
    }

    tab[*n] = l;
    (*n)++;

    sauvegarderLivres(tab, *n);

    printf("Livre ajoute avec succes !\n");
}

// Afficher tous les livres
void afficherLivres(Livre tab[], int n) {
    int i;

    if (n == 0) {
        printf("Il n'y a aucun livre.\n");
        return;
    }

    for (i = 0; i < n; i++) {
        printf("\n--- Livre %d ---\n", i + 1);
        afficherLivre(tab[i]);
    }
}

// Rechercher un livre par code ou par titre
void rechercherLivre(Livre tab[], int n) {
    int choix, code, pos, i, trouve = 0;
    char titre[100], t1[100], t2[100];

    printf("1. Rechercher par code\n");
    printf("2. Rechercher par titre\n");
    printf("Votre choix : ");

    if (!lireEntier(&choix)) {
        printf("Choix invalide !\n");
        return;
    }

    if (choix == 1) {
        printf("Code du livre : ");
        if (!lireEntier(&code)) {
            printf("Code invalide !\n");
            return;
        }

        pos = rechercherLivreParCode(tab, n, code);
        if (pos != -1) {
            printf("\n");
            afficherLivre(tab[pos]);
        } else {
            printf("Livre introuvable !\n");
        }
    }
    else if (choix == 2) {
        printf("Titre (ou une partie du titre) : ");
        if (!lireTexte(titre)) {
            printf("Saisie invalide !\n");
            return;
        }

        enMinuscules(t1, titre);

        for (i = 0; i < n; i++) {
            enMinuscules(t2, tab[i].titre);
            if (strstr(t2, t1) != NULL) {
                printf("\n");
                afficherLivre(tab[i]);
                trouve = 1;
            }
        }

        if (!trouve)
            printf("Aucun livre trouve !\n");
    }
    else {
        printf("Choix invalide !\n");
    }
}

// Modifier un livre (le code ne change pas)
void modifierLivre(Livre tab[], int n) {
    int code, pos;
    Livre l;

    printf("Code du livre a modifier : ");
    if (!lireEntier(&code)) {
        printf("Code invalide !\n");
        return;
    }

    pos = rechercherLivreParCode(tab, n, code);
    if (pos == -1) {
        printf("Livre introuvable !\n");
        return;
    }

    l.code = code;

    printf("Nouveau titre : ");
    if (!lireTexte(l.titre)) {
        printf("Saisie invalide !\n");
        return;
    }

    printf("Nouvel auteur : ");
    if (!lireTexte(l.auteur)) {
        printf("Saisie invalide !\n");
        return;
    }

    printf("Nouvelle annee de publication : ");
    if (!lireEntier(&l.annee) || l.annee < 1 || l.annee > 2100) {
        printf("Annee invalide !\n");
        return;
    }

    printf("Nouveau nombre d'exemplaires disponibles : ");
    if (!lireEntier(&l.nbExemplaires) || l.nbExemplaires < 0) {
        printf("Nombre invalide !\n");
        return;
    }

    // Tout est valide : on remplace
    tab[pos] = l;

    sauvegarderLivres(tab, n);

    printf("Modification effectuee !\n");
}

// Supprimer un livre
void supprimerLivre(Livre tab[], int *n, Emprunt emprunts[], int nbE) {
    int code, pos, i;

    printf("Code du livre a supprimer : ");
    if (!lireEntier(&code)) {
        printf("Code invalide !\n");
        return;
    }

    pos = rechercherLivreParCode(tab, *n, code);
    if (pos == -1) {
        printf("Livre introuvable !\n");
        return;
    }

    // On ne supprime pas un livre qui a un emprunt en cours
    if (livreEstEmprunte(emprunts, nbE, code)) {
        printf("Impossible : ce livre a un emprunt en cours !\n");
        return;
    }

    for (i = pos; i < *n - 1; i++)
        tab[i] = tab[i + 1];

    (*n)--;

    sauvegarderLivres(tab, *n);

    printf("Livre supprime !\n");
}

// ===== Gestion des emprunts =====

// Emprunter un livre
void emprunterLivre(Livre livres[], int nbL, Emprunt emprunts[], int *nbE) {
    int code, pos;
    Emprunt e;

    if (*nbE >= MAX_EMPRUNTS) {
        printf("Fichier des emprunts plein !\n");
        return;
    }

    printf("Code du livre : ");
    if (!lireEntier(&code)) {
        printf("Code invalide !\n");
        return;
    }

    pos = rechercherLivreParCode(livres, nbL, code);
    if (pos == -1) {
        printf("Livre introuvable !\n");
        return;
    }

    if (livres[pos].nbExemplaires <= 0) {
        printf("Aucun exemplaire disponible !\n");
        return;
    }

    printf("Nom de l'etudiant : ");
    if (!lireTexte(e.nomEtudiant)) {
        printf("Saisie invalide !\n");
        return;
    }

    printf("Date d'emprunt (jj/mm/aaaa) : ");
    if (!lireDate(&e.dateEmprunt))
        return;

    printf("Date de retour prevue (jj/mm/aaaa) : ");
    if (!lireDate(&e.dateRetour))
        return;

    if (comparerDates(e.dateRetour, e.dateEmprunt) < 0) {
        printf("La date de retour doit etre apres la date d'emprunt !\n");
        return;
    }

    e.numero = prochainNumero(emprunts, *nbE);
    e.codeLivre = code;
    e.etat = EN_COURS;

    emprunts[*nbE] = e;
    (*nbE)++;

    livres[pos].nbExemplaires--;

    sauvegarderLivres(livres, nbL);
    sauvegarderEmprunts(emprunts, *nbE);

    printf("Emprunt enregistre ! Numero d'emprunt : %d\n", e.numero);
}

// Retourner un livre
void retournerLivre(Livre livres[], int nbL, Emprunt emprunts[], int nbE) {
    int numero, posE, posL;

    printf("Numero de l'emprunt : ");
    if (!lireEntier(&numero)) {
        printf("Numero invalide !\n");
        return;
    }

    posE = rechercherEmprunt(emprunts, nbE, numero);
    if (posE == -1) {
        printf("Emprunt introuvable !\n");
        return;
    }

    if (emprunts[posE].etat != EN_COURS) {
        printf("Ce livre a deja ete retourne !\n");
        return;
    }

    posL = rechercherLivreParCode(livres, nbL, emprunts[posE].codeLivre);
    if (posL != -1)
        livres[posL].nbExemplaires++;

    emprunts[posE].etat = RENDU;

    sauvegarderLivres(livres, nbL);
    sauvegarderEmprunts(emprunts, nbE);

    printf("Livre retourne avec succes !\n");
}

// Afficher les livres disponibles
void afficherLivresDisponibles(Livre tab[], int n) {
    int i, trouve = 0;

    for (i = 0; i < n; i++) {
        if (tab[i].nbExemplaires > 0) {
            printf("\n");
            afficherLivre(tab[i]);
            trouve = 1;
        }
    }

    if (!trouve)
        printf("Aucun livre disponible.\n");
}

// Afficher les emprunts en cours
void afficherEmpruntsEnCours(Emprunt emprunts[], int nbE, Livre livres[], int nbL) {
    int i, pos, trouve = 0;

    for (i = 0; i < nbE; i++) {
        if (emprunts[i].etat == EN_COURS) {
            printf("\n--- Emprunt n %d ---\n", emprunts[i].numero);
            printf("Code du livre : %d\n", emprunts[i].codeLivre);

            pos = rechercherLivreParCode(livres, nbL, emprunts[i].codeLivre);
            if (pos != -1)
                printf("Titre : %s\n", livres[pos].titre);

            printf("Etudiant : %s\n", emprunts[i].nomEtudiant);

            printf("Date d'emprunt : ");
            afficherDate(emprunts[i].dateEmprunt);

            printf("\nDate de retour prevue : ");
            afficherDate(emprunts[i].dateRetour);

            printf("\nEtat : en cours\n");

            trouve = 1;
        }
    }

    if (!trouve)
        printf("Aucun emprunt en cours.\n");
}

// ===== Fichiers =====

void sauvegarderLivres(Livre tab[], int n) {
    FILE *f = fopen("livres.bin", "wb");

    if (f == NULL) {
        printf("Erreur d'ouverture du fichier livres.bin !\n");
        return;
    }

    fwrite(&n, sizeof(int), 1, f);
    fwrite(tab, sizeof(Livre), n, f);

    fclose(f);
}

void sauvegarderEmprunts(Emprunt tab[], int n) {
    FILE *f = fopen("emprunts.bin", "wb");

    if (f == NULL) {
        printf("Erreur d'ouverture du fichier emprunts.bin !\n");
        return;
    }

    fwrite(&n, sizeof(int), 1, f);
    fwrite(tab, sizeof(Emprunt), n, f);

    fclose(f);
}

void chargerLivres(Livre tab[], int *n) {
    FILE *f;

    *n = 0;

    f = fopen("livres.bin", "rb");
    if (f == NULL)
        return;   // le fichier n'existe pas encore

    if (fread(n, sizeof(int), 1, f) != 1 || *n < 0 || *n > MAX_LIVRES) {
        *n = 0;
        fclose(f);
        return;
    }

    if (fread(tab, sizeof(Livre), *n, f) != (size_t)*n)
        *n = 0;

    fclose(f);
}

void chargerEmprunts(Emprunt tab[], int *n) {
    FILE *f;

    *n = 0;

    f = fopen("emprunts.bin", "rb");
    if (f == NULL)
        return;

    if (fread(n, sizeof(int), 1, f) != 1 || *n < 0 || *n > MAX_EMPRUNTS) {
        *n = 0;
        fclose(f);
        return;
    }

    if (fread(tab, sizeof(Emprunt), *n, f) != (size_t)*n)
        *n = 0;

    fclose(f);
}

// ===== Programme principal =====
int main() {
    Livre livres[MAX_LIVRES];
    Emprunt emprunts[MAX_EMPRUNTS];
    int nbL = 0, nbE = 0;
    int choix;

    chargerLivres(livres, &nbL);
    chargerEmprunts(emprunts, &nbE);

    printf("Livres charges : %d\n", nbL);
    printf("Emprunts charges : %d\n", nbE);

    do {
        printf("\n===== GESTION DE LA BIBLIOTHEQUE =====\n1. Ajouter un livre\n2. Afficher tous les livres\n3. Rechercher un livre (code ou titre)\n4. Modifier un livre\n5. Supprimer un livre\n6. Emprunter un livre\n7. Retourner un livre\n8. Afficher les livres disponibles\n9. Afficher les emprunts en cours\n0. Quitter\n");
        printf("Votre choix : ");

        if (!lireEntier(&choix)) {
            printf("Choix invalide !\n");
            choix = -1;
            continue;
        }

        switch (choix) {
            case 1:
                ajouterLivre(livres, &nbL);
                break;

            case 2:
                afficherLivres(livres, nbL);
                break;

            case 3:
                rechercherLivre(livres, nbL);
                break;

            case 4:
                modifierLivre(livres, nbL);
                break;

            case 5:
                supprimerLivre(livres, &nbL, emprunts, nbE);
                break;

            case 6:
                emprunterLivre(livres, nbL, emprunts, &nbE);
                break;

            case 7:
                retournerLivre(livres, nbL, emprunts, nbE);
                break;

            case 8:
                afficherLivresDisponibles(livres, nbL);
                break;

            case 9:
                afficherEmpruntsEnCours(emprunts, nbE, livres, nbL);
                break;

            case 0:
                sauvegarderLivres(livres, nbL);
                sauvegarderEmprunts(emprunts, nbE);
                printf("Fin du programme.\n");
                break;

            default:
                printf("Choix invalide !\n");
        }

    } while (choix != 0);

    return 0;
}
