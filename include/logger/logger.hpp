#pragma once

#include <quill/Logger.h>
#include <quill/LogMacros.h>
#include <string>
#include <memory>

namespace logger {

class Logger {
public:
    static Logger& getInstance();
    
    void initialize(const std::string& log_file = "app.log");
    quill::Logger* getLogger() const;
    
private:
    Logger() = default;
    ~Logger() = default;
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    
    quill::Logger* logger_{nullptr};
    bool initialized_{false};
};

// Convenience macros (using different names to avoid conflicts with Quill's macros)
#define LOGGER_TRACE(...) QUILL_LOG_TRACE(logger::Logger::getInstance().getLogger(), __VA_ARGS__)
#define LOGGER_DEBUG(...) QUILL_LOG_DEBUG(logger::Logger::getInstance().getLogger(), __VA_ARGS__)
#define LOGGER_INFO(...) QUILL_LOG_INFO(logger::Logger::getInstance().getLogger(), __VA_ARGS__)
#define LOGGER_WARNING(...) QUILL_LOG_WARNING(logger::Logger::getInstance().getLogger(), __VA_ARGS__)
#define LOGGER_ERROR(...) QUILL_LOG_ERROR(logger::Logger::getInstance().getLogger(), __VA_ARGS__)
#define LOGGER_CRITICAL(...) QUILL_LOG_CRITICAL(logger::Logger::getInstance().getLogger(), __VA_ARGS__)

} // namespace logger

