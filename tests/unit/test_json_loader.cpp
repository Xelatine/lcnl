#include <gtest/gtest.h>
#include <json-glib/json-glib.h>
#include <fstream>
#include <string>

// Test de chargement du fichier JSON
TEST(ApplicationLoaderTest, LoadValidJSON) {
    // Créer un fichier JSON de test
    const char* test_json = R"({
        "categories": [
            {
                "name": "Test Category",
                "icon": "test-icon",
                "apps": [
                    {
                        "name": "Test App",
                        "exec": "test-command",
                        "description": "Test description"
                    }
                ]
            }
        ]
    })";
    
    // Écrire le JSON dans un fichier temporaire
    std::ofstream out("/tmp/test_applications.json");
    out << test_json;
    out.close();
    
    // Charger avec json-glib
    GError *error = NULL;
    JsonParser *parser = json_parser_new();
    
    ASSERT_TRUE(json_parser_load_from_file(parser, "/tmp/test_applications.json", &error));
    ASSERT_EQ(error, nullptr);
    
    JsonNode *root = json_parser_get_root(parser);
    ASSERT_NE(root, nullptr);
    
    JsonObject *root_obj = json_node_get_object(root);
    ASSERT_TRUE(json_object_has_member(root_obj, "categories"));
    
    JsonArray *categories = json_object_get_array_member(root_obj, "categories");
    ASSERT_EQ(json_array_get_length(categories), 1);
    
    JsonObject *category = json_array_get_object_element(categories, 0);
    ASSERT_STREQ(json_object_get_string_member(category, "name"), "Test Category");
    
    g_object_unref(parser);
}

// Test avec JSON invalide
TEST(ApplicationLoaderTest, LoadInvalidJSON) {
    const char* invalid_json = "{ invalid json }";
    
    std::ofstream out("/tmp/invalid_test.json");
    out << invalid_json;
    out.close();
    
    GError *error = NULL;
    JsonParser *parser = json_parser_new();
    
    ASSERT_FALSE(json_parser_load_from_file(parser, "/tmp/invalid_test.json", &error));
    ASSERT_NE(error, nullptr);
    
    g_clear_error(&error);
    g_object_unref(parser);
}

// Test avec fichier manquant
TEST(ApplicationLoaderTest, LoadMissingFile) {
    GError *error = NULL;
    JsonParser *parser = json_parser_new();
    
    ASSERT_FALSE(json_parser_load_from_file(parser, "/tmp/nonexistent.json", &error));
    ASSERT_NE(error, nullptr);
    
    g_clear_error(&error);
    g_object_unref(parser);
}

// Test de structure JSON complète
TEST(ApplicationLoaderTest, CompleteJSONStructure) {
    const char* complete_json = R"({
        "categories": [
            {
                "name": "Math",
                "icon": "applications-science",
                "apps": [
                    {
                        "name": "Calculator",
                        "exec": "gnome-calculator",
                        "description": "Simple calculator"
                    },
                    {
                        "name": "GeoGebra",
                        "exec": "geogebra",
                        "description": "Dynamic geometry"
                    }
                ]
            },
            {
                "name": "Office",
                "icon": "applications-office",
                "apps": [
                    {
                        "name": "LibreOffice",
                        "exec": "libreoffice",
                        "description": "Office suite"
                    }
                ]
            }
        ]
    })";
    
    std::ofstream out("/tmp/complete_test.json");
    out << complete_json;
    out.close();
    
    GError *error = NULL;
    JsonParser *parser = json_parser_new();
    
    ASSERT_TRUE(json_parser_load_from_file(parser, "/tmp/complete_test.json", &error));
    
    JsonNode *root = json_parser_get_root(parser);
    JsonObject *root_obj = json_node_get_object(root);
    JsonArray *categories = json_object_get_array_member(root_obj, "categories");
    
    // Vérifier le nombre de catégories
    ASSERT_EQ(json_array_get_length(categories), 2);
    
    // Vérifier la première catégorie
    JsonObject *cat1 = json_array_get_object_element(categories, 0);
    ASSERT_STREQ(json_object_get_string_member(cat1, "name"), "Math");
    
    JsonArray *apps1 = json_object_get_array_member(cat1, "apps");
    ASSERT_EQ(json_array_get_length(apps1), 2);
    
    // Vérifier la deuxième catégorie
    JsonObject *cat2 = json_array_get_object_element(categories, 1);
    ASSERT_STREQ(json_object_get_string_member(cat2, "name"), "Office");
    
    JsonArray *apps2 = json_object_get_array_member(cat2, "apps");
    ASSERT_EQ(json_array_get_length(apps2), 1);
    
    g_object_unref(parser);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
