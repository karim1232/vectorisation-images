#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "geometrie2d.h"
#include "simplifier_contour.h"

// Test pour le cas où le contour contient seulement 2 points (n = 1)
void test_approx_bezier3_n1() {
    // Définition des points de départ et d'arrivée
    Point P0 = set_point(0, 0);
    Point P1 = set_point(4, 4);

    // Création d'un tableau de points représentant le contour
    Tableau_Point contour;
    contour.taille = 2;
    contour.tab = (Point *)malloc(2 * sizeof(Point));
    contour.tab[0] = set_point(0, 0);
    contour.tab[1] = set_point(4, 4);

    // Approximation de la courbe de Bézier cubique pour ce contour
    Bezier3 B = approx_bezier3(contour, 0, 1);

    // Calcul des points de contrôle attendus pour la courbe de Bézier
    Point C0 = set_point(0, 0);
    Point C1 = set_point((2 * P0.x + P1.x) / 3, (2 * P0.y + P1.y) / 3);
    Point C2 = set_point((P0.x + 2 * P1.x) / 3, (P0.y + 2 * P1.y) / 3);
    Point C3 = set_point(4, 4);

    // Affichage des points attendus et calculés
    printf("Test n = 1:\n");
    printf("C0 attendu: "); afficher_point(C0); printf("\n");
    printf("C1 attendu: "); afficher_point(C1); printf("\n");
    printf("C2 attendu: "); afficher_point(C2); printf("\n");
    printf("C3 attendu: "); afficher_point(C3); printf("\n");

    printf("C0 calculé: "); afficher_point(B.a); printf("\n");
    printf("C1 calculé: "); afficher_point(B.b); printf("\n");
    printf("C2 calculé: "); afficher_point(B.c); printf("\n");
    printf("C3 calculé: "); afficher_point(B.d); printf("\n");

    // Vérification si les points calculés correspondent aux points attendus
    if (egalite_entre_deux_points(B.a, C0) && egalite_entre_deux_points(B.b, C1) &&
        egalite_entre_deux_points(B.c, C2) && egalite_entre_deux_points(B.d, C3)) {
        printf("Test n = 1 réussi\n");
    } else {
        printf("Test n = 1 échoué\n");
    }

    // Libération de la mémoire allouée pour le tableau de points
    free(contour.tab);
}

// Test pour le cas où le contour contient 3 points (n = 2)
void test_approx_bezier3_n2() {
    // Définition des points du contour
    Point P0 = set_point(0, 0);
    Point P1 = set_point(2, 4);
    Point P2 = set_point(4, 0);

    // Création d'un tableau de points représentant le contour
    Tableau_Point contour;
    contour.taille = 3;
    contour.tab = (Point *)malloc(3 * sizeof(Point));
    contour.tab[0] = set_point(0, 0);
    contour.tab[1] = set_point(2, 4);
    contour.tab[2] = set_point(4, 0);

    // Approximation de la courbe de Bézier cubique pour ce contour
    Bezier3 B = approx_bezier3(contour, 0, 2);

    // Calcul des points de contrôle attendus pour la courbe de Bézier
    Point C0 = set_point(0, 0);
    Point C1 = set_point((4 * P1.x - P2.x) / 3, (4 * P1.y - P2.y) / 3);
    Point C2 = set_point((4 * P1.x + P0.x) / 3, (4 * P1.y + P0.y) / 3);
    Point C3 = set_point(4, 0);

    // Affichage des points attendus et calculés
    printf("Test n = 2:\n");
    printf("C0 attendu: "); afficher_point(C0); printf("\n");
    printf("C1 attendu: "); afficher_point(C1); printf("\n");
    printf("C2 attendu: "); afficher_point(C2); printf("\n");
    printf("C3 attendu: "); afficher_point(C3); printf("\n");

    printf("C0 calculé: "); afficher_point(B.a); printf("\n");
    printf("C1 calculé: "); afficher_point(B.b); printf("\n");
    printf("C2 calculé: "); afficher_point(B.c); printf("\n");
    printf("C3 calculé: "); afficher_point(B.d); printf("\n");

    // Vérification si les points calculés correspondent aux points attendus
    if (egalite_entre_deux_points(B.a, C0) && egalite_entre_deux_points(B.b, C1) &&
        egalite_entre_deux_points(B.c, C2) && egalite_entre_deux_points(B.d, C3)) {
        printf("Test n = 2 réussi\n");
    } else {
        printf("Test n = 2 échoué\n");
    }

    // Libération de la mémoire allouée pour le tableau de points
    free(contour.tab);
}

