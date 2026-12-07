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

// Fonction qui prend en paramètre le nom du fichier.
// Elle permet de saisir 10 nouveaux véhicules et de les ajouter à la fin du fichier.
// Elle ne retourne aucune valeur.
void ajouterVehicules(char nomFichier[])
{
    // FILE *f permet de manipuler le fichier
    FILE *f;
    Vehicule v;
    int i;

    // "a" signifie append : ouverture en mode ajout
    // Les nouvelles données seront écrites à la fin du fichier
    // sans supprimer les données déjà présentes
    f = fopen(nomFichier, "a");   

    // Vérification que le fichier a bien été ouvert
    if (f == NULL) {
        printf("Erreur : impossible d'ecrire dans %s\n", nomFichier);
        return;
    }

    // La boucle permet de saisir les 10 nouveaux véhicules
    for (i = 0; i < NB_NOUVEAUX; i++) {
        printf("\n--- Vehicule %d/%d ---\n", i + 1, NB_NOUVEAUX);
        printf("Immatriculation (ex : VE051) : ");
        scanf("%s", v.immat);

        printf("Categorie (Citadine, Berline, Utilitaire, Poids lourd) : ");
        // L'espace avant %[^\n] permet d'ignorer les espaces et retours à la ligne précédents
        // %[^\n] permet de lire toute la ligne jusqu'au retour à la ligne
        // Cela permet de saisir une catégorie contenant un espace
        scanf(" %[^\n]", v.categorie);   

        printf("Anciennete (annees) : ");
        // %d permet de saisir un entier
        // & indique l'adresse de la variable pour que scanf puisse y stocker la valeur
        scanf("%d", &v.anciennete);

        printf("Kilometrage (milliers de km, avec un point : 125.4) : ");
        // %f permet de saisir un nombre décimal
        // & indique l'adresse de la variable
        scanf("%f", &v.km);

        printf("Consommation (L/100 km, avec un point : 5.2) : ");
        scanf("%f", &v.conso);

        printf("Cout annuel d'entretien (euros) : ");
        scanf("%d", &v.entretien);

        printf("Etat general (1 a 10) : ");
        scanf("%d", &v.etat);


        // fprintf fonctionne comme printf mais écrit dans le fichier
        // %s correspond à du texte
        // %d correspond à un entier
        // %.1f correspond à un nombre décimal avec 1 chiffre après la virgule
        // Les virgules servent à séparer les informations dans le fichier CSV
        // \n permet de passer à la ligne
        fprintf(f, "\n%s,%s,%d,%.1f,%.1f,%d,%d",
                v.immat, v.categorie, v.anciennete,
                v.km, v.conso, v.entretien, v.etat);
    }

    // On ferme le fichier après avoir terminé les écritures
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
    ajouterVehicules("flotte50.csv");


    // On relit le fichier pour récupérer les nouveaux véhicules ajoutés
    // et mettre à jour le tableau flotte ainsi que le nombre n
    n = lireFichier("flotte50.csv", flotte);
    printf("\n===== Fichier mis a jour =====");

    // On affiche le contenu du fichier après l'ajout des nouveaux véhicules
    afficher(flotte, n);

    return 0;
}
