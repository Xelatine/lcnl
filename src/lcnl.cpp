#include "../include/lcnl.h"
#include <iostream>
#include <fstream>
#include <algorithm>

// Constructeur
LCNL::LCNL() {
    load_applications();
    create_ui();
}

// Destructeur
LCNL::~LCNL() {
    // GTK se charge du nettoyage des widgets
}

// Charger les applications depuis le fichier JSON
void LCNL::load_applications() {
    GError *error = NULL;
    JsonParser *parser = json_parser_new();
    
    // Essayer de charger depuis différents chemins
    const char* paths[] = {
        "data/applications.json",
        "../data/applications.json",
        "/usr/share/lcnl/applications.json",
        "/home/claude/LCNL/data/applications.json"
    };
    
    bool loaded = false;
    for (const char* path : paths) {
        if (json_parser_load_from_file(parser, path, &error)) {
            loaded = true;
            break;
        }
        if (error) {
            g_clear_error(&error);
        }
    }
    
    if (!loaded) {
        std::cerr << "Erreur : Impossible de charger applications.json" << std::endl;
        g_object_unref(parser);
        return;
    }
    
    JsonNode *root = json_parser_get_root(parser);
    JsonObject *root_obj = json_node_get_object(root);
    JsonArray *categories_array = json_object_get_array_member(root_obj, "categories");
    
    guint n_categories = json_array_get_length(categories_array);
    
    for (guint i = 0; i < n_categories; i++) {
        JsonObject *cat_obj = json_array_get_object_element(categories_array, i);
        
        Category category;
        category.name = json_object_get_string_member(cat_obj, "name");
        category.icon = json_object_get_string_member(cat_obj, "icon");
        
        JsonArray *apps_array = json_object_get_array_member(cat_obj, "apps");
        guint n_apps = json_array_get_length(apps_array);
        
        for (guint j = 0; j < n_apps; j++) {
            JsonObject *app_obj = json_array_get_object_element(apps_array, j);
            
            Application app;
            app.name = json_object_get_string_member(app_obj, "name");
            app.exec = json_object_get_string_member(app_obj, "exec");
            app.description = json_object_get_string_member(app_obj, "description");
            
            category.apps.push_back(app);
        }
        
        categories.push_back(category);
    }
    
    g_object_unref(parser);
    
    std::cout << "Chargé " << categories.size() << " catégories avec un total de ";
    int total_apps = 0;
    for (const auto& cat : categories) {
        total_apps += cat.apps.size();
    }
    std::cout << total_apps << " applications." << std::endl;
}

// Créer l'interface utilisateur
void LCNL::create_ui() {
    // Fenêtre principale
    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "LCNL - Le Cartable Numérique Linux");
    gtk_window_set_default_size(GTK_WINDOW(window), 1200, 700);
    gtk_window_set_position(GTK_WINDOW(window), GTK_WIN_POS_CENTER);
    
    // Icône de la fenêtre
    gtk_window_set_icon_name(GTK_WINDOW(window), "applications-education");
    
    g_signal_connect(window, "destroy", G_CALLBACK(on_window_destroy), this);
    
    // Conteneur principal
    GtkWidget *main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_container_add(GTK_CONTAINER(window), main_box);
    
    // Barre d'outils supérieure
    GtkWidget *toolbar = gtk_header_bar_new();
    gtk_header_bar_set_show_close_button(GTK_HEADER_BAR(toolbar), TRUE);
    gtk_header_bar_set_title(GTK_HEADER_BAR(toolbar), "LCNL");
    gtk_header_bar_set_subtitle(GTK_HEADER_BAR(toolbar), "Le Cartable Numérique Linux");
    gtk_window_set_titlebar(GTK_WINDOW(window), toolbar);
    
    // Bouton À propos
    GtkWidget *about_button = gtk_button_new_from_icon_name("help-about", GTK_ICON_SIZE_BUTTON);
    gtk_header_bar_pack_end(GTK_HEADER_BAR(toolbar), about_button);
    g_signal_connect(about_button, "clicked", G_CALLBACK(on_about_clicked), window);
    
    // Barre de recherche
    search_entry = gtk_search_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(search_entry), "Rechercher une application...");
    gtk_widget_set_size_request(search_entry, 300, -1);
    gtk_header_bar_pack_start(GTK_HEADER_BAR(toolbar), search_entry);
    g_signal_connect(search_entry, "search-changed", G_CALLBACK(on_search_changed), this);
    
    // Zone principale avec sidebar
    GtkWidget *paned = gtk_paned_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_pack_start(GTK_BOX(main_box), paned, TRUE, TRUE, 0);
    
    // Sidebar (panneau gauche)
    create_sidebar();
    gtk_paned_pack1(GTK_PANED(paned), sidebar, FALSE, FALSE);
    
    // Vue principale (notebook avec les catégories)
    notebook = gtk_notebook_new();
    gtk_notebook_set_show_tabs(GTK_NOTEBOOK(notebook), FALSE);
    gtk_notebook_set_show_border(GTK_NOTEBOOK(notebook), FALSE);
    gtk_paned_pack2(GTK_PANED(paned), notebook, TRUE, FALSE);
    
    // Créer les pages pour chaque catégorie
    for (const auto& category : categories) {
        create_category_page(category);
    }
    
    // Afficher tous les widgets
    gtk_widget_show_all(window);
}

