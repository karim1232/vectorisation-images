/****************************************************************************** 
    Module simplifier_contour
    Ce module contient les fonctions nécessaires pour simplifier les contours
    d'une image en utilisant des segments ou des courbes de Bézier. Il inclut
    des algorithmes comme Douglas-Peucker pour la simplification.
******************************************************************************/

#include <stdio.h>
#include <stdlib.h>

#include "image.h"
#include "calcul_contour.h"
#include "robot.h"
#include "geometrie2d.h"
#include "simplifier_contour.h"

//#define DEBUG 
//#define AFFICHAGE

/*----------------------------SEGMENTS------------------------------------*/

/* Crée une cellule de liste contenant un segment donné.
    Renvoie un pointeur sur la cellule créée.
    Arrête le programme si l'allocation échoue. */
Cellule_Liste_Segment *creer_element_liste_Segment(Segment v) {
     Cellule_Liste_Segment *el;

     // Allocation mémoire pour une cellule de liste
     el = (Cellule_Liste_Segment *)malloc(sizeof(Cellule_Liste_Segment));
     if (el == NULL) {
          fprintf(stderr, "creer_element_liste_Segment : allocation impossible\n");
          exit(-1);
     }

     // Initialisation des données de la cellule
     el->data = v;
     el->suiv = NULL;
     return el;
}

/* Crée une liste vide de segments.
    Renvoie une structure Liste_Segment initialisée. */
Liste_Segment creer_liste_Segment_vide() {
     Liste_Segment L = {0, NULL, NULL};
     return L;
}

/* Ajoute un segment à la fin de la liste.
    Renvoie la liste modifiée. */
Liste_Segment ajouter_element_liste_Segment(Liste_Segment L, Segment e) {
     Cellule_Liste_Segment *el;

     // Crée une nouvelle cellule pour le segment
     el = creer_element_liste_Segment(e);
     
     if (L.taille == 0) {
          // Si la liste est vide, le segment devient le premier et le dernier élément
          L.first = L.last = el;
     } else {
          // Sinon, ajoute le segment à la fin
          L.last->suiv = el;
          L.last = el;
     }
     L.taille++;
     return L;
}

/* Supprime tous les éléments de la liste.
    Renvoie une liste vide. */
Liste_Segment supprimer_liste_Segment(Liste_Segment L) {
     Cellule_Liste_Segment *el = L.first;

     // Parcourt la liste et libère chaque cellule
     while (el) {
          Cellule_Liste_Segment *suiv = el->suiv;
          free(el);
          el = suiv;
     }
     // Réinitialise la liste
     L.first = L.last = NULL;
     L.taille = 0;
     return L;
}

/* Concatène deux listes de segments.
    Renvoie la première liste modifiée. */
Liste_Segment concatener_liste_Segment(Liste_Segment L1, Liste_Segment L2) {
     // Si l'une des listes est vide, retourne l'autre
     if (L1.taille == 0) return L2;
     if (L2.taille == 0) return L1;

     // Lie la fin de L1 au début de L2
     L1.last->suiv = L2.first;
     L1.last = L2.last;
     L1.taille += L2.taille;
     return L1;
}

/* Supprime le premier élément de la liste, si elle n'est pas vide.
    Renvoie la liste modifiée. */
Liste_Segment supprimer_premier_element_liste_Segment(Liste_Segment L) {
     // Si la liste est vide, ne fait rien
     if (L.taille == 0) return L;
     
     // Supprime le premier élément
     Cellule_Liste_Segment *e1 = L.first;
     Cellule_Liste_Segment *e2 = e1->suiv;
     free(e1);

     // Met à jour la liste
     L.first = e2;
     if (e2 == NULL) // Si la liste devient vide
          L.last = NULL;
     L.taille--;
     return L;
}

/* Convertit une liste de segments en un tableau de segments.
    Renvoie le tableau de segments. */
Tableau_Segment sequence_segments_liste_vers_tableau(Liste_Segment L) {
     Tableau_Segment T;

     // Initialise la taille du tableau
     T.taille = L.taille;

     // Alloue de la mémoire pour le tableau
     T.tab = malloc(sizeof(Segment) * T.taille);
     if (T.tab == NULL) {
          fprintf(stderr, "sequence_segments_liste_vers_tableau : allocation impossible\n");
          exit(-1);
     }

     // Remplit le tableau avec les segments de la liste
     int k = 0;
     Cellule_Liste_Segment *el = L.first;
     while (el) {
          T.tab[k] = el->data;
          k++;
          el = el->suiv;
     }

     return T;
}

/* Affiche une liste de segments sous forme de tableau. */
void ecrire_liste_segments(Liste_Segment L) {
     Tableau_Segment TS = sequence_segments_liste_vers_tableau(L);
     int k;
     int nS = TS.taille;

     printf("Contour avec %d segments\n[", nS);
     for (k = 0; k < nS; k++) {	
          Segment S = TS.tab[k]; // Récupère le segment d'indice k
          printf(" [ (%5.1f,%5.1f) (%5.1f,%5.1f) ]", S.a.x, S.a.y, S.b.x, S.b.y);
     } 
     printf("]\n");

     free(TS.tab); // Libère la mémoire du tableau
}

