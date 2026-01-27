# 📦 LCNL - Le Cartable Numérique Linux
## Récapitulatif du Projet

---

## 🎯 Description

**LCNL** est une application de bureau moderne en C++ pour Linux qui organise et lance automatiquement vos applications éducatives. Elle propose une interface graphique GTK+ intuitive avec :

- ✅ **200+ applications** préconfigurées
- ✅ **17 catégories** d'enseignement
- ✅ **Interface moderne** GTK3
- ✅ **Recherche intégrée**
- ✅ **Lancement en un clic**
- ✅ **Configuration JSON facile**

---

## 📁 Structure du Projet

```
LCNL/
├── src/
│   └── lcnl.cpp                    # Code source principal (580+ lignes)
├── include/
│   └── lcnl.h                      # Fichiers d'en-tête
├── data/
│   ├── applications.json           # Configuration des applications
│   └── custom_apps_example.json   # Exemple d'ajout d'apps
├── build/                          # Dossier de compilation
├── CMakeLists.txt                  # Configuration CMake
├── Makefile                        # Makefile pour compilation simple
├── install.sh                      # Script d'installation automatique
├── check_system.sh                 # Script de vérification système
├── README.md                       # Documentation complète
├── QUICKSTART.md                   # Guide de démarrage rapide
├── CONTRIBUTING.md                 # Guide de contribution
├── LICENSE                         # Licence GPL-3.0
└── .gitignore                      # Fichiers à ignorer par git
```

---

## 🚀 Installation Rapide

### Option 1 : Installation automatique (recommandée)
```bash
cd LCNL
chmod +x install.sh
sudo ./install.sh full
```

### Option 2 : Compilation manuelle
```bash
# Installer les dépendances
sudo apt-get install libgtk-3-dev libjson-glib-dev build-essential

# Compiler
cd LCNL
make

# Installer (optionnel)
sudo make install
```

### Option 3 : Avec CMake
```bash
mkdir build && cd build
cmake ..
make
sudo make install
```

---

## 📚 Catégories Disponibles

1. **Outils Texte & Dys** (18 apps)
   - Anki, Balabolka, Synthèse vocale, Aide dyslexie
   
2. **Dessin & Animation** (5 apps)
   - Pencil2D, Audacity, Artweaver
   
3. **Bureautique** (2 apps)
   - LibreOffice
   
4. **EPS & Sport** (10 apps)
   - Kinovea, Course d'orientation, OCAD
   
5. **Français & Littérature** (4 apps)
   - Le Littré, Le Conjugueur, Twine
   
6. **Arts Graphiques** (10 apps)
   - GIMP, Inkscape, Blender, Krita
   
7. **Internet & Communication** (4 apps)
   - Firefox, Chrome, Thunderbird, Skype
   
8. **Langues** (9 apps)
   - Allemand, Anglais, Espagnol, etc.
   
9. **Mathématiques** (10 apps)
   - GeoGebra, Scratch, Python, Xcas
   
10. **Technologie & CAO** (5 apps)
    - FreeCAD, Sweet Home 3D
    
11. **Musique** (1 app)
    - MuseScore
    
12. **Philosophie** (3 apps)
    - Classiques, Textes, Dissertations
    
13. **Géographie** (4 apps)
    - QGIS, Google Earth Pro, LEOWorks
    
14. **Informatique** (3 apps)
    - BlueGriffon, SQLite, Wireshark
    
15. **Sciences Physiques** (7 apps)
    - Chimie, Physique, VESTA
    
16. **SVT** (9 apps)
    - Anatomie, Biologie, Géologie
    
17. **Vidéo & Multimédia** (19 apps)
    - VLC, OpenShot, HandBrake

**Total : 200+ applications éducatives !**

---

## 🔧 Dépendances Requises

### Ubuntu/Debian
```bash
sudo apt-get install libgtk-3-dev libjson-glib-dev build-essential
```

### Fedora/RHEL
```bash
sudo dnf install gtk3-devel json-glib-devel gcc-c++ make
```

### Arch Linux
```bash
sudo pacman -S gtk3 json-glib base-devel
```

---

## 💻 Utilisation

### Lancement
```bash
lcnl                    # Si installé
./lcnl                  # Depuis le dossier de compilation
```

### Navigation
1. Sélectionnez une catégorie dans la barre latérale
2. Parcourez les applications disponibles
3. Cliquez sur "Lancer" pour ouvrir une application
4. Utilisez la recherche pour filtrer rapidement

---

## ⚙️ Personnalisation

### Ajouter vos propres applications

Éditez `data/applications.json` :

```json
{
  "categories": [
    {
      "name": "Ma Catégorie",
      "icon": "applications-education",
      "apps": [
        {
          "name": "Mon Application",
          "exec": "mon-commande",
          "description": "Description de mon app"
        }
      ]
    }
  ]
}
```

