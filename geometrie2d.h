/****************************************************************************** 
  Interface du module geometrie2d
******************************************************************************/

#ifndef _GEOMETRIE2D_H_
#define _GEOMETRIE2D_H_

/* type point */
typedef struct Point_{
  double x, y; /* coordonnees */
} Point;

/* type segment */
typedef struct Segment_{
  Point a;
  Point b;
}Segment;

/* type vecteur */
typedef struct Vecteur_{
  double x, y; /* coordonnees */
} Vecteur;

/* type bezier2 */
typedef struct Bezier2_{
  Point a, b, c;
} Bezier2;

/* type bezier3 */
typedef struct Bezier3_{
  Point a, b, c, d;
} Bezier3;

/* cree le point origine */
Point origine();

/* cree le point de cordonnees (x,y) */
Point set_point(double x, double y);

/* teste l'egalite entre deux points */
int egalite_entre_deux_points(Point A, Point B);

/* cree un segment a partir de deux points*/
Segment cree_segment(Point A, Point B);

/* cree le vecteur de coordonnees (x,y) */
Vecteur set_vecteur(double x, double y);

/* somme P1 + P2 */
Point add_point(Point P1, Point P2);

/* somme V1 + V2 */
Vecteur add_vecteur(Vecteur V1, Vecteur V2);

/* multiplication d un scalaire k par un point P*/
Point mult_point_par_scalaire(double k, Point P);

/* vecteur correspondant au bipoint AB */
Vecteur vect_bipoint(Point A, Point B);

/* produit scalaire V1.V2 */
double produit_scalaire(Vecteur V1, Vecteur V2);

/* produit vectoriel V1^V2 */
double produit_vectoriel(Vecteur V1, Vecteur V2);

/* norme du vecteur V */
double norme(Vecteur V);

/* distance entre les points A et B */
double distance_entre_deux_points(Point A, Point B);

/* normalise le vecteur V */
Vecteur normalise(Vecteur V);

/* Fonction pour afficher un point */
void afficher_point(Point p);

/* distance entre le point X et le segment S */
double distance_entre_point_et_segment(Point P, Segment S);

/* cree un bezier2 a partir de trois points */
Bezier2 * cree_bezier2(Point A, Point B, Point C);

/* cree un bezier3 a partir de quatre points */
Bezier3 * cree_bezier3(Point A, Point B, Point C, Point D);

/* calcule le point de la courbe de bezier2 au parametre t */
Point point_bezier2(Bezier2 B, double t);

/* calcule le point de la courbe de bezier3 au parametre t */
Point point_bezier3(Bezier3 B, double t);

/* convertit une courbe bezier2 en une courbe bezier3 */
Bezier3 bezier2_to_bezier3(Bezier2 B);

/* distance entre un point et un courbe de bezier2 */
double distance_point_bezier2(Point P, Bezier2 B, double t);

/* distance entre un point et un courbe de bezier3 */
double distance_point_bezier3(Point P, Bezier3 B, double t);

#endif /* _GEOMETRUE2D_H_ */