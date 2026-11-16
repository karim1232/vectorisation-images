#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "geometrie2d.h" // Bibliothèque pour les opérations géométriques 2D
#include "simplifier_contour.h" // Bibliothèque pour simplifier les contours

// Test pour le cas où le contour contient seulement 2 points (n = 1)
void test_approx_bezier2_n1() {
    // Définition des points de contrôle
    Point P0 = set_point(0, 0); // Point de départ
    Point P1 = set_point(4, 4); // Point d'arrivée

    // Création d'un tableau de points représentant le contour
    Tableau_Point contour;
    contour.taille = 2; // Le contour contient 2 points
    contour.tab = (Point *)malloc(2 * sizeof(Point)); // Allocation dynamique de mémoire
    contour.tab[0] = set_point(0, 0); // Premier point
    contour.tab[1] = set_point(4, 4); // Deuxième point

    // Approximation de la courbe de Bézier quadratique pour le contour
    Bezier2 B = approx_bezier2(contour, 0, 1);

    // Points de contrôle attendus pour la courbe de Bézier
    Point C0 = set_point(0, 0); // Point de départ
    Point C1 = set_point((P0.x + P1.x) / 2, (P0.y + P1.y) / 2); // Point intermédiaire
    Point C2 = set_point(4, 4); // Point d'arrivée

    // Affichage des résultats attendus et calculés
    printf("Test n = 1:\n");
    printf("C0 attendu: "); afficher_point(C0); printf("\n");
    printf("C1 attendu: "); afficher_point(C1); printf("\n");
    printf("C2 attendu: "); afficher_point(C2); printf("\n");

    printf("C0 calculé: "); afficher_point(B.a); printf("\n");
    printf("C1 calculé: "); afficher_point(B.b); printf("\n");
    printf("C2 calculé: "); afficher_point(B.c); printf("\n");

    // Vérification si les points calculés correspondent aux points attendus
    if (egalite_entre_deux_points(B.a, C0) && egalite_entre_deux_points(B.b, C1) && egalite_entre_deux_points(B.c, C2)) {
        printf("Test n = 1 réussi\n");
    } else {
        printf("Test n = 1 échoué\n");
    }

    // Libération de la mémoire allouée
    free(contour.tab);
}

// Test pour le cas où le contour contient plusieurs points (n ≥ 2)
void test_approx_bezier2_n2() {
    // Définition des points de contrôle pour une courbe de Bézier quadratique
    Point Q0 = set_point(0, 0); // Point de départ
    Point Q1 = set_point(2, 4); // Point intermédiaire
    Point Q2 = set_point(4, 0); // Point d'arrivée
    Bezier2 B = {Q0, Q1, Q2}; // Courbe de Bézier définie par ces points

    int n = 3; // Nombre de segments pour approximer la courbe
    Tableau_Point contour;
    contour.taille = n + 1; // Le contour contient n+1 points
    contour.tab = (Point *)malloc((n + 1) * sizeof(Point)); // Allocation dynamique de mémoire

    // Génération des points du contour à partir de la courbe de Bézier
    for (int i = 0; i <= n; i++) {
        double t = (double)i / n; // Paramètre t entre 0 et 1
        contour.tab[i] = point_bezier2(B, t); // Calcul du point sur la courbe
    }

    // Approximation de la courbe de Bézier quadratique pour le contour
    Bezier2 B_approx = approx_bezier2(contour, 0, n);

    // Points de contrôle attendus
    Point C0 = set_point(0, 0); // Point de départ
    Point C1 = set_point(2, 4); // Point intermédiaire
    Point C2 = set_point(4, 0); // Point d'arrivée

    // Affichage des résultats attendus et calculés
    printf("Test n = %d:\n", n);
    printf("C0 attendu: "); afficher_point(C0); printf("\n");
    printf("C1 attendu: "); afficher_point(C1); printf("\n");
    printf("C2 attendu: "); afficher_point(C2); printf("\n");

    printf("C0 calculé: "); afficher_point(B_approx.a); printf("\n");
    printf("C1 calculé: "); afficher_point(B_approx.b); printf("\n");
    printf("C2 calculé: "); afficher_point(B_approx.c); printf("\n");

    // Vérification si les points calculés correspondent aux points attendus
    if (egalite_entre_deux_points(B_approx.a, C0) && egalite_entre_deux_points(B_approx.b, C1) && egalite_entre_deux_points(B_approx.c, C2)) {
        printf("Test n = %d réussi\n", n);
    } else {
        printf("Test n = %d échoué\n", n);
    }

    // Libération de la mémoire allouée
    free(contour.tab);
}

// Test pour un exemple spécifique avec 9 points (exemple du cours)
void test_approx_bezier2_exemple() {
    // Points de départ et d'arrivée
    Point P0 = set_point(0, 0); // Point de départ
    Point P8 = set_point(5, 3); // Point d'arrivée

    // Création d'un tableau de points représentant le contour
    Tableau_Point contour;
    contour.taille = 9; // Le contour contient 9 points
    contour.tab = (Point *)malloc(9 * sizeof(Point)); // Allocation dynamique de mémoire
    contour.tab[0] = set_point(0, 0);
    contour.tab[1] = set_point(1, 0);
    contour.tab[2] = set_point(1, 1);
    contour.tab[3] = set_point(1, 2);
    contour.tab[4] = set_point(2, 2);
    contour.tab[5] = set_point(3, 2);
    contour.tab[6] = set_point(3, 3);
    contour.tab[7] = set_point(4, 3);
    contour.tab[8] = set_point(5, 3);

    // Approximation de la courbe de Bézier quadratique pour le contour
    Bezier2 B_approx = approx_bezier2(contour, 0, 8);

    // Point intermédiaire attendu (calculé à partir des points donnés)
    Point C1_attendu = set_point(1.547619, 2.452381);

    // Affichage des résultats attendus et calculés
    printf("Test exemple du cours avec 9 points:\n");
    printf("C0 attendu: "); afficher_point(P0); printf("\n");
    printf("C1 attendu: "); afficher_point(C1_attendu); printf("\n");
    printf("C2 attendu: "); afficher_point(P8); printf("\n");

    printf("C0 calculé: "); afficher_point(B_approx.a); printf("\n");
    printf("C1 calculé: "); afficher_point(B_approx.b); printf("\n");
    printf("C2 calculé: "); afficher_point(B_approx.c); printf("\n");

    // Vérification si les points calculés correspondent aux points attendus
    if (egalite_entre_deux_points(B_approx.a, P0) && egalite_entre_deux_points(B_approx.b, C1_attendu) && egalite_entre_deux_points(B_approx.c, P8)) {
        printf("Test exemple du cours réussi\n");
    } else {
        printf("Test exemple du cours échoué\n");
    }

    // Libération de la mémoire allouée
    free(contour.tab);
}

int main() {
    // Exécution des différents tests
    test_approx_bezier2_n1(); // Test pour n = 1
    test_approx_bezier2_n2(); // Test pour n ≥ 2
    test_approx_bezier2_exemple(); // Test pour l'exemple du cours
    return 0;
}
