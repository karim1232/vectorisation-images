#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "geometrie2d.h" // Inclusion de l'en-tête contenant les définitions pour les structures et fonctions géométriques

int main(int argc, char **argv) {
    // Déclaration des points A, B et P
    Point A;
    Point B;
    Point P;

    // Demande à l'utilisateur de saisir les coordonnées du point A
    printf("Entrez les coordonnées du point A: ");
    scanf("%lf %lf", &A.x, &A.y); // Lecture des coordonnées x et y de A

    // Demande à l'utilisateur de saisir les coordonnées du point B
    printf("Entrez les coordonnées du point B: ");
    scanf("%lf %lf", &B.x, &B.y); // Lecture des coordonnées x et y de B

    // Demande à l'utilisateur de saisir les coordonnées du point P
    printf("Entrez les coordonnées du point P: ");
    scanf("%lf %lf", &P.x, &P.y); // Lecture des coordonnées x et y de P

    // Création d'un segment S à partir des points A et B
    Segment S = cree_segment(A, B);

    // Calcul de la distance entre le point P et le segment S
    double distance = distance_entre_point_et_segment(P, S);

    // Affichage de la distance calculée
    printf("la distance entre le point P et le segment [AB] est: %lf\n", distance);

    return 0; // Fin du programme
}