#############################################################################
# Fichier Makefile 
#############################################################################
# utilisation des variables internes $@ $< $^ $*
# $@ : correspond au nom de la cible
# $< : correspond au nom de la premiere dependance
# $^ : correspond � toutes les d�pendances
# $* : correspond au nom du fichier sans extension 
#       (dans les regles generiques uniquement)
#############################################################################
# information sur la regle executee avec la commande @echo
# (une commande commancant par @ n'est pas affichee a l'ecran)
#############################################################################


#############################################################################
# definition des variables locales
#############################################################################

# compilateur C
CC = clang -g

# chemin d'acces aux librairies (interfaces)
INCDIR = .

# chemin d'acces aux librairies (binaires)
LIBDIR = .

# options pour l'�dition des liens
LDOPTS = -L$(LIBDIR) -lm

# options pour la recherche des fichiers .o et .h
INCLUDEOPTS = -I$(INCDIR)

# options de compilation
COMPILOPTS = -g -Wall $(INCLUDEOPTS)

# liste des executables
EXECUTABLES = test_image test_geometrie2d test_calcul_contour test_point_segment test_point_segment_tests test_simplifier_contour test_approx_bezier2  test_approx_bezier3 test_simplifier_contour_bezier2 test_simplifier_contour_bezier3


#############################################################################
# definition des regles
#############################################################################

########################################################
# la r�gle par d�faut
all : $(EXECUTABLES)

########################################################
# regle generique : 
#  remplace les regles de compilation separee de la forme
#	module.o : module.c module.h
#		$(CC) -c $(COMPILOPTS) module.c
%.o : %.c %.h
	@echo ""
	@echo "---------------------------------------------"
	@echo "Compilation du module "$*
	@echo "---------------------------------------------"
	$(CC) -c $(COMPILOPTS) $<

########################################################
# regles explicites de compilation separee de modules
# n'ayant pas de fichier .h ET/OU dependant d'autres modules
image.o : image.c image.h 
	@echo ""
	@echo "---------------------------------------------"
	@echo "Compilation du module image"
	@echo "---------------------------------------------"
	$(CC) -c $(COMPILOPTS) $<

test_image.o : test_image.c image.h 
	@echo ""
	@echo "---------------------------------------------"
	@echo "Compilation du module test_image"
	@echo "---------------------------------------------"
	$(CC) -c $(COMPILOPTS) $<

geometrie2d.o : geometrie2d.c geometrie2d.h
	@echo ""
	@echo "---------------------------------------------"
	@echo "Compilation du module geometrie2d"
	@echo "---------------------------------------------"
	$(CC) -c $(COMPILOPTS) $<

robot.o : robot.c  robot.h geometrie2d.h
	@echo ""
	@echo "---------------------------------------------"
	@echo "Compilation du module robot"
	@echo "---------------------------------------------"
	$(CC) -c $(COMPILOPTS) $<

calcul_contour.o : calcul_contour.c calcul_contour.h image.h geometrie2d.h robot.h
	@echo ""
	@echo "---------------------------------------------"
	@echo "Compilation du module calcul_contour"
	@echo "---------------------------------------------"
	$(CC) -c $(COMPILOPTS) $<

simplifier_contour.o : simplifier_contour.c simplifier_contour.h geometrie2d.h image.h robot.h calcul_contour.h
	@echo ""
	@echo "---------------------------------------------"
	@echo "Compilation du module simplifier_contour"
	@echo "---------------------------------------------"
	$(CC) -c $(COMPILOPTS) $<

test_calcul_contour.o : test_calcul_contour.c calcul_contour.h image.h geometrie2d.h robot.h
	@echo ""
	@echo "---------------------------------------------"
	@echo "Compilation du module test_calcul_contour"
	@echo "---------------------------------------------"
	$(CC) -c $(COMPILOPTS) $<

test_geometrie2d.o : test_geometrie2d.c geometrie2d.h
	@echo ""
	@echo "---------------------------------------------"
	@echo "Compilation du module test_geometrie2d"
	@echo "---------------------------------------------"
	$(CC) -c $(COMPILOPTS) $<

test_point_segment.o : test_point_segment.c geometrie2d.h
	@echo ""
	@echo "---------------------------------------------"
	@echo "Compilation du module test_point_segment"
	@echo "---------------------------------------------"
	$(CC) -c $(COMPILOPTS) $<

test_point_segment_tests.o : test_point_segment_tests.c geometrie2d.h 
	@echo ""
	@echo "---------------------------------------------"
	@echo "Compilation du module test_point_segment_tests"
	@echo "---------------------------------------------"
	$(CC) -c $(COMPILOPTS) $<

test_simplifier_contour.o : test_simplifier_contour.c geometrie2d.h robot.h image.h calcul_contour.h simplifier_contour.h
	@echo ""
	@echo "---------------------------------------------"
	@echo "Compilation du module test_simplifier_contour"
	@echo "---------------------------------------------"
	$(CC) -c $(COMPILOPTS) $<
		
