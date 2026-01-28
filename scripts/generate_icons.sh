#!/bin/bash
# Script pour générer toutes les tailles d'icônes PNG depuis SVG

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ICON_DIR="$SCRIPT_DIR/../resources/icons"
SVG_FILE="$ICON_DIR/lcnl.svg"

echo "🎨 Génération des icônes LCNL..."

# Vérifier que le fichier SVG existe
if [ ! -f "$SVG_FILE" ]; then
    echo "❌ Erreur : $SVG_FILE n'existe pas"
    exit 1
fi

# Vérifier que inkscape ou rsvg-convert est installé
if command -v inkscape &> /dev/null; then
    CONVERTER="inkscape"
    echo "✅ Utilisation de Inkscape"
elif command -v rsvg-convert &> /dev/null; then
    CONVERTER="rsvg"
    echo "✅ Utilisation de rsvg-convert"
elif command -v convert &> /dev/null; then
    CONVERTER="imagemagick"
    echo "✅ Utilisation de ImageMagick"
else
    echo "❌ Erreur : Aucun convertisseur SVG->PNG trouvé"
    echo "   Installez : inkscape, librsvg2-bin, ou imagemagick"
    echo ""
    echo "   Ubuntu/Debian: sudo apt install inkscape"
    echo "   Fedora: sudo dnf install inkscape"
    echo "   Arch: sudo pacman -S inkscape"
    exit 1
fi

# Tailles d'icônes standards
SIZES=(16 22 24 32 48 64 128 256 512)

echo ""
echo "📦 Génération des icônes aux tailles : ${SIZES[*]}"
echo ""

for size in "${SIZES[@]}"; do
    output="$ICON_DIR/lcnl-${size}x${size}.png"
    
    case $CONVERTER in
        inkscape)
            inkscape "$SVG_FILE" \
                --export-type=png \
                --export-filename="$output" \
                --export-width=$size \
                --export-height=$size \
                2>/dev/null
            ;;
        rsvg)
            rsvg-convert "$SVG_FILE" \
                -w $size \
                -h $size \
                -o "$output"
            ;;
        imagemagick)
            convert "$SVG_FILE" \
                -resize ${size}x${size} \
                "$output"
            ;;
    esac
    
    if [ -f "$output" ]; then
        echo "  ✓ Généré: lcnl-${size}x${size}.png"
    else
        echo "  ✗ Échec: lcnl-${size}x${size}.png"
    fi
done

echo ""
echo "🎉 Génération terminée !"
echo ""
echo "📁 Icônes générées dans: $ICON_DIR"
ls -lh "$ICON_DIR"/*.png 2>/dev/null || echo "   (aucune icône PNG générée)"

echo ""
echo "💡 Pour installer les icônes système :"
echo "   sudo make install-icons"
