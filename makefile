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
LDFLAGS=-L$(LIBDIR)
EXEC=tri
ROBOTDIR = code/robot
LABYDIR = code/labyrinthe
ROBOTCFLAGS=-Wall -pedantic -I$(ROBOTDIR)/$(INCLUDEDIR)
LABYCFLAGS=-Wall -pedantic -I$(LABYDIR)/$(INCLUDEDIR)
ROBOT_SRCS = $(ROBOTDIR)/$(SRCDIR)/motors.c \
             $(ROBOTDIR)/$(SRCDIR)/ultraSound.c \
             $(ROBOTDIR)/$(SRCDIR)/buzzer.c \
             $(ROBOTDIR)/$(SRCDIR)/LCD.c \
             $(ROBOTDIR)/$(SRCDIR)/lineFollower.c \
             $(ROBOTDIR)/$(SRCDIR)/robotController.c \
             $(ROBOTDIR)/$(SRCDIR)/main.c \
             $(ROBOTDIR)/$(SRCDIR)/moveUntilIntersection.c
ROBOT_OBJS = $(ROBOT_SRCS:.c=.o)
ROBOT_LIBS = -lwiringPi -lwiringPiDev
LABY_SRCS = $(LABYDIR)/$(SRCDIR)/pathFinder.c \
            $(LABYDIR)/$(SRCDIR)/queue.c \
            $(LABYDIR)/$(SRCDIR)/directionsToInstruction.c \
            $(LABYDIR)/$(SRCDIR)/parseFileToConnections.c \
            $(LABYDIR)/$(SRCDIR)/generateOrders.c \
            $(LABYDIR)/$(SRCDIR)/directionTarget.c \
            $(LABYDIR)/$(SRCDIR)/labyrinth.c \
            $(LABYDIR)/$(SRCDIR)/main.c
LABY_OBJS = $(LABY_SRCS:.c=.o)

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
	@find code -type f -name '*.o' -delete
	@find code -type f -name '*.a' -delete
	rm -rf code/labyrinthe/bin
	rm -rf code/robot/bin

robot : $(ROBOTDIR)/$(BINDIR)/robot

$(ROBOTDIR)/$(BINDIR)/robot : $(ROBOT_OBJS)
	$(CC) -o $@ $^ $(ROBOT_LIBS)

$(ROBOTDIR)/$(SRCDIR)/%.o : $(ROBOTDIR)/$(SRCDIR)/%.c
	$(CC) -o $@ -c $< $(ROBOTCFLAGS)

labyrinthe : $(LABYDIR)/$(BINDIR)/labyrinthe

$(LABYDIR)/$(BINDIR)/labyrinthe : $(LABY_OBJS)
	$(CC) -o $@ $^

$(LABYDIR)/$(SRCDIR)/%.o : $(LABYDIR)/$(SRCDIR)/%.c
	$(CC) -o $@ -c $< $(LABYCFLAGS)

# Vérification de l'existence du fichier de configuration Doxygen
$(DOXYFILE):
	@echo "Création d'un fichier Doxyfile par défaut..."
	@$(DOXYGEN) -g $(DOXYFILE) > /dev/null 2>&1
	@echo "Veuillez configurer $(DOXYFILE) avant de générer la documentation."
