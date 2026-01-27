# 🎨 LCNL - Visualisation & Diagrammes

## Architecture de l'Application

```
┌─────────────────────────────────────────────────────────────────┐
│                    LCNL - Fenêtre Principale                     │
├─────────────────────────────────────────────────────────────────┤
│  ┌──────────┐  [🔍 Rechercher...]              [❓]  [─]  [□]  [✕] │
│  │   LCNL   │                                                   │
├──┴──────────┴───────────────────────────────────────────────────┤
│                                                                  │
│  ┌──────────────────┬──────────────────────────────────────────┐│
│  │                  │                                          ││
│  │  📚 Catégories  │         Zone d'Applications              ││
│  │                  │                                          ││
│  │  📝 Texte & Dys  │  ┌─────────────┐  ┌─────────────┐      ││
│  │  🎨 Dessin       │  │   Anki      │  │   GIMP      │      ││
│  │  💼 Bureautique  │  │ Cartes      │  │ Retouche    │      ││
│  │  ⚽ EPS & Sport  │  │ mémoire     │  │ d'images    │      ││
│  │  📖 Français     │  │  [Lancer]   │  │  [Lancer]   │      ││
│  │  🎭 Arts         │  └─────────────┘  └─────────────┘      ││
│  │  🌐 Internet     │                                          ││
│  │  🗣️ Langues     │  ┌─────────────┐  ┌─────────────┐      ││
│  │  🔢 Maths        │  │ GeoGebra    │  │  Scratch    │      ││
│  │  🔧 Techno       │  │ Géométrie   │  │ Program.    │      ││
│  │  🎵 Musique      │  │ dynamique   │  │ visuelle    │      ││
│  │  🤔 Philo        │  │  [Lancer]   │  │  [Lancer]   │      ││
│  │  🌍 Géographie   │  └─────────────┘  └─────────────┘      ││
│  │  💻 Informatique │                                          ││
│  │  🔬 Physique     │  ... (plus d'applications)              ││
│  │  🧬 SVT          │                                          ││
│  │  🎬 Vidéo        │                                          ││
│  │                  │                                          ││
│  └──────────────────┴──────────────────────────────────────────┘│
│                                                                  │
└─────────────────────────────────────────────────────────────────┘
```

## Flux de Données

```
┌──────────────┐
│   Fichier    │
│ JSON Config  │
└──────┬───────┘
       │
       │ Chargement
       ▼
┌──────────────────┐
│  Parseur JSON    │
│  (json-glib)     │
└──────┬───────────┘
       │
       │ Création objets
       ▼
┌──────────────────┐      ┌─────────────────┐
│   Catégories     │◄─────┤  Applications   │
│   std::vector    │      │  std::vector    │
└──────┬───────────┘      └─────────────────┘
       │
       │ Affichage
       ▼
┌──────────────────┐
│   Interface GTK  │
│   - Sidebar      │
│   - Grid         │
│   - Buttons      │
└──────┬───────────┘
       │
       │ Clic utilisateur
       ▼
┌──────────────────┐
│ Lancement App    │
│ g_spawn_...      │
└──────────────────┘
```

## Structure des Classes

```
┌────────────────────────────────────────────┐
│              Classe LCNL                   │
├────────────────────────────────────────────┤
│ - window: GtkWidget*                       │
│ - sidebar: GtkWidget*                      │
│ - main_view: GtkWidget*                    │
│ - search_entry: GtkWidget*                 │
│ - notebook: GtkWidget*                     │
│ - categories: vector<Category>             │
│ - category_pages: map<string, GtkWidget*>  │
├────────────────────────────────────────────┤
│ + load_applications()                      │
│ + create_ui()                              │
│ + create_sidebar()                         │
│ + create_category_page()                   │
│ + launch_application()                     │
│ + filter_applications()                    │
│ + run()                                    │
├────────────────────────────────────────────┤
│ Static callbacks:                          │
│ - on_category_clicked()                    │
│ - on_app_launch_clicked()                  │
│ - on_search_changed()                      │
│ - on_window_destroy()                      │
│ - on_about_clicked()                       │
└────────────────────────────────────────────┘

┌──────────────────┐         ┌──────────────────┐
│    Category      │         │   Application    │
├──────────────────┤         ├──────────────────┤
│ - name: string   │    1    │ - name: string   │
│ - icon: string   ├────┬────┤ - exec: string   │
│ - apps: vector   │    *    │ - desc: string   │
└──────────────────┘         └──────────────────┘
```

