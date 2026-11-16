#!/bin/bash

# Definir le dossier contenant les images
IMAGE_FOLDER="TACHE8_IMAGES"

# Definir les images à tester
IMAGES=("Asterix3.pbm" "lettre-L-cursive.pbm" "ColombesDeLaPaix.pbm")

# Definir les seuils à tester
SEUILS=(0.0 0.5 1.0 2.0 4.0 8.0 16.0)

for IMAGE in "${IMAGES[@]}"; do
    # Boucle sur chaque seuil
    for SEUIL in "${SEUILS[@]}"; do
        # Exécuter le script de test avec l'image et le seuil
        echo "#####################################################################################"
        echo "# Image: $IMAGE seuil: $SEUIL #"
        ./test_simplifier_contour_bezier2 "$IMAGE_FOLDER/$IMAGE" "$SEUIL" 2
    done
done
