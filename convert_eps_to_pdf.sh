#!/bin/bash

# Voir si le script est exécuté avec un argument
if [ "$#" -ne 1 ]; then
    echo "Usage: $0 <path_to_eps_file>"
    exit 1
fi

# Recuperer le nom du fichier EPS à convertir
EPS_FILE="$1"

# Verifier si le fichier EPS existe
if [ ! -f "$EPS_FILE" ]; then
    echo "Error: File $EPS_FILE does not exist."
    exit 1
fi

# Definir le dossier de sortie pour les fichiers PDF
# Créer le dossier de sortie s'il n'existe pas
OUTPUT_DIR="fichiers_pdf"
mkdir -p "$OUTPUT_DIR"

# Extraire le nom de base du fichier EPS
BASE_NAME=$(basename "$EPS_FILE" .eps)

# Definir le nom du fichier PDF de sortie
PDF_FILE="$OUTPUT_DIR/$BASE_NAME.pdf"

# Convertir le fichier EPS en PDF
ps2pdf "$EPS_FILE" "$PDF_FILE"

# Message de confirmation
echo "Converted $EPS_FILE to $PDF_FILE"
