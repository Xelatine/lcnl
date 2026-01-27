# LCNL - Le Cartable Numérique Linux

![Version](https://img.shields.io/badge/version-1.0-blue.svg)
![License](https://img.shields.io/badge/license-GPL--3.0-green.svg)
![Platform](https://img.shields.io/badge/platform-Linux-lightgrey.svg)

**LCNL (Le Cartable Numérique Linux)** est une application de bureau moderne pour Linux qui organise et lance automatiquement vos applications éducatives. Elle propose une interface intuitive avec classement par catégories et recherche intégrée.

## 📸 Captures d'écran

L'application propose :
- **Interface moderne** avec barre latérale de catégories
- **Grille d'applications** organisée et claire
- **Recherche instantanée** pour trouver rapidement vos outils
- **Lancement en un clic** de toutes vos applications

## ✨ Fonctionnalités

- 🗂️ **17 catégories d'applications** couvrant tous les domaines éducatifs
- 🔍 **Recherche en temps réel** dans toutes les applications
- 🚀 **Lancement rapide** avec gestion d'erreurs
- 🎨 **Interface GTK3** moderne et responsive
- 📚 **Plus de 200 applications** préconfigurées
- ⚙️ **Configuration JSON** facilement modifiable
- 🌍 **100% compatible Linux**

## 📦 Catégories disponibles

1. **Outils Texte & Dys** - Aide à la lecture, synthèse vocale, outils pour dyslexiques
2. **Dessin & Animation** - Logiciels de dessin, animation 2D, édition audio
3. **Bureautique** - Suite LibreOffice, gestion de bibliothèque
4. **EPS & Sport** - Analyse vidéo sportive, course d'orientation
5. **Français & Littérature** - Dictionnaires, conjugaison, orthographe
6. **Arts Graphiques** - GIMP, Inkscape, Blender, création BD
7. **Internet & Communication** - Navigateurs, messagerie, visioconférence
8. **Langues** - Outils d'apprentissage de 9 langues
9. **Mathématiques** - GeoGebra, Scratch, Python éducatif, calculatrices
10. **Technologie & CAO** - FreeCAD, Sweet Home 3D, modélisation 3D
11. **Musique** - Édition de partitions avec MuseScore
12. **Philosophie** - Textes classiques, sujets de dissertation
13. **Géographie** - QGIS, Google Earth, analyse satellite
14. **Informatique** - Développement web, bases de données, réseau
15. **Sciences Physiques** - Chimie, physique, expériences virtuelles
16. **SVT** - Anatomie, biologie, géologie, écologie
17. **Vidéo & Multimédia** - Montage vidéo, conversion, capture d'écran

## 🔧 Prérequis

### Dépendances système

Sur **Ubuntu/Debian** :
```bash
sudo apt-get update
sudo apt-get install libgtk-3-dev libjson-glib-dev build-essential cmake
```

Sur **Fedora/RHEL** :
```bash
sudo dnf install gtk3-devel json-glib-devel gcc-c++ make cmake
```

Sur **Arch Linux** :
```bash
sudo pacman -S gtk3 json-glib base-devel cmake
```

## 🚀 Installation

### Méthode 1 : Compilation avec Make (recommandée)

```bash
# Cloner ou télécharger le projet
cd LCNL

# Compiler
make

# Tester l'application
make run

# Installer sur le système (nécessite sudo)
sudo make install
```

### Méthode 2 : Compilation avec CMake

```bash
# Créer un dossier de build
mkdir build && cd build

# Configurer avec CMake
cmake ..

# Compiler
make

# Installer (nécessite sudo)
sudo make install
```

### Méthode 3 : Compilation manuelle

```bash
# Compiler directement
g++ -std=c++17 -o lcnl src/lcnl.cpp \
    $(pkg-config --cflags --libs gtk+-3.0 json-glib-1.0) \
    -I include

# Lancer
./lcnl
```

## 📖 Utilisation

### Lancement de l'application

Après installation :
```bash
lcnl
```

Ou depuis le menu applications de votre bureau (Éducation > LCNL).

### Navigation

1. **Sélectionner une catégorie** dans la barre latérale gauche
2. **Parcourir les applications** dans la grille principale
3. **Cliquer sur "Lancer"** pour ouvrir une application
4. **Utiliser la recherche** en haut pour filtrer les applications

### Raccourcis clavier

- `Ctrl+F` : Activer la recherche
- `Ctrl+Q` : Quitter l'application

## ⚙️ Configuration

### Ajouter vos propres applications

Éditez le fichier `data/applications.json` :

```json
{
  "categories": [
    {
      "name": "Ma Catégorie",
      "icon": "applications-science",
      "apps": [
        {
          "name": "Mon Application",
          "exec": "mon-application",
          "description": "Description de mon application"
        }
      ]
    }
  ]
}
```

### Icônes disponibles

Vous pouvez utiliser n'importe quelle icône du thème système. Quelques exemples :
- `applications-education`
- `applications-science`
- `applications-graphics`
- `applications-multimedia`
- `accessories-text-editor`
- `accessories-calculator`

Liste complète : `/usr/share/icons/`

## 🔍 Résolution de problèmes

### L'application ne se lance pas

Vérifiez que toutes les dépendances sont installées :
```bash
pkg-config --modversion gtk+-3.0
pkg-config --modversion json-glib-1.0
```

### Une application ne se lance pas

Vérifiez que l'application est bien installée sur votre système :
```bash
which nom-application
```

Si elle n'est pas trouvée, installez-la ou modifiez le chemin dans `applications.json`.

### Erreur de compilation

Assurez-vous d'avoir g++ avec support C++17 :
```bash
g++ --version
```

Version minimale requise : GCC 7.0 ou supérieur.

## 🛠️ Développement

### Structure du projet

```
LCNL/
├── src/
│   └── lcnl.cpp          # Code source principal
├── include/
│   └── lcnl.h            # Fichiers d'en-tête
├── data/
│   └── applications.json # Configuration des applications
├── build/                # Fichiers compilés (généré)
├── CMakeLists.txt        # Configuration CMake
├── Makefile              # Makefile alternatif
└── README.md             # Cette documentation
```

### Contribuer

Les contributions sont les bienvenues ! Pour contribuer :

1. Forkez le projet
2. Créez une branche pour votre fonctionnalité
3. Committez vos changements
4. Poussez vers la branche
5. Ouvrez une Pull Request

## 📝 TODO / Améliorations futures

- [ ] Ajout de favoris
- [ ] Historique des applications lancées
- [ ] Gestion des thèmes (clair/sombre)
- [ ] Export/import de configuration
- [ ] Support multi-langue
- [ ] Statistiques d'utilisation
- [ ] Mode kiosque pour les écoles
- [ ] Intégration avec gestionnaire de paquets

## 📄 Licence

Ce projet est sous licence GPL-3.0. Voir le fichier `LICENSE` pour plus de détails.

## 👥 Auteurs

Développé pour l'éducation nationale française.

## 🙏 Remerciements

- Communauté GTK+ pour l'excellent framework
- Tous les développeurs d'applications éducatives libres
- Les enseignants qui utilisent ces outils au quotidien

## 📧 Contact & Support

Pour toute question ou suggestion :
- Ouvrir une issue sur GitHub
- Contacter le développeur

---

**LCNL** - Simplifier l'accès aux outils numériques éducatifs sous Linux 🐧📚
