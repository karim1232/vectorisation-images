/****************************************************************************** 
  Interface du module calcul_contour
******************************************************************************/

#ifndef _CALCUL_CONTOUR_H_
#define _CALCUL_CONTOUR_H_

#include "geometrie2d.h"
#include "image.h"
#include "robot.h"


/*---- le type cellule de liste de point ----*/
typedef struct Cellule_Liste_Point_
{
	Point data;    /* donnee de l'element de liste */
	struct Cellule_Liste_Point_* suiv; /* pointeur sur l'element suivant */
} Cellule_Liste_Point;

/*---- le type liste de point ----*/
typedef struct Liste_Point_
{
	unsigned int taille;        /* nombre d'elements dans la liste */
	Cellule_Liste_Point *first; /* pointeur sur le premier element de la liste */
	Cellule_Liste_Point *last;  /* pointeur sur le dernier element de la liste */
	                       /* first = last = NULL et taille = 0 <=> liste vide */
} Liste_Point;

typedef Liste_Point Contour; /* type Contour = type Liste_Point */

/*---- le type tableau de point ----*/
typedef struct Tableau_Point_
{
	unsigned int taille; /* nombre d'elements dans le tableau */
	Point *tab;          /* (pointeur vers) le tableau des elements */
} Tableau_Point;


/* creer une cellule de liste avec l'element v 
    renvoie le pointeur sur la cellule de liste creee
    la fonction s'arrete si la creation n'a pas pu se faire */
Cellule_Liste_Point *creer_element_liste_Point(Point v);

/* creer une liste vide */
Liste_Point creer_liste_Point_vide();

/* ajouter l'element e en fin de la liste L, renvoie la liste L modifiee */
Liste_Point ajouter_element_liste_Point(Liste_Point L, Point e);

/* supprimer tous les elements de la liste, renvoie la liste L vide */
Liste_Point supprimer_liste_Point(Liste_Point L);

/* concatener L2 a la suite de L1, renvoie la liste L1 modifiee */
Liste_Point concatener_liste_Point(Liste_Point L1, Liste_Point L2);

/* si la liste est non vide, la fonction supprime le premier element de L 
    si la liste est vide, la fonction ne fait rien 
    la fonction renvoie la liste (eventuellement) modifiee */
Liste_Point supprimer_premier_element_liste_Point(Liste_Point L);

/* creer une sequence de points sous forme d'un tableau de points 
    a partir de la liste de points L */
Tableau_Point sequence_points_liste_vers_tableau(Liste_Point L);

/* Calcul le nombre de segments composant un contour */
int calcul_nbre_segments(Liste_Point L, int *nbre_contours);


/* ecrire le contour L a l'ecran 
    cette fonction montre un exemple de conversion d'une liste de points en
    tableau de points afin de pouvoir par la suite acceder aux elements d'une
    sequence de points par indice 
    et renvoie le nombre de segments composant le contour */
void ecrire_contour(Liste_Point L);

/* ecrire l'ensemble de contours L a l'ecran depuis une sequence de points */
void ecrire_ens_contours_sequence_points(Liste_Point L);

/* ecrire l'ensemble de contours L a l'ecran depuis apres transformer sequence de points en tableau de points */
void ecrire_ens_contours_tableau_points(Liste_Point L);


/* cree un masque de l'image I
    cette fonction cree un masque de l'image I en utilisant l'algorithme du suiveur de bord */
Image creer_image_masque(Image I);

/* trouve le pixel de depart
    cette fonction trouve le premier pixel noir de l'image dont le Nord est blanc */
int trouver_pixel_depart(Image I, int *x, int *y);

/* calcule la nouvelle orientation du robot
    cette fonction calcule la nouvelle orientation du robot apres avoir avance d'une case */
void nouvelle_orientation(Image I, double x, double y, Robot *r);

/* calcule le contour de l'image I
    cette fonction calcule le contour de l'image I en utilisant l'algorithme du suiveur de bord */
Liste_Point calcul_contour(Image I, Image image_masque);

/* calcule l'ensemble des contours de l'image */
Liste_Point calcul_ens_contours(Image I, Image image_masque);

/* cree un fichier EPS correspondant au contour L en mode tracé (1) ou mode remplissage (2) */
void cree_eps(Image I, Liste_Point L, FILE *fich, int mode);

#endif /* _CALCUL_CONTOUR_ */