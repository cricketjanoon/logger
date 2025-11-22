#include "logger/logger.hpp"
#include <quill/Backend.h>
#include <quill/Frontend.h>
#include <quill/sinks/FileSink.h>
#include <quill/sinks/ConsoleSink.h>
#include <quill/backend/BackendOptions.h>
#include <filesystem>

namespace logger {

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

void Logger::initialize(const std::string& log_file) {
    if (initialized_) {
        return;
    }
    
    // Start the logging backend thread
    quill::Backend::start();
    
    // Create a file sink (use filename as sink name, like SimpleSetup does)
    std::shared_ptr<quill::Sink> file_sink = quill::Frontend::create_or_get_sink<quill::FileSink>(
        log_file
    );
    
    // Create a console sink
    std::shared_ptr<quill::Sink> console_sink = quill::Frontend::create_or_get_sink<quill::ConsoleSink>(
        "console_sink"
    );
    
    // Create logger with both sinks
    quill::Logger* logger_ptr = quill::Frontend::create_or_get_logger(
        "logger",
        {file_sink, console_sink},
        quill::PatternFormatterOptions{
            "%(time) [%(thread_id)] %(short_source_location:<28) LOG_%(log_level:<9) %(message)"
        }
    );
    
    logger_ptr->set_log_level(quill::LogLevel::TraceL3);
    logger_ = logger_ptr;
    
    initialized_ = true;
}

quill::Logger* Logger::getLogger() const {
    return logger_;
}

} // namespace logger

