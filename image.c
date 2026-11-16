/****************************************************************************** 
	Implementation du module image_pbm
	-----------------------------------
	Ce module fournit des fonctions pour manipuler des images au format PBM
	(Portable Bitmap). Les images PBM sont des images binaires où chaque pixel
	est soit blanc (0) soit noir (1). Les fonctionnalités incluent la création,
	la suppression, la lecture, l'écriture, et la manipulation des pixels
	individuels, ainsi que la génération d'un négatif d'une image.
******************************************************************************/

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include"image.h"

/* Macro pour calculer l'indice d'un pixel dans le tableau de pixels de l'image.
	 (_x, _y) sont les coordonnées du pixel, et _I est l'image. */
#define INDICE_PIXEL(_I,_x,_y) ((_x)-1)+(_I).la_largeur_de_l_image*((_y)-1)

/* Fonction pour créer une image PBM de dimensions L x H avec tous les pixels blancs. */
Image creer_image(UINT L, UINT H)
{
	Image I;
	UINT i;
	
	// Initialisation des dimensions de l'image
	I.la_largeur_de_l_image = L;
	I.la_hauteur_de_l_image = H;
	
	// Allocation dynamique d'un tableau pour les pixels de l'image
	I.pointeur_vers_le_tableau_de_pixels = (Pixel *)malloc(sizeof(Pixel)*L*H);
	
	// Vérification si l'allocation a réussi
	if (I.pointeur_vers_le_tableau_de_pixels == (Pixel *)NULL)
	{
		ERREUR_FATALE("Impossible de creer une image");
	}
	
	// Initialisation de tous les pixels à blanc
	for (i=0; i<L*H; i++)
		I.pointeur_vers_le_tableau_de_pixels[i] = BLANC;
		
	return I;
}

/* Fonction pour libérer la mémoire associée à une image et réinitialiser ses dimensions. */
void supprimer_image(Image *p_I)
{
	free(p_I->pointeur_vers_le_tableau_de_pixels); // Libération de la mémoire
	p_I->la_largeur_de_l_image = 0; // Réinitialisation de la largeur
	p_I->la_hauteur_de_l_image = 0; // Réinitialisation de la hauteur
}

/* Fonction pour obtenir la valeur d'un pixel (x, y) dans l'image I.
	 Retourne BLANC si les coordonnées sont hors de l'image. */
Pixel get_pixel_image(Image I, int x, int y)
{
	if (x<1 || x>I.la_largeur_de_l_image || y<1 || y>I.la_hauteur_de_l_image)
		return BLANC; // Retourne blanc si hors limites
	return I.pointeur_vers_le_tableau_de_pixels[INDICE_PIXEL(I,x,y)];
}

/* Fonction pour modifier la valeur d'un pixel (x, y) dans l'image I.
	 Ne fait rien si les coordonnées sont hors de l'image. */
void set_pixel_image(Image I, int x, int y, Pixel v)
{
	if (x<1 || x>I.la_largeur_de_l_image || y<1 || y>I.la_hauteur_de_l_image)
		return; // Ne fait rien si hors limites
	I.pointeur_vers_le_tableau_de_pixels[INDICE_PIXEL(I,x,y)] = v;
}

/* Fonction pour obtenir la largeur de l'image I. */
UINT largeur_image(Image I)
{
	return I.la_largeur_de_l_image;
}

/* Fonction pour obtenir la hauteur de l'image I. */
UINT hauteur_image(Image I)
{
	return I.la_hauteur_de_l_image;
}

/* Fonction pour lire l'en-tête d'un fichier PBM.
	 Vérifie si le fichier commence par "P1" et ignore les lignes de commentaires. */
