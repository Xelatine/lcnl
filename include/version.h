#ifndef VERSION_H
#define VERSION_H

#define LCNL_VERSION_MAJOR 1
#define LCNL_VERSION_MINOR 1
#define LCNL_VERSION_PATCH 0
#define LCNL_VERSION_STRING "1.1.0"
#define LCNL_VERSION_NAME "Educational Revolution"

// Date de compilation
#define LCNL_BUILD_DATE __DATE__
#define LCNL_BUILD_TIME __TIME__

// Informations du projet
#define LCNL_PROJECT_NAME "LCNL - Le Cartable Numérique Linux"
#define LCNL_AUTHOR "Éducation Nationale"
#define LCNL_LICENSE "GPL-3.0"
#define LCNL_WEBSITE "https://github.com/education/lcnl"

// Version complète formatée
inline const char* get_version_string() {
    static char version[128];
    snprintf(version, sizeof(version), "%s v%s (%s)", 
             LCNL_PROJECT_NAME, LCNL_VERSION_STRING, LCNL_VERSION_NAME);
    return version;
}

#endif // VERSION_H
