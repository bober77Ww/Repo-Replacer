#include "read.h"
#include <fstream>
#include <stdexcept>


std::string read_file(const std::string& path){
    std::ifstream input = std::ifstream(path);

    if (!input.is_open()) {
        throw std::runtime_error("He удалось открыть файл " + path);
    }

    std::string text = "";
    char ch;

    while (input.get(ch)) {
        text += ch;
    }
    if (input.bad()) {
        throw std::runtime_error("He удалось открыть файл " + path);
    }
    return text; 
}


std::map<std::string, std::string> parse_rules(const std::string& text) {
    std::map<std::string, std::string> rules;
    std::string old_url;
    std::string new_url;
    bool reading_new_url = false;

    for (std::size_t i = 0; i < text.size(); i++) {
        char ch = text[i];
        if (ch == '\n') {
            if (!old_url.empty() && !new_url.empty()) {
                rules[old_url] = new_url;
            } else if (!old_url.empty() && new_url.empty()) {
                throw std::runtime_error("He указана новая ссылка для " + old_url);
            }
            old_url.clear();
            new_url.clear();
            reading_new_url = false;
        
        } else if (ch == ' ') {
            reading_new_url = true;

        } else if (reading_new_url) {
            new_url += ch;

        } else {
            old_url += ch;
        }
    }

    if (!old_url.empty() && !new_url.empty()) {
        rules[old_url] = new_url;
    } else if (!old_url.empty() && new_url.empty()) {
        throw std::runtime_error("He указана новая ссылка для " + old_url);
    }
    return rules;
}