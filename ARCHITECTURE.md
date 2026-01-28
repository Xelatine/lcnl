# Architecture de LCNL

Ce document décrit l'architecture technique et les choix de conception de LCNL.

## 📐 Vue d'ensemble

LCNL est une application de bureau Linux écrite en C++17 utilisant GTK3 pour l'interface graphique et JSON-GLib pour la configuration.

```
┌─────────────────────────────────────────────────────────────┐
│                     Interface Utilisateur                    │
│                         (GTK3 Widgets)                       │
├─────────────────────────────────────────────────────────────┤
│                   Couche de Présentation                     │
│         (LCNL Class - Gestion UI et événements)             │
├─────────────────────────────────────────────────────────────┤
│                    Couche Métier                             │
│  (Chargement apps, Recherche, Lancement, Configuration)     │
├─────────────────────────────────────────────────────────────┤
│                  Couche de Données                           │
│        (JSON Config, Logs, Fichiers utilisateur)            │
├─────────────────────────────────────────────────────────────┤
│                    Système Linux                             │
│           (GTK3, JSON-GLib, Système de fichiers)            │
└─────────────────────────────────────────────────────────────┘
```

## 🏗️ Structure des composants

### 1. Classe principale : LCNL

```cpp
class LCNL {
private:
    // Widgets GTK
    GtkWidget *window;
    GtkWidget *sidebar;
    GtkWidget *main_view;
    GtkWidget *search_entry;
    GtkWidget *notebook;
    
    // Données
    std::vector<Category> categories;
    std::map<std::string, GtkWidget*> category_pages;
    
    // Composants système
    Logger logger;
    Config config;
    
public:
    LCNL();
    ~LCNL();
    void run();
};
```

### 2. Structures de données

```cpp
struct Application {
    std::string name;        // Nom affiché
    std::string exec;        // Commande à exécuter
    std::string description; // Description
};

struct Category {
    std::string name;                 // Nom de la catégorie
    std::string icon;                 // Icône GTK
    std::vector<Application> apps;    // Liste d'applications
};
```

### 3. Système de logs

```cpp
class Logger {
    - Niveaux : DEBUG, INFO, WARNING, ERROR, CRITICAL
    - Fichier : ~/.local/share/lcnl/lcnl.log
    - Console : stdout/stderr
    - Format : [timestamp] [niveau] message
};
```

### 4. Système de configuration

```cpp
class Config {
    - Fichier : ~/.config/lcnl/config.json
    - Apparence (thème, taille fenêtre)
    - Comportement (notifications, minimisation)
    - Favoris et historique
    - Paramètres de logs
};
```

## 🔄 Flux de données

### Démarrage de l'application

```
1. main()
   ↓
2. gtk_init()
   ↓
3. LCNL::LCNL()
   ↓
4. Logger::Logger()      → Crée ~/.local/share/lcnl/lcnl.log
   ↓
5. Config::Config()      → Charge ~/.config/lcnl/config.json
   ↓
6. load_applications()   → Lit data/applications.json
   ↓
7. create_ui()           → Construit l'interface GTK
   ↓
8. LCNL::run()
   ↓
9. gtk_main()            → Boucle événementielle
```

### Lancement d'une application

```
1. Utilisateur clique "Lancer"
   ↓
2. on_app_launch_clicked()
   ↓
3. launch_application(exec_cmd)
   ↓
4. Logger::info("Lancement de : " + exec_cmd)
   ↓
5. fork() + exec() ou g_spawn_command_line_async()
   ↓
6. Config::add_to_recent(app)
   ↓
7. Config::save()
```

### Recherche d'applications

```
1. Utilisateur tape dans la barre de recherche
   ↓
2. on_search_changed()
   ↓
3. filter_applications(search_text)
   ↓
4. Pour chaque catégorie :
   ↓
5.   Pour chaque application :
   ↓
6.     Si match → gtk_widget_show()
   ↓
7.     Sinon → gtk_widget_hide()
```

## 📂 Organisation des fichiers

```
LCNL/
├── src/
│   └── lcnl.cpp              # Implémentation principale
│
├── include/
│   ├── lcnl.h                # Classe LCNL
│   ├── logger.h              # Système de logs
│   └── config.h              # Configuration utilisateur
│
├── data/
│   ├── applications.json      # Liste des applications
│   └── custom_apps_example.json
│
├── resources/
│   ├── icons/                # Icônes de l'app
│   ├── images/               # Captures d'écran
│   └── lcnl.desktop          # Fichier menu système
│
├── tests/
│   ├── unit/                 # Tests unitaires
│   └── integration/          # Tests d'intégration
│
├── docs/
│   ├── api/                  # Documentation API
│   ├── architecture/         # Diagrammes
│   └── screenshots/          # Images de doc
│
├── scripts/
│   ├── generate-icons.sh     # Génération d'icônes
│   ├── install.sh            # Installation
│   └── check_system.sh       # Vérification système
│
└── packaging/
    ├── debian/               # Package .deb
    ├── rpm/                  # Package .rpm
    └── appimage/             # AppImage
```

