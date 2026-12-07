#include <stdio.h>
#include <string.h> 

#define MAX 100          
#define NB_NOUVEAUX 10   

#define ANCIENNETE_MAX 30      
#define KM_MAX         1000    
#define CONSO_MIN      1      
#define CONSO_MAX      60     
#define ENTRETIEN_MAX  10000  


typedef struct vehicule {
    char  immat[10];
    char  categorie[20];
    int   anciennete;
    float km;
    float conso;
    int   entretien;
    int   etat;
} Vehicule;


// Fonction qui prend en paramètre le nom du fichier et un tableau de véhicules.
// Elle lit les données du fichier, les stocke dans le tableau et retourne le nombre de véhicules lus.
int lireFichier(char nomFichier[], Vehicule tab[])
{
    // FILE *f permet de manipuler un fichier ouvert
    FILE *f;
    char ligne[200];   
    int n = 0;

    // fopen permet d'ouvrir un fichier
    // "r" signifie que l'on ouvre le fichier en mode lecture
    f = fopen(nomFichier, "r");

    // Si le fichier ne s'ouvre pas, fopen renvoie NULL
    if (f == NULL) {
        printf("Erreur : fichier %s introuvable\n", nomFichier);
        return 0;
    }

    // fgets permet de lire une ligne du fichier
    // Ici, on lit la première ligne qui contient les titres des colonnes
    // afin de ne pas la considérer comme un véhicule
    fgets(ligne, 200, f);   

    // fscanf permet de lire les données directement depuis le fichier
    // %[^,] permet de lire du texte jusqu'à rencontrer une virgule
    // %d permet de lire un entier
    // %f permet de lire un nombre décimal
    // Les virgules dans le format correspondent aux virgules du fichier CSV
    // == 7 vérifie que les 7 informations ont bien été lues
    // La boucle continue tant qu'il reste de la place dans le tableau
    // et que les 7 informations sont correctement lues
    while (n < MAX && fscanf(f, " %[^,],%[^,],%d,%f,%f,%d,%d",
                             tab[n].immat, tab[n].categorie,
                             &tab[n].anciennete, &tab[n].km, &tab[n].conso,
                             &tab[n].entretien, &tab[n].etat) == 7) {
        n++;
    }

    // fclose permet de fermer le fichier après son utilisation
    fclose(f);
    return n;
}


// Fonction qui prend en paramètre un tableau de véhicules et leur nombre.
// Elle affiche les informations de chaque véhicule à l'écran et ne retourne aucune valeur.
void afficher(Vehicule tab[], int n)
{
    int i;

    // %-8s permet d'afficher du texte aligné à gauche sur 8 caractères
    // %10s permet d'afficher du texte aligné à droite sur 10 caractères
    // Ces formats permettent d'aligner les colonnes du tableau
    printf("\n%-8s %-12s %10s %13s %8s %10s %5s\n",
           "Immat.", "Categorie", "Anciennete", "Km (milliers)",
           "Conso", "Entretien", "Etat");

    // La boucle parcourt tous les véhicules du tableau
    // i correspond à l'indice du véhicule affiché
    for (i = 0; i < n; i++) {
        // %.1f permet d'afficher un nombre décimal avec 1 chiffre après la virgule
        // %-8s permet d'aligner le texte à gauche
        // Les autres formats permettent d'aligner les données dans les colonnes
        printf("%-8s %-12s %10d %13.1f %8.1f %10d %5d\n",
               tab[i].immat, tab[i].categorie, tab[i].anciennete,
               tab[i].km, tab[i].conso, tab[i].entretien, tab[i].etat);
    }
    printf("--> %d vehicules\n", n);
}

// Fonction qui prend en paramètre un message et deux limites (minimum et maximum).
// Elle demande la saisie d'un nombre entier, vérifie sa validité et retourne la valeur saisie.
int saisirEntier(char message[], int min, int max)
{
    int x;          // Variable qui stocke le nombre entier saisi
    int lu;         // Indique si scanf a réussi à lire un entier
    int c;          // Permet de récupérer les caractères restants dans la saisie
    int valide = 0; // Indique si la saisie est correcte (0 = faux, 1 = vrai)

    // Tant que la saisie n'est pas valide, on redemande une valeur
    while (valide == 0) {
        printf("%s", message);

        // scanf retourne 1 si un entier a bien été lu
        lu = scanf("%d", &x);

        // getchar récupère le caractère suivant dans la saisie
        c = getchar();

        // Vérifie qu'un entier a été lu et que la ligne est terminée
        if (lu == 1 && c == '\n') {

            // Vérifie que le nombre est compris entre les deux limites
            if (x >= min && x <= max)
                valide = 1;
            else
                printf("  Erreur : la valeur doit etre entre %d et %d.\n", min, max);
        } else {

            printf("  Erreur : il faut saisir un nombre entier (sans lettre, ni virgule, ni point).\n");

            // Vide les caractères restants jusqu'à la fin de la ligne
            while (c != '\n' && c != EOF)
                c = getchar();
        }
    }

    // Retourne le nombre entier validé
    return x;
}