test_approx_bezier2.o : test_approx_bezier2.c geometrie2d.h robot.h image.h calcul_contour.h simplifier_contour.h
	@echo ""
	@echo "---------------------------------------------"
	@echo "Compilation du module test_approx_bezier2"
	@echo "---------------------------------------------"
	$(CC) -c $(COMPILOPTS) $<

test_simplifier_contour_bezier2.o : test_simplifier_contour_bezier2.c geometrie2d.h robot.h image.h calcul_contour.h simplifier_contour.h
	@echo ""
	@echo "---------------------------------------------"
	@echo "Compilation du module test_simplifier_contour_bezier2"
	@echo "---------------------------------------------"
	$(CC) -c $(COMPILOPTS) $<

test_approx_bezier3.o : test_approx_bezier3.c geometrie2d.h robot.h image.h calcul_contour.h simplifier_contour.h
	@echo ""
	@echo "---------------------------------------------"
	@echo "Compilation du module test_approx_bezier3"
	@echo "---------------------------------------------"
	$(CC) -c $(COMPILOPTS) $<

test_simplifier_contour_bezier3.o : test_simplifier_contour_bezier3.c geometrie2d.h robot.h image.h calcul_contour.h simplifier_contour.h
	@echo ""
	@echo "---------------------------------------------"
	@echo "Compilation du module test_simplifier_contour_bezier3"
	@echo "---------------------------------------------"
	$(CC) -c $(COMPILOPTS) $<
	
########################################################
# regles explicites de creation des executables

test_image : test_image.o image.o 
	@echo ""
	@echo "---------------------------------------------"
	@echo "Creation de l'executable "$@
	@echo "---------------------------------------------"
	$(CC) $^ $(LDOPTS) -o $@

test_geometrie2d : test_geometrie2d.o geometrie2d.o
	@echo ""
	@echo "---------------------------------------------"
	@echo "Creation de l'executable "$@
	@echo "---------------------------------------------"
	$(CC) $^ $(LDOPTS) -o $@

test_calcul_contour : test_calcul_contour.o robot.o calcul_contour.o image.o geometrie2d.o
	@echo ""
	@echo "---------------------------------------------"
	@echo "Creation de l'executable "$@
	@echo "---------------------------------------------"
	$(CC) $^ $(LDOPTS) -o $@

test_point_segment : test_point_segment.o geometrie2d.o
	@echo ""
	@echo "---------------------------------------------"
	@echo "Creation de l'executable "$@
	@echo "---------------------------------------------"
	$(CC) $^ $(LDOPTS) -o $@

test_point_segment_tests : test_point_segment_tests.o geometrie2d.o
	@echo ""
	@echo "---------------------------------------------"
	@echo "Creation de l'executable "$@
	@echo "---------------------------------------------"
	$(CC) $^ $(LDOPTS) -o $@

test_simplifier_contour : test_simplifier_contour.o geometrie2d.o robot.o image.o calcul_contour.o simplifier_contour.o
	@echo ""
	@echo "---------------------------------------------"
	@echo "Creation de l'executable "$@
	@echo "---------------------------------------------"
	$(CC) $^ $(LDOPTS) -o $@

test_approx_bezier2 : test_approx_bezier2.o geometrie2d.o robot.o image.o calcul_contour.o simplifier_contour.o
	@echo ""
	@echo "---------------------------------------------"
	@echo "Creation de l'executable "$@
	@echo "---------------------------------------------"
	$(CC) $^ $(LDOPTS) -o $@

test_simplifier_contour_bezier2 : test_simplifier_contour_bezier2.o geometrie2d.o robot.o image.o calcul_contour.o simplifier_contour.o
	@echo ""
	@echo "---------------------------------------------"
	@echo "Creation de l'executable "$@
	@echo "---------------------------------------------"
	$(CC) $^ $(LDOPTS) -o $@

test_approx_bezier3 : test_approx_bezier3.o geometrie2d.o robot.o image.o calcul_contour.o simplifier_contour.o
	@echo ""
	@echo "---------------------------------------------"
	@echo "Creation de l'executable "$@
	@echo "---------------------------------------------"
	$(CC) $^ $(LDOPTS) -o $@

test_simplifier_contour_bezier3 : test_simplifier_contour_bezier3.o geometrie2d.o robot.o image.o calcul_contour.o simplifier_contour.o
	@echo ""
	@echo "---------------------------------------------"
	@echo "Creation de l'executable "$@
	@echo "---------------------------------------------"
	$(CC) $^ $(LDOPTS) -o $@
########################################################
# regle pour "nettoyer" le r�pertoire
clean:
	rm -fR $(EXECUTABLES) *.o 
