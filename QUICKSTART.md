# 🚀 Guide de démarrage rapide - LCNL

## Installation en 3 étapes

### 1. Installer les dépendances

**Ubuntu/Debian :**
```bash
sudo apt-get install libgtk-3-dev libjson-glib-dev build-essential
```

**Fedora :**
```bash
sudo dnf install gtk3-devel json-glib-devel gcc-c++ make
```

**Arch Linux :**
```bash
sudo pacman -S gtk3 json-glib base-devel
```

### 2. Compiler

```bash
cd LCNL
make
```

### 3. Installer (optionnel)

```bash
sudo make install
```

Ou utilisez le script d'installation automatique :
```bash
sudo ./install.sh full
```

## Lancement

Après installation :
```bash
lcnl
```

Ou depuis le dossier de développement :
```bash
./lcnl
```

## Utilisation rapide

1. **Cliquez sur une catégorie** dans la barre de gauche
2. **Parcourez les applications** disponibles
3. **Cliquez sur "Lancer"** pour ouvrir une application
4. **Utilisez la recherche** pour filtrer rapidement

## Personnalisation

Modifiez `data/applications.json` pour ajouter vos propres applications.

Exemple :
```json
{
  "name": "Mon App",
  "exec": "mon-app",
  "description": "Ma super application"
}
```

## Aide

Pour plus d'informations, consultez le [README.md](README.md) complet.

## Support

- 📖 Documentation complète dans README.md
- 🐛 Problèmes ? Ouvrez une issue sur GitHub
- 💡 Suggestions ? Les contributions sont bienvenues !

---

**Bonne utilisation de LCNL !** 🎓