// Créer la barre latérale
void LCNL::create_sidebar() {
    sidebar = gtk_scrolled_window_new(NULL, NULL);
    gtk_widget_set_size_request(sidebar, 250, -1);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(sidebar),
                                   GTK_POLICY_NEVER,
                                   GTK_POLICY_AUTOMATIC);
    
    GtkWidget *sidebar_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_widget_set_margin_start(sidebar_box, 10);
    gtk_widget_set_margin_end(sidebar_box, 10);
    gtk_widget_set_margin_top(sidebar_box, 10);
    gtk_widget_set_margin_bottom(sidebar_box, 10);
    
    gtk_container_add(GTK_CONTAINER(sidebar), sidebar_box);
    
    // Titre de la sidebar
    GtkWidget *title_label = gtk_label_new(NULL);
    gtk_label_set_markup(GTK_LABEL(title_label), "<b>Catégories</b>");
    gtk_widget_set_halign(title_label, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(sidebar_box), title_label, FALSE, FALSE, 5);
    
    GtkWidget *separator = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_pack_start(GTK_BOX(sidebar_box), separator, FALSE, FALSE, 5);
    
    // Boutons pour chaque catégorie
    for (size_t i = 0; i < categories.size(); i++) {
        GtkWidget *button_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
        
        GtkWidget *icon = gtk_image_new_from_icon_name(categories[i].icon.c_str(),
                                                        GTK_ICON_SIZE_LARGE_TOOLBAR);
        gtk_box_pack_start(GTK_BOX(button_box), icon, FALSE, FALSE, 0);
        
        GtkWidget *label = gtk_label_new(categories[i].name.c_str());
        gtk_widget_set_halign(label, GTK_ALIGN_START);
        gtk_box_pack_start(GTK_BOX(button_box), label, TRUE, TRUE, 0);
        
        GtkWidget *button = gtk_button_new();
        gtk_button_set_relief(GTK_BUTTON(button), GTK_RELIEF_NONE);
        gtk_container_add(GTK_CONTAINER(button), button_box);
        
        g_object_set_data(G_OBJECT(button), "category_index", GINT_TO_POINTER(i));
        g_signal_connect(button, "clicked", G_CALLBACK(on_category_clicked), this);
        
        gtk_box_pack_start(GTK_BOX(sidebar_box), button, FALSE, FALSE, 2);
    }
}

// Créer une page de catégorie
void LCNL::create_category_page(const Category& category) {
    GtkWidget *scrolled = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled),
                                   GTK_POLICY_AUTOMATIC,
                                   GTK_POLICY_AUTOMATIC);
    
    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 15);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 15);
    gtk_widget_set_margin_start(grid, 20);
    gtk_widget_set_margin_end(grid, 20);
    gtk_widget_set_margin_top(grid, 20);
    gtk_widget_set_margin_bottom(grid, 20);
    
    gtk_container_add(GTK_CONTAINER(scrolled), grid);
    
    // Titre de la catégorie
    GtkWidget *title_label = gtk_label_new(NULL);
    gchar *escaped = g_markup_escape_text("Vidéo & Multimédia", -1);
    // escaped contient maintenant : "Vidéo &amp; Multimédia"
    std::string markup = std::string("<span>") + escaped + "</span
    g_free(escaped);
    gtk_label_set_markup(label, markup.c_str());
    gtk_widget_set_halign(title_label, GTK_ALIGN_START);
    gtk_grid_attach(GTK_GRID(grid), title_label, 0, 0, 4, 1);
    
    // Applications en grille (3 colonnes)
    int row = 1;
    int col = 0;
    
    for (const auto& app : category.apps) {
        GtkWidget *app_frame = gtk_frame_new(NULL);
        gtk_widget_set_size_request(app_frame, 280, 120);
        
        GtkWidget *app_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
        gtk_widget_set_margin_start(app_box, 10);
        gtk_widget_set_margin_end(app_box, 10);
        gtk_widget_set_margin_top(app_box, 10);
        gtk_widget_set_margin_bottom(app_box, 10);
        gtk_container_add(GTK_CONTAINER(app_frame), app_box);
        
        // Nom de l'application
        GtkWidget *app_name = gtk_label_new(NULL);
        std::string name_markup = "<b>" + app.name + "</b>";
        gtk_label_set_markup(GTK_LABEL(app_name), name_markup.c_str());
        gtk_label_set_line_wrap(GTK_LABEL(app_name), TRUE);
        gtk_label_set_max_width_chars(GTK_LABEL(app_name), 30);
        gtk_widget_set_halign(app_name, GTK_ALIGN_START);
        gtk_box_pack_start(GTK_BOX(app_box), app_name, FALSE, FALSE, 0);
        
        // Description
        GtkWidget *app_desc = gtk_label_new(app.description.c_str());
        gtk_label_set_line_wrap(GTK_LABEL(app_desc), TRUE);
        gtk_label_set_max_width_chars(GTK_LABEL(app_desc), 30);
        gtk_widget_set_halign(app_desc, GTK_ALIGN_START);
        gtk_label_set_xalign(GTK_LABEL(app_desc), 0.0);
        gtk_widget_set_opacity(app_desc, 0.7);
        gtk_box_pack_start(GTK_BOX(app_box), app_desc, TRUE, TRUE, 0);
        
        // Bouton de lancement
        GtkWidget *launch_button = gtk_button_new_with_label("Lancer");
        gtk_widget_set_halign(launch_button, GTK_ALIGN_END);
        g_object_set_data_full(G_OBJECT(launch_button), "exec_cmd",
                              g_strdup(app.exec.c_str()), g_free);
        g_signal_connect(launch_button, "clicked", G_CALLBACK(on_app_launch_clicked), this);
        gtk_box_pack_start(GTK_BOX(app_box), launch_button, FALSE, FALSE, 0);
        
        gtk_grid_attach(GTK_GRID(grid), app_frame, col, row, 1, 1);
        
        col++;
        if (col >= 3) {
            col = 0;
            row++;
        }
    }
    
    int page_num = gtk_notebook_append_page(GTK_NOTEBOOK(notebook), scrolled, NULL);
    category_pages[category.name] = scrolled;
}

