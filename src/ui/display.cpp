#include "display.h"
#include <cstring>
#include <thread>
#include <chrono>
#include <locale>
#include <climits>
#include <wchar.h>

Display::Display() {
    // Set UTF-8 locale for proper character encoding
    setlocale(LC_ALL, "");
    
    initscr();
    cbreak();
    noecho();
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
    
    getmaxyx(stdscr, maxY, maxX);
    
    // Initialize colors if available
    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_WHITE, COLOR_BLACK);
        init_pair(2, COLOR_YELLOW, COLOR_BLACK);
        init_pair(3, COLOR_RED, COLOR_BLACK);
    }
}

Display::~Display() {
    endwin();
}

void Display::clear() {
    ::clear();
}

void Display::refresh() {
    ::refresh();
}

int Display::getKey() {
    return getch();
}

bool Display::hasInput() {
    int ch = getch();
    if (ch != ERR) {
        ungetch(ch);
        return true;
    }
    return false;
}

void Display::displayWord(const std::string& word, int totalWords, int currentIndex, float progress, int wpm) {
    clear();

    std::mbstate_t state = std::mbstate_t();
    const char* str = word.c_str();
    size_t len = std::mbsrtowcs(nullptr, &str, 0, &state);

    int wordY = maxY / 2 - 3;
    int totalWidth = 0;
    int wordX = 0;
    std::string separator;

    if (len == (size_t)-1) {
        // Conversion error, fallback to simple display
        int wordLen = word.length();
        totalWidth = wordLen + 4;
        wordX = (maxX - totalWidth) / 2;
        separator = std::string(totalWidth, ' ');

        attron(A_BOLD | COLOR_PAIR(2));
        mvaddstr(wordY, wordX, separator.c_str());
        mvaddstr(wordY, wordX, "  ");
        addstr(word.c_str());
        addstr("  ");
        attroff(A_BOLD | COLOR_PAIR(2));
    } else {
        // Convert to wide string
        wchar_t* wstr = new wchar_t[len + 1];
        str = word.c_str();
        state = std::mbstate_t();
        std::mbsrtowcs(wstr, &str, len + 1, &state);

        int wordWidth = wcswidth(wstr, len);
        totalWidth = wordWidth + 4;
        wordX = (maxX - totalWidth) / 2;
        int anchorPos = len / 2;

        separator = std::string(totalWidth, ' ');

        // Top separator
        attron(COLOR_PAIR(2));
        mvprintw(wordY - 1, wordX, "%s", separator.c_str());
        attroff(COLOR_PAIR(2));

        // Display word with anchor letter in red
        move(wordY, wordX);
        addstr("  ");

        for (int i = 0; i < len; i++) {
            char mbChar[MB_LEN_MAX + 1];
            state = std::mbstate_t();
            size_t mbLen = std::wcrtomb(mbChar, wstr[i], &state);
            if (mbLen != (size_t)-1) {
                mbChar[mbLen] = '\0';
                if (i == anchorPos) {
                    attron(A_BOLD | COLOR_PAIR(3));
                    addstr(mbChar);
                    attroff(A_BOLD | COLOR_PAIR(3));
                } else {
                    attron(A_BOLD | COLOR_PAIR(2));
                    addstr(mbChar);
                    attroff(A_BOLD | COLOR_PAIR(2));
                }
            }
        }
        addstr("  ");
        delete[] wstr;
    }

    // Bottom separator
    attron(COLOR_PAIR(2));
    mvprintw(wordY + 1, wordX, "%s", separator.c_str());
    attroff(COLOR_PAIR(2));

    // Display progress
    int barY = wordY + 3;
    int barWidth = 42;
    int filledWidth = (progress / 100.0f) * (barWidth - 2); // -2 for the brackets
    int barX = (maxX - barWidth) / 2;
    
    move(barY, barX);
    addch('[');
    for (int i = 0; i < barWidth - 2; i++) {
        if (i < filledWidth) {
            attron(COLOR_PAIR(2));
            addch('=');
            attroff(COLOR_PAIR(2));
        } else {
            addch('-');
        }
    }
    addch(']');


    // Display statistics
    int statY = wordY + 5;
    mvprintw(statY, (maxX - 40) / 2, "Word: %d/%d | Progress: %.1f%% | Speed: %d WPM",
             currentIndex + 1, totalWords, progress, wpm);

    // Display controls
    int ctrlY = maxY - 2;
    mvprintw(ctrlY, 2, "SPACE: Pause/Resume | LEFT/RIGHT: Navigate | +/-: Speed | Q: Quit");

    refresh();
}

void Display::displayMenu() {
    clear();
    
    int menuY = maxY / 2 - 5;
    int menuX = (maxX - 40) / 2;
    
    mvprintw(menuY, menuX + 5, "=== RSVP Reader ===");
    mvprintw(menuY + 2, menuX, "1. Load File");
    mvprintw(menuY + 3, menuX, "2. Paste Text");
    mvprintw(menuY + 4, menuX, "3. Exit");
    
    refresh();
}

void Display::displayMessage(const std::string& message, int durationMs) {
    int msgY = maxY / 2;
    int msgX = (maxX - message.length()) / 2;
    
    attron(COLOR_PAIR(2));
    mvaddstr(msgY, msgX, message.c_str());
    attroff(COLOR_PAIR(2));
    
    refresh();
    std::this_thread::sleep_for(std::chrono::milliseconds(durationMs));
}

void Display::displayError(const std::string& error) {
    int msgY = maxY - 3;
    int msgX = (maxX - error.length()) / 2;
    
    attron(COLOR_PAIR(3));
    mvaddstr(msgY, msgX, error.c_str());
    attroff(COLOR_PAIR(3));
    
    refresh();
}