// Test pour le cas où le contour est généré à partir d'une courbe de Bézier cubique (n = 6)
void test_approx_bezier3_n6() {
    // Définition des points de contrôle de la courbe de Bézier originale
    Point Q0 = set_point(0, 0);
    Point Q1 = set_point(2, 4);
    Point Q2 = set_point(4, 0);
    Point Q3 = set_point(6, 2);
    Bezier3 B = {Q0, Q1, Q2, Q3};

    int n = 6; // Nombre de segments pour générer le contour
    Tableau_Point contour;
    contour.taille = n + 1;
    contour.tab = (Point *)malloc((n + 1) * sizeof(Point));

    // Génération des points du contour à partir de la courbe de Bézier
    for (int i = 0; i <= n; i++) {
        double t = (double)i / n;
        contour.tab[i] = point_bezier3(B, t);
    }

    // Approximation de la courbe de Bézier cubique pour ce contour
    Bezier3 B_approx = approx_bezier3(contour, 0, n);

    // Affichage des points attendus et calculés
    printf("Test n = %d:\n", n);
    printf("C0 attendu: "); afficher_point(Q0); printf("\n");
    printf("C1 attendu: "); afficher_point(Q1); printf("\n");
    printf("C2 attendu: "); afficher_point(Q2); printf("\n");
    printf("C3 attendu: "); afficher_point(Q3); printf("\n");

    printf("C0 calculé: "); afficher_point(B_approx.a); printf("\n");
    printf("C1 calculé: "); afficher_point(B_approx.b); printf("\n");
    printf("C2 calculé: "); afficher_point(B_approx.c); printf("\n");
    printf("C3 calculé: "); afficher_point(B_approx.d); printf("\n");

    // Vérification si les points calculés correspondent aux points attendus
    if (egalite_entre_deux_points(B_approx.a, Q0) &&
        egalite_entre_deux_points(B_approx.b, Q1) &&
        egalite_entre_deux_points(B_approx.c, Q2) &&
        egalite_entre_deux_points(B_approx.d, Q3)) {
        printf("Test n = %d réussi\n", n);
    } else {
        printf("Test n = %d échoué\n", n);
    }

    // Libération de la mémoire allouée pour le tableau de points
    free(contour.tab);
}

// Test pour un exemple donné avec 9 points
void test_approx_bezier3_exemple() {
    // Création d'un tableau de points représentant le contour
    Tableau_Point contour;
    contour.taille = 9;
    contour.tab = (Point *)malloc(9 * sizeof(Point));
    contour.tab[0] = set_point(0, 0);
    contour.tab[1] = set_point(1, 0);
    contour.tab[2] = set_point(1, 1);
    contour.tab[3] = set_point(1, 2);
    contour.tab[4] = set_point(2, 2);
    contour.tab[5] = set_point(3, 2);
    contour.tab[6] = set_point(3, 3);
    contour.tab[7] = set_point(4, 3);
    contour.tab[8] = set_point(5, 3);

    // Approximation de la courbe de Bézier cubique pour ce contour
    Bezier3 B_approx = approx_bezier3(contour, 0, 8);

    // Points de contrôle attendus calculés à partir des données fournies
    Point C1_attendu = set_point(1.737287, 0.929380);
    Point C2_attendu = set_point(1.844176, 3.489158);

    // Affichage des points attendus et calculés
    printf("Test exemple du cours avec 9 points (Bézier3):\n");
    printf("C0 attendu: "); afficher_point(contour.tab[0]); printf("\n");
    printf("C1 attendu: "); afficher_point(C1_attendu); printf("\n");
    printf("C2 attendu: "); afficher_point(C2_attendu); printf("\n");
    printf("C3 attendu: "); afficher_point(contour.tab[8]); printf("\n");

    printf("C0 calculé: "); afficher_point(B_approx.a); printf("\n");
    printf("C1 calculé: "); afficher_point(B_approx.b); printf("\n");
    printf("C2 calculé: "); afficher_point(B_approx.c); printf("\n");
    printf("C3 calculé: "); afficher_point(B_approx.d); printf("\n");

    // Vérification si les points calculés correspondent aux points attendus
    if (egalite_entre_deux_points(B_approx.a, contour.tab[0]) &&
        egalite_entre_deux_points(B_approx.b, C1_attendu) &&
        egalite_entre_deux_points(B_approx.c, C2_attendu) &&
        egalite_entre_deux_points(B_approx.d, contour.tab[8])) {
        printf("Test exemple du cours réussi\n");
    } else {
        printf("Test exemple du cours échoué\n");
    }

    // Libération de la mémoire allouée pour le tableau de points
    free(contour.tab);
}

int main() {
    // Exécution des différents tests
    test_approx_bezier3_n1();
    test_approx_bezier3_n2();
    test_approx_bezier3_n6();
    test_approx_bezier3_exemple();
    return 0;
}