// Fonction qui prend en paramètre un message et deux limites (minimum et maximum).
// Elle demande la saisie d'un nombre décimal, vérifie sa validité et retourne la valeur saisie.
float saisirReel(char message[], float min, float max)
{
    float x;        // Variable qui stocke le nombre décimal saisi
    int lu;         // Indique si scanf a réussi à lire un nombre
    int c;          // Permet de récupérer les caractères restants dans la saisie
    int valide = 0; // Indique si la saisie est correcte (0 = faux, 1 = vrai)

    // Tant que la saisie n'est pas valide, on redemande une valeur
    while (valide == 0) {
        printf("%s", message);

        // scanf lit un nombre décimal et le stocke dans x
        lu = scanf("%f", &x);
        
        // Récupère le caractère suivant dans la saisie
        c = getchar();
        
        // Vérifie que le nombre a été lu et que la ligne est terminée
        if (lu == 1 && c == '\n') {

            // Vérifie que le nombre est compris entre les deux limites
            if (x >= min && x <= max)
                valide = 1;
            else
                printf("  Erreur : la valeur doit etre entre %.0f et %.0f.\n", min, max);
        } else {

            printf("  Erreur : il faut saisir un nombre avec un POINT et non une virgule (ex : 12.5).\n");

            // Vide les caractères restants jusqu'à la fin de la ligne
            while (c != '\n' && c != EOF)
                c = getchar();
        }
    }

    // Retourne le nombre décimal validé
    return x;
}


