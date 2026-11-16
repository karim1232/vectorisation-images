#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "calcul_contour.h" // Module pour calculer les contours
#include "robot.h"          // Module pour manipuler le robot
#include "image.h"          // Module pour manipuler les images
#include "geometrie2d.h"    // Module pour manipuler les points et vecteurs

/* Programme principal pour tester le calcul des contours et générer un fichier EPS */
int main(int argc, char **argv) {
    if (argc != 3) 
    {
        printf("Usage: %s <image.pbm> <mode de tracé (1 ou 2)>\n", argv[0]);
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
    int mode = atoi(argv[2]);

    if (mode != 1 && mode != 2) 
    {
        printf("Le mode de tracé doit être 1 ou 2.\n");
        return 1;
    }
    if (dot != NULL) {
        *dot = '\0'; // Supprimer l'extension
    }
    char result_path[256];
    snprintf(result_path, sizeof(result_path), "FICHIERS_EPS_CONTOURS/%s_mode%d.eps", filename, mode);
    char suffix[50];
    snprintf(suffix, sizeof(suffix), "_mode%d.eps", mode);
    strncat(output_filename, suffix, sizeof(output_filename) - strlen(output_filename) - 1);
    FILE *fich = fopen(result_path, "w");
    if (fich == NULL) {
        printf("Erreur lors de la création du fichier.\n");
        return 1;
    }
    #ifdef DEBUG
    printf("Lecture du fichier image pbm %s:\n\n", argv[1]);
    #endif

    // Lecture de l'image à partir du fichier spécifié
    Image I = lire_fichier_image(argv[1]);

    // Création d'une image masque pour le calcul des contours
    Image image_masque = creer_image_masque(I);

    // Calcul des contours de l'image
    Liste_Point L = calcul_ens_contours(I, image_masque);

    // Vérification si aucun contour n'a été trouvé
    if (L.taille == 0) {
        return 1; // Retourne une erreur si aucun contour n'est trouvé
    }

    // Affichage des contours (décommenter pour afficher les points des contours)
    // ecrire_ens_contours_tableau_points(L);

    // Calcul du nombre de contours et de segments
    int nbre_contours = 0;
    int nbre_segments = calcul_nbre_segments(L, &nbre_contours);

    // Affichage des résultats
    printf("Il y a %d contours et un total de %d points soit un total de %d segments.\n", 
           nbre_contours, nbre_segments + nbre_contours, nbre_segments);

    // Génération du fichier EPS (décommenter pour activer le tracé)
    if (mode == 1) {
        cree_eps(I, L, fich, 1); // Tracé des contours en mode tracé
    } else {
        cree_eps(I, L, fich, 2); // Tracé des contours en mode remplissage
    }
    // Fermeture du fichier de sortie
    fclose(fich);
    printf("##############################################################################################\n");
    printf("Nom de fichier sortie :");
    printf("%s\n", result_path);
    return 0; // Fin du programme
}