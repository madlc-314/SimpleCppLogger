#pragma once

#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <sstream>
#include "type.h"

typedef enum {
    DEBUG,
    INFO,
    WARNING,
    ERROR,
    CRITICAL
} LogLevel;

typedef struct {
    double timestamp_num;
    std::string timestamp_str;
    LogLevel level;
    std::string message;
    bool isTimestampNum;
} LogEntry;

typedef union {
    double timestamp_num;
    std::string timestamp_str;
} Timestamp;

// find entries with timestamp, level, or message
// For example:
// Logger.find(find::timestamp | find::level , FindArgs{.timestamp = 123.456, .level = LogLevel::INFO});
namespace find
{
    constexpr int timestamp = 1;
    constexpr int level = 2;
    constexpr int message = 4;
    typedef struct {
        double timestamp;
        std::string timestamp_str;
        LogLevel level;
        std::string message;
        bool isTimestampNum;
    } FindArgs;
}


class Logger
{
private:
    std::vector<LogEntry> logEntries;
    std::fstream logFile;
    std::string filename;
    bool isTimestampNum;
public:
    Logger(const std::string& filename, bool isTimestampNum = true)
    {
        this->filename = filename;
        this->isTimestampNum = isTimestampNum;
        logFile.open(filename, std::ios::out | std::ios::in | std::ios::app);
        if (!logFile.is_open())
        {
            std::cerr << "Error: Could not open log file: " << filename << "\n";
        }
    }

    Logger(const Logger& other)
    {
        logEntries = other.logEntries;
        this->filename = other.filename;
        this->isTimestampNum = other.isTimestampNum;
        logFile.open(other.filename, std::ios::out | std::ios::in | std::ios::app);
        if (!logFile.is_open())
        {
            std::cerr << "Error: Could not open log file: " << other.filename << "\n";
        }
    }

    Logger()
    {
        filename = "default.log";
        isTimestampNum = true;
    }

    ~Logger()
    {
        close();
    }

    void setTimestampType(bool useNumeric)
    {
        isTimestampNum = useNumeric;
    }
    
    bool getTimestampType() const
    {
        return isTimestampNum;
    }

    void open(const std::string& filename)
    {
        if (logFile.is_open())
        {
            logFile.close();
        }
        this->filename = filename;
        logFile.open(filename, std::ios::out | std::ios::in | std::ios::app);
        if (!logFile.is_open())
        {
            std::cerr << "Error: Could not open log file: " << filename << "\n";
        }
    }

