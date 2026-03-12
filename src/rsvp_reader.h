#ifndef RSVP_READER_H
#define RSVP_READER_H

#include <vector>
#include <string>
#include <chrono>

class RSVPReader {
private:
    std::vector<std::string> words;
    int wpm;  // Words per minute
    size_t currentIndex;
    bool paused;
    std::chrono::steady_clock::time_point startTime;
    std::chrono::steady_clock::duration pausedTime;

public:
    RSVPReader(int wordsPerMinute = 300);
    
    void loadWords(const std::vector<std::string>& wordList);
    void loadFromFile(const std::string& filepath);
    
    void start();
    void pause();
    void resume();
    void stop();
    void setSpeed(int wordsPerMinute);
    
    const std::string& getCurrentWord() const;
    int getCurrentIndex() const;
    int getTotalWords() const;
    float getProgress() const;
    bool isFinished() const;
    bool isPaused() const;
    int getSpeed() const;
    
    void nextWord();
    void previousWord();
    void reset();
    
    long long getElapsedMilliseconds() const;
    int getExpectedWordIndex() const;
    
private:
};

#endif // RSVP_READER_H
