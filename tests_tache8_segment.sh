#!/bin/bash

# Définir le dossier contenant les images
IMAGE_FOLDER="TACHE8_IMAGES"

# Définir les images à tester
IMAGES=("Asterix3.pbm" "lettre-L-cursive.pbm" "ColombesDeLaPaix.pbm")

# Définir les seuils à tester1
SEUILS=(0.0 0.5 1.0 2.0 4.0 8.0 16.0)

#  Boucle sur chaque image
for IMAGE in "${IMAGES[@]}"; do
    # Boucle sur chaque seuil
    for SEUIL in "${SEUILS[@]}"; do
        # Exécuter le script de test avec l'image et le seuil
        echo "#####################################################################################"
        echo "# Image: $IMAGE seuil: $SEUIL #"
        ./test_simplifier_contour "$IMAGE_FOLDER/$IMAGE" "$SEUIL" 2
    done
done