## Cycle de Vie de l'Application

```
┌─────────────┐
│   START     │
└──────┬──────┘
       │
       ▼
┌──────────────────────┐
│  Initialisation GTK  │
│  gtk_init()          │
└──────┬───────────────┘
       │
       ▼
┌──────────────────────┐
│  Création LCNL()     │
│  - Constructeur      │
└──────┬───────────────┘
       │
       ▼
┌──────────────────────────────┐
│  load_applications()         │
│  - Lecture JSON              │
│  - Parsing                   │
│  - Création structures       │
└──────┬───────────────────────┘
       │
       ▼
┌──────────────────────────────┐
│  create_ui()                 │
│  - Fenêtre principale        │
│  - Header bar                │
│  - Sidebar                   │
│  - Notebook (pages)          │
└──────┬───────────────────────┘
       │
       ▼
┌──────────────────────────────┐
│  Boucle événements GTK       │
│  gtk_main()                  │
│                              │
│  ┌─────────────────────┐    │
│  │ Événements:         │    │
│  │ - Clic catégorie    │◄───┤
│  │ - Clic lancement    │    │
│  │ - Recherche         │    │
│  │ - Fenêtre fermée    │    │
│  └─────────────────────┘    │
└──────┬───────────────────────┘
       │
       ▼
┌──────────────────────┐
│  Destructeur ~LCNL() │
└──────┬───────────────┘
       │
       ▼
┌─────────────┐
│     END     │
└─────────────┘
```

## Format du Fichier de Configuration

```json
{
  "categories": [
    {
      "name": "Catégorie 1",    ◄── Nom affiché
      "icon": "icon-name",       ◄── Icône GTK
      "apps": [                  ◄── Liste d'apps
        {
          "name": "App 1",       ◄── Nom affiché
          "exec": "commande",    ◄── Commande à lancer
          "description": "..."   ◄── Description
        },
        ...
      ]
    },
    ...
  ]
}
```

## Processus de Compilation

```
┌──────────────────┐
│  Fichiers source │
│  - lcnl.cpp      │
│  - lcnl.h        │
└────────┬─────────┘
         │
         ▼
┌──────────────────────────────┐
│  Préprocesseur               │
│  - Inclusion headers         │
│  - Macros                    │
└────────┬─────────────────────┘
         │
         ▼
┌──────────────────────────────┐
│  Compilation                 │
│  g++ -std=c++17              │
│  + flags GTK                 │
│  + flags json-glib           │
└────────┬─────────────────────┘
         │
         ▼
┌──────────────────────────────┐
│  Fichiers objets             │
│  - lcnl.o                    │
└────────┬─────────────────────┘
         │
         ▼
┌──────────────────────────────┐
│  Édition de liens            │
│  - Bibliothèques GTK         │
│  - Bibliothèques json-glib   │
└────────┬─────────────────────┘
         │
         ▼
┌──────────────────────────────┐
│  Exécutable                  │
│  lcnl                        │
└──────────────────────────────┘
```

## Installation Système

```
/usr/local/
├── bin/
│   └── lcnl                    ◄── Exécutable principal
├── share/
│   ├── lcnl/
│   │   └── applications.json   ◄── Configuration
│   └── applications/
│       └── lcnl.desktop         ◄── Fichier .desktop
```

## Hiérarchie des Widgets GTK

