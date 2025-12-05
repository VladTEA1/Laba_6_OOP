#include "Observer.h"
#include <iostream>
#include <ctime>

void ConsoleObserver::updateEvent(const std::string& event) {
    std::cout << "[BATTLE] " << event << std::endl;
}

void ConsoleObserver::updateKill(const std::string& killerType, 
                                const std::string& killerName,
                                const std::string& victimType,
                                const std::string& victimName,
                                const std::string& message) {
    std::cout << "[KILL] " << message << std::endl;
    std::cout << "   " << killerType << " '" << killerName 
              << "' defeated " << victimType << " '" << victimName << "'" << std::endl;
}

FileObserver::FileObserver(const std::string& filename) {
    logFile.open(filename, std::ios::app);
    if (!logFile.is_open()) {
        throw std::runtime_error("Cannot open log file: " + filename);
    }
}

FileObserver::~FileObserver() {
    if (logFile.is_open()) {
        logFile.close();
    }
}

std::string FileObserver::getCurrentTimestamp() const {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    std::tm tm = *std::localtime(&time);
    
    char buffer[20];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &tm);
    return std::string(buffer);
}

void FileObserver::updateEvent(const std::string& event) {
    if (logFile.is_open()) {
        logFile << "[" << getCurrentTimestamp() << "] [EVENT] " << event << std::endl;
    }
}

void FileObserver::updateKill(const std::string& killerType, 
                             const std::string& killerName,
                             const std::string& victimType,
                             const std::string& victimName,
                             const std::string& message) {
    if (logFile.is_open()) {
        logFile << "[" << getCurrentTimestamp() << "] [KILL] " 
                << killerType << ":" << killerName 
                << " -> " << victimType << ":" << victimName 
                << " | " << message << std::endl;
    }
}

Observer* Observer::instance = nullptr;

Observer::Observer() {
    addObserver(std::make_unique<ConsoleObserver>());
    addObserver(std::make_unique<FileObserver>());
}

Observer& Observer::getInstance() {
    if (!instance) {
        instance = new Observer();
    }
    return *instance;
}

void Observer::addObserver(std::unique_ptr<IObserver> observer) {
    observers.push_back(std::move(observer));
}

void Observer::removeAllObservers() {
    observers.clear();
}

void Observer::notifyEvent(const std::string& event) {
    for (const auto& observer : observers) {
        observer->updateEvent(event);
    }
}

void Observer::notifyKill(const std::string& killerType, 
                         const std::string& killerName,
                         const std::string& victimType,
                         const std::string& victimName,
                         const std::string& message) {
    for (const auto& observer : observers) {
        observer->updateKill(killerType, killerName, victimType, victimName, message);
    }
}