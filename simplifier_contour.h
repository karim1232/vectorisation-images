/****************************************************************************** 
  Interface du module simplifier_contour
******************************************************************************/

#ifndef _SIMPLIFIER_CONTOUR_H_
#define _SIMPLIFIER_CONTOUR_H_

#include "image.h"
#include "calcul_contour.h"
#include "robot.h"
#include "geometrie2d.h"

/*----------------------------TYPES------------------------------------*/

/*---- le type cellule de liste de segment ----*/
typedef struct Cellule_Liste_Segment_
{
    Segment data;    /* donnee de l'element de liste */
    struct Cellule_Liste_Segment_* suiv; /* pointeur sur l'element suivant */
} Cellule_Liste_Segment;

/*---- le type liste de segment ----*/
typedef struct Liste_Segment_
{
    unsigned int taille;        /* nombre d'elements dans la liste */
    Cellule_Liste_Segment *first; /* pointeur sur le premier element de la liste */
    Cellule_Liste_Segment *last;  /* pointeur sur le dernier element de la liste */
                               /* first = last = NULL et taille = 0 <=> liste vide */
} Liste_Segment;

/*---- le type tableau de segment ----*/
typedef struct Tableau_Segment_
{
    unsigned int taille; /* nombre d'elements dans le tableau */
    Segment *tab;          /* (pointeur vers) le tableau des elements */
} Tableau_Segment;

/*---- le type cellule de liste de bezier2 ----*/
typedef struct Cellule_Liste_Bezier2_
{
    Bezier2 data;    /* donnee de l'element de liste */
    struct Cellule_Liste_Bezier2_* suiv; /* pointeur sur l'element suivant */
} Cellule_Liste_Bezier2;    

/*---- le type liste de bezier2 ----*/
typedef struct Liste_Bezier2_
{
    unsigned int taille;        /* nombre d'elements dans la liste */
    Cellule_Liste_Bezier2 *first; /* pointeur sur le premier element de la liste */
    Cellule_Liste_Bezier2 *last;  /* pointeur sur le dernier element de la liste */
                               /* first = last = NULL et taille = 0 <=> liste vide */
} Liste_Bezier2;

/*---- le type tableau de bezier2 ----*/
typedef struct Tableau_Bezier2_
{
    unsigned int taille; /* nombre d'elements dans le tableau */
    Bezier2 *tab;          /* (pointeur vers) le tableau des elements */
} Tableau_Bezier2;


/*---- le type cellule de liste de bezier3 ----*/
typedef struct Cellule_Liste_Bezier3_
{
    Bezier3 data;    /* donnee de l'element de liste */
    struct Cellule_Liste_Bezier3_* suiv; /* pointeur sur l'element suivant */
} Cellule_Liste_Bezier3;

/*---- le type liste de bezier3 ----*/      
typedef struct Liste_Bezier3_
{
    unsigned int taille;        /* nombre d'elements dans la liste */
    Cellule_Liste_Bezier3 *first; /* pointeur sur le premier element de la liste */
    Cellule_Liste_Bezier3 *last;  /* pointeur sur le dernier element de la liste */
                               /* first = last = NULL et taille = 0 <=> liste vide */
} Liste_Bezier3;

/*---- le type tableau de bezier3 ----*/
typedef struct Tableau_Bezier3_
{
    unsigned int taille; /* nombre d'elements dans le tableau */
    Bezier3 *tab;          /* (pointeur vers) le tableau des elements */
} Tableau_Bezier3;

/*----------------------------SEGMENT------------------------------------*/

/* creer une cellule de liste avec l'element v 
    renvoie le pointeur sur la cellule de liste creee
    la fonction s'arrete si la creation n'a pas pu se faire */
Cellule_Liste_Segment *creer_element_liste_Segment(Segment v); 

/* creer une liste vide */
Liste_Segment creer_liste_Segment_vide();

/* ajouter l'element e en fin de la liste L, renvoie la liste L modifiee */
Liste_Segment ajouter_element_liste_Segment(Liste_Segment L, Segment e);

/* supprimer tous les elements de la liste, renvoie la liste L vide */
Liste_Segment supprimer_liste_Segment(Liste_Segment L);

/* concatener L2 a la suite de L1, renvoie la liste L1 modifiee */
Liste_Segment concatener_liste_Segment(Liste_Segment L1, Liste_Segment L2);

/* si la liste est non vide, la fonction supprime le premier element de L 
    si la liste est vide, la fonction ne fait rien 
    la fonction renvoie la liste (eventuellement) modifiee */
Liste_Segment supprimer_premier_element_liste_Segment(Liste_Segment L);

/* creer une sequence de segments sous forme d'un tableau de segments 
    a partir de la liste de segments L */
Tableau_Segment sequence_segments_liste_vers_tableau(Liste_Segment L);

/* ecrire le contour L a l'ecran 
    cette fonction montre un exemple de conversion d'une liste de points en
    tableau de points afin de pouvoir par la suite acceder aux elements d'une
    sequence de points par indice 
    et renvoie le nombre de segments composant le contour */
void ecrire_liste_segments(Liste_Segment L);

// Simplification d'un contour
//  image : l'image dont on veut simplifier le contour
//  contour : le contour à simplifier
//  seuil : le seuil de simplification
//  retourne le contour simplifié

/* algorithme de Douglas-Peucker */
Liste_Segment simplification_douglas_peucker(Tableau_Point contour, int j1, int j2, double seuil);

// Ecriture d'une liste de segments
void ecrire_ens_contours_simp_sequence_segments(Liste_Segment L, int *s);

