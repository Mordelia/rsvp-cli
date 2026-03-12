#include "rsvp_reader.h"
#include "text_parser.h"
#include <stdexcept>

RSVPReader::RSVPReader(int wordsPerMinute)
    : wpm(wordsPerMinute), currentIndex(0), paused(false), pausedTime(0) {
    if (wpm < 1) {
        throw std::invalid_argument("WPM must be at least 1");
    }
}

void RSVPReader::loadWords(const std::vector<std::string>& wordList) {
    words = wordList;
    reset();
}

void RSVPReader::loadFromFile(const std::string& filepath) {
    words = TextParser::parseWordsFromFile(filepath);
    reset();
}

void RSVPReader::start() {
    paused = false;
    startTime = std::chrono::steady_clock::now();
}

void RSVPReader::pause() {
    if (!paused) {
        pausedTime = std::chrono::steady_clock::now() - startTime;
        paused = true;
    }
}

void RSVPReader::resume() {
    if (paused) {
        startTime = std::chrono::steady_clock::now() - pausedTime;
        paused = false;
    }
}

void RSVPReader::stop() {
    paused = true;
    reset();
}

void RSVPReader::setSpeed(int wordsPerMinute) {
    if (wordsPerMinute < 1) {
        throw std::invalid_argument("WPM must be at least 1");
    }
    
    // Adjust startTime to maintain current word position when changing speed
    if (!paused) {
        // Calculate how much time should have elapsed to reach currentIndex at new speed
        long long newElapsedMs = (currentIndex * 60000LL) / wordsPerMinute;
        auto newElapsed = std::chrono::milliseconds(newElapsedMs);
        startTime = std::chrono::steady_clock::now() - newElapsed;
    } else {
        // If paused, update pausedTime to maintain position
        long long newElapsedMs = (currentIndex * 60000LL) / wordsPerMinute;
        pausedTime = std::chrono::milliseconds(newElapsedMs);
    }
    
    wpm = wordsPerMinute;
}

const std::string& RSVPReader::getCurrentWord() const {
    if (words.empty()) {
        static std::string empty = "";
        return empty;
    }
    if (currentIndex >= words.size()) {
        return words.back();
    }
    return words[currentIndex];
}

int RSVPReader::getCurrentIndex() const {
    return currentIndex;
}

int RSVPReader::getTotalWords() const {
    return words.size();
}

float RSVPReader::getProgress() const {
    if (words.empty()) return 0.0f;
    return (float)currentIndex / words.size() * 100.0f;
}

bool RSVPReader::isFinished() const {
    return currentIndex >= words.size();
}

bool RSVPReader::isPaused() const {
    return paused;
}

int RSVPReader::getSpeed() const {
    return wpm;
}

void RSVPReader::nextWord() {
    if (currentIndex < words.size()) {
        currentIndex++;
    }
}

void RSVPReader::previousWord() {
    if (currentIndex > 0) {
        currentIndex--;
    }
}

void RSVPReader::reset() {
    currentIndex = 0;
    paused = false;
    pausedTime = std::chrono::steady_clock::duration(0);
}

long long RSVPReader::getElapsedMilliseconds() const {
    if (paused) {
        return std::chrono::duration_cast<std::chrono::milliseconds>(pausedTime).count();
    }
    auto elapsed = std::chrono::steady_clock::now() - startTime;
    return std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count();
}

int RSVPReader::getExpectedWordIndex() const {
    if (paused) return currentIndex;
    
    long long elapsedMs = getElapsedMilliseconds();
    // 60000 ms = 1 minute
    int expectedIndex = (elapsedMs * wpm) / 60000;
    
    if (expectedIndex >= (int)words.size()) {
        return words.size();
    }
    return expectedIndex;
}