void entete_fichier_pbm(FILE *f)
{
	char *ligne;
	size_t n;
	ssize_t l_ligne;

	// Revenir au début du fichier
	fseek(f, 0, SEEK_SET);
	
	// Lecture de la première ligne
	ligne = (char *)NULL;
	n = 0;
	l_ligne = getline(&ligne, &n, f);
	
	// Vérification si la première ligne est correcte (doit commencer par "P1")
	if (l_ligne < 3)
	{
		ERREUR_FATALE("entete_fichier_pbm : ligne 1 incorrecte\n");
	}
	if ((ligne[0] != 'P') || (ligne[1] != '1'))
	{
		ERREUR_FATALE("entete_fichier_pbm : ligne 1 incorrecte\n");
	}
	free(ligne);
	
	// Lecture des lignes de commentaires (commençant par '#')
	BOOL boucle_ligne_commentaire = TRUE;
	do
	{
		// Vérification de la fin du fichier
		if (feof(f))
		{
			ERREUR_FATALE("entete_fichier_pbm : fin fichier inattendue\n");
		}
		
		// Lecture d'un caractère pour vérifier s'il s'agit d'un commentaire
		char c;
		fscanf(f, "%c", &c);
		if (c=='#')
		{
			// Lire le reste de la ligne de commentaire
			ligne = (char *)NULL;
			n = 0;
			l_ligne = getline(&ligne, &n, f);
			free(ligne);
		}
		else
		{
			// Reculer d'un caractère si ce n'est pas un commentaire
			fseek(f, -1, SEEK_CUR);
			boucle_ligne_commentaire = FALSE;
		}
	} while (boucle_ligne_commentaire);
}

/* Fonction pour lire une image PBM à partir d'un fichier.
	 Arrête le programme en cas d'erreur dans le fichier. */
Image lire_fichier_image(char *nom_f)
{
	FILE *f;
	UINT L,H;
	UINT x,y;
	int res_fscanf;
	Image I;
	
	// Ouverture du fichier en lecture
	f = fopen(nom_f, "r");
	if (f == (FILE *)NULL)
	{
		ERREUR_FATALE("lire_fichier_image : ouverture du fichier impossible\n");
	}
	
	// Lecture de l'en-tête
	entete_fichier_pbm(f);
	
	// Lecture des dimensions de l'image
	res_fscanf = fscanf(f, "%d", &L);
	if (res_fscanf != 1)
	{
		ERREUR_FATALE("lire_fichier_image : dimension L incorrecte\n");
	}
	res_fscanf = fscanf(f, "%d", &H);
	if (res_fscanf != 1)
	{
		ERREUR_FATALE("lire_fichier_image : dimension H incorrecte\n");
	}
	
	// Création de l'image avec les dimensions lues
	I = creer_image(L,H);
	
	// Lecture des pixels de l'image
	x = 1; y = 1;
	while (!feof(f) && y<=H)
	{
		char c;
		// Lecture d'un caractère, en ignorant les caractères autres que '0' et '1'
		fscanf(f, "%c", &c);
		while (!feof(f) && !(c == '0' || c == '1'))
		{
			fscanf(f, "%c", &c);
		}
		if (!feof(f))
		{
			// Mise à jour du pixel dans l'image
			set_pixel_image(I,x,y,c=='1' ? NOIR : BLANC );
			x++;
			if (x>L)
			{
				x = 1; y++;
			}
		}
	}   
	
	// Fermeture du fichier
	fclose(f);
	
	return I;
}

/* Fonction pour afficher une image PBM sur la console. */
void ecrire_image(Image I)
{
	UINT i;
	UINT L,H;

	L = largeur_image(I); // Largeur de l'image
	H = hauteur_image(I); // Hauteur de l'image
	
	// Parcours de tous les pixels de l'image
	for ( i=0; i<L*H; i++ ){
		if (i%L == 0){
			printf("\n"); // Nouvelle ligne pour chaque ligne de l'image
		}
		// Affichage du pixel (0 pour blanc, 1 pour noir)
		printf("%c", get_pixel_image(I, (i%L) + 1, (i/L) + 1) == BLANC ? '0' : '1');
	}
	printf("\n");
}

/* Fonction pour créer une image "négatif" à partir d'une image donnée.
	 L'image originale n'est pas modifiée. */
Image negatif_image(Image I)
{
	UINT L,H;
	UINT i;
	Image I_negatif;

	L = largeur_image(I); // Largeur de l'image
	H = hauteur_image(I); // Hauteur de l'image
	I_negatif = creer_image(L,H); // Création de l'image négative

	// Parcours de tous les pixels pour inverser leur couleur
	for (i=0; i<L*H; i++){
		if (get_pixel_image(I, (i%L) + 1, (i/L) + 1) == BLANC){
			set_pixel_image(I_negatif, (i%L) + 1, (i/L) + 1, NOIR);
		}
		else{
			set_pixel_image(I_negatif, (i%L) + 1, (i/L) + 1, BLANC);
		}
	}
	return I_negatif; // Retourne l'image négative
}