```
GtkWindow (window)
└── GtkBox (main_box) [VERTICAL]
    ├── GtkHeaderBar (toolbar)
    │   ├── GtkSearchEntry (search_entry)
    │   └── GtkButton (about_button)
    └── GtkPaned (paned) [HORIZONTAL]
        ├── GtkScrolledWindow (sidebar)
        │   └── GtkBox (sidebar_box) [VERTICAL]
        │       ├── GtkLabel (title)
        │       ├── GtkSeparator
        │       └── GtkButton (x17) [catégories]
        └── GtkNotebook (notebook)
            └── GtkScrolledWindow (x17) [pages]
                └── GtkGrid
                    ├── GtkLabel (titre catégorie)
                    └── GtkFrame (x N) [applications]
                        └── GtkBox [VERTICAL]
                            ├── GtkLabel (nom app)
                            ├── GtkLabel (description)
                            └── GtkButton (lancer)
```

## Diagramme de Séquence - Lancement d'Application

```
Utilisateur    Interface       LCNL         Système
    │              │             │              │
    │──Click─────►│             │              │
    │              │─callback──►│              │
    │              │             │              │
    │              │             │──Récupère──►│
    │              │             │   exec_cmd   │
    │              │             │              │
    │              │             │──g_spawn────►│
    │              │             │   command    │
    │              │             │              │
    │              │             │              │──Lance─►
    │              │             │              │  Process
    │              │             │              │
    │              │◄─Retour────│              │
    │              │   (ou erreur)              │
    │              │             │              │
    │◄─Feedback───│             │              │
    │  (dialogue)  │             │              │
```

## Exemple de Session Utilisateur

```
1. Démarrage
   └─► LCNL se lance
       └─► Charge applications.json
           └─► Affiche interface

2. Navigation
   └─► Utilisateur clique "Mathématiques"
       └─► Page change vers catégorie Maths
           └─► Affiche GeoGebra, Scratch, etc.

3. Lancement
   └─► Utilisateur clique "Lancer" sur GeoGebra
       └─► g_spawn_command_line_async("geogebra")
           └─► GeoGebra se lance en arrière-plan

4. Recherche
   └─► Utilisateur tape "geo"
       └─► Filtre applications
           └─► Affiche: GeoGebra, Google Earth, etc.

5. Fermeture
   └─► Utilisateur ferme la fenêtre
       └─► Signal "destroy"
           └─► gtk_main_quit()
               └─► Fin du programme
```

## Statistiques du Projet

```
┌─────────────────────────────────────────┐
│         LCNL en chiffres                │
├─────────────────────────────────────────┤
│ Lignes de code C++        │    ~580    │
│ Fichiers sources          │      2     │
│ Catégories                │     17     │
│ Applications              │    200+    │
│ Lignes JSON (config)      │   ~3800    │
│ Lignes documentation      │   ~1500    │
│ Scripts utilitaires       │      2     │
│ Dépendances externes      │      2     │
└─────────────────────────────────────────┘
```

## Schéma des Dépendances

```
┌──────────────────────────────────────────────────────┐
│                      LCNL                            │
├──────────────────────────────────────────────────────┤
│                                                      │
│  ┌─────────────┐              ┌─────────────┐      │
│  │    GTK+ 3   │              │ json-glib   │      │
│  │  Interface  │              │  Parsing    │      │
│  │   Graphique │              │    JSON     │      │
│  └──────┬──────┘              └──────┬──────┘      │
│         │                            │              │
│         └────────────┬───────────────┘              │
│                      │                              │
│              ┌───────▼────────┐                     │
│              │   C++ STL      │                     │
│              │  - vector      │                     │
│              │  - map         │                     │
│              │  - string      │                     │
│              └────────────────┘                     │
│                                                      │
└──────────────────────────────────────────────────────┘
                       │
                       │ Utilise
                       ▼
              ┌─────────────────┐
              │  Bibliothèque   │
              │   Système C     │
              │  - glibc        │
              └─────────────────┘
```

---

**Ces diagrammes vous aident à visualiser l'architecture et le fonctionnement de LCNL !**
