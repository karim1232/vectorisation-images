#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "geometrie2d.h" // Inclusion du module pour manipuler les points et vecteurs

/* Programme principal pour tester les fonctions du module geometrie2d */
int main(int argc, char **argv) {
    /* Déclaration des points et vecteurs */
    Point P1, P2, P3, P4, P5, P6; // Points utilisés pour les tests
    Vecteur V1, V2, V3, V4, V5, V6, V7, V8; // Vecteurs utilisés pour les tests

    /* Initialisation des points */
    P1 = set_point(3.0, -4.0); // Point P1 avec les coordonnées (3.0, -4.0)
    P2 = set_point(1.0, 2.0);  // Point P2 avec les coordonnées (1.0, 2.0)
    P3 = set_point(3.0, 12.0); // Point P3 avec les coordonnées (3.0, 12.0)
    P4 = origine();            // Point P4 initialisé à l'origine (0, 0)
    P5 = add_point(P1, P3);    // Point P5 obtenu par addition de P1 et P3
    P6 = set_point(1.0, 0.0);  // Point P6 avec les coordonnées (1.0, 0.0)

    /* Initialisation des vecteurs */
    V1 = vect_bipoint(P4, P3); // Vecteur V1 correspondant au bipoint P4P3
    V2 = vect_bipoint(P4, P2); // Vecteur V2 correspondant au bipoint P4P2
    V3 = vect_bipoint(P4, P5); // Vecteur V3 correspondant au bipoint P4P5
    V4 = set_vecteur(2.0, 4.0); // Vecteur V4 avec les coordonnées (2.0, 4.0)
    V5 = add_vecteur(V1, V3);  // Vecteur V5 obtenu par addition de V1 et V3
    V6 = set_vecteur(0.0, 1.0); // Vecteur V6 avec les coordonnées (0.0, 1.0)
    V7 = vect_bipoint(P4, P6); // Vecteur V7 correspondant au bipoint P4P6

    /* Affichage des résultats */
    printf("P1 -> (%f, %f)\n", P1.x, P1.y); // Affichage des coordonnées de P1
    printf("V4 -> (%f, %f)\n\n", V4.x, V4.y); // Affichage des coordonnées de V4
    printf("V1 = P4P3 -> (%f, %f)\n\n", V1.x, V1.y); // Affichage des coordonnées de V1
    printf("Le point d'origine P4 -> (%f, %f)\n\n", P4.x, P4.y); // Affichage des coordonnées de P4
    printf("P5 = P1 + P3 -> (%f, %f) = (%f, %f) + (%f, %f)\n", 
           P5.x, P5.y, P1.x, P1.y, P3.x, P3.y); // Affichage de P5 et de l'addition de P1 et P3
    printf("V5 = V1 + V3 -> (%f, %f) = (%f, %f) + (%f, %f)\n\n", 
           V5.x, V5.y, V1.x, V1.y, V3.x, V3.y); // Affichage de V5 et de l'addition de V1 et V3

    /* Calcul et affichage de la distance entre deux points */
    printf("La distance entre P1 et P2 est %f\n\n", distance_entre_deux_points(P1, P2));

    /* Vérification de l'orthogonalité de deux vecteurs */
    if (produit_scalaire(V6, V7) == 0.0) {
        printf("V6 et V7 sont orthogonaux\n");
    } else {
        printf("V6 et V7 ne sont pas orthogonaux\n");
    }

    /* Vérification de la colinéarité de deux vecteurs */
    if (produit_vectoriel(V2, V4) == 0.0) {
        printf("V2 et V4 sont colinéaires\n\n");
    } else {
        printf("V2 et V4 ne sont pas colinéaires\n\n");
    }

    /* Multiplication d'un point par un scalaire */
    printf("P2 -> (%f, %f)\n", P2.x, P2.y); // Affichage des coordonnées de P2
    P2 = mult_point_par_scalaire(2.0, P2); // Multiplication de P2 par 2.0
    printf("P2 = P2 * 2.0 -> (%f, %f)\n\n", P2.x, P2.y); // Affichage du résultat

    /* Calcul de la norme d'un vecteur */
    printf("V3 -> (%f, %f)\n", V3.x, V3.y); // Affichage des coordonnées de V3
    printf("La norme de V3 est %f\n", norme(V3)); // Affichage de la norme de V3

    /* Normalisation d'un vecteur */
    V8 = normalise(V3); // Normalisation de V3
    printf("V8 = V3 normalisé -> (%f, %f)\n", V8.x, V8.y); // Affichage des coordonnées de V8
    printf("La norme de V8 est %f\n", norme(V8)); // Vérification de la norme de V8

    return 0; // Fin du programme
}