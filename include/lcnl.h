#ifndef LCNL_H
#define LCNL_H

#include <gtk/gtk.h>
#include <json-glib/json-glib.h>
#include <string>
#include <vector>
#include <map>

// Structure pour une application
struct Application {
    std::string name;
    std::string exec;
    std::string description;
};

// Structure pour une catégorie
struct Category {
    std::string name;
    std::string icon;
    std::vector<Application> apps;
};

// Classe principale de l'application LCNL
class LCNL {
private:
    GtkWidget *window;
    GtkWidget *sidebar;
    GtkWidget *main_view;
    GtkWidget *search_entry;
    GtkWidget *notebook;
    
    std::vector<Category> categories;
    std::map<std::string, GtkWidget*> category_pages;
    
    // Méthodes privées
    void load_applications();
    void create_ui();
    void create_sidebar();
    void create_category_page(const Category& category);
    void launch_application(const std::string& exec_cmd);
    void filter_applications(const std::string& search_text);
    
    // Callbacks statiques
    static void on_category_clicked(GtkWidget *button, gpointer data);
    static void on_app_launch_clicked(GtkWidget *button, gpointer data);
    static void on_search_changed(GtkSearchEntry *entry, gpointer data);
    static void on_window_destroy(GtkWidget *widget, gpointer data);
    static void on_about_clicked(GtkWidget *button, gpointer data);
    
public:
    LCNL();
    ~LCNL();
    
    void run();
};

#endif // LCNL_H
