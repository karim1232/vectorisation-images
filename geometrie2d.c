/****************************************************************************** 
    Module: calcul_contour
    Description: Ce module contient les fonctions nécessaires pour calculer 
    et manipuler les contours d'une image.
******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "geometrie2d.h"

// Définition d'une fonction qui retourne l'origine (point (0, 0)).
Point origine() {
    Point P = {0, 0};
    return P;
}

// Définition d'une fonction qui crée un point avec des coordonnées données.
Point set_point(double x, double y) {
    Point P = {x, y};
    return P;
}

// Vérifie si deux points sont égaux en utilisant une tolérance epsilon pour éviter les erreurs d'arrondi.
int egalite_entre_deux_points(Point A, Point B) {
    double epsilon = 0.000001;
    if (fabs(A.x - B.x) < epsilon && fabs(A.y - B.y) < epsilon) {
        return 1; // Les points sont égaux.
    }
    return 0; // Les points sont différents.
}

// Crée un segment à partir de deux points.
Segment cree_segment(Point A, Point B) {
    Segment S;
    S.a = A;
    S.b = B;
    return S;
}

// Crée un vecteur à partir de ses coordonnées.
Vecteur set_vecteur(double x, double y) {
    Vecteur V = {x, y};
    return V;
}

// Additionne deux points et retourne le résultat.
Point add_point(Point P1, Point P2) {
    return set_point(P1.x + P2.x, P1.y + P2.y);
}

// Additionne deux vecteurs et retourne le résultat.
Vecteur add_vecteur(Vecteur V1, Vecteur V2) {
    return set_vecteur(V1.x + V2.x, V1.y + V2.y);
}

// Multiplie un point par un scalaire et retourne le résultat.
Point mult_point_par_scalaire(double k, Point P) {
    return set_point(k * P.x, k * P.y);
}

// Calcule le vecteur bipoint entre deux points (B - A).
Vecteur vect_bipoint(Point A, Point B) {
    return set_vecteur(B.x - A.x, B.y - A.y);
}

// Calcule le produit scalaire entre deux vecteurs.
double produit_scalaire(Vecteur V1, Vecteur V2) {
    return (V1.x * V2.x) + (V1.y * V2.y);
}

// Calcule le produit vectoriel entre deux vecteurs.
double produit_vectoriel(Vecteur V1, Vecteur V2) {
    return (V1.x * V2.y) - (V1.y * V2.x);
}

// Calcule la norme (longueur) d'un vecteur.
double norme(Vecteur V) {
    return sqrt((V.x * V.x) + (V.y * V.y));
}

// Calcule la distance entre deux points.
double distance_entre_deux_points(Point A, Point B) {
    return norme(vect_bipoint(A, B));
}

// Normalise un vecteur (le rend unitaire).
Vecteur normalise(Vecteur V) {
    double n = norme(V);
    return set_vecteur(V.x / n, V.y / n);
}

// Affiche un point sous la forme "(x, y)".
void afficher_point(Point p) {
    printf("(%f, %f)", p.x, p.y);
}

// Calcule la distance entre un point et un segment.
double distance_entre_point_et_segment(Point P, Segment S) {
    #ifdef DEBUG
    printf("Calculons distance entre point P et segment S:\n\n");
    printf("Point P: (%lf, %lf)\n", P.x, P.y);    
    printf("Segment S: (%lf, %lf) (%lf, %lf)\n\n", S.a.x, S.a.y, S.b.x, S.b.y);
    #endif
    
    // Si les deux extrémités du segment sont identiques, retourne la distance au point.
    if (egalite_entre_deux_points(S.a, S.b) == 1) {
        return distance_entre_deux_points(S.a, P);
    }

    double x, y, t;
    Point Q;

    // Calcul des projections scalaires.
    x = produit_scalaire(vect_bipoint(S.a, P), vect_bipoint(S.a, S.b));
    y = produit_scalaire(vect_bipoint(S.a, S.b), vect_bipoint(S.a, S.b));

    #ifdef DEBUG
    printf("x = %lf, y = %lf\n", x, y);
    #endif

    t = x / y;

    #ifdef DEBUG
    printf("t = %lf\n\n", t);
    #endif

    // Si t < 0, retourne la distance au point S.a.
    if (t < 0) {
        return norme(vect_bipoint(S.a, P));
    }

    // Si t > 1, retourne la distance au point S.b.
    if (t > 1) {
        return norme(vect_bipoint(S.b, P));
    }

    // Sinon, calcule le point Q sur le segment correspondant à t.
    Point D = set_point((S.b.x - S.a.x), (S.b.y - S.a.y));
    Q = add_point(S.a, mult_point_par_scalaire(t, D));

    return norme(vect_bipoint(P, Q));
}

// Crée une courbe Bézier quadratique (degré 2) à partir de trois points.
Bezier2 * cree_bezier2(Point A, Point B, Point C) {
    Bezier2 *B2 = (Bezier2 *)malloc(sizeof(Bezier2));
    B2->a = A;
    B2->b = B;
    B2->c = C;
    return B2;
}

// Crée une courbe Bézier cubique (degré 3) à partir de quatre points.
Bezier3 * cree_bezier3(Point A, Point B, Point C, Point D) {
    Bezier3 *B3 = (Bezier3 *)malloc(sizeof(Bezier3));
    B3->a = A;
    B3->b = B;
    B3->c = C;
    B3->d = D;
    return B3;
}

// Calcule un point sur une courbe Bézier quadratique pour un paramètre t donné.
Point point_bezier2(Bezier2 B2, double t) {  
    Point P;
    P.x = (1 - t) * (1 - t) * B2.a.x + 2 * (1 - t) * t * B2.b.x + t * t * B2.c.x;
    P.y = (1 - t) * (1 - t) * B2.a.y + 2 * (1 - t) * t * B2.b.y + t * t * B2.c.y;
    return P;
}

// Calcule un point sur une courbe Bézier cubique pour un paramètre t donné.
Point point_bezier3(Bezier3 B3, double t) {
    Point P;
    P.x = (1 - t) * (1 - t) * (1 - t) * B3.a.x + 3 * (1 - t) * (1 - t) * t * B3.b.x + 3 * (1 - t) * t * t * B3.c.x + t * t * t * B3.d.x;
    P.y = (1 - t) * (1 - t) * (1 - t) * B3.a.y + 3 * (1 - t) * (1 - t) * t * B3.b.y + 3 * (1 - t) * t * t * B3.c.y + t * t * t * B3.d.y;
    return P;
}

// Convertit une courbe Bézier quadratique en une courbe Bézier cubique équivalente.
Bezier3 bezier2_to_bezier3(Bezier2 B2) {
    Bezier3 B3;
    B3.a = B2.a;
    B3.b = set_point((B2.a.x + 2 * B2.b.x) / 3, (B2.a.y + 2 * B2.b.y) / 3);
    B3.c = set_point((2 * B2.b.x + B2.c.x) / 3, (2 * B2.b.y + B2.c.y) / 3);
    B3.d = B2.c;
    return B3;
}

// Calcule la distance entre un point et une courbe Bézier quadratique pour un paramètre t donné.
double distance_point_bezier2(Point P, Bezier2 B, double t) {
    Point Q = point_bezier2(B, t);
    return distance_entre_deux_points(P, Q);
}

// Calcule la distance entre un point et une courbe Bézier cubique pour un paramètre t donné.
double distance_point_bezier3(Point P, Bezier3 B, double t) {
    Point Q = point_bezier3(B, t);
    return distance_entre_deux_points(P, Q);
}
