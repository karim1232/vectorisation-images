# Image vectorization: contours and Bézier curves

A C program that turns a black-and-white bitmap image (`.pbm`) into a vector image (`.eps`) that can be scaled up without losing quality.

```
image.pbm  ──►  contour extraction  ──►  simplification  ──►  image.eps
 (pixels)        (tracing robot)        (Douglas-Peucker)      (curves)
```

## How it works

### 1. Contour extraction
A robot walks along the edge of the black areas pixel by pixel, turning left or right depending on the neighboring pixels. A mask image keeps track of contours already visited, so every contour in the image is found, including nested ones.

### 2. Simplification with Douglas-Peucker
A contour can have tens of thousands of points. The algorithm replaces them with straight segments, degree-2 Bézier curves, or degree-3 Bézier curves (fitted by least squares).

The threshold `d` is the largest distance allowed between the original image and the simplified version. The larger it is, the fewer elements remain.

### 3. Export
The simplified image is written as PostScript (`.eps`), with contours either stroked or filled, then converted to PDF with `ps2pdf`.

## Results of segment simplification

| Image | Contours | Initial segments | d = 1 | d = 2 |
|---|---|---|---|---|
| `elephant-gotlib` | 313 | 115 564 | 13 189 (−89 %) | 4 281 (−96 %) |
| `JoaquimHock-LesArbres` | 543 | 231 284 | 26 572 (−89 %) | 13 090 (−94 %) |
| `goudyini-A` | 258 | 73 444 | 5 335 (−93 %) | 2 713 (−96 %) |
| `cheval` | 59 | 32 002 | 3 157 (−90 %) | 1 381 (−96 %) |

Examples for several thresholds are in `FICHIERS_EPS_RESULTATS_*` and `fichiers_pdf/`.

## Usage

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

Mode 1 draws the contours as lines, mode 2 fills the areas. The second argument of the simplification programs is the threshold `d`.

Output files go to `FICHIERS_EPS_CONTOURS/` and to `FICHIERS_EPS_RESULTATS_SEGMENTS/`, `_BEZIER2/` or `_BEZIER3/`.

## Code organization

| Module | Role |
|---|---|
| `image.c/h` | reading and writing PBM images |
| `geometrie2d.c/h` | points, vectors, point-to-segment distance, Bézier curves |
| `robot.c/h` | the contour-tracing robot (position, orientation, turns) |
| `calcul_contour.c/h` | contour extraction, point lists, EPS export |
| `simplifier_contour.c/h` | Douglas-Peucker, Bézier 2 and 3 fitting |
| `test_*.c` | one test program per step |

## Authors

Karim Glelah and Jan Chrobak.