// Ecriture d'une liste de segments apres conversion en tableau
void ecrire_ens_contours_simp_tableau_segments(Liste_Segment L, int *s);

// creer le fichier eps d'une liste de segments
void cree_eps_de_segment(Image I, Liste_Segment L, FILE *fich, int mode);

/*----------------------------BEZIER2------------------------------------*/

/* creer une cellule de liste avec l'element v 
    renvoie le pointeur sur la cellule de liste creee
    la fonction s'arrete si la creation n'a pas pu se faire */
Cellule_Liste_Bezier2 *creer_element_liste_Bezier2(Bezier2 v);

/* creer une liste vide */
Liste_Bezier2 creer_liste_Bezier2_vide();

/* ajouter l'element e en fin de la liste L, renvoie la liste L modifiee */
Liste_Bezier2 ajouter_element_liste_Bezier2(Liste_Bezier2 L, Bezier2 e);

/* supprimer tous les elements de la liste, renvoie la liste L vide */
Liste_Bezier2 supprimer_liste_Bezier2(Liste_Bezier2 L);

/* concatener L2 a la suite de L1, renvoie la liste L1 modifiee */
Liste_Bezier2 concatener_liste_Bezier2(Liste_Bezier2 L1, Liste_Bezier2 L2);

/* si la liste est non vide, la fonction supprime le premier element de L 
    si la liste est vide, la fonction ne fait rien 
    la fonction renvoie la liste (eventuellement) modifiee */
Liste_Bezier2 supprimer_premier_element_liste_Bezier2(Liste_Bezier2 L);

/* creer une sequence de bezier2 sous forme d'un tableau de bezier2 
    a partir de la liste de bezier2 L */
Tableau_Bezier2 sequence_bezier2_liste_vers_tableau(Liste_Bezier2 L);

/* ecrire le contour L a l'ecran 
    cette fonction montre un exemple de conversion d'une liste de points en
    tableau de points afin de pouvoir par la suite acceder aux elements d'une
    sequence de points par indice 
    et renvoie le nombre de segments composant le contour */
void ecrire_liste_bezier2(Liste_Bezier2 L);

// Approximation d'un contour de n points (n = j2 - j1) par un courbe de bezier2
Bezier2 approx_bezier2(Tableau_Point contour, int j1, int j2);

/* algorithme de Douglas-Peucker */
Liste_Bezier2 simplification_douglas_peucker_bezier2(Tableau_Point contour, int j1, int j2, double seuil);

// Ecriture d'une liste de bezier2
void ecrire_ens_contours_simp_sequence_bezier2(Liste_Bezier2 L, int *s);

// Ecriture d'une liste de bezier2 apres conversion en tableau
void ecrire_ens_contours_simp_tableau_bezier2(Liste_Bezier2 L, int *s);	

// cree eps de bezier2  
void cree_eps_de_bezier2(Image I, Liste_Bezier2 B2, FILE *fich, int mode);

/*----------------------------BEZIER3------------------------------------*/

/* creer une cellule de liste avec l'element v 
    renvoie le pointeur sur la cellule de liste creee
    la fonction s'arrete si la creation n'a pas pu se faire */
Cellule_Liste_Bezier3 *creer_element_liste_Bezier3(Bezier3 v);

/* creer une liste vide */
Liste_Bezier3 creer_liste_Bezier3_vide();

/* ajouter l'element e en fin de la liste L, renvoie la liste L modifiee */
Liste_Bezier3 ajouter_element_liste_Bezier3(Liste_Bezier3 L, Bezier3 e);

/* supprimer tous les elements de la liste, renvoie la liste L vide */
Liste_Bezier3 supprimer_liste_Bezier3(Liste_Bezier3 L);

/* concatener L2 a la suite de L1, renvoie la liste L1 modifiee */
Liste_Bezier3 concatener_liste_Bezier3(Liste_Bezier3 L1, Liste_Bezier3 L2);

/* si la liste est non vide, la fonction supprime le premier element de L 
    si la liste est vide, la fonction ne fait rien 
    la fonction renvoie la liste (eventuellement) modifiee */
Liste_Bezier3 supprimer_premier_element_liste_Bezier3(Liste_Bezier3 L);

/* creer une sequence de bezier3 sous forme d'un tableau de bezier3 
    a partir de la liste de bezier3 L */
Tableau_Bezier3 sequence_bezier3_liste_vers_tableau(Liste_Bezier3 L);

/* ecrire le contour L a l'ecran 
    cette fonction montre un exemple de conversion d'une liste de points en
    tableau de points afin de pouvoir par la suite acceder aux elements d'une
    sequence de points par indice 
    et renvoie le nombre de segments composant le contour */
void ecrire_liste_bezier3(Liste_Bezier3 L);

// Approximation d'un contour de n points (n = j2 - j1) par un courbe de bezier2
Bezier3 approx_bezier3(Tableau_Point contour, int j1, int j2);

/* algorithme de Douglas-Peucker */
Liste_Bezier3 simplification_douglas_peucker_bezier3(Tableau_Point contour, int j1, int j2, double seuil);

// Ecriture d'une liste de bezier3
void ecrire_ens_contours_simp_sequence_bezier3(Liste_Bezier3 L, int *s);

// Ecriture d'une liste de bezier3 apres conversion en tableau
void ecrire_ens_contours_simp_tableau_bezier3(Liste_Bezier3 L, int *s);

// cree eps de bezier3
void cree_eps_de_bezier3(Image I, Liste_Bezier3 B3, FILE *fich, int mode);

#endif /* _SIMPLIFIER_CONTOUR_H_ */
