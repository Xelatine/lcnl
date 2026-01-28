#ifndef LCNL_CONFIG_H
#define LCNL_CONFIG_H

#include <json-glib/json-glib.h>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
#include <pwd.h>

class Config {
private:
    std::string config_path;
    JsonNode *config_root;
    
    std::string get_home_dir() {
        const char* home = getenv("HOME");
        if (home) return std::string(home);
        
        struct passwd* pw = getpwuid(getuid());
        if (pw) return std::string(pw->pw_dir);
        
        return "/tmp";
    }
    
    void ensure_config_directory() {
        std::string home = get_home_dir();
        std::string config_dir = home + "/.config/lcnl";
        
        mkdir((home + "/.config").c_str(), 0755);
        mkdir(config_dir.c_str(), 0755);
        
        config_path = config_dir + "/config.json";
    }
    
    void create_default_config() {
        JsonBuilder *builder = json_builder_new();
        
        json_builder_begin_object(builder);
        
        // Apparence
        json_builder_set_member_name(builder, "appearance");
        json_builder_begin_object(builder);
        json_builder_set_member_name(builder, "theme");
        json_builder_add_string_value(builder, "light");
        json_builder_set_member_name(builder, "window_width");
        json_builder_add_int_value(builder, 1200);
        json_builder_set_member_name(builder, "window_height");
        json_builder_add_int_value(builder, 700);
        json_builder_set_member_name(builder, "remember_size");
        json_builder_add_boolean_value(builder, TRUE);
        json_builder_end_object(builder);
        
        // Comportement
        json_builder_set_member_name(builder, "behavior");
        json_builder_begin_object(builder);
        json_builder_set_member_name(builder, "show_notifications");
        json_builder_add_boolean_value(builder, TRUE);
        json_builder_set_member_name(builder, "minimize_on_launch");
        json_builder_add_boolean_value(builder, FALSE);
        json_builder_set_member_name(builder, "remember_last_category");
        json_builder_add_boolean_value(builder, TRUE);
        json_builder_set_member_name(builder, "last_category");
        json_builder_add_string_value(builder, "");
        json_builder_end_object(builder);
        
        // Favoris
        json_builder_set_member_name(builder, "favorites");
        json_builder_begin_array(builder);
        json_builder_end_array(builder);
        
        // Historique
        json_builder_set_member_name(builder, "recent_apps");
        json_builder_begin_array(builder);
        json_builder_end_array(builder);
        
        // Logs
        json_builder_set_member_name(builder, "logging");
        json_builder_begin_object(builder);
        json_builder_set_member_name(builder, "level");
        json_builder_add_string_value(builder, "INFO");
        json_builder_set_member_name(builder, "console_output");
        json_builder_add_boolean_value(builder, TRUE);
        json_builder_end_object(builder);
        
        json_builder_end_object(builder);
        
        config_root = json_builder_get_root(builder);
        g_object_unref(builder);
        
        save();
    }
    
public:
    Config() : config_root(nullptr) {
        ensure_config_directory();
        load();
    }
    
    ~Config() {
        if (config_root) {
            json_node_free(config_root);
        }
    }
    
    bool load() {
        GError *error = NULL;
        JsonParser *parser = json_parser_new();
        
        if (!json_parser_load_from_file(parser, config_path.c_str(), &error)) {
            if (error) {
                g_clear_error(&error);
            }
            g_object_unref(parser);
            
            // Créer une configuration par défaut
            create_default_config();
            return false;
        }
        
        config_root = json_node_copy(json_parser_get_root(parser));
        g_object_unref(parser);
        
        return true;
    }
    
    bool save() {
        if (!config_root) return false;
        
        JsonGenerator *generator = json_generator_new();
        json_generator_set_root(generator, config_root);
        json_generator_set_pretty(generator, TRUE);
        
        GError *error = NULL;
        gboolean result = json_generator_to_file(generator, config_path.c_str(), &error);
        
        if (error) {
            g_clear_error(&error);
            g_object_unref(generator);
            return false;
        }
        
        g_object_unref(generator);
        return result;
    }
    
    // Getters
    std::string get_string(const char* path, const char* default_value = "") {
        if (!config_root) return default_value;
        
        JsonObject *obj = json_node_get_object(config_root);
        gchar **parts = g_strsplit(path, ".", -1);
        
        for (int i = 0; parts[i] != NULL && parts[i+1] != NULL; i++) {
            if (!json_object_has_member(obj, parts[i])) {
                g_strfreev(parts);
                return default_value;
            }
            obj = json_object_get_object_member(obj, parts[i]);
        }
        
        int last = 0;
        while (parts[last+1] != NULL) last++;
        
        if (!json_object_has_member(obj, parts[last])) {
            g_strfreev(parts);
            return default_value;
        }
        
        const char* result = json_object_get_string_member(obj, parts[last]);
        g_strfreev(parts);
        
        return result ? std::string(result) : default_value;
    }
    
    int get_int(const char* path, int default_value = 0) {
        if (!config_root) return default_value;
        
        JsonObject *obj = json_node_get_object(config_root);
        gchar **parts = g_strsplit(path, ".", -1);
        
        for (int i = 0; parts[i] != NULL && parts[i+1] != NULL; i++) {
            if (!json_object_has_member(obj, parts[i])) {
                g_strfreev(parts);
                return default_value;
            }
            obj = json_object_get_object_member(obj, parts[i]);
        }
        
        int last = 0;
        while (parts[last+1] != NULL) last++;
        
        if (!json_object_has_member(obj, parts[last])) {
            g_strfreev(parts);
            return default_value;
        }
        
        int result = json_object_get_int_member(obj, parts[last]);
        g_strfreev(parts);
        
        return result;
    }
    
    bool get_bool(const char* path, bool default_value = false) {
        if (!config_root) return default_value;
        
        JsonObject *obj = json_node_get_object(config_root);
        gchar **parts = g_strsplit(path, ".", -1);
        
        for (int i = 0; parts[i] != NULL && parts[i+1] != NULL; i++) {
            if (!json_object_has_member(obj, parts[i])) {
                g_strfreev(parts);
                return default_value;
            }
            obj = json_object_get_object_member(obj, parts[i]);
        }
        
        int last = 0;
        while (parts[last+1] != NULL) last++;
        
        if (!json_object_has_member(obj, parts[last])) {
            g_strfreev(parts);
            return default_value;
        }
        
        bool result = json_object_get_boolean_member(obj, parts[last]);
        g_strfreev(parts);
        
        return result;
    }
    
    std::string get_config_path() const {
        return config_path;
    }
};

#endif // LCNL_CONFIG_H