/* Affiche les contours simplifiés sous forme de liste chaînée. */
void ecrire_ens_contours_simp_sequence_segments(Liste_Segment L, int *s) {
     Cellule_Liste_Segment *cel = L.first;
    int k = 1;
    #ifdef AFFICHAGE
     int i = 1;
     int compteur = 1;
    #endif
     if (L.taille == 1) {
          printf("HUH!!! Image vide ??\n");
          return;
     }

     #ifdef AFFICHAGE
     printf("Contour %d:\n", i);
     #endif
    
     while (cel != NULL) {
          if (cel->data.a.x == -1 && cel->data.a.y == -1 && cel->data.b.x == -1 && cel->data.b.y == -1) {
                #ifdef AFFICHAGE
                printf("\n\n");
                #endif
                if (k != L.taille) {
                     #ifdef AFFICHAGE
                     printf("Contour %d:\n", i);
                     #endif
                }
          } else {
                #ifdef AFFICHAGE
                printf(" Segment %d: [ (%5.1f, %5.1f) (%5.1f, %5.1f) ] \n", compteur, cel->data.a.x, cel->data.a.y, cel->data.b.x, cel->data.b.y);
                #endif
                (*s)++;
          }
          cel = cel->suiv;
          k++;
     }
} 

/* Affiche les contours simplifiés sous forme de tableau. */
void ecrire_ens_contours_simp_tableau_segments(Liste_Segment L, int *s) {
     Tableau_Segment TS = sequence_segments_liste_vers_tableau(L);
     int nS = TS.taille;
     #ifdef AFFICHAGE
     int i = 1;
     int compteur = 1;
     #endif
     if (nS == 1) {
          printf("HUH!!! Image vide ??\n");
          return;
     }

     #ifdef AFFICHAGE
     printf("Contour %d:\n", i);
     #endif
    
     for (int k = 0; k < nS; k++) {
          Segment S = TS.tab[k]; // Récupère le segment d'indice k
          if (S.a.x == -1 && S.a.y == -1 && S.b.x == -1 && S.b.y == -1) {
                #ifdef AFFICHAGE
                printf("\n\n");
                #endif
                if (k + 1 != nS) {
                     #ifdef AFFICHAGE
                     printf("Contour %d:\n", i);
                     #endif
                }
          } else {
                #ifdef AFFICHAGE
                printf(" Segment %d: [ (%5.1f, %5.1f) (%5.1f, %5.1f) ] \n", compteur, S.a.x, S.a.y, S.b.x, S.b.y);
                #endif
                (*s)++;
          }
     }
}

/* Simplifie un contour en utilisant l'algorithme de Douglas-Peucker.
    Renvoie une liste de segments simplifiés. */
Liste_Segment simplification_douglas_peucker(Tableau_Point contour, int j1, int j2, double d) {
     // Crée un segment entre les points j1 et j2
     Segment S = cree_segment(contour.tab[j1], contour.tab[j2]);
     Liste_Segment L = creer_liste_Segment_vide();
     Liste_Segment L1 = creer_liste_Segment_vide();
     Liste_Segment L2 = creer_liste_Segment_vide();

     double dmax = 0.0;
     double dj;
     int k = j1;

     // Trouve le point le plus éloigné du segment
     for (int j = j1; j < j2; j++) {
          dj = distance_entre_point_et_segment(contour.tab[j], S);
          
          #ifdef DEBUG
          printf("distance entre le point %d et le segment [%d, %d] est: %lf\n\n", j, j1, j2, dj);
          printf("-------------------------------------------------------------------------------------------\n\n");
          #endif

          if (dmax < dj) {
                dmax = dj;
                k = j;
          }
     }

     #ifdef DEBUG
     printf("dmax: %lf, k: %d\n\n", dmax, k);
     printf("-------------Simplifions le segment [%d, %d] ou non ?-------------\n\n\n\n", j1, j2);
     #endif

     // Si la distance maximale est inférieure au seuil, ajoute le segment
     if (dmax <= d) {
          #ifdef DEBUG
          printf("Segment [%d, %d] est simplifie\n\n", j1, j2);
          #endif
          L = ajouter_element_liste_Segment(L, S);
     } else {
          // Sinon, divise le segment en deux et applique récursivement l'algorithme
          #ifdef DEBUG
          printf("Segment [%d, %d] n'est pas simplifie\n\n", j1, j2);
          #endif
          L1 = simplification_douglas_peucker(contour, j1, k, d);
          L2 = simplification_douglas_peucker(contour, k, j2, d);
          L = concatener_liste_Segment(L1, L2);
     }

     #ifdef DEBUG
     printf("-------------Verification que le segment [%d, %d] est bien ajoutee a la liste de segments L-------------\n\n", j1, j2);
     ecrire_liste_segments(L);
     printf("\n\n");
     #endif

     return L; 
}

/* Génère un fichier EPS représentant une liste de segments. */
void cree_eps_de_segment(Image I, Liste_Segment L, FILE *fich, int mode) {
     fprintf(fich, "%%!PS-Adobe-3.0 EPSF-3.0\n");
     fprintf(fich, "%%%%BoundingBox 0 0 %u %u\n", largeur_image(I), hauteur_image(I));

     Cellule_Liste_Segment *cel = L.first;

     // Déplace le curseur au premier point
     fprintf(fich, "%5.1f %5.1f moveto ", cel->data.a.x, hauteur_image(I) - cel->data.a.y);
     cel = cel->suiv;

     // Parcourt la liste et trace les segments
     while (cel != NULL) {
          if (cel->data.a.x == -1 && cel->data.a.y == -1) {
                cel = cel->suiv;
                if (cel == NULL) {
                     break;
                }
                fprintf(fich, "%5.1f %5.1f moveto ", cel->data.a.x, hauteur_image(I) - cel->data.a.y);
          } else {
                fprintf(fich, "%5.1f %5.1f lineto ", cel->data.a.x, hauteur_image(I) - cel->data.a.y);
          }
          cel = cel->suiv;	
     }

     // Définit l'épaisseur des lignes et applique le mode (stroke ou fill)
     fprintf(fich, "\n0 setlinewidth ");
     if (mode == 1) {
          fprintf(fich, "stroke\n");
     } else {
          fprintf(fich, "fill\n");
     }
     fprintf(fich, "showpage");
}

