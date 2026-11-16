/****************************************************************************** 
  Implementation du module calcul_contour
  Ce module contient les fonctions nécessaires pour calculer les contours
  d'une image et les manipuler.
******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "image.h"
#include "geometrie2d.h"
#include "robot.h"
#include "calcul_contour.h"

/* Macro donnant l'indice du pixel de coordonnées (_x,_y) de l'image _I 
	dans le tableau de pixels de l'image _I */
#define INDICE_PIXEL(_I,_x,_y) ((_x)-1)+(_I).la_largeur_de_l_image*((_y)-1)

/* Crée une cellule de liste avec l'élément v 
	Renvoie le pointeur sur la cellule de liste créée
	La fonction s'arrête si la création n'a pas pu se faire */
Cellule_Liste_Point *creer_element_liste_Point(Point v)
{
	Cellule_Liste_Point *el;
	el = (Cellule_Liste_Point *)malloc(sizeof(Cellule_Liste_Point));
	if (el == NULL)
	{
		/* Affiche une erreur et arrête le programme si l'allocation échoue */
		fprintf(stderr, "creer_element_liste_Point : allocation impossible\n");
		exit(-1);
	}
	el->data = v;  /* Initialise les données de la cellule */
	el->suiv = NULL; /* Initialise le pointeur suivant à NULL */
	return el;
}

/* Crée une liste vide */
Liste_Point creer_liste_Point_vide()
{
	Liste_Point L = {0, NULL, NULL}; /* Initialise une liste vide avec taille 0 */
	return L;
}

/* Ajoute l'élément e en fin de la liste L, renvoie la liste L modifiée */
Liste_Point ajouter_element_liste_Point(Liste_Point L, Point e)
{
	Cellule_Liste_Point *el;
	
	/* Crée une nouvelle cellule pour l'élément e */
	el = creer_element_liste_Point(e);
	if (L.taille == 0)
	{
		/* Si la liste est vide, le nouvel élément devient le premier et le dernier */
		L.first = L.last = el;
	}
	else
	{
		/* Sinon, ajoute l'élément à la fin de la liste */
		L.last->suiv = el;
		L.last = el;
	}
	L.taille++; /* Incrémente la taille de la liste */
	return L;
}

/* Supprime tous les éléments de la liste, renvoie la liste L vide */
Liste_Point supprimer_liste_Point(Liste_Point L)
{
	Cellule_Liste_Point *el = L.first;
	
	/* Parcourt la liste et libère chaque cellule */
	while (el) 
	{		
		Cellule_Liste_Point *suiv = el->suiv; /* Sauvegarde le pointeur suivant */
		free(el); /* Libère la cellule actuelle */
		el = suiv; /* Passe à la cellule suivante */
	}
	/* Réinitialise la liste à vide */
	L.first = L.last = NULL; 
	L.taille = 0;
	return L;
}

/* Concatène L2 à la suite de L1, renvoie la liste L1 modifiée */
Liste_Point concatener_liste_Point(Liste_Point L1, Liste_Point L2)
{
	/* Cas où l'une des deux listes est vide */
	if (L1.taille == 0) return L2; 
	if (L2.taille == 0) return L1;
	
	/* Les deux listes sont non vides */
	L1.last->suiv = L2.first; /* Lien entre le dernier élément de L1 et le premier de L2 */
	L1.last = L2.last;        /* Le dernier élément de L1 devient celui de L2 */
	L1.taille += L2.taille;   /* Met à jour la taille de L1 */
	return L1;
}

/* Si la liste est non vide, la fonction supprime le premier élément de L 
	Si la liste est vide, la fonction ne fait rien 
	La fonction renvoie la liste (éventuellement) modifiée */
Liste_Point supprimer_premier_element_liste_Point(Liste_Point L)
{
	/* Cas d'une liste L vide : ne rien faire */
	if (L.taille == 0) return L;
	
	/* Pointeur vers le premier élément */
	Cellule_Liste_Point *e1 = L.first;  
	/* Pointeur vers le deuxième élément */
	Cellule_Liste_Point *e2 = e1->suiv; 
	
	/* Supprimer l'élément pointé par e1 */
	free(e1);
	
	/* Mettre à jour la structure L */
	L.first = e2; /* Le deuxième élément devient le premier */
	if (e2 == NULL)    /* Cas d'une liste L avec un seul élément */
		L.last = NULL; /* La liste L devient une liste vide */
	L.taille--; /* Décrémenter la taille de la liste */
	return L;
}

