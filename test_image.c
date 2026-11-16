#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "image.h" // Inclusion du module image pour manipuler les images

/* Programme principal pour tester les fonctions du module image */
int main(int argc, char **argv) {
    // Déclaration des variables pour les images
    Image I;           // Image originale
    Image I_negatif;   // Image négative

    // Vérification du nombre d'arguments
    if (argc != 2) {
        ERREUR_FATALE("Usage: test_image <nom_fichier_test>\n");
    }

    // Lecture de l'image à partir du fichier spécifié en argument
    I = lire_fichier_image(argv[1]);

    // Création de l'image négative à partir de l'image originale
    I_negatif = negatif_image(I);

    // Affichage de l'image originale
    printf("Image originale:\n");
    ecrire_image(I);

    // Affichage de l'image négative
    printf("\n\nImage negative:\n");
    ecrire_image(I_negatif);

    // Fin du programme
    return 0;
}