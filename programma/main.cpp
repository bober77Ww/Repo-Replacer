#include "read.h"
#include "replacer.h"
#include <string>
#include <fstream>
#include <map>
#include <stdexcept>
#include <iostream>

int main() {
    
    try {
        std::string text = read_file("examples/rules.txt");
        std::string cmake_text = read_file("examples/CMakeLists.txt"); // хз зач, там будет весь текст из смейк
        std::map<std::string, std::string> rules = parse_rules(text); // здесь словарь ключ - значение
        std::string result = replace_repositories(cmake_text, rules);

        std::ofstream output("examples/result.cmake");
        if (!output) {
            throw std::runtime_error("Не удалось открыть examples/result.cmake для записи");
        }
        output << result;
        output.close();

        if (!output) {
            throw std::runtime_error("Ошибка записи файла");
        }
        
    } catch (const std::runtime_error& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}