/* Crée une séquence de points sous forme d'un tableau de points 
	à partir de la liste de points L */
Tableau_Point sequence_points_liste_vers_tableau(Liste_Point L)
{
	Tableau_Point T;
	
	/* Taille de T = taille de L */
	T.taille = L.taille;
	
	/* Allocation dynamique du tableau de Point */
	T.tab = malloc(sizeof(Point) * T.taille);
	if (T.tab == NULL)
	{
		/* Allocation impossible : arrêt du programme avec un message */
		fprintf(stderr, "sequence_points_liste_vers_tableau : ");
		fprintf(stderr, " allocation impossible\n");
		exit(-1);
	}
	
	/* Remplir le tableau de points T en parcourant la liste L */
	int k = 0; /* Indice de l'élément dans T.tab */
	Cellule_Liste_Point *el = L.first; /* Pointeur sur l'élément dans L */
	while (el) 
	{
		/* Copier les données de la cellule dans le tableau */
		T.tab[k] = el->data;
		k++; /* Incrémenter k */
		el = el->suiv; /* Passer à l'élément suivant dans la liste chaînée */
	}
	
	return T;
}

/* Écrire le contour L à l'écran 
	Cette fonction montre un exemple de conversion d'une liste de points en
	tableau de points afin de pouvoir par la suite accéder aux éléments d'une
	séquence de points par indice 
	Et renvoie le nombre de segments composant le contour */
void ecrire_contour(Liste_Point L)
{
	/* Convertir la liste de points en tableau de points */
	Tableau_Point TP = sequence_points_liste_vers_tableau(L);
	int k;
	int nP = TP.taille; /* Nombre de points dans le contour */
	
	/* Afficher les points du contour */
	printf("Contour avec %d points\n[", nP);
	for (k = 0; k < nP; k++)
	{	
		Point P = TP.tab[k]; /* Récupérer le point d'indice k */
		printf(" (%5.1f,%5.1f)", P.x, P.y);
	} 
	printf("]\n");
	
	/* Libérer la mémoire allouée pour le tableau de points */
	free(TP.tab);
}

/* Version liste chaînée : écrire l'ensemble des contours sous forme de séquence de points */
void ecrire_ens_contours_sequence_points(Liste_Point L){
	
	Cellule_Liste_Point *cel = L.first; /* Pointeur sur la première cellule */
	int i = 1; /* Numéro du contour */
	int k = 1; /* Compteur pour parcourir la liste */

	/* Vérifier si la liste contient un seul élément */
	if (L.taille == 1){
		printf("HUH!!! Image vide ??\n");
		return;
	}

	/* Afficher le premier contour */
	printf("Contour %d:\n", i);
	
	/* Parcourir la liste chaînée */
	while (cel != NULL){
		/* Vérifier si le point est un séparateur (-1, -1) */
		if (cel->data.x == -1 && cel->data.y == -1){
			printf("\n\n"); /* Séparateur entre contours */
			i++; /* Passer au contour suivant */
			if (k != L.taille){
				printf("Contour %d:\n", i);
			}
		} else {
			/* Afficher les coordonnées du point */
			printf(" (%5.1f, %5.1f)\n", cel->data.x, cel->data.y);
		}
		cel = cel->suiv; /* Passer à la cellule suivante */
		k++;
	}
} 

/* Version tableau : écrire l'ensemble des contours sous forme de tableau de points */
void ecrire_ens_contours_tableau_points(Liste_Point L){

	/* Convertir la liste de points en tableau de points */
	Tableau_Point TP = sequence_points_liste_vers_tableau(L);
	int nP = TP.taille; /* Nombre de points dans le tableau */
	int i = 1; /* Numéro du contour */
	
	/* Vérifier si le tableau contient un seul point */
	if (nP == 1){
		printf("HUH!!! Image vide ??\n");
		return;
	}

	/* Afficher le premier contour */
	printf("Contour %d:\n", i);
	
	/* Parcourir le tableau de points */
	for (int k = 0; k < nP; k++){
		Point P = TP.tab[k]; /* Récupérer le point d'indice k */
		/* Vérifier si le point est un séparateur (-1, -1) */
		if (P.x == -1 && P.y == -1){
			printf("\n\n"); /* Séparateur entre contours */
			i++; /* Passer au contour suivant */
			if (k + 1 != nP){
				printf("Contour %d:\n", i);
			}
		} else {
			/* Afficher les coordonnées du point */
			printf(" (%5.1f, %5.1f)\n", P.x, P.y);
		}
	}
}


