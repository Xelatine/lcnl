#include <gtest/gtest.h>
#include "../../include/config.h"
#include <fstream>
#include <cstdlib>

class ConfigTest : public ::testing::Test {
protected:
    std::string test_config_path;
    
    void SetUp() override {
        // Créer un répertoire temporaire pour les tests
        test_config_path = "/tmp/lcnl_test_config";
        setenv("HOME", "/tmp", 1);
    }
    
    void TearDown() override {
        // Nettoyer les fichiers de test
        system(("rm -rf " + test_config_path).c_str());
    }
};

TEST_F(ConfigTest, LoadDefaultConfig) {
    Config config;
    
    // Vérifier que la configuration par défaut est chargée
    EXPECT_EQ(config.get_theme(), "light");
    EXPECT_EQ(config.get_window_width(), 1200);
    EXPECT_EQ(config.get_window_height(), 700);
    EXPECT_TRUE(config.get_show_descriptions());
}

TEST_F(ConfigTest, SaveAndLoadConfig) {
    Config config;
    
    // Modifier des valeurs
    config.set_theme("dark");
    config.set_window_width(1400);
    config.set_window_height(900);
    config.set_show_descriptions(false);
    
    // Sauvegarder
    EXPECT_TRUE(config.save());
    
    // Créer une nouvelle instance et charger
    Config config2;
    
    // Vérifier que les valeurs sont correctes
    EXPECT_EQ(config2.get_theme(), "dark");
    EXPECT_EQ(config2.get_window_width(), 1400);
    EXPECT_EQ(config2.get_window_height(), 900);
    EXPECT_FALSE(config2.get_show_descriptions());
}

TEST_F(ConfigTest, GetFavorites) {
    Config config;
    
    // Ajouter des favoris
    config.add_favorite("gimp");
    config.add_favorite("geogebra");
    config.add_favorite("libreoffice");
    
    auto favorites = config.get_favorites();
    EXPECT_EQ(favorites.size(), 3);
    EXPECT_TRUE(config.is_favorite("gimp"));
    EXPECT_FALSE(config.is_favorite("blender"));
}

TEST_F(ConfigTest, RemoveFavorite) {
    Config config;
    
    config.add_favorite("gimp");
    config.add_favorite("geogebra");
    
    EXPECT_TRUE(config.is_favorite("gimp"));
    
    config.remove_favorite("gimp");
    
    EXPECT_FALSE(config.is_favorite("gimp"));
    EXPECT_TRUE(config.is_favorite("geogebra"));
}

TEST_F(ConfigTest, GetRecentApps) {
    Config config;
    
    // Ajouter des applications récentes
    config.add_recent_app("gimp");
    config.add_recent_app("geogebra");
    config.add_recent_app("libreoffice");
    
    auto recent = config.get_recent_apps(2);
    EXPECT_EQ(recent.size(), 2);
    EXPECT_EQ(recent[0], "libreoffice");
    EXPECT_EQ(recent[1], "geogebra");
}

TEST_F(ConfigTest, InvalidTheme) {
    Config config;
    
    // Essayer de définir un thème invalide
    config.set_theme("invalid_theme");
    
    // Devrait revenir au thème par défaut
    EXPECT_EQ(config.get_theme(), "light");
}

TEST_F(ConfigTest, WindowSizeBounds) {
    Config config;
    
    // Tester les limites min/max
    config.set_window_width(100);  // Trop petit
    EXPECT_GE(config.get_window_width(), 800);
    
    config.set_window_width(10000);  // Trop grand
    EXPECT_LE(config.get_window_width(), 4096);
    
    config.set_window_height(50);  // Trop petit
    EXPECT_GE(config.get_window_height(), 600);
}

// Test de performance
TEST_F(ConfigTest, PerformanceSaveLoad) {
    Config config;
    
    // Ajouter beaucoup de favoris
    for (int i = 0; i < 100; i++) {
        config.add_favorite("app_" + std::to_string(i));
    }
    
    // Mesurer le temps de sauvegarde
    auto start = std::chrono::high_resolution_clock::now();
    config.save();
    auto end = std::chrono::high_resolution_clock::now();
    
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    
    // La sauvegarde doit prendre moins de 100ms
    EXPECT_LT(duration.count(), 100);
}
