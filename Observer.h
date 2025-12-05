#ifndef OBSERVER_H
#define OBSERVER_H

#include <string>
#include <memory>
#include <vector>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <ctime>

class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void updateEvent(const std::string& event) = 0;
    virtual void updateKill(const std::string& killerType, 
                           const std::string& killerName,
                           const std::string& victimType,
                           const std::string& victimName,
                           const std::string& message) = 0;
};

class ConsoleObserver : public IObserver {
public:
    void updateEvent(const std::string& event) override;
    void updateKill(const std::string& killerType, 
                   const std::string& killerName,
                   const std::string& victimType,
                   const std::string& victimName,
                   const std::string& message) override;
};

class FileObserver : public IObserver {
private:
    std::ofstream logFile;
    std::string getCurrentTimestamp() const;
    
public:
    FileObserver(const std::string& filename = "battle_log.txt");
    ~FileObserver();
    
    void updateEvent(const std::string& event) override;
    void updateKill(const std::string& killerType, 
                   const std::string& killerName,
                   const std::string& victimType,
                   const std::string& victimName,
                   const std::string& message) override;
};

class Observer {
private:
    static Observer* instance;
    std::vector<std::unique_ptr<IObserver>> observers;
    
    Observer();
    
public:
    Observer(const Observer&) = delete;
    Observer& operator=(const Observer&) = delete;
    
    static Observer& getInstance();
    
    void addObserver(std::unique_ptr<IObserver> observer);
    void removeAllObservers();
    
    void notifyEvent(const std::string& event);
    void notifyKill(const std::string& killerType, 
                   const std::string& killerName,
                   const std::string& victimType,
                   const std::string& victimName,
                   const std::string& message);
    
    size_t getObserverCount() const { return observers.size(); }
};

#endif