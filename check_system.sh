#!/bin/bash
# Script de vérification de l'environnement pour LCNL

echo "======================================"
echo "  LCNL - Vérification du système"
echo "======================================"
echo ""

# Couleurs
GREEN='\033[0;32m'
RED='\033[0;31m'
YELLOW='\033[1;33m'
NC='\033[0m'

check_ok=true

echo "🔍 Vérification de l'environnement..."
echo ""

# Vérifier GTK3
echo -n "GTK+ 3.0... "
if pkg-config --exists gtk+-3.0; then
    version=$(pkg-config --modversion gtk+-3.0)
    echo -e "${GREEN}✓${NC} (version $version)"
else
    echo -e "${RED}✗ Non installé${NC}"
    check_ok=false
fi

# Vérifier json-glib
echo -n "json-glib... "
if pkg-config --exists json-glib-1.0; then
    version=$(pkg-config --modversion json-glib-1.0)
    echo -e "${GREEN}✓${NC} (version $version)"
else
    echo -e "${RED}✗ Non installé${NC}"
    check_ok=false
fi

# Vérifier g++
echo -n "g++... "
if command -v g++ &> /dev/null; then
    version=$(g++ --version | head -n1 | awk '{print $NF}')
    echo -e "${GREEN}✓${NC} (version $version)"
    
    # Vérifier le support C++17
    echo -n "Support C++17... "
    if g++ -std=c++17 -x c++ -c - <<< "int main(){}" &> /dev/null; then
        echo -e "${GREEN}✓${NC}"
    else
        echo -e "${RED}✗${NC}"
        check_ok=false
    fi
else
    echo -e "${RED}✗ Non installé${NC}"
    check_ok=false
fi

# Vérifier make
echo -n "make... "
if command -v make &> /dev/null; then
    version=$(make --version | head -n1 | awk '{print $NF}')
    echo -e "${GREEN}✓${NC} (version $version)"
else
    echo -e "${RED}✗ Non installé${NC}"
    check_ok=false
fi

# Vérifier cmake (optionnel)
echo -n "cmake (optionnel)... "
if command -v cmake &> /dev/null; then
    version=$(cmake --version | head -n1 | awk '{print $NF}')
    echo -e "${GREEN}✓${NC} (version $version)"
else
    echo -e "${YELLOW}⚠ Non installé (optionnel)${NC}"
fi

echo ""
echo "📁 Vérification des fichiers du projet..."
echo ""

# Vérifier les fichiers nécessaires
files=(
    "src/lcnl.cpp"
    "include/lcnl.h"
    "data/applications.json"
    "Makefile"
    "CMakeLists.txt"
)

for file in "${files[@]}"; do
    echo -n "$file... "
    if [ -f "$file" ]; then
        echo -e "${GREEN}✓${NC}"
    else
        echo -e "${RED}✗ Manquant${NC}"
        check_ok=false
    fi
done

echo ""
echo "📊 Statistiques du projet..."
echo ""

if [ -f "data/applications.json" ]; then
    # Compter les catégories et applications
    categories=$(grep -o '"name":' data/applications.json | wc -l)
    echo "Catégories configurées: $categories"
fi

if [ -f "src/lcnl.cpp" ]; then
    lines=$(wc -l < src/lcnl.cpp)
    echo "Lignes de code C++: $lines"
fi

echo ""
echo "======================================"
if [ "$check_ok" = true ]; then
    echo -e "${GREEN}✓ Système prêt pour la compilation !${NC}"
    echo ""
    echo "Étapes suivantes:"
    echo "  1. Compiler: make"
    echo "  2. Tester: make run"
    echo "  3. Installer: sudo make install"
else
    echo -e "${RED}✗ Des dépendances sont manquantes${NC}"
    echo ""
    echo "Installez les dépendances avec:"
    echo ""
    echo "Ubuntu/Debian:"
    echo "  sudo apt-get install libgtk-3-dev libjson-glib-dev build-essential"
    echo ""
    echo "Fedora:"
    echo "  sudo dnf install gtk3-devel json-glib-devel gcc-c++ make"
    echo ""
    echo "Arch Linux:"
    echo "  sudo pacman -S gtk3 json-glib base-devel"
fi
echo "======================================"
