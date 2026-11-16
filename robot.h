/****************************************************************************** 
  Interface du module robot
******************************************************************************/

#ifndef _ROBOT_H_
#define _ROBOT_H_

#include "geometrie2d.h"

typedef enum {Nord, Est, Sud, Ouest} Orientation;

typedef struct Robot_ {
    Point pos;
    Orientation o;
} Robot;


// Crée un robot de la position (x,y) d'un pixel et orienté vers l'est
Robot *creer_robot(double x, double y);

// Détruit le robot
void detruire_robot(Robot *r);

// Renvoie la position du robot
Point position_robot(Robot *r);

// Renvoie l'orientation du robot
Orientation orientation_robot(Robot *r);

// Fait tourner le robot de 90° vers la droite
void tourner_a_droite(Robot *r);

// Fait tourner le robot de 90° vers la gauche
void tourner_a_gauche(Robot *r);

// Avance le robot d'une case dans la direction courante
void avancer(Robot *r);

#endif