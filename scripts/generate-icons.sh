#!/bin/bash
# Script pour générer les icônes à partir d'un SVG source

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ICONS_DIR="$SCRIPT_DIR/../resources/icons"

# Couleurs pour les messages
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

echo -e "${BLUE}========================================${NC}"
echo -e "${BLUE}  Générateur d'icônes LCNL${NC}"
echo -e "${BLUE}========================================${NC}\n"

# Vérifier si ImageMagick ou Inkscape est installé
if command -v convert &> /dev/null; then
    CONVERTER="convert"
    echo -e "${GREEN}✓${NC} ImageMagick trouvé"
elif command -v inkscape &> /dev/null; then
    CONVERTER="inkscape"
    echo -e "${GREEN}✓${NC} Inkscape trouvé"
else
    echo -e "${RED}✗${NC} Erreur : ImageMagick ou Inkscape requis"
    echo "Installation :"
    echo "  Ubuntu/Debian: sudo apt-get install imagemagick"
    echo "  Fedora: sudo dnf install ImageMagick"
    echo "  Arch: sudo pacman -S imagemagick"
    exit 1
fi

# Créer le dossier icons si nécessaire
mkdir -p "$ICONS_DIR"

# Vérifier si le fichier SVG source existe
SVG_SOURCE="$ICONS_DIR/lcnl.svg"

if [ ! -f "$SVG_SOURCE" ]; then
    echo -e "${YELLOW}⚠${NC} Fichier SVG source introuvable : $SVG_SOURCE"
    echo ""
    echo "Création d'une icône SVG par défaut..."
    
    # Créer un SVG simple par défaut
    cat > "$SVG_SOURCE" << 'EOF'
<?xml version="1.0" encoding="UTF-8"?>
<svg width="256" height="256" version="1.1" viewBox="0 0 256 256" xmlns="http://www.w3.org/2000/svg">
  <defs>
    <linearGradient id="grad1" x1="0%" y1="0%" x2="100%" y2="100%">
      <stop offset="0%" style="stop-color:#4A90E2;stop-opacity:1" />
      <stop offset="100%" style="stop-color:#357ABD;stop-opacity:1" />
    </linearGradient>
  </defs>
  
  <!-- Arrière-plan -->
  <rect width="256" height="256" rx="40" fill="url(#grad1)"/>
  
  <!-- Cartable/Sac -->
  <g transform="translate(128, 128)">
    <!-- Corps du cartable -->
    <rect x="-60" y="-40" width="120" height="80" rx="10" fill="#2C3E50" opacity="0.9"/>
    
    <!-- Poignée -->
    <path d="M -40,-40 Q -40,-60 -20,-60 L 20,-60 Q 40,-60 40,-40" 
          stroke="#2C3E50" stroke-width="8" fill="none" stroke-linecap="round" opacity="0.9"/>
    
    <!-- Boucle -->
    <rect x="-15" y="-15" width="30" height="30" rx="3" fill="#E74C3C"/>
    <rect x="-10" y="-10" width="20" height="20" rx="2" fill="#C0392B"/>
    
    <!-- Détails -->
    <line x1="-40" y1="-20" x2="-40" y2="20" stroke="#34495E" stroke-width="3"/>
    <line x1="40" y1="-20" x2="40" y2="20" stroke="#34495E" stroke-width="3"/>
  </g>
  
  <!-- Livre stylisé en bas -->
  <g transform="translate(128, 190)">
    <rect x="-30" y="-10" width="60" height="20" rx="2" fill="#ECF0F1" opacity="0.8"/>
    <line x1="-25" y1="-5" x2="25" y2="-5" stroke="#BDC3C7" stroke-width="2"/>
    <line x1="-25" y1="0" x2="25" y2="0" stroke="#BDC3C7" stroke-width="2"/>
    <line x1="-25" y1="5" x2="25" y2="5" stroke="#BDC3C7" stroke-width="2"/>
  </g>
</svg>
EOF
    echo -e "${GREEN}✓${NC} Icône SVG par défaut créée"
fi

# Tailles d'icônes à générer
SIZES=(16 22 24 32 48 64 128 256 512)

echo ""
echo "Génération des icônes PNG..."

for size in "${SIZES[@]}"; do
    OUTPUT="$ICONS_DIR/lcnl-${size}x${size}.png"
    
    if [ "$CONVERTER" = "convert" ]; then
        convert -background none -density 1200 -resize "${size}x${size}" "$SVG_SOURCE" "$OUTPUT"
    else
        inkscape --export-filename="$OUTPUT" --export-width="$size" --export-height="$size" "$SVG_SOURCE" 2>/dev/null
    fi
    
    echo -e "  ${GREEN}✓${NC} lcnl-${size}x${size}.png"
done

# Créer aussi une icône .ico pour Windows (optionnel)
if [ "$CONVERTER" = "convert" ]; then
    ICO_OUTPUT="$ICONS_DIR/lcnl.ico"
    convert "$ICONS_DIR/lcnl-16x16.png" "$ICONS_DIR/lcnl-32x32.png" "$ICONS_DIR/lcnl-48x48.png" "$ICO_OUTPUT"
    echo -e "  ${GREEN}✓${NC} lcnl.ico (multi-résolution)"
fi

echo ""
echo -e "${GREEN}========================================${NC}"
echo -e "${GREEN}  Génération terminée avec succès !${NC}"
echo -e "${GREEN}========================================${NC}\n"

echo "Icônes générées dans : $ICONS_DIR"
echo ""
echo "Installation des icônes :"
echo "  sudo cp $ICONS_DIR/lcnl-*.png /usr/share/icons/hicolor/*/apps/"
echo "  sudo gtk-update-icon-cache /usr/share/icons/hicolor/"
