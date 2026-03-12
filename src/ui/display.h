#ifndef DISPLAY_H
#define DISPLAY_H

#include <string>
#include <ncurses.h>

class Display {
private:
    int maxX, maxY;
    
public:
    Display();
    ~Display();
    
    void clear();
    void refresh();
    void displayWord(const std::string& word, int totalWords, int currentIndex, float progress, int wpm);
    void displayMenu();
    void displayMessage(const std::string& message, int durationMs = 2000);
    void displayError(const std::string& error);
    
    int getWidth() const { return maxX; }
    int getHeight() const { return maxY; }
    
    int getKey();
    bool hasInput();
};

#endif // DISPLAY_H
