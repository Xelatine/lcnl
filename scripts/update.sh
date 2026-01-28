#!/bin/bash
# Script de mise à jour de LCNL

set -e

VERSION_FILE="/usr/share/lcnl/VERSION"
CURRENT_VERSION="1.1.0"
REPO_URL="https://github.com/education/lcnl"
UPDATE_URL="${REPO_URL}/releases/latest"

echo "🔄 LCNL - Script de mise à jour"
echo "================================"
echo ""

# Vérifier si LCNL est installé
if ! command -v lcnl &> /dev/null; then
    echo "❌ LCNL n'est pas installé sur ce système"
    echo "   Installez-le d'abord avec: sudo ./install.sh"
    exit 1
fi

# Obtenir la version installée
if [ -f "$VERSION_FILE" ]; then
    INSTALLED_VERSION=$(cat "$VERSION_FILE")
else
    INSTALLED_VERSION="unknown"
fi

echo "📌 Version installée: $INSTALLED_VERSION"
echo "📌 Version actuelle: $CURRENT_VERSION"
echo ""

# Fonction pour comparer les versions
version_gt() { 
    test "$(printf '%s\n' "$@" | sort -V | head -n 1)" != "$1"
}

# Vérifier s'il y a une mise à jour
echo "🔍 Vérification des mises à jour..."

if command -v curl &> /dev/null; then
    LATEST_VERSION=$(curl -s "${UPDATE_URL}" | grep -oP 'tag/v\K[0-9.]+' | head -1)
elif command -v wget &> /dev/null; then
    LATEST_VERSION=$(wget -qO- "${UPDATE_URL}" | grep -oP 'tag/v\K[0-9.]+' | head -1)
else
    echo "⚠️  curl ou wget requis pour vérifier les mises à jour"
    LATEST_VERSION="$CURRENT_VERSION"
fi

if [ -z "$LATEST_VERSION" ]; then
    echo "⚠️  Impossible de vérifier la dernière version"
    echo "   Vérifiez votre connexion internet"
    exit 1
fi

echo "📦 Dernière version disponible: $LATEST_VERSION"
echo ""

if version_gt "$LATEST_VERSION" "$INSTALLED_VERSION"; then
    echo "✨ Une nouvelle version est disponible!"
    echo ""
    echo "Voulez-vous mettre à jour LCNL de $INSTALLED_VERSION vers $LATEST_VERSION ?"
    read -p "Continuer? (o/N) " -n 1 -r
    echo ""
    
    if [[ ! $REPLY =~ ^[OoYy]$ ]]; then
        echo "❌ Mise à jour annulée"
        exit 0
    fi
    
    echo ""
    echo "📥 Téléchargement de la mise à jour..."
    
    # Télécharger la dernière version
    TMP_DIR=$(mktemp -d)
    cd "$TMP_DIR"
    
    if command -v curl &> /dev/null; then
        curl -L "${REPO_URL}/archive/refs/tags/v${LATEST_VERSION}.tar.gz" -o lcnl.tar.gz
    else
        wget "${REPO_URL}/archive/refs/tags/v${LATEST_VERSION}.tar.gz" -O lcnl.tar.gz
    fi
    
    echo "📦 Extraction..."
    tar xzf lcnl.tar.gz
    cd "lcnl-${LATEST_VERSION}"
    
    echo "🔧 Installation de la mise à jour..."
    chmod +x install.sh
    sudo ./install.sh install
    
    echo ""
    echo "✅ Mise à jour terminée avec succès!"
    echo "   LCNL est maintenant en version $LATEST_VERSION"
    
    # Nettoyer
    cd /
    rm -rf "$TMP_DIR"
    
else
    echo "✅ Vous avez déjà la dernière version de LCNL"
fi

echo ""
echo "📝 Changelog:"
echo "   Consultez ${REPO_URL}/blob/main/CHANGELOG.md"
echo ""
echo "Pour lancer LCNL: lcnl"