// Lancer une application
void LCNL::launch_application(const std::string& exec_cmd) {
    std::string command = exec_cmd + " &";
    
    std::cout << "Lancement de : " << exec_cmd << std::endl;
    
    GError *error = NULL;
    if (!g_spawn_command_line_async(exec_cmd.c_str(), &error)) {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(window),
                                                   GTK_DIALOG_MODAL,
                                                   GTK_MESSAGE_ERROR,
                                                   GTK_BUTTONS_OK,
                                                   "Erreur de lancement");
        gtk_message_dialog_format_secondary_text(GTK_MESSAGE_DIALOG(dialog),
                                                 "Impossible de lancer %s:\n%s",
                                                 exec_cmd.c_str(),
                                                 error->message);
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        g_error_free(error);
    }
}

// Filtrer les applications selon la recherche
void LCNL::filter_applications(const std::string& search_text) {
    // TODO: Implémenter le filtrage des applications
    // Pour l'instant, cette fonction est un placeholder
    std::cout << "Recherche : " << search_text << std::endl;
}

// Callbacks
void LCNL::on_category_clicked(GtkWidget *button, gpointer data) {
    LCNL *app = static_cast<LCNL*>(data);
    int category_index = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(button), "category_index"));
    
    gtk_notebook_set_current_page(GTK_NOTEBOOK(app->notebook), category_index);
}

void LCNL::on_app_launch_clicked(GtkWidget *button, gpointer data) {
    LCNL *app = static_cast<LCNL*>(data);
    const char *exec_cmd = static_cast<const char*>(g_object_get_data(G_OBJECT(button), "exec_cmd"));
    
    if (exec_cmd) {
        app->launch_application(exec_cmd);
    }
}

void LCNL::on_search_changed(GtkSearchEntry *entry, gpointer data) {
    LCNL *app = static_cast<LCNL*>(data);
    const char *text = gtk_entry_get_text(GTK_ENTRY(entry));
    
    if (text && strlen(text) > 0) {
        app->filter_applications(text);
    }
}

void LCNL::on_window_destroy(GtkWidget *widget, gpointer data) {
    gtk_main_quit();
}

void LCNL::on_about_clicked(GtkWidget *button, gpointer data) {
    GtkWidget *parent_window = GTK_WIDGET(data);
    
    const gchar *authors[] = {
        "Développé pour l'éducation nationale",
        NULL
    };
    
    gtk_show_about_dialog(GTK_WINDOW(parent_window),
                         "program-name", "LCNL",
                         "title", "À propos de LCNL",
                         "version", "1.0",
                         "comments", "Le Cartable Numérique Linux\nOrganisateur d'applications éducatives",
                         "authors", authors,
                         "logo-icon-name", "applications-education",
                         "website", "https://github.com/LCNL",
                         "website-label", "Site web du projet",
                         NULL);
}

// Lancer l'application
void LCNL::run() {
    gtk_main();
}

// Fonction main
int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);
    
    LCNL app;
    app.run();
    
    return 0;
}
