#ifndef TEXT_PARSER_H
#define TEXT_PARSER_H

#include <vector>
#include <string>

class TextParser {
public:
    static std::vector<std::string> parseWordsFromFile(const std::string& filepath);
    static std::vector<std::string> parseWords(const std::string& text);
    
private:
    static std::string trim(const std::string& str);
};

#endif // TEXT_PARSER_H