/* Fonction pour calculer le nombre de segments dans une liste de points L
	et mettre à jour le nombre de contours via le pointeur nbre_contours */
int calcul_nbre_segments(Liste_Point L, int *nbre_contours){

	/* Convertir la liste de points en tableau de points pour un accès par indice */
	Tableau_Point TP = sequence_points_liste_vers_tableau(L);
	int nP = TP.taille; /* Nombre de points dans le tableau */
	int nbre_seg = 0;   /* Initialisation du compteur de segments */

	/* Parcourir tous les points du tableau */
	for (int i = 0; i < nP; i++){
		/* Vérifier si le point est un séparateur (-1, -1) */
		if (TP.tab[i].x == -1 && TP.tab[i].y == -1){
			(*nbre_contours)++; /* Incrémenter le nombre de contours */
		}else {
			nbre_seg++; /* Incrémenter le nombre de segments */
		}
	}

	/* Libérer la mémoire allouée pour le tableau de points */
	free(TP.tab);
	
	return nbre_seg; /* Retourner le nombre total de segments */
}

/* Fonction pour créer une image masque à partir d'une image donnée I */
Image creer_image_masque(Image I){

	/* Récupérer les dimensions de l'image */
	UINT L = largeur_image(I);
	UINT H = hauteur_image(I);

	/* Créer une nouvelle image vide avec les mêmes dimensions */
	Image image_masque = creer_image(L, H);

	/* Parcourir tous les pixels de l'image */
	for (int i = 0; i< L*H; i++){
		/* Vérifier si le pixel courant est NOIR et le pixel au-dessus est BLANC */
		if (get_pixel_image(I, (i%L) + 1, (i/L) + 1) == NOIR){
				if (get_pixel_image(I, (i%L) + 1, (i/L) ) == BLANC){
				/* Marquer le pixel correspondant dans l'image masque comme NOIR */
				set_pixel_image(image_masque, (i%L) + 1, (i/L) + 1, NOIR);
			}
		}
	}
	return image_masque; /* Retourner l'image masque */
}

/* Fonction pour trouver le premier pixel de départ pour le calcul des contours */
int trouver_pixel_depart(Image I,int *x, int *y){

	 /* Récupérer les dimensions de l'image */
	 UINT L = largeur_image(I);
	 UINT H = hauteur_image(I);
	int flag = 1; /* Indicateur pour signaler si un pixel de départ est trouvé */

	 /* Parcourir tous les pixels de l'image */
	 for (int i = 0; i < L*H; i++){
		  /* Vérifier si le pixel courant est NOIR et le pixel au-dessus est BLANC */
		  if (get_pixel_image(I, (i%L) + 1, (i/L) + 1) == NOIR && get_pixel_image(I, (i%L) + 1, (i/L) ) == BLANC){
				*x = (i%L) + 1; /* Enregistrer les coordonnées du pixel de départ */
				*y = (i/L) + 1;
			flag = 0; /* Pixel de départ trouvé */
				return flag;            
		  }
	 }
	return flag; /* Retourner l'indicateur (1 si aucun pixel trouvé, 0 sinon) */
}

/* Fonction pour mettre à jour l'orientation du robot en fonction de son environnement */
void nouvelle_orientation(Image I, double x, double y, Robot *r){
	 Pixel pG, pD; /* Pixels à gauche et à droite du robot */
	 switch (r->o) /* Vérifier l'orientation actuelle du robot */
	 {
	 case Nord:
		  pG = get_pixel_image(I, x, y); /* Pixel à gauche */
		  pD = get_pixel_image(I, x + 1, y); /* Pixel à droite */
		  break;
	 case Sud:
		  pG = get_pixel_image(I, x + 1, y + 1);
		  pD = get_pixel_image(I, x, y + 1);
		  break;
	 case Est:
		  pG = get_pixel_image(I, x + 1, y);
		  pD = get_pixel_image(I, x + 1, y + 1);
		  break;
	 case Ouest:
		  pG = get_pixel_image(I, x, y + 1);
		  pD = get_pixel_image(I, x, y);
		  break;
	 default:
		  break;
	 }
	 if (pG == NOIR){ /* Si le pixel à gauche est NOIR, tourner à gauche */
		  tourner_a_gauche(r);
	 }else if (pD == BLANC){ /* Si le pixel à droite est BLANC, tourner à droite */
		  tourner_a_droite(r);
	 }
}

