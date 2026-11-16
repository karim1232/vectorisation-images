#include <stdio.h>
#include <stdlib.h>
#include <string.h> 

#include "image.h"
#include "calcul_contour.h"
#include "robot.h"
#include "geometrie2d.h"
#include "simplifier_contour.h" 

//#define DEBUG
#define AFFICHAGE  // Pour désactiver tous les affichages, commentez cette ligne dans le fichier simplifier_contour.c.

int main(int argc, char **argv) {
    
    //Debut de la mesure du temps d'exécution
    // clock_t start_time = clock();
    if (argc != 4)
    {
        printf("Usage: %s <image.pbm> <d (seuil)> <mode de tracé (1 ou 2)>\n", argv[0]);
        return 1;
    }
    // Créer le nom de fichier de sortie en changeant l'extension
    char output_filename[256];
    strcpy(output_filename, argv[1]);
    // Supprimer le préfixe "IMAGES_TEST/" du chemin du fichier
    char *filename = strrchr(output_filename, '/');
    if (filename != NULL) 
    {
        filename++; // Passer le '/'
    } else 
    {
        filename = output_filename; // Pas de '/' trouvé, utiliser le chemin complet
    }
    char *dot = strrchr(filename, '.');
    double d = atof(argv[2]);
    int mode = atoi(argv[3]);
    if (mode != 1 && mode != 2) 
    {
        printf("Le mode de tracé doit être 1 ou 2.\n");
        return 1;
    }
    if (dot != NULL) {
        *dot = '\0'; // Supprimer l'extension
    }
    char result_path[256];
    snprintf(result_path, sizeof(result_path), "FICHIERS_EPS_RESULTATS_BEZIER3/%s_bezier3_mode%d_d%.2f.eps", filename, mode, d);
    char suffix[50];
    snprintf(suffix, sizeof(suffix), "_mode%d_d%.2f.eps", mode, d);
    strncat(output_filename, suffix, sizeof(output_filename) - strlen(output_filename) - 1);

    FILE *fich = fopen(result_path, "w");
    if (fich == NULL) {
        printf("Erreur lors de la création du fichier.\n");
        return 1;
    }
    #ifdef DEBUG
    printf("Lecture du fichier image pbm %s:\n\n", argv[1]);
    #endif

    // Lecture de l'image PBM
    Image I = lire_fichier_image(argv[1]);
    // Création d'une image masque pour le traitement des contours
    Image image_masque = creer_image_masque(I);
    Tableau_Point tab_de_points;

    // Initialisation des structures pour les courbes de Bézier
    Point A;
    A.x = -1;
    A.y = -1;
    Bezier3 v = {A, A, A, A};
    Liste_Bezier3 L_bez = creer_liste_Bezier3_vide();
    Liste_Bezier3 L_bez_1 = creer_liste_Bezier3_vide();

    #ifdef DEBUG
    printf("Calcul des contours:\n");
    #endif

    // Calcul des contours de l'image
    Liste_Point L = calcul_ens_contours(I, image_masque);

    #ifdef AFFICHAGE
    // Calcul du nombre de contours et de segments
    int nbre_contours = 0;
    int nbre_segments = calcul_nbre_segments(L, &nbre_contours);
    #endif
    
    // Si aucun contour n'est trouvé, on ferme le fichier et on quitte
    if (L.taille == 0) {
        fclose(fich);
        return 1;
    }

    // Conversion de la liste de points en tableau pour simplification
    tab_de_points = sequence_points_liste_vers_tableau(L);
    int somme = 0;

    // Parcours des points pour identifier les contours individuels
    for (int i = 0; i < tab_de_points.taille; i++) {
        if (tab_de_points.tab[i].x == -1 && tab_de_points.tab[i].y == -1) 
        {
            // Création d'un tableau temporaire pour stocker un contour
            Tableau_Point *tab_inter = (Tableau_Point *)malloc(sizeof(Tableau_Point));
            tab_inter->taille = somme;
            tab_inter->tab = (Point *)malloc(sizeof(Point) * somme);

            // Copie des points du contour dans le tableau temporaire
            for (int j = 0; j < somme; j++) {
                tab_inter->tab[j].x = tab_de_points.tab[i - somme + j].x;
                tab_inter->tab[j].y = tab_de_points.tab[i - somme + j].y;

                #ifdef DEBUG
                printf("tab_inter->tab[%d].x = %lf, tab_inter->tab[%d].y = %lf\n", j, tab_inter->tab[j].x, j, tab_inter->tab[j].y);
                #endif
            }

            #ifdef DEBUG
            printf("Somme = %d\n\n", somme);
            printf("-------------Simplification du contour avec l'algorithme de Douglas-Peucker-------------\n\n\n\n");
            #endif

            // Simplification du contour avec l'algorithme de Douglas-Peucker
            L_bez_1 = simplification_douglas_peucker_bezier3(*tab_inter, 0, somme - 1, d);
            // Ajout d'un élément vide pour terminer le contour
            L_bez_1 = ajouter_element_liste_Bezier3(L_bez_1, v);
            // Concaténation des courbes simplifiées
            L_bez = concatener_liste_Bezier3(L_bez, L_bez_1);
            
            #ifdef DEBUG
            printf("-------------Contour simplifié-------------\n\n\n\n");
            ecrire_liste_Bezier3(L_bez);
            #endif

            // Libération de la mémoire allouée pour le tableau temporaire
            free(tab_inter->tab); 
            free(tab_inter); 
            somme = -1; 
        }
        somme++;
    }

    // Écriture des contours simplifiés dans le fichier de sortie
    int s = 0;
    ecrire_ens_contours_simp_tableau_bezier3(L_bez, &s);

    #ifdef AFFICHAGE
    // Affichage des statistiques sur les contours et la simplification
    printf("Image initiale : %d contours et %d segments\n", nbre_contours, nbre_segments);
    printf("Simplification avec d = %.2f : %d courbes de Bézier de degrée 3\n", d, s);
    #endif

    // Création du fichier EPS avec les courbes de Bézier
    cree_eps_de_bezier3(I, L_bez, fich, mode);
    printf("##############################################################################################\n");
    printf("Nom de fichier sortie :");
    printf("%s\n", result_path);
    #ifdef DEBUG
    ecrire_liste_Bezier3(L_bez);
    printf("-------------Fin de la fonction main-------------\n");
    #endif

    // Fermeture du fichier de sortie
    fclose(fich);
    return 0;
}