    void add(LogLevel level, std::string message)
    {
        LogEntry entry;
        if (isTimestampNum)
        {
            entry.timestamp_num = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::system_clock::now().time_since_epoch()).count() / 1'000'000.0;
        }
        else
        {
            auto now = std::chrono::system_clock::now();
            auto time_t_now = std::chrono::system_clock::to_time_t(now);
            auto microseconds = std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch()).count() % 1000000;
            std::tm tm_now;
#ifdef _WIN32
            localtime_s(&tm_now, &time_t_now);
#else
            localtime_r(&time_t_now, &tm_now);
#endif
            char buffer[64];
            std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &tm_now);
            char microbuffer[64];
            std::snprintf(microbuffer, sizeof(microbuffer), "%s.%06lld", buffer, microseconds);
            entry.timestamp_str = microbuffer;
        }
        entry.level = level;
        entry.message = message;
        entry.isTimestampNum = isTimestampNum;
        logEntries.push_back(entry);
    }

    void write()
    {
        if (logFile.is_open())
        {
            logFile << std::fixed;
            for (LogEntry entry : logEntries)
            {
                switch (entry.level)
                {
                case DEBUG:
                    logFile <<  "[DEBUG]\t\t";
                    break;
                case INFO:
                    logFile << "[INFO]\t\t";
                    break;
                case WARNING:
                    logFile << "[WARNING]\t";
                    break;
                case ERROR:
                    logFile << "[ERROR]\t\t";
                    break;
                case CRITICAL:
                    logFile << "[CRITICAL]\t";
                    break;
                default:
                    // What? We should not get here.
                    std::cerr << "Error: Unknown log level: " << entry.level << "\n";
                    break;
                }
                
                if (entry.isTimestampNum) {
                    logFile << entry.timestamp_num;
                } else {
                    logFile << entry.timestamp_str;
                }
                logFile << "\t" << entry.message << "\n";
            }
        }
        else
        {
            std::cerr << "Error: Log file is not open." << "\n";
        }
    }

    void read()
    {
        if (logFile.is_open())
        {
            logFile.clear();
            logFile.seekg(0, std::ios::beg);
            
            logEntries.clear();
            
            std::string line;
            int lineNum = 0;
            
            while (std::getline(logFile, line))
            {
                lineNum++;
                if (line.empty())
                    continue;
                
                LogEntry entry;
                size_t pos = 0;
                
                size_t levelEnd = line.find(']');
                if (levelEnd == std::string::npos || levelEnd <= 1)
                {
                    std::cerr << "Error parsing log level in line " << lineNum << ": " << line << "\n";
                    continue;
                }
                
                std::string levelStr = line.substr(0, levelEnd + 1);
                pos = levelEnd + 1;
                
                while (pos < line.size() && (line[pos] == ' ' || line[pos] == '\t'))
                {
                    pos++;
                }
                
                size_t timestampEnd = line.find('\t', pos);
                if (timestampEnd == std::string::npos)
                {
                    std::cerr << "Error parsing timestamp in line " << lineNum << ": " << line << "\n";
                    continue;
                }
                
                std::string timestampStr = line.substr(pos, timestampEnd - pos);
                pos = timestampEnd + 1;
                
                while (pos < line.size() && (line[pos] == ' ' || line[pos] == '\t'))
                {
                    pos++;
                }
                
                std::string message = line.substr(pos);
                
                char* endptr;
                double timestampNum = std::strtod(timestampStr.c_str(), &endptr);
                if (*endptr == '\0')
                {
                    entry.timestamp_num = timestampNum;
                    entry.isTimestampNum = true;
                }
                else
                {
                    entry.timestamp_str = timestampStr;
                    entry.isTimestampNum = false;
                }
                
                entry.message = message;
                
                if (levelStr == "[DEBUG]")
                {
                    entry.level = DEBUG;
                }
                else if (levelStr == "[INFO]")
                {
                    entry.level = INFO;
                }
                else if (levelStr == "[WARNING]")
                {
                    entry.level = WARNING;
                }
                else if (levelStr == "[ERROR]")
                {
                    entry.level = ERROR;
                }
                else if (levelStr == "[CRITICAL]")
                {
                    entry.level = CRITICAL;
                }
                else
                {
                    std::cerr << "Error: Unknown log level: " << levelStr << " in line " << lineNum << ": " << line << "\n";
                    continue;
                }
                
                logEntries.push_back(entry);
            }
            
            std::cout << "Successfully read " << logEntries.size() << " log entries.\n";
        }
        else
        {
            logFile.open(filename, std::ios::in);
            if (logFile.is_open())
            {
                std::cout << "File reopened in read mode.\n";
                read();
                return;
            }
            std::cerr << "Error: Log file is not open." << "\n";
        }
    }

    void print() const
    {
        std::cout << std::fixed;
        for (LogEntry entry : logEntries)
        {
            switch (entry.level)
            {
            case DEBUG:
                std::cout <<  "[DEBUG]\t\t";
                break;
            case INFO:
                std::cout << "[INFO]\t\t";
                break;
            case WARNING:
                std::cout << "[WARNING]\t";
                break;
            case ERROR:
                std::cout << "[ERROR]\t\t";
                break;
            case CRITICAL:
                std::cout << "[CRITICAL]\t";
                break;
            default:
                // What? We should not get here.
                std::cerr << "Error: Unknown log level: " << entry.level << "\n";
                break;
            }
            
            if (entry.isTimestampNum)
            {
                std::cout << entry.timestamp_num;
            }
            else
            {   
                std::cout << entry.timestamp_str;
            }
            std::cout << "\t" << entry.message << "\n";
        }
    }
    
    void clear()
    {
        logEntries.clear();
    }

    void close()
    {
        if (logFile.is_open())
        {
            logFile.close();
        }
        clear();
    }

    Logger find(LogLevel level) const
    {
        Logger result;
        for (LogEntry entry : logEntries)
        {
            if (entry.level == level)
            {
                result.logEntries.push_back(entry);
            }
        }
        return result;
    }

    Logger find(const std::string& keyword) const
    {
        Logger result;
        for (LogEntry entry : logEntries)
        {
            if (entry.message.find(keyword) != std::string::npos)
            {
                result.logEntries.push_back(entry);
            }
        }
        return result;
    }

    Logger find(double timestamp_a, double timestamp_b) const
    {
        Logger result;
        for (LogEntry entry : logEntries)
        {
            if (entry.isTimestampNum && entry.timestamp_num >= timestamp_a && entry.timestamp_num <= timestamp_b)
            {
                result.logEntries.push_back(entry);
            }
        }
        return result;
    }

    Logger find(std::string timestamp_a, std::string timestamp_b) const
    {
        Logger result;
        result.isTimestampNum = false;
        for (LogEntry entry : logEntries)
        {
            if (!entry.isTimestampNum)
            {
                if (entry.timestamp_str >= timestamp_a && entry.timestamp_str <= timestamp_b)
                {
                    result.logEntries.push_back(entry);
                }
            }
        }
        return result;
    }
    
    Logger find(int flags, find::FindArgs arg) const
    {
        Logger result;
        for (LogEntry entry : logEntries)
        {
            if ((flags & find::timestamp))
            {
                if (arg.isTimestampNum && entry.isTimestampNum && entry.timestamp_num == arg.timestamp)
                {
                    result.logEntries.push_back(entry);
                }
                else if (!arg.isTimestampNum && !entry.isTimestampNum && entry.timestamp_str == arg.timestamp_str)
                {
                    result.logEntries.push_back(entry);
                }
            }
            if ((flags & find::level) && entry.level == arg.level)
            {
                result.logEntries.push_back(entry);
            }
            if ((flags & find::message) && entry.message.find(arg.message) != std::string::npos)
            {
                result.logEntries.push_back(entry);
            }
        }
        return result;
    }


    friend std::ostream& operator<<(std::ostream& os, const Logger& logger)
    {
        logger.print();
        return os;
    }

    LogEntry operator[](uint64 index) const
    {
        return logEntries[index];
    }
};
