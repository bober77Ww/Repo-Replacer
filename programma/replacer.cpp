#include "replacer.h"
#include <stdexcept>
#include <string>
#include <map>


std::string replace_repositories(const std::string& cmake_text, const std::map<std::string, std::string>& rules) {
    std::string result = cmake_text;
    std::size_t index = 0;

    while(true) {
        std::size_t block_start = result.find("FetchContent_Declare", index);
        if (block_start == std::string::npos) {
            break;
        }
        std::size_t open_paren = result.find('(', block_start);
        if (open_paren == std::string::npos) {
            throw std::runtime_error("Не найдена открывающая скобка FetchContent_Declare");
        }
        std::size_t close_paren = result.find(')', open_paren);
        if (close_paren == std::string::npos) {
            throw std::runtime_error("Не найдена закрывающая скобка FetchContent_Declare");
        }
        std::size_t repo_index = result.find("GIT_REPOSITORY", open_paren);

        if (repo_index < close_paren) { // при npos тоже не войдет в условие
            std::size_t url_start = repo_index + 14;

            while (url_start < close_paren && (result[url_start] == ' ' || result[url_start] == '\t' || result[url_start] == '\r' || result[url_start] == '\n')) {
                ++url_start;
            }
            if (url_start == close_paren) {
                throw std::runtime_error("После GIT_REPOSITORY отсутствует ссылка");
            }

            std::size_t url_end = url_start;
            if (url_start < close_paren && result[url_start] == '"') {
                ++url_start;
                url_end = result.find('"', url_start);

                if (url_end == std::string::npos || url_end > close_paren) {
                    throw std::runtime_error("Не найдена закрывающая кавычка у ссылки");
                }
            } else {
                while (url_end < close_paren && result[url_end] != ' ' && result[url_end] != '\t' && result[url_end] != '\r' && result[url_end] != '\n') { // здесь url_strart и url_end указывают на h(https)
                    ++url_end;
                }
            }
            
            std::string old_url(result, url_start, url_end - url_start); // собрали старую ссылку
            
            if (old_url.empty()) {
                throw std::runtime_error("После GIT_REPOSITORY указана пустая ссылка");
            }
            
            auto rule = rules.find(old_url);
            if (rule == rules.end()) {
                throw std::runtime_error("Не найдена замена для ссылки: " + old_url);
            }
            std::string new_url = rule->second; // обратились по значению 2 к новой ссылке 
            result.replace(url_start, url_end - url_start, new_url); // в самом cmake_text заменяем ссылку, колво старых символов->колво новых
            close_paren = close_paren - old_url.size() + new_url.size();
        }

        index = close_paren + 1;
    }
    
    return result;
}