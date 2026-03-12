#include "text_parser.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>

std::string TextParser::trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, last - first + 1);
}

std::vector<std::string> TextParser::parseWords(const std::string& text) {
    std::vector<std::string> words;
    std::istringstream iss(text);
    std::string word;
    
    while (iss >> word) {
        std::string trimmed = trim(word);
        if (!trimmed.empty()) {
            words.push_back(trimmed);
        }
    }
    
    return words;
}

std::vector<std::string> TextParser::parseWordsFromFile(const std::string& filepath) {
    std::ifstream file(filepath);
    
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + filepath);
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    
    return parseWords(buffer.str());
}
