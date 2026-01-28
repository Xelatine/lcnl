#!/bin/bash
# Script pour créer un package Debian (.deb)

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$(dirname "$SCRIPT_DIR")")"
VERSION="1.1.0"
ARCH="amd64"
PACKAGE_NAME="lcnl_${VERSION}_${ARCH}"

echo "📦 Création du package Debian pour LCNL v${VERSION}"
echo ""

# Créer la structure du package
BUILD_DIR="/tmp/lcnl-build"
rm -rf "$BUILD_DIR"
mkdir -p "$BUILD_DIR/$PACKAGE_NAME"

cd "$BUILD_DIR/$PACKAGE_NAME"

# Créer l'arborescence DEBIAN
mkdir -p DEBIAN
mkdir -p usr/bin
mkdir -p usr/share/lcnl/data
mkdir -p usr/share/applications
mkdir -p usr/share/icons/hicolor/{16x16,22x22,24x24,32x32,48x48,64x64,128x128,256x256,512x512}/apps
mkdir -p usr/share/doc/lcnl
mkdir -p usr/share/man/man1

echo "✅ Structure créée"

# Compiler le projet
cd "$PROJECT_DIR"
mkdir -p build
cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
make -j$(nproc)

echo "✅ Compilation terminée"

# Copier les fichiers
cp "$PROJECT_DIR/build/lcnl" "$BUILD_DIR/$PACKAGE_NAME/usr/bin/"
cp "$PROJECT_DIR/data/applications.json" "$BUILD_DIR/$PACKAGE_NAME/usr/share/lcnl/data/"
cp "$PROJECT_DIR/resources/lcnl.desktop" "$BUILD_DIR/$PACKAGE_NAME/usr/share/applications/"

# Copier les icônes
for size in 16 22 24 32 48 64 128 256 512; do
    if [ -f "$PROJECT_DIR/resources/icons/lcnl-${size}x${size}.png" ]; then
        cp "$PROJECT_DIR/resources/icons/lcnl-${size}x${size}.png" \
           "$BUILD_DIR/$PACKAGE_NAME/usr/share/icons/hicolor/${size}x${size}/apps/lcnl.png"
    fi
done

# Copier la documentation
cp "$PROJECT_DIR/README.md" "$BUILD_DIR/$PACKAGE_NAME/usr/share/doc/lcnl/"
cp "$PROJECT_DIR/LICENSE" "$BUILD_DIR/$PACKAGE_NAME/usr/share/doc/lcnl/copyright"
cp "$PROJECT_DIR/CHANGELOG.md" "$BUILD_DIR/$PACKAGE_NAME/usr/share/doc/lcnl/"

echo "✅ Fichiers copiés"

# Créer le fichier control
cat > "$BUILD_DIR/$PACKAGE_NAME/DEBIAN/control" << EOF
Package: lcnl
Version: ${VERSION}
Section: education
Priority: optional
Architecture: ${ARCH}
Depends: libgtk-3-0, libjson-glib-1.0-0, libc6 (>= 2.34)
Maintainer: LCNL Team <lcnl@education.gouv.fr>
Description: Le Cartable Numérique Linux
 LCNL est une application de bureau moderne pour Linux qui organise
 et lance automatiquement vos applications éducatives.
 .
 Elle propose une interface intuitive avec classement par catégories
 et recherche intégrée pour plus de 200 applications éducatives.
Homepage: https://github.com/education/lcnl
EOF

# Créer le fichier postinst
cat > "$BUILD_DIR/$PACKAGE_NAME/DEBIAN/postinst" << 'EOF'
#!/bin/bash
set -e

# Mettre à jour le cache des icônes
if command -v gtk-update-icon-cache &> /dev/null; then
    gtk-update-icon-cache -q -t -f /usr/share/icons/hicolor || true
fi

# Mettre à jour le cache des applications
if command -v update-desktop-database &> /dev/null; then
    update-desktop-database -q || true
fi

echo "LCNL installé avec succès!"
echo "Lancez-le avec la commande: lcnl"
echo "Ou depuis le menu: Applications → Éducation → LCNL"

exit 0
EOF

chmod 755 "$BUILD_DIR/$PACKAGE_NAME/DEBIAN/postinst"

# Créer le fichier postrm
cat > "$BUILD_DIR/$PACKAGE_NAME/DEBIAN/postrm" << 'EOF'
#!/bin/bash
set -e

if [ "$1" = "remove" ] || [ "$1" = "purge" ]; then
    # Mettre à jour le cache des icônes
    if command -v gtk-update-icon-cache &> /dev/null; then
        gtk-update-icon-cache -q -t -f /usr/share/icons/hicolor || true
    fi
    
    # Mettre à jour le cache des applications
    if command -v update-desktop-database &> /dev/null; then
        update-desktop-database -q || true
    fi
fi

exit 0
EOF

chmod 755 "$BUILD_DIR/$PACKAGE_NAME/DEBIAN/postrm"

echo "✅ Scripts Debian créés"

# Définir les permissions
chmod 755 "$BUILD_DIR/$PACKAGE_NAME/usr/bin/lcnl"
find "$BUILD_DIR/$PACKAGE_NAME" -type d -exec chmod 755 {} \;
find "$BUILD_DIR/$PACKAGE_NAME" -type f -exec chmod 644 {} \;
chmod 755 "$BUILD_DIR/$PACKAGE_NAME/usr/bin/lcnl"
chmod 755 "$BUILD_DIR/$PACKAGE_NAME/DEBIAN/postinst"
chmod 755 "$BUILD_DIR/$PACKAGE_NAME/DEBIAN/postrm"

# Construire le package
cd "$BUILD_DIR"
dpkg-deb --build "$PACKAGE_NAME"

# Déplacer le package
mv "${PACKAGE_NAME}.deb" "$PROJECT_DIR/"

echo ""
echo "✅ Package Debian créé avec succès!"
echo "📦 Fichier: $PROJECT_DIR/${PACKAGE_NAME}.deb"
echo ""
echo "Pour installer:"
echo "   sudo dpkg -i ${PACKAGE_NAME}.deb"
echo "   sudo apt-get install -f  # Si des dépendances manquent"
echo ""
echo "Pour tester:"
echo "   dpkg-deb -c ${PACKAGE_NAME}.deb  # Lister le contenu"
echo "   dpkg-deb -I ${PACKAGE_NAME}.deb  # Voir les infos"