## 🔐 Sécurité

### Validation des commandes

```cpp
bool is_safe_command(const std::string& cmd) {
    // Pas de caractères dangereux
    if (cmd.find(";") != std::string::npos) return false;
    if (cmd.find("&&") != std::string::npos) return false;
    if (cmd.find("||") != std::string::npos) return false;
    if (cmd.find("|") != std::string::npos) return false;
    if (cmd.find(">") != std::string::npos) return false;
    if (cmd.find("<") != std::string::npos) return false;
    
    // Vérifier que la commande existe
    return command_exists(cmd);
}
```

### Sandbox (futur)

```
- Utiliser Flatpak pour le sandboxing
- Limiter les permissions des applications lancées
- Vérifier les signatures des applications
```

## 🎨 Interface utilisateur

### Hiérarchie des widgets

```
GtkWindow (window)
└── GtkBox (main_box) [HORIZONTAL]
    ├── GtkScrolledWindow (sidebar_scroll)
    │   └── GtkListBox (sidebar)
    │       └── GtkListBoxRow × 17 (catégories)
    │           └── GtkBox [HORIZONTAL]
    │               ├── GtkImage (icon)
    │               └── GtkLabel (nom)
    │
    └── GtkBox (content_box) [VERTICAL]
        ├── GtkSearchEntry (search_entry)
        │
        └── GtkNotebook (notebook)
            └── GtkScrolledWindow × 17 (pages)
                └── GtkFlowBox (app_grid)
                    └── GtkBox × N (cards)
                        ├── GtkLabel (nom)
                        ├── GtkLabel (description)
                        └── GtkButton (lancer)
```

### Thème et style

```css
/* CSS GTK personnalisé (futur) */
.lcnl-window {
    background: #f5f5f5;
}

.lcnl-sidebar {
    background: #2c3e50;
    color: white;
}

.lcnl-app-card {
    background: white;
    border-radius: 8px;
    padding: 16px;
    box-shadow: 0 2px 4px rgba(0,0,0,0.1);
}

.lcnl-launch-button {
    background: #3498db;
    color: white;
}
```

## 🔌 Extensibilité

### Système de plugins (futur)

```cpp
class Plugin {
public:
    virtual std::string name() = 0;
    virtual std::string version() = 0;
    virtual bool init() = 0;
    virtual void shutdown() = 0;
    virtual std::vector<Application> get_apps() = 0;
};
```

### API pour extensions

```cpp
// Enregistrer un nouveau lanceur
LCNL::register_launcher(CustomLauncher* launcher);

// Ajouter une catégorie dynamique
LCNL::add_category(Category cat);

// Hook de pré/post lancement
LCNL::on_before_launch(callback);
LCNL::on_after_launch(callback);
```

## 📊 Performance

### Optimisations

1. **Chargement paresseux** : Ne charger que la catégorie active
2. **Cache d'icônes** : Mettre en cache les GdkPixbuf
3. **Indexation de recherche** : Index pré-construit pour la recherche
4. **Threads** : Charger les applications en arrière-plan

### Métriques cibles

- Temps de démarrage : < 500ms
- Temps de recherche : < 50ms
- Temps de lancement : < 200ms
- Mémoire utilisée : < 100 MB

## 🧪 Tests

### Structure des tests

```
tests/
├── unit/
│   ├── test_json_loader.cpp
│   ├── test_config.cpp
│   ├── test_logger.cpp
│   └── test_search.cpp
│
└── integration/
    ├── test_integration.cpp
    ├── test_ui.cpp
    └── test_launch.cpp
```

### Couverture de code cible

- Unités : > 80%
- Intégration : > 60%
- Total : > 70%

## 🌐 Internationalisation

### Support i18n

```cpp
// Utiliser gettext
#include <libintl.h>
#define _(String) gettext(String)

// Dans le code
gtk_label_set_text(label, _("Launch"));
```

### Langues supportées (futur)

- Français (fr_FR)
- Anglais (en_US)
- Espagnol (es_ES)
- Allemand (de_DE)
- Italien (it_IT)

## 📦 Distribution

### Formats de packages

1. **Debian (.deb)** : Ubuntu, Debian, Mint
2. **RPM (.rpm)** : Fedora, RHEL, openSUSE
3. **AppImage** : Universel Linux
4. **Flatpak** : Sandbox et distribution moderne
5. **Snap** : Ubuntu Software

### Dépendances runtime

```
Runtime:
- GTK+ >= 3.22
- JSON-GLib >= 1.4
- glibc >= 2.27

Build:
- g++ >= 7.0 (C++17)
- pkg-config
- make ou cmake >= 3.10
```

## 🔮 Roadmap future

### Version 1.1
- [ ] Système de favoris
- [ ] Historique complet
- [ ] Thème sombre

### Version 1.2
- [ ] Support i18n complet
- [ ] Statistiques d'utilisation
- [ ] Mode kiosque

### Version 2.0
- [ ] Architecture plugin
- [ ] Interface web optionnelle
- [ ] Synchronisation cloud

---

Pour plus d'informations, consultez le code source ou la documentation complète.