/* Fonction pour calculer un contour à partir d'une image et d'une image masque */
Liste_Point calcul_contour(Image I, Image image_masque){
	 
	 int x, y; /* Coordonnées du pixel de départ */
	 double xo, yo; /* Coordonnées initiales du robot */
	int flag; /* Indicateur pour signaler si un contour est trouvé */

	/* Créer une liste vide pour stocker les points du contour */
	Liste_Point L = creer_liste_Point_vide();

	 /* Trouver le pixel de départ */
	 flag = trouver_pixel_depart(image_masque, &x, &y);
	if (flag == 1){ /* Si aucun pixel de départ n'est trouvé, retourner une liste vide */
		return L ;
	}
	 xo = x - 1; /* Initialiser les coordonnées du robot */
	 yo = y - 1;
	
	 Robot *r = creer_robot(xo, yo); /* Créer un robot à la position initiale */

	 do{
		  /* Ajouter la position actuelle du robot à la liste */
		  L = ajouter_element_liste_Point(L, r->pos);
		if (r->o == Est){
			/* Marquer le pixel comme traité dans l'image masque */
			image_masque.pointeur_vers_le_tableau_de_pixels[INDICE_PIXEL(image_masque, (int)r->pos.x + 1, (int)r->pos.y + 1)] = BLANC;
		}
		avancer(r); /* Faire avancer le robot */
		  nouvelle_orientation(I, r->pos.x, r->pos.y, r); /* Mettre à jour l'orientation */
	 }while (r->pos.x != xo || r->pos.y != yo || r->o != Est); /* Continuer jusqu'à revenir au point de départ */
	 
	 /* Ajouter le dernier point pour fermer le contour */
	 L = ajouter_element_liste_Point(L, r->pos);

	detruire_robot(r); /* Libérer la mémoire allouée au robot */

	 return L; /* Retourner la liste des points du contour */
}

/* Fonction pour calculer l'ensemble des contours d'une image */
Liste_Point calcul_ens_contours(Image I, Image image_masque){
	
	/* Créer une liste vide pour stocker tous les contours */
	Liste_Point L = creer_liste_Point_vide();
	Liste_Point L1 = creer_liste_Point_vide(); /* Liste pour un contour individuel */
	Point P = {-1, -1}; /* Point séparateur entre contours */
	
	while (TRUE){
		/* Calculer un contour */
		L1 = calcul_contour(I, image_masque);
		if (L1.taille == 0){ /* Si aucun contour n'est trouvé, arrêter */
			break;
		}
		/* Ajouter le contour à la liste principale */
		L = concatener_liste_Point(L, L1);
		/* Ajouter un point séparateur */
		L = ajouter_element_liste_Point(L, P);
	}
	
	return L; /* Retourner la liste des contours */
}

/* Fonction pour créer un fichier EPS représentant les contours d'une image */
void cree_eps(Image I, Liste_Point L, FILE *fich, int mode){

	/* Écrire l'en-tête du fichier EPS */
	fprintf(fich, "%%!PS-Adobe-3.0 EPSF-3.0\n");
	fprintf(fich, "%%%%BoundingBox 0 0 %u %u\n", largeur_image(I), hauteur_image(I));

	/* Parcourir la liste des points pour écrire les instructions PostScript */
	Cellule_Liste_Point *cel = L.first;

	/* Déplacer le curseur au premier point */
	fprintf(fich, "%5.1f %5.1f moveto ", cel->data.x, hauteur_image(I) - cel->data.y);
	cel = cel->suiv;

	while (cel != NULL){
		if (cel->data.x == -1 && cel->data.y == -1){ /* Si le point est un séparateur */
			cel = cel->suiv;
			if (cel == NULL){
				break;
			}
			/* Déplacer le curseur au début du prochain contour */
			fprintf(fich, "%5.1f %5.1f moveto ", cel->data.x, hauteur_image(I) - cel->data.y);
		}else {
			/* Tracer une ligne vers le point suivant */
			fprintf(fich, "%5.1f %5.1f lineto ", cel->data.x, hauteur_image(I) - cel->data.y);
		}
		cel = cel->suiv;	
	}

	/* Définir l'épaisseur du trait */
	fprintf(fich, "\n0 setlinewidth ");
	
	if (mode == 1){
		fprintf(fich, "stroke\n"); /* Tracer les contours */
	}else {
		fprintf(fich, "fill\n"); /* Remplir les contours */
	}
	
	fprintf(fich, "showpage"); /* Terminer la page */
}

