#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "geometrie2d.h" // Inclusion du fichier d'en-tête contenant les définitions des structures et fonctions géométriques

// Fonction pour exécuter un seul cas de test
// Cette fonction prend en entrée deux points définissant un segment (A et B),
// un point P dont on veut calculer la distance au segment, et la distance attendue.
// Elle affiche les résultats du test et vérifie si la distance calculée correspond à la distance attendue.
void run_test(Point A, Point B, Point P, double expected_distance) {
    Segment S = cree_segment(A, B); // Création du segment à partir des points A et B
    double distance = distance_entre_point_et_segment(P, S); // Calcul de la distance entre le point P et le segment S
    // Affichage des détails du test : les coordonnées des points, la distance calculée et la distance attendue
    printf("Test: A(%lf, %lf), B(%lf, %lf), P(%lf, %lf) -> Distance: %lf (Attendu: %lf)\n",
           A.x, A.y, B.x, B.y, P.x, P.y, distance, expected_distance);
    // Vérification si la distance calculée est proche de la distance attendue (tolérance de 0.0001)
    if (fabs(distance - expected_distance) < 0.0001) {
        printf("PASS\n"); // Test réussi
    } else {
        printf("FAIL\n"); // Test échoué
    }
}

int main(int argc, char **argv) {
    // Cas de test 1 : Point sur le segment
    // Le point P1 est situé exactement sur le segment défini par A1 et B1
    Point A1 = {0, 0};
    Point B1 = {4, 0};
    Point P1 = {2, 0};
    double expected_distance1 = 0.0; // La distance attendue est 0
    run_test(A1, B1, P1, expected_distance1);

    // Cas de test 2 : Point en dehors du segment, plus proche de A
    // Le point P2 est situé à gauche du segment, plus proche de A2
    Point A2 = {0, 0};
    Point B2 = {4, 0};
    Point P2 = {-1, 0};
    double expected_distance2 = 1.0; // La distance attendue est 1
    run_test(A2, B2, P2, expected_distance2);

    // Cas de test 3 : Point en dehors du segment, plus proche de B
    // Le point P3 est situé à droite du segment, plus proche de B3
    Point A3 = {0, 0};
    Point B3 = {4, 0};
    Point P3 = {5, 0};
    double expected_distance3 = 1.0; // La distance attendue est 1
    run_test(A3, B3, P3, expected_distance3);

    // Cas de test 4 : Point au-dessus du segment
    // Le point P4 est situé au-dessus du segment horizontal
    Point A4 = {0, 0};
    Point B4 = {4, 0};
    Point P4 = {2, 3};
    double expected_distance4 = 3.0; // La distance attendue est 3
    run_test(A4, B4, P4, expected_distance4);

    // Cas de test 5 : Point en dessous du segment
    // Le point P5 est situé en dessous du segment horizontal
    Point A5 = {0, 0};
    Point B5 = {4, 0};
    Point P5 = {2, -3};
    double expected_distance5 = 3.0; // La distance attendue est 3
    run_test(A5, B5, P5, expected_distance5);

    // Cas de test 6 : Point sur le segment vertical
    // Le point P6 est situé exactement sur un segment vertical
    Point A6 = {0, 0};
    Point B6 = {0, 4};
    Point P6 = {0, 2};
    double expected_distance6 = 0.0; // La distance attendue est 0
    run_test(A6, B6, P6, expected_distance6);

    // Cas de test 7 : Point en dehors du segment vertical, plus proche de A
    // Le point P7 est situé en dessous du segment vertical, plus proche de A7
    Point A7 = {0, 0};
    Point B7 = {0, 4};
    Point P7 = {0, -1};
    double expected_distance7 = 1.0; // La distance attendue est 1
    run_test(A7, B7, P7, expected_distance7);

    // Cas de test 8 : Point en dehors du segment vertical, plus proche de B
    // Le point P8 est situé au-dessus du segment vertical, plus proche de B8
    Point A8 = {0, 0};
    Point B8 = {0, 4};
    Point P8 = {0, 5};
    double expected_distance8 = 1.0; // La distance attendue est 1
    run_test(A8, B8, P8, expected_distance8);

    // Cas de test 9 : Point P est un point de segment
    // Le point P9 est exactement l'extrémité B9 du segment
    Point A9 = {0, 0};
    Point B9 = {4, 0};
    Point P9 = {4, 0};
    double expected_distance9 = 0.0; // La distance attendue est 0
    run_test(A9, B9, P9, expected_distance9);

    // Cas de test 10 : Point P est un point de segment vertical
    // Le point P10 est exactement l'extrémité A10 du segment vertical
    Point A10 = {0, 0};
    Point B10 = {0, 4};
    Point P10 = {0, 0};
    double expected_distance10 = 0.0; // La distance attendue est 0
    run_test(A10, B10, P10, expected_distance10);

    return 0; // Fin du programme
}