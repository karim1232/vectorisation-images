# 🖋️ Vectorisation d'images — contours & courbes de Bézier

Programme en **C** qui transforme une image **bitmap noir et blanc** (`.pbm`) en image **vectorielle** (`.eps`), qu'on peut agrandir sans perdre en qualité.

```
image.pbm  ──►  extraction des contours  ──►  simplification  ──►  image.eps
 (pixels)          (robot suiveur)          (Douglas-Peucker)     (courbes)
```

## ⚙️ Fonctionnement

**1. Extraction des contours**
Un **robot** se déplace sur le bord des zones noires, pixel par pixel, en tournant à gauche ou à droite selon les pixels voisins. Une **image masque** garde la trace des contours déjà parcourus, ce qui permet de trouver tous les contours de l'image, même ceux qui sont imbriqués.

**2. Simplification avec l'algorithme de Douglas-Peucker**
Un contour peut contenir des dizaines de milliers de points. L'algorithme les remplace par :
- des **segments** de droite
- des **courbes de Bézier de degré 2**
- des **courbes de Bézier de degré 3** (approximation par moindres carrés)

Le **seuil `d`** est la distance maximale tolérée entre l'image d'origine et la courbe simplifiée. Plus il est grand, moins il reste d'éléments.

**3. Export**
L'image simplifiée est écrite en **PostScript** (`.eps`), avec les contours tracés ou remplis, puis convertie en PDF avec `ps2pdf`.

## 📊 Résultats (simplification par segments)

| Image | Contours | Segments au départ | d = 1 | d = 2 |
|---|---|---|---|---|
| `elephant-gotlib` | 313 | 115 564 | 13 189 (−89 %) | 4 281 (−96 %) |
| `JoaquimHock-LesArbres` | 543 | 231 284 | 26 572 (−89 %) | 13 090 (−94 %) |
| `goudyini-A` | 258 | 73 444 | 5 335 (−93 %) | 2 713 (−96 %) |
| `cheval` | 59 | 32 002 | 3 157 (−90 %) | 1 381 (−96 %) |

Des exemples de résultats pour plusieurs seuils sont dans `FICHIERS_EPS_RESULTATS_*` et `fichiers_pdf/`.

## 🚀 Utilisation

```bash
make

# Extraction des contours  (mode 1 = contours tracés, 2 = zones remplies)
./test_calcul_contour IMAGES_TEST/lettre-L-cursive.pbm 2

# Simplification  (image, seuil d, mode)
./test_simplifier_contour         IMAGES_TEST/lettre-L-cursive.pbm 2.0 2   # segments
./test_simplifier_contour_bezier2 IMAGES_TEST/lettre-L-cursive.pbm 2.0 2   # Bézier 2
./test_simplifier_contour_bezier3 IMAGES_TEST/lettre-L-cursive.pbm 2.0 2   # Bézier 3

# Tests sur plusieurs images et seuils (0 à 16)
./tests_tache8_segment.sh
./tests_tache8_bezier2.sh
./tests_tache8_bezier3.sh

# Conversion EPS -> PDF
./convert_eps_to_pdf.sh FICHIERS_EPS_RESULTATS_BEZIER3/Asterix3_bezier3_mode2_d8.00.eps
```

Les fichiers produits vont dans `FICHIERS_EPS_CONTOURS/` et `FICHIERS_EPS_RESULTATS_SEGMENTS/`, `_BEZIER2/` ou `_BEZIER3/`.

## 📁 Organisation du code

| Module | Rôle |
|---|---|
| `image.c/h` | Lecture et écriture des images PBM |
| `geometrie2d.c/h` | Points, vecteurs, distance point–segment, courbes de Bézier |
| `robot.c/h` | Le robot qui suit les contours (position, orientation, rotations) |
| `calcul_contour.c/h` | Extraction des contours, listes de points, export EPS |
| `simplifier_contour.c/h` | Douglas-Peucker, approximation par Bézier 2 et 3 |
| `test_*.c` | Programmes de test pour chaque étape |

## 👥 Auteurs

- Karim Glelah
- Jan Chrobak
