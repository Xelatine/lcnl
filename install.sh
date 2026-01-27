#!/bin/bash
# Script d'installation de LCNL - Le Cartable Numérique Linux

set -e

echo "======================================"
echo "  LCNL - Installation"
echo "  Le Cartable Numérique Linux"
echo "======================================"
echo ""

# Couleurs pour l'affichage
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Fonction pour afficher des messages colorés
print_success() {
    echo -e "${GREEN}✓${NC} $1"
}

print_error() {
    echo -e "${RED}✗${NC} $1"
}

print_info() {
    echo -e "${YELLOW}ℹ${NC} $1"
}

# Vérifier si l'utilisateur est root pour l'installation
if [ "$EUID" -ne 0 ] && [ "$1" == "install" ]; then
    print_error "Veuillez exécuter avec sudo pour l'installation système"
    echo "Usage: sudo ./install.sh install"
    exit 1
fi

# Détection de la distribution
detect_distro() {
    if [ -f /etc/os-release ]; then
        . /etc/os-release
        DISTRO=$ID
    else
        print_error "Impossible de détecter la distribution"
        exit 1
    fi
}

# Installation des dépendances
install_dependencies() {
    print_info "Installation des dépendances..."
    
    case $DISTRO in
        ubuntu|debian|linuxmint|pop)
            apt-get update
            apt-get install -y libgtk-3-dev libjson-glib-dev build-essential cmake
            ;;
        fedora|rhel|centos)
            dnf install -y gtk3-devel json-glib-devel gcc-c++ make cmake
            ;;
        arch|manjaro)
            pacman -Sy --noconfirm gtk3 json-glib base-devel cmake
            ;;
        opensuse*)
            zypper install -y gtk3-devel json-glib-devel gcc-c++ make cmake
            ;;
        *)
            print_error "Distribution non supportée: $DISTRO"
            print_info "Installez manuellement: libgtk-3-dev, libjson-glib-dev, build-essential, cmake"
            exit 1
            ;;
    esac
    
    print_success "Dépendances installées"
}

# Vérification des dépendances
check_dependencies() {
    print_info "Vérification des dépendances..."
    
    DEPS_OK=true
    
    if ! pkg-config --exists gtk+-3.0; then
        print_error "GTK+ 3.0 non trouvé"
        DEPS_OK=false
    else
        print_success "GTK+ 3.0 trouvé"
    fi
    
    if ! pkg-config --exists json-glib-1.0; then
        print_error "json-glib non trouvé"
        DEPS_OK=false
    else
        print_success "json-glib trouvé"
    fi
    
    if ! command -v g++ &> /dev/null; then
        print_error "g++ non trouvé"
        DEPS_OK=false
    else
        print_success "g++ trouvé"
    fi
    
    if [ "$DEPS_OK" = false ]; then
        echo ""
        print_error "Des dépendances sont manquantes"
        echo ""
        read -p "Voulez-vous installer les dépendances automatiquement? (o/N) " -n 1 -r
        echo
        if [[ $REPLY =~ ^[Oo]$ ]]; then
            detect_distro
            install_dependencies
        else
            print_error "Installation annulée"
            exit 1
        fi
    fi
}

# Compilation
compile() {
    print_info "Compilation de LCNL..."
    
    if [ -f "Makefile" ]; then
        make clean 2>/dev/null || true
        make
        print_success "Compilation réussie"
    else
        print_error "Makefile non trouvé"
        exit 1
    fi
}

# Installation
install() {
    print_info "Installation de LCNL..."
    
    # Créer les répertoires nécessaires
    mkdir -p /usr/local/bin
    mkdir -p /usr/local/share/lcnl
    mkdir -p /usr/local/share/applications
    
    # Copier le binaire
    if [ -f "lcnl" ]; then
        cp lcnl /usr/local/bin/
        chmod +x /usr/local/bin/lcnl
        print_success "Binaire installé dans /usr/local/bin/lcnl"
    else
        print_error "Binaire lcnl non trouvé. Compilez d'abord avec: make"
        exit 1
    fi
    
    # Copier les données
    if [ -f "data/applications.json" ]; then
        cp data/applications.json /usr/local/share/lcnl/
        print_success "Données installées dans /usr/local/share/lcnl/"
    else
        print_error "Fichier applications.json non trouvé"
        exit 1
    fi
    
    # Créer le fichier .desktop
    cat > /usr/local/share/applications/lcnl.desktop << EOF
[Desktop Entry]
Name=LCNL
Comment=Le Cartable Numérique Linux
Exec=/usr/local/bin/lcnl
Icon=applications-education
Terminal=false
Type=Application
Categories=Education;Utility;
EOF
    
    chmod 644 /usr/local/share/applications/lcnl.desktop
    print_success "Raccourci bureau créé"
    
    # Mise à jour du cache des applications
    if command -v update-desktop-database &> /dev/null; then
        update-desktop-database /usr/local/share/applications 2>/dev/null || true
    fi
    
    print_success "Installation terminée!"
    echo ""
    print_info "Vous pouvez maintenant lancer LCNL depuis:"
    echo "  - Le menu Applications (catégorie Éducation)"
    echo "  - Le terminal avec la commande: lcnl"
}

# Désinstallation
uninstall() {
    print_info "Désinstallation de LCNL..."
    
    rm -f /usr/local/bin/lcnl
    rm -rf /usr/local/share/lcnl
    rm -f /usr/local/share/applications/lcnl.desktop
    
    # Mise à jour du cache
    if command -v update-desktop-database &> /dev/null; then
        update-desktop-database /usr/local/share/applications 2>/dev/null || true
    fi
    
    print_success "LCNL a été désinstallé"
}

# Test
test_run() {
    print_info "Test de LCNL..."
    
    if [ -f "./lcnl" ]; then
        ./lcnl
    else
        print_error "Binaire non trouvé. Compilez d'abord avec: make"
        exit 1
    fi
}

# Menu principal
show_help() {
    echo "Usage: ./install.sh [commande]"
    echo ""
    echo "Commandes disponibles:"
    echo "  check       - Vérifier les dépendances"
    echo "  deps        - Installer les dépendances (nécessite sudo)"
    echo "  compile     - Compiler l'application"
    echo "  install     - Installer l'application (nécessite sudo)"
    echo "  uninstall   - Désinstaller l'application (nécessite sudo)"
    echo "  test        - Compiler et tester l'application"
    echo "  full        - Installation complète (nécessite sudo)"
    echo "  help        - Afficher cette aide"
    echo ""
    echo "Exemples:"
    echo "  ./install.sh check"
    echo "  sudo ./install.sh full"
    echo "  sudo ./install.sh install"
}

# Traitement des commandes
case "${1:-help}" in
    check)
        check_dependencies
        ;;
    deps)
        detect_distro
        install_dependencies
        ;;
    compile)
        check_dependencies
        compile
        ;;
    install)
        if [ "$EUID" -ne 0 ]; then
            print_error "Cette commande nécessite sudo"
            exit 1
        fi
        install
        ;;
    uninstall)
        if [ "$EUID" -ne 0 ]; then
            print_error "Cette commande nécessite sudo"
            exit 1
        fi
        uninstall
        ;;
    test)
        check_dependencies
        compile
        test_run
        ;;
    full)
        if [ "$EUID" -ne 0 ]; then
            print_error "Cette commande nécessite sudo"
            exit 1
        fi
        detect_distro
        check_dependencies
        compile
        install
        ;;
    help|*)
        show_help
        ;;
esac
