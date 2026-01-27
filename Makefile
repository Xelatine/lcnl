# Makefile pour LCNL
# Le Cartable Numérique Linux

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET = lcnl

# GTK3 et JSON-GLib flags
GTK_CFLAGS = $(shell pkg-config --cflags gtk+-3.0 json-glib-1.0)
GTK_LIBS = $(shell pkg-config --libs gtk+-3.0 json-glib-1.0)

# Directories
SRCDIR = src
INCDIR = include
BUILDDIR = build
DATADIR = data

# Source files
SOURCES = $(SRCDIR)/lcnl.cpp
OBJECTS = $(BUILDDIR)/lcnl.o
HEADERS = $(INCDIR)/lcnl.h

# Installation directories
PREFIX = /usr/local
BINDIR = $(PREFIX)/bin
SHAREDIR = $(PREFIX)/share/lcnl
DESKTOPDIR = $(PREFIX)/share/applications

.PHONY: all clean install uninstall run

all: $(BUILDDIR) $(TARGET)

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

$(BUILDDIR)/lcnl.o: $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(GTK_CFLAGS) -I$(INCDIR) -c $(SOURCES) -o $@

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) $(GTK_LIBS) -o $@

clean:
	rm -rf $(BUILDDIR) $(TARGET)

install: all
	install -d $(BINDIR)
	install -m 755 $(TARGET) $(BINDIR)
	install -d $(SHAREDIR)
	install -m 644 $(DATADIR)/applications.json $(SHAREDIR)
	install -d $(DESKTOPDIR)
	@echo "[Desktop Entry]" > lcnl.desktop
	@echo "Name=LCNL" >> lcnl.desktop
	@echo "Comment=Le Cartable Numérique Linux" >> lcnl.desktop
	@echo "Exec=$(BINDIR)/lcnl" >> lcnl.desktop
	@echo "Icon=applications-education" >> lcnl.desktop
	@echo "Terminal=false" >> lcnl.desktop
	@echo "Type=Application" >> lcnl.desktop
	@echo "Categories=Education;Utility;" >> lcnl.desktop
	install -m 644 lcnl.desktop $(DESKTOPDIR)
	@echo "Installation terminée!"
	@echo "Lancer avec: lcnl"

uninstall:
	rm -f $(BINDIR)/$(TARGET)
	rm -rf $(SHAREDIR)
	rm -f $(DESKTOPDIR)/lcnl.desktop
	@echo "Désinstallation terminée!"

run: all
	./$(TARGET)

help:
	@echo "LCNL - Le Cartable Numérique Linux"
	@echo ""
	@echo "Commandes disponibles:"
	@echo "  make          - Compiler l'application"
	@echo "  make clean    - Nettoyer les fichiers compilés"
	@echo "  make install  - Installer l'application (nécessite sudo)"
	@echo "  make uninstall- Désinstaller l'application (nécessite sudo)"
	@echo "  make run      - Compiler et lancer l'application"
	@echo "  make help     - Afficher cette aide"
	@echo ""
	@echo "Dépendances requises:"
	@echo "  - GTK+ 3.0"
	@echo "  - json-glib-1.0"
	@echo "  - g++ avec support C++17"
	@echo ""
	@echo "Installation des dépendances (Ubuntu/Debian):"
	@echo "  sudo apt-get install libgtk-3-dev libjson-glib-dev build-essential"
