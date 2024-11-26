# Nom du fichier de configuration Doxygen
DOXYFILE = Doxyfile

# Commandes
DOXYGEN = doxygen

# Variables
TEX_FILES := $(shell find doc -type f -name '*.tex') 
PDF_FILES := $(TEX_FILES:.tex=.pdf)
C_FILES := $(shell find code -type f -name '*.c')
H_FILES := $(shell find code -type f -name '*.h')


# Cibles
.PHONY: all clean doc pdf

# Cible principale
all: doc pdf 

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

# Vérification de l'existence du fichier de configuration Doxygen
$(DOXYFILE):
	@echo "Création d'un fichier Doxyfile par défaut..."
	@$(DOXYGEN) -g $(DOXYFILE) > /dev/null 2>&1
	@echo "Veuillez configurer $(DOXYFILE) avant de générer la documentation."