/*----------------------------BEZIER2------------------------------------*/

/* creer une cellule de liste avec l'element v 
    renvoie le pointeur sur la cellule de liste creee
    la fonction s'arrete si la creation n'a pas pu se faire */
    Cellule_Liste_Bezier2 *creer_element_liste_Bezier2(Bezier2 v) {
        Cellule_Liste_Bezier2 *el;
    
        el = (Cellule_Liste_Bezier2 *)malloc(sizeof(Cellule_Liste_Bezier2));
        if (el == NULL) {
            fprintf(stderr, "creer_element_liste_Bezier2 : allocation impossible\n");
            exit(-1);
        }
    
        el->data = v;
        el->suiv = NULL;
        return el;
    }   
    
    /* creer une liste vide */
    Liste_Bezier2 creer_liste_Bezier2_vide() {
        Liste_Bezier2 L = {0, NULL, NULL};
        return L;
    }
    
    /* ajouter l'element e en fin de la liste L, renvoie la liste L modifiee */
    Liste_Bezier2 ajouter_element_liste_Bezier2(Liste_Bezier2 L, Bezier2 e) {
        Cellule_Liste_Bezier2 *el;
    
        el = creer_element_liste_Bezier2(e);
        if (L.taille == 0) {
            /* premier element de la liste */
            L.first = L.last = el;
        } else {
            L.last->suiv = el;
            L.last = el;
        }
        L.taille++;
        return L;
    }
    
    /* Supprimer tous les elements de la liste, renvoie la liste L vide */
    Liste_Bezier2 supprimer_liste_Bezier2(Liste_Bezier2 L) {
        Cellule_Liste_Bezier2 *el = L.first;
    
        while (el) {
            Cellule_Liste_Bezier2 *suiv = el->suiv;
            free(el);
            el = suiv;
        }
        L.first = L.last = NULL;
        L.taille = 0;
        return L;
    }
    
    /* Concatener L2 a la suite de L1, renvoie la liste L1 modifiee */
    Liste_Bezier2 concatener_liste_Bezier2(Liste_Bezier2 L1, Liste_Bezier2 L2){
        /* cas où l'une des deux listes est vide */
        if (L1.taille == 0) return L2;
        if (L2.taille == 0) return L1;
    
    /* les deux listes sont non vides */
        L1.last->suiv = L2.first; /* lien entre L1.last et L2.first */
        L1.last = L2.last;        /* le dernier element de L1 est celui de L2 */
        L1.taille += L2.taille;   /* nouvelle taille pour L1 */
        return L1;
    }
    
    /* si la liste est non vide, la fonction supprime le premier element de L 
        si la liste est vide, la fonction ne fait rien 
        la fonction renvoie la liste (eventuellement) modifiee */
    Liste_Bezier2 supprimer_premier_element_liste_Bezier2(Liste_Bezier2 L) {
        /* cas d'une liste L vide : ne rien faire */
        if (L.taille == 0) return L;
        
        Cellule_Liste_Bezier2 *e1 = L.first;  /* pointeur vers le premier element  */
        Cellule_Liste_Bezier2 *e2 = e1->suiv; /* pointeur vers le deuxieme element */
        
        /* supprimer l'element pointe par e1 */
        free(e1);
        
        /* mettre a jour la structure L */
        L.first = e2;
        if (e2 == NULL)    /* cas d'une liste L avec un seul element */
            L.last = NULL; /* --> la liste L devient une liste vide  */
        L.taille--;
        return L;
    }
    
    /* creer une sequence de Bezier2 sous forme d'un tableau de Bezier2 
        a partir de la liste de Bezier2 L */
    Tableau_Bezier2 sequence_Bezier2_liste_vers_tableau(Liste_Bezier2 L) {
        Tableau_Bezier2 T;
        
        /* taille de T = taille de L */
        T.taille = L.taille;
        
        /* allocation dynamique du tableau de Bezier2 */
        T.tab = malloc(sizeof(Bezier2) * T.taille);
        if (T.tab == NULL) {
            /* allocation impossible : arret du programme avec un message */
            fprintf(stderr, "sequence_Bezier2_liste_vers_tableau : ");
            fprintf(stderr, " allocation impossible\n");
            exit(-1);
        }
        
        /* remplir le tableau de Bezier2 T en parcourant la liste L */
        int k = 0; /* indice de l'element dans T.tab */
        Cellule_Liste_Bezier2 *el = L.first; /* pointeur sur l'element dans L */
        while (el) {
            T.tab[k] = el->data;
            k++; /* incrementer k */
            el = el->suiv; /* passer a l'element suivant dans la liste chainee */
        }
        
        return T;
    }
    
    void ecrire_liste_Bezier2(Liste_Bezier2 L)
    {
        Tableau_Bezier2 TB = sequence_Bezier2_liste_vers_tableau(L);
        int k;
        int nB = TB.taille;
        
        printf("Contour avec %d courbes de Bezier2\n[", nB);
        for (k = 0; k < nB; k++)
        {	
            Bezier2 B = TB.tab[k]; /* recuperer la courbe de Bezier2 d'indice k */
            printf(" [ (%5.1f,%5.1f) (%5.1f,%5.1f) (%5.1f,%5.1f) ]", B.a.x, B.a.y, B.b.x, B.b.y, B.c.x, B.c.y);
        } 
        printf("]\n");
        
        free(TB.tab); /* supprimer le tableau de Bezier2 */
    }
    
    /* Approximation d'une courbe de Bézier quadratique (Bézier2) à partir d'un contour donné */
    Bezier2 approx_bezier2(Tableau_Point contour, int j1, int j2) {
        Bezier2 B;	
        B.a = contour.tab[j1]; // Premier point de contrôle
        B.c = contour.tab[j2]; // Dernier point de contrôle
    
        // Vérification des indices
        if (j2 - j1 < 1) {
            printf("Erreur les deux points sont invalides\n");
            exit(1);
        }
    
        // Cas où il n'y a qu'un seul segment entre les deux points
        if (j2 - j1 == 1) {
            // Le point de contrôle intermédiaire est la moyenne des deux extrémités
            B.b = add_point(B.a, B.c);
            B.b = mult_point_par_scalaire(0.5, B.b); 
        } else {	
            // Calcul des coefficients pour déterminer le point de contrôle intermédiaire
            double n = j2 - j1;
            double alpha = (3 * n) / ((n * n) - 1);
            double beta = (1 - (2 * n)) / (2 * (n + 1));
            #ifdef DEBUG
            printf("alpha: %lf, beta: %lf\n", alpha, beta);
            #endif
            Point p = origine();
    
            // Contribution des points extrêmes
            p = add_point(B.a, B.c);
            p = mult_point_par_scalaire(beta, p);
    
            // Contribution des points intermédiaires
            B.b = origine();
            for (int i = 1; i <= n - 1; i++) {
                B.b = add_point(B.b, contour.tab[j1 + i]);               
            }
            B.b = mult_point_par_scalaire(alpha, B.b);
            B.b = add_point(B.b, p);
        }
        return B;
    }
    
    /* Simplification d'un contour en utilisant l'algorithme de Douglas-Peucker pour Bézier2 */
    Liste_Bezier2 simplification_douglas_peucker_bezier2(Tableau_Point contour, int j1, int j2, double seuil) {
        Liste_Bezier2 L = creer_liste_Bezier2_vide(); // Liste des courbes simplifiées
        Liste_Bezier2 L1 = creer_liste_Bezier2_vide(); // Liste pour la première moitié
        Liste_Bezier2 L2 = creer_liste_Bezier2_vide(); // Liste pour la seconde moitié
        
        double n = j2 - j1;
    
        // Approximation initiale par une courbe de Bézier2
        Bezier2 B = approx_bezier2(contour, j1, j2);
        
        double dmax = 0.0; // Distance maximale entre un point et la courbe
        int k = j1; // Indice du point le plus éloigné
        
        // Calcul de la distance maximale
        for (int j = j1 + 1; j <= j2; j++) {
            int i = j - j1;
            double t = (double)i / n; // Paramètre t pour la courbe
            double dj = distance_point_bezier2(contour.tab[j], B, t);
    
            if (dmax < dj) {
                dmax = dj;
                k = j;
            }
        }
    
        // Si la distance maximale est inférieure au seuil, on garde la courbe
        if (dmax <= seuil) {
            L = ajouter_element_liste_Bezier2(L, B);
        } else {
            // Sinon, on divise le contour en deux parties et on applique récursivement l'algorithme
            L1 = simplification_douglas_peucker_bezier2(contour, j1, k, seuil);
            L2 = simplification_douglas_peucker_bezier2(contour, k, j2, seuil);
            L = concatener_liste_Bezier2(L1, L2);
        }
        return L;
    }
    
    /* Affichage des contours simplifiés sous forme de liste chaînée */
    void ecrire_ens_contours_simp_sequence_bezier2(Liste_Bezier2 L, int *s) {
        Cellule_Liste_Bezier2 *cel = L.first;
        #ifdef AFFICHAGE
        int i = 1; // Numéro du contour
        int compteur = 1; // Numéro de la courbe dans le contour
        #endif
        int k = 1; // Indice dans la liste
        // Vérification si la liste est vide
        if (L.taille == 1) {
            printf("HUH!!! Image vide ??\n");
            return;
        }
    
        #ifdef AFFICHAGE
        printf("Contour %d:\n", i);
        #endif
        
        // Parcours de la liste
        while (cel != NULL) {
            // Détection d'un séparateur de contour
            if (cel->data.a.x == -1 && cel->data.a.y == -1 && cel->data.b.x == -1 && cel->data.b.y == -1 && cel->data.c.x == -1 && cel->data.c.y == -1) {
                #ifdef AFFICHAGE
                printf("\n\n");
                i++;
                compteur = 1;
                #endif
                if (k != L.taille) {
                    #ifdef AFFICHAGE
                    printf("Contour %d:\n", i);
                    #endif
                }
            } else {
                // Affichage d'une courbe de Bézier2
                #ifdef AFFICHAGE
                printf(" Courbe de Bezier2 %d: [ (%5.1f, %5.1f) (%5.1f, %5.1f) (%5.1f, %5.1f) ] \n", compteur, cel->data.a.x, cel->data.a.y, cel->data.b.x, cel->data.b.y, cel->data.c.x, cel->data.c.y);
                compteur++;
                #endif
                (*s)++;
            }
            cel = cel->suiv;
            k++;
        }
    } 
    
    /* Affichage des contours simplifiés sous forme de tableau */
    void ecrire_ens_contours_simp_tableau_bezier2(Liste_Bezier2 L, int *s) {
        Tableau_Bezier2 TB = sequence_Bezier2_liste_vers_tableau(L);
        int nB = TB.taille; // Nombre de courbes
        #ifdef AFFICHAGE
        int i = 1; // Numéro du contour
        int compteur = 1; // Numéro de la courbe dans le contour
        #endif
        
        // Vérification si le tableau est vide
        if (nB == 1) {
            printf("HUH!!! Image vide ??\n");
            return;
        }
    
        #ifdef AFFICHAGE
        printf("Contour %d:\n", i);
        #endif
        
        // Parcours du tableau
        for (int k = 0; k < nB; k++) {
            Bezier2 B = TB.tab[k]; // Récupération de la courbe
            // Détection d'un séparateur de contour
            if (B.a.x == -1 && B.a.y == -1 && B.b.x == -1 && B.b.y == -1 && B.c.x == -1 && B.c.y == -1) {
                #ifdef AFFICHAGE
                printf("\n\n");
                i++;
                compteur = 1;
                #endif
                if (k + 1 != nB) {
                    #ifdef AFFICHAGE
                    printf("Contour %d:\n", i);
                    #endif
                }
            } else {
                // Affichage d'une courbe de Bézier2
                #ifdef AFFICHAGE
                printf(" Courbe de Bezier2 %d: [ (%5.1f, %5.1f) (%5.1f, %5.1f) (%5.1f, %5.1f) ] \n", compteur, B.a.x, B.a.y, B.b.x, B.b.y, B.c.x, B.c.y);
                compteur++;
                #endif
                (*s)++;
            }
        }
        free(TB.tab); // Libération de la mémoire
    }
    
    /* Génération d'un fichier EPS représentant une liste de courbes de Bézier2 */
    void cree_eps_de_bezier2(Image I, Liste_Bezier2 B2, FILE *fich, int mode) {
        fprintf(fich, "%%!PS-Adobe-3.0 EPSF-3.0\n");
        fprintf(fich, "%%%%BoundingBox 0 0 %u %u\n", largeur_image(I), hauteur_image(I));
    
        Cellule_Liste_Bezier2 *cel = B2.first;
        if (cel == NULL) {
            fprintf(stderr, "Erreur: la liste de Bezier2 est vide\n");
            return;
        }
    
        // Conversion de Bézier2 en Bézier3 pour l'affichage
        Bezier2 B = cel->data;
        Bezier3 B3 = bezier2_to_bezier3(B);
        fprintf(fich, "%5.1f %5.1f moveto ", B3.a.x, hauteur_image(I) - B3.a.y);
    
        // Parcours de la liste
        while (cel != NULL) {
            if (cel->data.a.x == -1 && cel->data.a.y == -1) {
                cel = cel->suiv;
                if (cel == NULL) {
                    break;
                }
                B = cel->data;
                B3 = bezier2_to_bezier3(B);
                fprintf(fich, "%5.1f %5.1f moveto ", B3.a.x, hauteur_image(I) - B3.a.y);
            }
            B = cel->data;
            B3 = bezier2_to_bezier3(B);
            fprintf(fich, "%5.1f %5.1f %5.1f %5.1f %5.1f %5.1f curveto\n", B3.b.x, hauteur_image(I) - B3.b.y, B3.c.x, hauteur_image(I) - B3.c.y, B3.d.x, hauteur_image(I) - B3.d.y);
            cel = cel->suiv;
        }
    
        fprintf(fich, "0 setlinewidth ");
        if (mode == 1) {
            fprintf(fich, "stroke\n");
        } else {
            fprintf(fich, "fill\n");
        }
        fprintf(fich, "showpage");
    }
    
    /*----------------------------BEZIER3------------------------------------*/
    
    /* creer une cellule de liste avec l'element v 
        renvoie le pointeur sur la cellule de liste creee
        la fonction s'arrete si la creation n'a pas pu se faire */
    Cellule_Liste_Bezier3 *creer_element_liste_Bezier3(Bezier3 v) {
        Cellule_Liste_Bezier3 *el;
    
        el = (Cellule_Liste_Bezier3 *)malloc(sizeof(Cellule_Liste_Bezier3));
        if (el == NULL) {
            fprintf(stderr, "creer_element_liste_Bezier2 : allocation impossible\n");
            exit(-1);
        }
    
        el->data = v;
        el->suiv = NULL;
        return el;
    }   
    
    /* creer une liste vide */
    Liste_Bezier3 creer_liste_Bezier3_vide() {
        Liste_Bezier3 L = {0, NULL, NULL};
        return L;
    }
    
    /* ajouter l'element e en fin de la liste L, renvoie la liste L modifiee */
    Liste_Bezier3 ajouter_element_liste_Bezier3(Liste_Bezier3 L, Bezier3 e) {
        Cellule_Liste_Bezier3 *el;
    
        el = creer_element_liste_Bezier3(e);
        if (L.taille == 0) {
            /* premier element de la liste */
            L.first = L.last = el;
        } else {
            L.last->suiv = el;
            L.last = el;
        }
        L.taille++;
        return L;
    }
    
    /* Supprimer tous les elements de la liste, renvoie la liste L vide */
    Liste_Bezier3 supprimer_liste_Bezier3(Liste_Bezier3 L) {
        Cellule_Liste_Bezier3 *el = L.first;
    
        while (el) {
            Cellule_Liste_Bezier3 *suiv = el->suiv;
            free(el);
            el = suiv;
        }
        L.first = L.last = NULL;
        L.taille = 0;
        return L;
    }
    
    /* Concatener L2 a la suite de L1, renvoie la liste L1 modifiee */
    Liste_Bezier3 concatener_liste_Bezier3(Liste_Bezier3 L1, Liste_Bezier3 L2){
        /* cas où l'une des deux listes est vide */
        if (L1.taille == 0) return L2;
        if (L2.taille == 0) return L1;
    
        /* les deux listes sont non vides */
        L1.last->suiv = L2.first; /* lien entre L1.last et L2.first */
        L1.last = L2.last;        /* le dernier element de L1 est celui de L2 */
        L1.taille += L2.taille;   /* nouvelle taille pour L1 */
        return L1;
    }
    
    /* si la liste est non vide, la fonction supprime le premier element de L 
        si la liste est vide, la fonction ne fait rien 
        la fonction renvoie la liste (eventuellement) modifiee */
    Liste_Bezier3 supprimer_premier_element_liste_Bezier3(Liste_Bezier3 L) {
        /* cas d'une liste L vide : ne rien faire */
        if (L.taille == 0) return L;
        
        Cellule_Liste_Bezier3 *e1 = L.first;  /* pointeur vers le premier element  */
        Cellule_Liste_Bezier3 *e2 = e1->suiv; /* pointeur vers le deuxieme element */
        
        /* supprimer l'element pointe par e1 */
        free(e1);
        
        /* mettre a jour la structure L */
        L.first = e2;
        if (e2 == NULL)    /* cas d'une liste L avec un seul element */
            L.last = NULL; /* --> la liste L devient une liste vide  */
        L.taille--;
        return L;
    }
    
    /* creer une sequence de Bezier3 sous forme d'un tableau de Bezier3 
        a partir de la liste de Bezier3 L */
    Tableau_Bezier3 sequence_Bezier3_liste_vers_tableau(Liste_Bezier3 L) {
        Tableau_Bezier3 T;
        
        /* taille de T = taille de L */
        T.taille = L.taille;
        
        /* allocation dynamique du tableau de Bezier3 */
        T.tab = malloc(sizeof(Bezier3) * T.taille);
        if (T.tab == NULL) {
            /* allocation impossible : arret du programme avec un message */
            fprintf(stderr, "sequence_Bezier3_liste_vers_tableau : ");
            fprintf(stderr, " allocation impossible\n");
            exit(-1);
        }
        
        /* remplir le tableau de Bezier3 T en parcourant la liste L */
        int k = 0; /* indice de l'element dans T.tab */
        Cellule_Liste_Bezier3 *el = L.first; /* pointeur sur l'element dans L */
        while (el) {
            T.tab[k] = el->data;
            k++; /* incrementer k */
            el = el->suiv; /* passer a l'element suivant dans la liste chainee */
        }
        
        return T;
    }
    
    /* Approximation d'une courbe de Bézier cubique (Bézier3) à partir d'un contour donné */
    Bezier3 approx_bezier3(Tableau_Point contour, int j1, int j2) {
        Bezier3 B; // Courbe de Bézier3 à retourner
    
        // Vérification des indices pour s'assurer qu'il y a au moins deux points
        if (j2 - j1 < 1) {
            printf("Erreur les deux points sont invalides\n");
            exit(1);
        }
    
        // Cas où il n'y a qu'un ou deux segments entre les deux points
        if (j2 - j1 == 1 || j2 - j1 == 2) {
            // Approximation par une courbe de Bézier quadratique (Bézier2)
            Bezier2 B2 = approx_bezier2(contour, j1, j2);
            // Conversion de Bézier2 en Bézier3
            B = bezier2_to_bezier3(B2);
        } else {
            // Initialisation des points de contrôle extrêmes
            B.a = contour.tab[j1]; // Premier point de contrôle
            B.d = contour.tab[j2]; // Dernier point de contrôle
            
            int m = j2 - j1; // Nombre de segments entre les deux points
            double n = j2 - j1; // Nombre de segments en double précision
            
            // Calcul des coefficients alpha, beta et lambda
            double alpha = (- (15.0 * n * n * n) + (5.0 * n * n) + (2.0 * n) + 4.0) / ((3.0 * (n + 2.0)) * ((3.0 * n * n) + 1.0));
            double beta = ((10.0 * n * n * n) - (15.0 * n * n) + (n) + 2.0) / ((3.0 * (n + 2.0)) * ((3.0 * n * n) + 1.0));
            double lamda = (70.0 * n) / ((3.0 * ((n * n) - 1.0)) * ((n * n) - 4.0) * ((3.0 * n * n) + 1.0));
            
            #ifdef DEBUG
            printf("alpha: %lf, beta: %lf, lamda: %lf\n", alpha, beta, lamda);
            #endif
    
            // Calcul du point de contrôle B.b
            Point p = origine(); // Point temporaire pour les calculs
            Point somme = origine(); // Somme des contributions des points intermédiaires
            Point pj1 = mult_point_par_scalaire(alpha, B.a); // Contribution du premier point
            Point pj2 = mult_point_par_scalaire(beta, B.d); // Contribution du dernier point
            B.b = add_point(pj1, pj2); // Initialisation de B.b avec les contributions des extrémités
    
            // Ajout des contributions des points intermédiaires pour B.b
            for (int i = 1; i <= m - 1; i++) {
                double k = (double)i; // Indice du point intermédiaire
                double gamma = (6.0 * k * k * k * k) - (8.0 * n * k * k * k) + (6.0 * k * k) - (4.0 * n * k) + (n * n * n * n) - (n * n);
                p = mult_point_par_scalaire(gamma, contour.tab[j1 + i]); // Contribution du point intermédiaire
                somme = add_point(somme, p); // Ajout à la somme
            }
            somme = mult_point_par_scalaire(lamda, somme); // Application du coefficient lambda
            B.b = add_point(B.b, somme); // Ajout des contributions intermédiaires à B.b
    
            // Calcul du point de contrôle B.c
            p = origine(); // Réinitialisation du point temporaire
            somme = origine(); // Réinitialisation de la somme
            pj1 = mult_point_par_scalaire(beta, B.a); // Contribution du premier point
            pj2 = mult_point_par_scalaire(alpha, B.d); // Contribution du dernier point
            B.c = add_point(pj1, pj2); // Initialisation de B.c avec les contributions des extrémités
    
            // Ajout des contributions des points intermédiaires pour B.c
            for (int i = 1; i <= m - 1; i++) {
                double k = n - (double)i; // Indice inversé du point intermédiaire
                double gamma = (6.0 * k * k * k * k) - (8.0 * n * k * k * k) + (6.0 * k * k) - (4.0 * n * k) + (n * n * n * n) - (n * n);
                p = mult_point_par_scalaire(gamma, contour.tab[j1 + i]); // Contribution du point intermédiaire
                somme = add_point(somme, p); // Ajout à la somme
            }
            somme = mult_point_par_scalaire(lamda, somme); // Application du coefficient lambda
            B.c = add_point(B.c, somme); // Ajout des contributions intermédiaires à B.c
        }
        return B; // Retourne la courbe de Bézier3 approximée
    }
    
    /* Simplification d'un contour en utilisant l'algorithme de Douglas-Peucker pour Bézier3 */
    Liste_Bezier3 simplification_douglas_peucker_bezier3(Tableau_Point contour, int j1, int j2, double seuil) {
        // Création d'une liste vide pour stocker les courbes simplifiées
        Liste_Bezier3 L = creer_liste_Bezier3_vide();
        Liste_Bezier3 L1 = creer_liste_Bezier3_vide(); // Liste pour la première moitié
        Liste_Bezier3 L2 = creer_liste_Bezier3_vide(); // Liste pour la seconde moitié
    
        double n = j2 - j1; // Nombre de segments entre les points j1 et j2
    
        // Approximation initiale par une courbe de Bézier3
        Bezier3 B = approx_bezier3(contour, j1, j2);
    
        double dmax = 0.0; // Distance maximale entre un point et la courbe
        int k = j1; // Indice du point le plus éloigné
    
        #ifdef DEBUG
        printf("-------------Début de simplification Douglas-Peucker pour Bézier3-------------\n");
        printf("Intervalle [%d, %d], seuil = %lf\n", j1, j2, seuil);
        printf("Points de contrôle initiaux :\n");
        printf("B.a = (%5.1f, %5.1f), B.b = (%5.1f, %5.1f), B.c = (%5.1f, %5.1f), B.d = (%5.1f, %5.1f)\n",
               B.a.x, B.a.y, B.b.x, B.b.y, B.c.x, B.c.y, B.d.x, B.d.y);
        #endif
    
        // Parcours des points intermédiaires pour calculer la distance maximale
        for (int j = j1 + 1; j <= j2; j++) {
            int i = j - j1; // Position relative du point
            double t = (double)i / n; // Paramètre t pour la courbe
            double dj = distance_point_bezier3(contour.tab[j], B, t); // Distance entre le point et la courbe
    
            #ifdef DEBUG
            printf("Point %d : (%5.1f, %5.1f), t = %lf, distance = %lf\n", j, contour.tab[j].x, contour.tab[j].y, t, dj);
            #endif
    
            // Mise à jour de la distance maximale et de l'indice du point le plus éloigné
            if (dmax < dj) {
                dmax = dj;
                k = j;
            }
        }
    
        #ifdef DEBUG
        printf("Point avec distance maximale : k = %d, dmax = %lf\n", k, dmax);
        #endif
    
        // Si la distance maximale est inférieure ou égale au seuil, on garde la courbe
        if (dmax <= seuil) {
            #ifdef DEBUG
            printf("Distance maximale (%lf) <= seuil (%lf), ajout de la courbe Bézier3\n", dmax, seuil);
            printf("Courbe ajoutée :\n");
            printf("B.a = (%5.1f, %5.1f), B.b = (%5.1f, %5.1f), B.c = (%5.1f, %5.1f), B.d = (%5.1f, %5.1f)\n",
                   B.a.x, B.a.y, B.b.x, B.b.y, B.c.x, B.c.y, B.d.x, B.d.y);
            #endif
            L = ajouter_element_liste_Bezier3(L, B); // Ajout de la courbe à la liste
        } else {
            // Sinon, on divise le contour en deux parties et on applique récursivement l'algorithme
            #ifdef DEBUG
            printf("Distance maximale (%lf) > seuil (%lf), division de l'intervalle [%d, %d]\n", dmax, seuil, j1, j2);
            printf("Division en deux sous-intervalles : [%d, %d] et [%d, %d]\n", j1, k, k, j2);
            #endif
            L1 = simplification_douglas_peucker_bezier3(contour, j1, k, seuil); // Simplification de la première moitié
            L2 = simplification_douglas_peucker_bezier3(contour, k, j2, seuil); // Simplification de la seconde moitié
            L = concatener_liste_Bezier3(L1, L2); // Concaténation des deux listes
        }
    
        #ifdef DEBUG
        printf("-------------Fin de simplification pour l'intervalle [%d, %d]-------------\n", j1, j2);
        #endif
    
        return L; // Retourne la liste des courbes simplifiées
    }
    
    /* Affichage d'une liste de courbes de Bézier3 */
    void ecrire_liste_Bezier3(Liste_Bezier3 L)
    {
        // Conversion de la liste en tableau pour un affichage plus simple
        Tableau_Bezier3 TB = sequence_Bezier3_liste_vers_tableau(L);
        int k;
        int nB = TB.taille; // Nombre de courbes dans la liste
        
        printf("Contour avec %d courbes de Bezier3\n[", nB);
        for (k = 0; k < nB; k++)
        {	
            Bezier3 B = TB.tab[k]; // Récupération de la courbe de Bézier3 d'indice k
            printf(" [ (%5.1f,%5.1f) (%5.1f,%5.1f) (%5.1f,%5.1f) (%5.1f,%5.1f) ]", B.a.x, B.a.y, B.b.x, B.b.y, B.c.x, B.c.y, B.d.x, B.d.y);
        } 
        printf("]\n");
        
        free(TB.tab); // Libération de la mémoire du tableau
    }
    
    /* Affichage des contours simplifiés sous forme de liste chaînée */
    void ecrire_ens_contours_simp_sequence_bezier3(Liste_Bezier3 L, int *s){
        
        Cellule_Liste_Bezier3 *cel = L.first; // Pointeur sur le premier élément de la liste
        #ifdef AFFICHAGE
        int i = 1; // Numéro du contour
        int compteur = 1; // Numéro de la courbe dans le contour
        #endif
        int k = 1; // Indice dans la liste
        // Vérification si la liste est vide
        if ( L.taille == 1){
            printf("HUH!!! Image vide ??\n");
            return ;
        }
    
        #ifdef AFFICHAGE
        printf("Contour %d:\n", i);
        #endif
        
        // Parcours de la liste
        while (cel != NULL){
            // Détection d'un séparateur de contour
            if (cel->data.a.x == -1 && cel->data.a.y == -1 && cel->data.b.x == -1 && cel->data.b.y == -1 && cel->data.c.x == -1 && cel->data.c.y == -1 && cel->data.d.x == -1 && cel->data.d.y == -1){
                #ifdef AFFICHAGE
                printf("\n\n");
                i++;
                compteur = 1;
                #endif
                if ( k != L.taille ){
                    #ifdef AFFICHAGE
                    printf("Contour %d:\n", i);
                    #endif
                }
            }else {
                // Affichage d'une courbe de Bézier3
                #ifdef AFFICHAGE
                printf(" Courbe de Bezier3 %d: [ (%5.1f, %5.1f) (%5.1f, %5.1f) (%5.1f, %5.1f) (%5.1f, %5.1f) ] \n", compteur, cel->data.a.x, cel->data.a.y, cel->data.b.x, cel->data.b.y, cel->data.c.x, cel->data.c.y, cel->data.d.x, cel->data.d.y);
                compteur++;
                #endif
                (*s)++;
            }
            cel = cel->suiv; // Passage à l'élément suivant
            k++;
        }
    } 
    
    /* Affichage des contours simplifiés sous forme de tableau */
    void ecrire_ens_contours_simp_tableau_bezier3(Liste_Bezier3 L, int *s){
    
        Tableau_Bezier3 TB = sequence_Bezier3_liste_vers_tableau(L); // Conversion de la liste en tableau
        int nB = TB.taille; // Nombre de courbes dans le tableau
        #ifdef AFFICHAGE
        int i = 1; // Numéro du contour
        int compteur = 1; // Numéro de la courbe dans le contour
        #endif
        // Vérification si le tableau est vide
        if ( nB == 1){
            printf("HUH!!! Image vide ??\n");
            return;
        }
    
        #ifdef AFFICHAGE
        printf("Contour %d:\n", i);
        #endif
        
        // Parcours du tableau
        for (int k = 0; k < nB; k++){
            Bezier3 B = TB.tab[k]; // Récupération de la courbe de Bézier3 d'indice k
            // Détection d'un séparateur de contour
            if (B.a.x == -1 && B.a.y == -1 && B.b.x == -1 && B.b.y == -1 && B.c.x == -1 && B.c.y == -1 && B.d.x == -1 && B.d.y == -1){
                #ifdef AFFICHAGE
                printf("\n\n");
                i++;
                compteur = 1;
                #endif
                if ( k + 1 != nB){
                    #ifdef AFFICHAGE
                    printf("Contour %d:\n", i);
                    #endif
                }
            }else {
                // Affichage d'une courbe de Bézier3
                #ifdef AFFICHAGE
                printf(" Courbe de Bezier3 %d: [ (%5.1f, %5.1f) (%5.1f, %5.1f) (%5.1f, %5.1f) (%5.1f, %5.1f) ] \n", compteur, B.a.x, B.a.y, B.b.x, B.b.y, B.c.x, B.c.y, B.d.x, B.d.y);
                compteur++;
                #endif
                (*s)++;
            }
        }
        free(TB.tab); // Libération de la mémoire du tableau
    }
    
    /* Génération d'un fichier EPS représentant une liste de courbes de Bézier3 */
    void cree_eps_de_bezier3(Image I, Liste_Bezier3 B3, FILE *fich, int mode){
        fprintf(fich, "%%!PS-Adobe-3.0 EPSF-3.0\n");
        fprintf(fich, "%%%%BoundingBox 0 0 %u %u\n", largeur_image(I), hauteur_image(I));
    
        Cellule_Liste_Bezier3 *cel = B3.first; // Pointeur sur le premier élément de la liste
        Bezier3 B = cel->data; // Première courbe
        fprintf(fich, "%5.1f %5.1f moveto ", B.a.x, hauteur_image(I) - B.a.y); // Déplacement initial
    
        // Parcours de la liste
        while (cel != NULL){
            // Détection d'un séparateur de contour
            if (cel->data.a.x == -1 && cel->data.a.y == -1){
                cel = cel->suiv;
                if (cel == NULL){
                    break;
                }
                Bezier3 B = cel->data;
                fprintf(fich, "%5.1f %5.1f moveto ", B.a.x, hauteur_image(I) - B.a.y);
            }
            Bezier3 B = cel->data;
            
            // Tracé de la courbe de Bézier3
            fprintf(fich, "%5.1f %5.1f %5.1f %5.1f %5.1f %5.1f curveto\n", B.b.x, hauteur_image(I) - B.b.y, B.c.x, hauteur_image(I) - B.c.y, B.d.x, hauteur_image(I) - B.d.y);
        
            cel = cel->suiv; // Passage à l'élément suivant
        }
        fprintf(fich, "0 setlinewidth ");
    
        // Mode d'affichage (stroke ou fill)
        if (mode == 1){
            fprintf(fich, "stroke\n");
        }else {
            fprintf(fich, "fill\n");
        }
    
        fprintf(fich, "showpage");
    }