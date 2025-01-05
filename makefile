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
EXEC=tri
ROBOTDIR = code/robot
LABYDIR = code/labyrinthe
ROBOTCFLAGS=-Wall -pedantic -I$(ROBOTDIR)/$(INCLUDEDIR) -L$(ROBOTDIR)/$(LIBDIR)
LABYCFLAGS=-Wall -pedantic -I$(LABYDIR)/$(INCLUDEDIR) -L$(LABYDIR)/$(LIBDIR)
ROBOT_SRCS = $(ROBOTDIR)/$(SRCDIR)/motors.c \
             $(ROBOTDIR)/$(SRCDIR)/ultraSound.c \
             $(ROBOTDIR)/$(SRCDIR)/buzzer.c \
             $(ROBOTDIR)/$(SRCDIR)/LCD.c \
             $(ROBOTDIR)/$(SRCDIR)/lineFollower.c \
             $(ROBOTDIR)/$(SRCDIR)/robotController.c \
             $(ROBOTDIR)/$(SRCDIR)/moveUntilIntersection.c
ROBOT_OBJS = $(ROBOT_SRCS:.c=.o)
ROBOT_LIB = $(ROBOTDIR)/$(LIBDIR)/librobot.a
ROBOT_LIBS = -lwiringPi -lwiringPiDev

LABY_SRCS = $(LABYDIR)/$(SRCDIR)/pathFinder.c \
            $(LABYDIR)/$(SRCDIR)/queue.c \
            $(LABYDIR)/$(SRCDIR)/directionsToInstruction.c \
            $(LABYDIR)/$(SRCDIR)/parseFileToConnections.c \
            $(LABYDIR)/$(SRCDIR)/generateOrders.c \
            $(LABYDIR)/$(SRCDIR)/directionTarget.c \
            $(LABYDIR)/$(SRCDIR)/labyrinth.c
LABY_OBJS = $(LABY_SRCS:.c=.o)
LABY_LIB = $(LABYDIR)/$(LIBDIR)/liblabyrinthe.a

# Cibles
.PHONY: all clean doc pdf rapport

# Cible principale
all: doc pdf rapport robot labyrinthe

# Génération des PDF depuis Latex
pdf:
	@echo "Génération des pdf depuis .tex...."
	@mkdir -p doc/output
	@for tex in $(TEX_FILES); do \
		pdflatex -output-directory=doc/output $$tex \
		if [ $$? -ne 0 ]; then \
			echo "Erreur dans la compilation de $$tex"; \
		fi; \
	done

rapport:
	pdflatex -output-directory=rapport rapport/rapport.tex

# Génération de la documentation
doc: $(DOXYFILE)
	@echo "Génération de la documentation avec Doxygen..."
	@$(DOXYGEN) $(DOXYFILE)

# Nettoyage des fichiers générés
clean:
	@echo "Nettoyage des fichiers de documentation..."
	@rm -rf html latex xml
	@find doc -type f -name '*.pdf' -delete
	@find doc -type f -name '*.aux' -delete
	@find doc -type f -name '*.log' -delete
	@find code -type f -name '*.o' -delete
	@find code -type f -name '*.a' -delete
	rm -rf $(BINDIR)

# Compilation de la bibliothèque pour le robot
$(ROBOT_LIB): $(ROBOT_OBJS)
	@mkdir -p $(ROBOTDIR)/$(LIBDIR)
	$(AR) rcs $@ $^

$(ROBOTDIR)/$(SRCDIR)/%.o: $(ROBOTDIR)/$(SRCDIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) -c $< -o $@ $(ROBOTCFLAGS)

robot: $(ROBOT_LIB)
	@mkdir -p $(BINDIR)
	$(CC) $(ROBOTDIR)/$(SRCDIR)/main.c -o $(BINDIR)/robot $(ROBOTCFLAGS) -lrobot $(ROBOT_LIBS)

# Compilation de la bibliothèque pour le labyrinthe
$(LABY_LIB): $(LABY_OBJS)
	@mkdir -p $(LABYDIR)/$(LIBDIR)
	$(AR) rcs $@ $^

$(LABYDIR)/$(SRCDIR)/%.o: $(LABYDIR)/$(SRCDIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) -c $< -o $@ $(LABYCFLAGS)

labyrinthe: $(LABY_LIB)
	@mkdir -p $(BINDIR)
	$(CC) $(LABYDIR)/$(SRCDIR)/main.c -o $(BINDIR)/labyrinthe $(LABYCFLAGS) -llabyrinthe

# Vérification de l'existence du fichier de configuration Doxygen
$(DOXYFILE):
	@echo "Création d'un fichier Doxyfile par défaut..."
	@$(DOXYGEN) -g $(DOXYFILE) > /dev/null 2>&1
	@echo "Veuillez configurer $(DOXYFILE) avant de générer la documentation."
