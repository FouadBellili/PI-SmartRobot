# Nom du fichier de configuration Doxygen
DOXYFILE = Doxyfile

# Commandes
DOXYGEN = doxygen

# Variables
TEX_FILES := $(shell find doc -type f -name '*.tex')
PDF_FILES := $(TEX_FILES:.tex=.pdf)
SRCDIR=src
LIBDIR=lib
BINDIR=bin
INCLUDEDIR=include
CC = gcc
AR = ar
CFLAGS=-Wall -pedantic -I$(INCLUDEDIR) -c
LDFLAGS=-L$(LIBDIR)
EXEC=tri
ROBOTDIR = code/robot
LABYDIR = code/labyrinthe

# Cibles
.PHONY: all clean doc pdf

# Cible principale
all: doc pdf labyrinthe robot

# Génération des PDF depuis Latex
pdf:
	@echo "Génération des pdf depuis .tex...."
	@mkdir -p doc/output
	@for tex in $(TEX_FILES); do \
		pdflatex -output-directory=doc/output $$tex > /dev/null 2>&1; \
		if [ $$? -ne 0 ]; then \
			echo "Erreur dans la compilation de $$tex"; \
		fi; \
	done

# Génération de la documentation
doc: $(DOXYFILE)
	@echo "Génération de la documentation avec Doxygen..."
	@$(DOXYGEN) $(DOXYFILE) > /dev/null 2>&1

# Nettoyage des fichiers générés
clean:
	@echo "Nettoyage des fichiers de documentation..."
	@rm -rf html latex xml
	@find doc -type f -name '*.pdf' -delete
	@find doc -type f -name '*.aux' -delete
	@find doc -type f -name '*.log' -delete

#compilation de la partie labyrinthe
labyrinthe:
	INCLUDEDIR=$(LABYDIR)/include
	CFLAGS=-Wall -pedantic -I$(INCLUDEDIR) -c
	C_FILES = $(shell find $(LABYDIR)/$(SRCDIR) -type f -name '*.c')
	for c in $(C_FILES); do \
		$(CC) -o $(c:.c=.o) $(CFLAGS) c
	

#compilation de la partie robot
robot:

# Vérification de l'existence du fichier de configuration Doxygen
$(DOXYFILE):
	@echo "Création d'un fichier Doxyfile par défaut..."
	@$(DOXYGEN) -g $(DOXYFILE) > /dev/null 2>&1
	@echo "Veuillez configurer $(DOXYFILE) avant de générer la documentation."