### Icônes disponibles
- `applications-education`
- `applications-science`
- `applications-graphics`
- `applications-multimedia`
- `accessories-calculator`
- Et bien d'autres dans `/usr/share/icons/`

---

## 🛠️ Compilation

### Vérifier le système
```bash
./check_system.sh
```

### Compiler
```bash
make                    # Avec Makefile
make run                # Compiler et lancer
make clean              # Nettoyer
```

### Installer
```bash
sudo make install       # Installation système
sudo make uninstall     # Désinstallation
```

---

## 📖 Documentation

- **README.md** : Documentation complète et détaillée
- **QUICKSTART.md** : Guide de démarrage rapide
- **CONTRIBUTING.md** : Guide pour contribuer au projet
- **LICENSE** : Licence GPL-3.0

---

## 🔍 Scripts Utiles

### check_system.sh
Vérifie que toutes les dépendances sont installées et que le système est prêt pour la compilation.

```bash
./check_system.sh
```

### install.sh
Script d'installation automatique avec plusieurs options :

```bash
./install.sh check      # Vérifier les dépendances
./install.sh deps       # Installer les dépendances
./install.sh compile    # Compiler
./install.sh test       # Compiler et tester
sudo ./install.sh install   # Installer
sudo ./install.sh full      # Installation complète
sudo ./install.sh uninstall # Désinstaller
```

---

## 🎨 Caractéristiques Techniques

- **Langage** : C++17
- **Interface** : GTK+ 3.0
- **Configuration** : JSON (json-glib)
- **Compilation** : g++, make, CMake
- **Licence** : GPL-3.0
- **Plateforme** : Linux (testé sur Ubuntu, Debian, Fedora, Arch)

---

## 🚀 Fonctionnalités Futures

- [ ] Système de favoris
- [ ] Historique des lancements
- [ ] Thèmes clair/sombre
- [ ] Export/import de configuration
- [ ] Support multi-langue
- [ ] Statistiques d'utilisation
- [ ] Mode kiosque pour écoles
- [ ] Intégration gestionnaires de paquets

---

## 📝 Fichiers Importants

### Code Source
- `src/lcnl.cpp` : Code principal (580+ lignes)
- `include/lcnl.h` : Déclarations de classes et fonctions

### Configuration
- `data/applications.json` : Liste complète des applications
- `data/custom_apps_example.json` : Exemple d'ajout d'applications

### Compilation
- `Makefile` : Compilation simple
- `CMakeLists.txt` : Configuration CMake

### Documentation
- `README.md` : Documentation complète (300+ lignes)
- `QUICKSTART.md` : Guide rapide
- `CONTRIBUTING.md` : Guide de contribution

### Scripts
- `install.sh` : Installation automatique
- `check_system.sh` : Vérification du système

---

## 💡 Conseils d'Utilisation

### Pour les enseignants
- Personnalisez la liste d'applications selon vos besoins
- Créez des catégories spécifiques à vos cours
- Partagez votre configuration avec vos collègues

### Pour les écoles
- Installez LCNL sur toutes les machines Linux
- Centralisez la configuration via un fichier JSON partagé
- Utilisez le mode kiosque (à venir) pour les salles informatiques

### Pour les développeurs
- Le code est bien commenté et structuré
- Consultez CONTRIBUTING.md pour participer
- Les PR sont les bienvenues !

---

## 🐛 Dépannage

### Problème de compilation
```bash
./check_system.sh       # Vérifier les dépendances
make clean              # Nettoyer
make                    # Recompiler
```

### Application ne se lance pas
- Vérifiez que l'application est installée : `which nom-app`
- Modifiez le chemin dans `applications.json`
- Consultez les logs d'erreur

### Problème d'affichage
- Vérifiez votre thème GTK
- Testez avec un autre environnement de bureau
- Rapportez le bug sur GitHub

---

## 📧 Support & Contact

- 📖 Documentation : Voir README.md
- 🐛 Bugs : Ouvrir une issue sur GitHub
- 💡 Suggestions : Proposer une amélioration
- 🤝 Contribution : Voir CONTRIBUTING.md

---

## 📊 Statistiques du Projet

- **Lignes de code C++** : ~580
- **Catégories** : 17
- **Applications** : 200+
- **Fichiers de configuration** : JSON
- **Documentation** : 4 fichiers Markdown
- **Scripts** : 2 (installation + vérification)

---

## ✅ Installation Réussie !

Après l'installation, vous pouvez :

1. **Lancer depuis le terminal** :
   ```bash
   lcnl
   ```

2. **Lancer depuis le menu** :
   Applications → Éducation → LCNL

3. **Créer un raccourci** sur le bureau

---

## 🎓 Objectif du Projet

LCNL vise à simplifier l'accès aux outils numériques éducatifs sous Linux, en proposant une interface unique et intuitive pour lancer toutes les applications dont les enseignants et élèves ont besoin au quotidien.

**Bonne utilisation de LCNL ! 🚀📚**

---

*Développé pour l'éducation nationale française*
*Sous licence GPL-3.0*
