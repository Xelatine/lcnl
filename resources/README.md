# Ressources LCNL

Ce dossier contient toutes les ressources graphiques et fichiers de configuration pour LCNL.

## 📁 Structure

```
resources/
├── icons/              # Icônes de l'application
│   ├── lcnl.svg       # Icône source (vectoriel)
│   ├── lcnl-16x16.png
│   ├── lcnl-32x32.png
│   ├── lcnl-48x48.png
│   ├── lcnl-128x128.png
│   └── lcnl-256x256.png
├── images/            # Images et captures d'écran
│   └── screenshots/
└── lcnl.desktop       # Fichier d'entrée menu système
```

## 🎨 Icônes

### Génération automatique

Pour générer toutes les tailles d'icônes à partir du SVG source :

```bash
cd scripts
./generate-icons.sh
```

**Prérequis** : ImageMagick ou Inkscape
```bash
# Ubuntu/Debian
sudo apt-get install imagemagick

# Fedora
sudo dnf install ImageMagick

# Arch Linux
sudo pacman -S imagemagick
```

### Icône SVG personnalisée

Pour utiliser votre propre icône :

1. Créez un fichier SVG de 256x256 pixels
2. Enregistrez-le comme `icons/lcnl.svg`
3. Lancez le générateur : `./scripts/generate-icons.sh`

**Recommandations pour l'icône** :
- Taille : 256x256 px (carré)
- Format : SVG (vectoriel)
- Design : Simple et reconnaissable
- Couleurs : Éviter trop de détails pour les petites tailles
- Thème : Éducatif (livre, cartable, crayon, etc.)

### Tailles générées

Le script génère automatiquement ces tailles :
- **16x16** : Petites icônes système
- **22x22** : Barres d'outils
- **24x24** : Menus
- **32x32** : Icônes moyennes
- **48x48** : Taille standard
- **64x64** : Haute résolution
- **128x128** : Très haute résolution
- **256x256** : Maximale
- **512x512** : Ultra HD (pour macOS, etc.)

## 🖼️ Captures d'écran

Placez vos captures d'écran dans `images/screenshots/` :

```bash
images/screenshots/
├── main-window.png        # Fenêtre principale
├── search-feature.png     # Fonctionnalité de recherche
├── category-view.png      # Vue par catégories
└── app-launch.png         # Lancement d'application
```

**Recommandations** :
- Format : PNG
- Résolution : 1920x1080 ou similaire
- Nommage : descriptif en kebab-case
- Taille : < 500 Ko par image

## 🖥️ Fichier .desktop

Le fichier `lcnl.desktop` permet l'intégration au menu des applications.

### Installation manuelle

```bash
# Installation utilisateur
cp resources/lcnl.desktop ~/.local/share/applications/

# Installation système (nécessite sudo)
sudo cp resources/lcnl.desktop /usr/share/applications/
```

### Personnalisation

Éditez `lcnl.desktop` pour changer :
- **Name** : Nom affiché dans le menu
- **Comment** : Description
- **Icon** : Nom de l'icône (sans extension)
- **Categories** : Emplacement dans le menu

## 🌍 Traductions

Le fichier .desktop supporte plusieurs langues :
- Français (`[fr]`)
- Anglais (`[en]`)
- Espagnol (`[es]`)

Ajoutez d'autres langues selon le format :
```ini
Name[de]=LCNL
GenericName[de]=Bildungs-App-Starter
Comment[de]=Bildungsanwendungen organisieren und starten
```

## 🎯 Utilisation dans le code

Pour charger l'icône dans le code C++ :

```cpp
// Charger l'icône depuis le thème système
gtk_window_set_icon_name(GTK_WINDOW(window), "lcnl");

// Ou depuis un fichier
GdkPixbuf *icon = gdk_pixbuf_new_from_file("resources/icons/lcnl-48x48.png", NULL);
gtk_window_set_icon(GTK_WINDOW(window), icon);
```

## 📦 Installation des ressources

Lors de l'installation, les ressources sont copiées vers :

```bash
/usr/share/lcnl/              # Application
/usr/share/icons/hicolor/     # Icônes système
/usr/share/applications/      # Entrée menu
```

Le Makefile s'occupe de l'installation automatique :
```bash
sudo make install
```

## 🎨 Outils recommandés

### Création d'icônes
- **Inkscape** : Éditeur SVG professionnel
- **GIMP** : Édition bitmap
- **Krita** : Peinture numérique

### Optimisation
- **OptiPNG** : Optimiser les PNG
- **SVGO** : Optimiser les SVG

```bash
# Installation des outils
sudo apt-get install inkscape gimp optipng

# Optimiser une icône PNG
optipng -o7 lcnl-48x48.png
```

## 📝 Checklist pour nouvelles icônes

- [ ] Créer le SVG source (256x256)
- [ ] Lancer `generate-icons.sh`
- [ ] Vérifier toutes les tailles générées
- [ ] Tester l'affichage dans le menu système
- [ ] Optimiser les PNG si nécessaire
- [ ] Commiter le SVG ET les PNG générés

## 🐛 Dépannage

### L'icône n'apparaît pas dans le menu

```bash
# Mettre à jour le cache d'icônes
sudo gtk-update-icon-cache /usr/share/icons/hicolor/

# Recharger le menu
killall gnome-panel  # GNOME
xfce4-panel -r       # XFCE
```

### L'icône est floue

- Utilisez un SVG source de haute qualité
- Vérifiez que le SVG fait exactement 256x256px
- Régénérez les icônes avec le script

### Le fichier .desktop ne fonctionne pas

```bash
# Valider le fichier .desktop
desktop-file-validate resources/lcnl.desktop

# Vérifier les permissions
chmod 644 resources/lcnl.desktop
```

## 📚 Ressources utiles

- [Icône GNOME HIG](https://developer.gnome.org/hig/guidelines/app-icons.html)
- [Freedesktop Icon Theme Spec](https://specifications.freedesktop.org/icon-theme-spec/latest/)
- [Desktop Entry Specification](https://specifications.freedesktop.org/desktop-entry-spec/latest/)

---

Pour toute question, consultez la documentation principale ou ouvrez une issue.