// Fonction qui prend en paramètre le nom du fichier, un tableau de véhicules et le nombre de véhicules existants.
// Elle permet de saisir 10 nouveaux véhicules, vérifie leurs informations et les ajoute dans le fichier CSV.
// Elle ne retourne aucune valeur.
void ajouterVehicules(char nomFichier[], Vehicule tab[], int n)
{
    FILE *f;     // Pointeur permettant de manipuler le fichier
    int i, j;    // Variables utilisées pour parcourir les véhicules
    int k;       // Indice du véhicule actuellement ajouté dans le tableau
    int c;       // Permet de récupérer les caractères restants dans la saisie
    int choix;   // Stocke le choix de catégorie du véhicule
    int valide;  // Indique si l'immatriculation est valide
    int doublon; // Indique si l'immatriculation existe déjà

    // Vérifie que le tableau possède suffisamment de places pour les 10 nouveaux véhicules
    if (n + NB_NOUVEAUX > MAX) {
        printf("Erreur : plus assez de place dans le tableau (%d vehicules max)\n", MAX);
        return;
    }

    // Ouvre le fichier en mode ajout pour écrire à la fin sans supprimer les données existantes
    f = fopen(nomFichier, "a");

    // Vérifie que le fichier a bien été ouvert
    if (f == NULL) {
        printf("Erreur : impossible d'ecrire dans %s\n", nomFichier);
        return;
    }

    // Boucle permettant de saisir les 10 nouveaux véhicules
    for (i = 0; i < NB_NOUVEAUX; i++) {

        // Calcule l'indice du nouveau véhicule dans le tableau
        k = n + i;

        printf("\n--- Vehicule %d/%d ---\n", i + 1, NB_NOUVEAUX);

        // La saisie de l'immatriculation est répétée jusqu'à obtenir une valeur valide
        valide = 0;
        while (valide == 0) {
            printf("Immatriculation (VE + 3 chiffres, ex : VE051) : ");

            // %9s limite la saisie à 9 caractères maximum
            scanf("%9s", tab[k].immat);

            // Récupère le caractère suivant pour vérifier la fin de saisie
            c = getchar();

            // Vérifie si des caractères supplémentaires ont été saisis
            if (c != '\n') {
                printf("  Erreur : saisie trop longue ou contenant un espace.\n");

                // Vide les caractères restants jusqu'à la fin de la ligne
                while (c != '\n' && c != EOF)
                    c = getchar();
            }

            // Vérifie que l'immatriculation commence par VE,
            // contient exactement 3 chiffres et se termine correctement (\0)
            else if (!(tab[k].immat[0] == 'V' && tab[k].immat[1] == 'E'
                       && tab[k].immat[2] >= '0' && tab[k].immat[2] <= '9'
                       && tab[k].immat[3] >= '0' && tab[k].immat[3] <= '9'
                       && tab[k].immat[4] >= '0' && tab[k].immat[4] <= '9'
                       && tab[k].immat[5] == '\0')) {
                printf("  Erreur : format attendu = VE suivi de 3 chiffres, en majuscules (ex : VE051).\n");
            }

            else {
                // On vérifie que l'immatriculation n'existe pas déjà dans le tableau
                doublon = 0;
                for (j = 0; j < k; j++) {

                    // strcmp compare deux chaînes de caractères
                    // Si le résultat est égal à 0, les deux immatriculations sont identiques
                    if (strcmp(tab[j].immat, tab[k].immat) == 0)
                        doublon = 1;
                }

                // Si l'immatriculation existe déjà, on refuse la saisie
                if (doublon == 1)
                    printf("  Erreur : cette immatriculation existe deja.\n");
                else
                    valide = 1;
            }
        }

        // Affiche les différentes catégories disponibles
        printf("Categories : 1 = Citadine, 2 = Berline, 3 = Utilitaire, 4 = Poids lourd\n");

        // Demande un choix compris entre 1 et 4
        choix = saisirEntier("Categorie (1 a 4) : ", 1, 4);

        // Selon le choix, copie le nom de la catégorie dans la structure
        // strcpy permet de copier une chaîne de caractères dans une autre
        if (choix == 1)
            strcpy(tab[k].categorie, "Citadine");
        else if (choix == 2)
            strcpy(tab[k].categorie, "Berline");
        else if (choix == 3)
            strcpy(tab[k].categorie, "Utilitaire");
        else
            strcpy(tab[k].categorie, "Poids lourd");

        // Demande les autres informations du véhicule
        // Les fonctions saisirEntier et saisirReel vérifient les valeurs saisies avant de les enregistrer dans le tableau
        tab[k].anciennete = saisirEntier("Anciennete (annees) : ", 0, ANCIENNETE_MAX);
        tab[k].km         = saisirReel("Kilometrage (milliers de km, ex : 125.4) : ", 0, KM_MAX);
        tab[k].conso      = saisirReel("Consommation (L/100 km, ex : 5.2) : ", CONSO_MIN, CONSO_MAX);
        tab[k].entretien  = saisirEntier("Cout annuel d'entretien (euros) : ", 0, ENTRETIEN_MAX);
        tab[k].etat       = saisirEntier("Etat general (1 a 10) : ", 1, 10);

        // Écrit les informations du nouveau véhicule à la fin du fichier CSV
        // fprintf fonctionne comme printf mais écrit directement dans le fichier
        fprintf(f, "\n%s,%s,%d,%.1f,%.1f,%d,%d",
                tab[k].immat, tab[k].categorie, tab[k].anciennete,
                tab[k].km, tab[k].conso, tab[k].entretien, tab[k].etat);
    }

    // Ferme le fichier après avoir terminé les ajouts
    fclose(f);
}
// Code principale du programme.
// Il lit le fichier initial, affiche les véhicules, permet d'en ajouter 10,
// puis relit et affiche le fichier mis à jour.
int main()
{
    // Tableau pouvant contenir jusqu'à MAX véhicules
    Vehicule flotte[MAX];   
    int n;


    // On lit le fichier initial et on récupère le nombre de véhicules lus
    // Ce nombre est stocké dans n
    n = lireFichier("flotte50.csv", flotte);
    printf("===== Fichier initial =====");

    // On affiche les véhicules présents dans le fichier au départ
    afficher(flotte, n);


    // On ajoute 10 véhicules à la fin du fichier CSV
    ajouterVehicules("flotte50.csv", flotte, n);


    // On relit le fichier pour récupérer les nouveaux véhicules ajoutés
    // et mettre à jour le tableau flotte ainsi que le nombre n
    n = lireFichier("flotte50.csv", flotte);
    printf("\n===== Fichier mis a jour =====");

    // On affiche le contenu du fichier après l'ajout des nouveaux véhicules
    afficher(flotte, n);

    return 0;
}
