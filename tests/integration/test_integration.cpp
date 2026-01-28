#include <gtest/gtest.h>
#include <gtk/gtk.h>
#include <cstdlib>

// Test d'intégration : vérifier que GTK peut être initialisé
TEST(IntegrationTest, GTKInitialization) {
    int argc = 0;
    char **argv = NULL;
    
    ASSERT_TRUE(gtk_init_check(&argc, &argv));
}

// Test : création d'une fenêtre
TEST(IntegrationTest, WindowCreation) {
    int argc = 0;
    char **argv = NULL;
    gtk_init(&argc, &argv);
    
    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    ASSERT_NE(window, nullptr);
    
    gtk_window_set_title(GTK_WINDOW(window), "Test Window");
    gtk_window_set_default_size(GTK_WINDOW(window), 800, 600);
    
    // Vérifier les propriétés
    const gchar *title = gtk_window_get_title(GTK_WINDOW(window));
    ASSERT_STREQ(title, "Test Window");
    
    int width, height;
    gtk_window_get_default_size(GTK_WINDOW(window), &width, &height);
    ASSERT_EQ(width, 800);
    ASSERT_EQ(height, 600);
    
    gtk_widget_destroy(window);
}

// Test : recherche d'application
TEST(IntegrationTest, SearchFunctionality) {
    std::string search_term = "calc";
    std::vector<std::string> apps = {
        "Calculator",
        "LibreOffice Calc",
        "GeoGebra",
        "Text Editor"
    };
    
    std::vector<std::string> filtered;
    for (const auto& app : apps) {
        std::string app_lower = app;
        std::transform(app_lower.begin(), app_lower.end(), app_lower.begin(), ::tolower);
        
        if (app_lower.find(search_term) != std::string::npos) {
            filtered.push_back(app);
        }
    }
    
    ASSERT_EQ(filtered.size(), 2);
    ASSERT_EQ(filtered[0], "Calculator");
    ASSERT_EQ(filtered[1], "LibreOffice Calc");
}

// Test : lancement d'application (vérification de commande)
TEST(IntegrationTest, ApplicationLaunch) {
    // Tester avec une commande qui devrait toujours exister
    int result = system("which ls > /dev/null 2>&1");
    ASSERT_EQ(result, 0); // ls devrait exister
    
    // Tester avec une commande qui n'existe pas
    result = system("which nonexistent_command_xyz > /dev/null 2>&1");
    ASSERT_NE(result, 0); // ne devrait pas exister
}

// Test : vérification des dépendances système
TEST(IntegrationTest, SystemDependencies) {
    // Vérifier GTK3
    ASSERT_EQ(system("pkg-config --exists gtk+-3.0"), 0);
    
    // Vérifier json-glib
    ASSERT_EQ(system("pkg-config --exists json-glib-1.0"), 0);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
