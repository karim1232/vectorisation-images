/****************************************************************************** 
  Implementation du module robot
  Ce module contient les fonctions nécessaires pour manipuler un robot dans un
  environnement 2D. Il permet de créer un robot, de gérer sa position et son
  orientation, ainsi que de le déplacer ou de le faire tourner.
******************************************************************************/

#include <stdio.h>   // Inclusion de la bibliothèque standard pour les entrées/sorties
#include <stdlib.h>  // Inclusion de la bibliothèque standard pour la gestion de la mémoire
#include "robot.h"   // Inclusion du fichier d'en-tête pour les définitions liées au robot
#include "geometrie2d.h" // Inclusion du fichier d'en-tête pour les définitions géométriques en 2D

// Fonction pour créer un robot à une position donnée (x, y)
Robot *creer_robot(double x, double y) {
  Robot *r = (Robot *)malloc(sizeof(Robot)); // Allocation dynamique de mémoire pour un robot
  r->pos.x = x; // Initialisation de la position x du robot
  r->pos.y = y; // Initialisation de la position y du robot
  r->o = Est;   // Initialisation de l'orientation du robot à Est
  return r;     // Retourne un pointeur vers le robot créé
}

// Fonction pour détruire un robot et libérer la mémoire associée
void detruire_robot(Robot *r) {
  free(r); // Libération de la mémoire allouée pour le robot
}

// Fonction pour obtenir la position actuelle du robot
Point position_robot(Robot *r) {
  return r->pos; // Retourne la position du robot sous forme de structure Point
}

// Fonction pour obtenir l'orientation actuelle du robot
Orientation orientation_robot(Robot *r) {
  return r->o; // Retourne l'orientation actuelle du robot
}

// Fonction pour faire tourner le robot à gauche (90° dans le sens antihoraire)
void tourner_a_gauche(Robot *r) {
  switch(r->o) { // Vérifie l'orientation actuelle du robot
    case Est:    // Si le robot est orienté vers l'Est
      r->o = Nord; // Change l'orientation vers le Nord
      break;
    case Nord:   // Si le robot est orienté vers le Nord
      r->o = Ouest; // Change l'orientation vers l'Ouest
      break;
    case Ouest:  // Si le robot est orienté vers l'Ouest
      r->o = Sud; // Change l'orientation vers le Sud
      break;
    case Sud:    // Si le robot est orienté vers le Sud
      r->o = Est; // Change l'orientation vers l'Est
      break;
  }
}

// Fonction pour faire tourner le robot à droite (90° dans le sens horaire)
void tourner_a_droite(Robot *r) {
  switch(r->o) { // Vérifie l'orientation actuelle du robot
    case Est:    // Si le robot est orienté vers l'Est
      r->o = Sud; // Change l'orientation vers le Sud
      break;
    case Nord:   // Si le robot est orienté vers le Nord
      r->o = Est; // Change l'orientation vers l'Est
      break;
    case Ouest:  // Si le robot est orienté vers l'Ouest
      r->o = Nord; // Change l'orientation vers le Nord
      break;
    case Sud:    // Si le robot est orienté vers le Sud
      r->o = Ouest; // Change l'orientation vers l'Ouest
      break;
  }
}

// Fonction pour faire avancer le robot d'une unité dans la direction actuelle
void avancer(Robot *r) {
  switch(r->o) { // Vérifie l'orientation actuelle du robot
    case Est:    // Si le robot est orienté vers l'Est
      r->pos.x++; // Incrémente la position x (déplacement vers la droite)
      break;
    case Nord:   // Si le robot est orienté vers le Nord
      r->pos.y--; // Décrémente la position y (déplacement vers le haut)
      break;
    case Ouest:  // Si le robot est orienté vers l'Ouest
      r->pos.x--; // Décrémente la position x (déplacement vers la gauche)
      break;
    case Sud:    // Si le robot est orienté vers le Sud
      r->pos.y++; // Incrémente la position y (déplacement vers le bas)
      break;
  }
}
