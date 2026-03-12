#include "rsvp_reader.h"
#include "text_parser.h"
#include "ui/display.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <fstream>

int main(int argc, char* argv[]) {
    try {
        Display display;
        RSVPReader reader(70);  // 70 WPM by default
        
        std::string filepath;
        
        // Get file path from command line or prompt user
        if (argc > 1) {
            filepath = argv[1];
        } else {
            // Simple TUI to get file path
            display.clear();
            mvprintw(display.getHeight() / 2, 2, "Enter file path: ");
            display.refresh();
            
            char buffer[256];
            echo();
            getnstr(buffer, sizeof(buffer) - 1);
            noecho();
            
            filepath = buffer;
        }
        
        // Load words from file
        try {
            reader.loadFromFile(filepath);
        } catch (const std::exception& e) {
            display.displayError(std::string("Error loading file: ") + e.what());
            std::this_thread::sleep_for(std::chrono::seconds(3));
            return 1;
        }
        
        if (reader.getTotalWords() == 0) {
            display.displayError("File is empty!");
            std::this_thread::sleep_for(std::chrono::seconds(3));
            return 1;
        }
        
        // Start reading
        reader.start();
        bool running = true;
        
        while (running && !reader.isFinished()) {
            // Update current word based on elapsed time
            int expectedIndex = reader.getExpectedWordIndex();
            
            // Update the reader's current index to match expected index based on elapsed time
            while (reader.getCurrentIndex() < expectedIndex && !reader.isFinished()) {
                reader.nextWord();
            }
            
            // Manually update display
            display.displayWord(
                reader.getCurrentWord(),
                reader.getTotalWords(),
                expectedIndex,
                reader.getProgress(),
                reader.getSpeed()
            );
            
            // Check for user input
            int ch = display.getKey();
            switch (ch) {
                case ' ':  // Space - pause/resume
                    if (reader.isPaused()) {
                        reader.resume();
                    } else {
                        reader.pause();
                    }
                    break;
                case 'q':
                case 'Q':
                    running = false;
                    break;
                case '+':
                case '=':
                    reader.setSpeed(reader.getSpeed() + 10);
                    break;
                case '-':
                    if (reader.getSpeed() > 10) {
                        reader.setSpeed(reader.getSpeed() - 10);
                    }
                    break;
                case KEY_LEFT:
                    reader.previousWord();
                    break;
                case KEY_RIGHT:
                    reader.nextWord();
                    break;
            }
            
            // Small delay to prevent busy waiting
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        
        display.displayMessage("End of document - Press any key to exit", 3000);
        display.getKey();
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
