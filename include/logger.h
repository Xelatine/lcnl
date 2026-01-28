#ifndef LCNL_LOGGER_H
#define LCNL_LOGGER_H

#include <string>
#include <fstream>
#include <iostream>
#include <ctime>
#include <sstream>
#include <sys/stat.h>
#include <unistd.h>
#include <pwd.h>

enum class LogLevel {
    DEBUG,
    INFO,
    WARNING,
    ERROR,
    CRITICAL
};

class Logger {
private:
    std::ofstream log_file;
    LogLevel current_level;
    bool console_output;
    std::string log_path;
    
    std::string get_timestamp() {
        time_t now = time(0);
        char buf[80];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
        return std::string(buf);
    }
    
    std::string level_to_string(LogLevel level) {
        switch(level) {
            case LogLevel::DEBUG:    return "DEBUG";
            case LogLevel::INFO:     return "INFO";
            case LogLevel::WARNING:  return "WARNING";
            case LogLevel::ERROR:    return "ERROR";
            case LogLevel::CRITICAL: return "CRITICAL";
            default:                 return "UNKNOWN";
        }
    }
    
    std::string get_home_dir() {
        const char* home = getenv("HOME");
        if (home) return std::string(home);
        
        struct passwd* pw = getpwuid(getuid());
        if (pw) return std::string(pw->pw_dir);
        
        return "/tmp";
    }
    
    void ensure_log_directory() {
        std::string home = get_home_dir();
        std::string log_dir = home + "/.local/share/lcnl";
        
        // Créer le dossier si nécessaire
        mkdir((home + "/.local").c_str(), 0755);
        mkdir((home + "/.local/share").c_str(), 0755);
        mkdir(log_dir.c_str(), 0755);
        
        log_path = log_dir + "/lcnl.log";
    }
    
public:
    Logger(LogLevel level = LogLevel::INFO, bool console = true) 
        : current_level(level), console_output(console) {
        ensure_log_directory();
        log_file.open(log_path, std::ios::app);
        
        if (log_file.is_open()) {
            log(LogLevel::INFO, "=== LCNL started ===");
        }
    }
    
    ~Logger() {
        if (log_file.is_open()) {
            log(LogLevel::INFO, "=== LCNL stopped ===");
            log_file.close();
        }
    }
    
    void log(LogLevel level, const std::string& message) {
        if (level < current_level) return;
        
        std::stringstream ss;
        ss << "[" << get_timestamp() << "] "
           << "[" << level_to_string(level) << "] "
           << message;
        
        std::string log_line = ss.str();
        
        // Écrire dans le fichier
        if (log_file.is_open()) {
            log_file << log_line << std::endl;
            log_file.flush();
        }
        
        // Écrire dans la console
        if (console_output) {
            if (level >= LogLevel::ERROR) {
                std::cerr << log_line << std::endl;
            } else {
                std::cout << log_line << std::endl;
            }
        }
    }
    
    void debug(const std::string& message) {
        log(LogLevel::DEBUG, message);
    }
    
    void info(const std::string& message) {
        log(LogLevel::INFO, message);
    }
    
    void warning(const std::string& message) {
        log(LogLevel::WARNING, message);
    }
    
    void error(const std::string& message) {
        log(LogLevel::ERROR, message);
    }
    
    void critical(const std::string& message) {
        log(LogLevel::CRITICAL, message);
    }
    
    void set_level(LogLevel level) {
        current_level = level;
    }
    
    void set_console_output(bool enabled) {
        console_output = enabled;
    }
    
    std::string get_log_path() const {
        return log_path;
    }
};

#endif // LCNL_LOGGER_H
