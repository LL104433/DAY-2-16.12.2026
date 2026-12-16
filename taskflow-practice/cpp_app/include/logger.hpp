#pragma once
#include <string>

namespace taskflow {
    class FileLogger {
        std::string filepath_;
        std::size_t max_bytes_;
        void rotate_if_needed() const;
    public:
        explicit FileLogger(std::string filepath = "logs/taskflow.log", std::size_t max_bytes = 51200);
        void log(const std::string& level, const std::string& source, const std::string& message) const;
        void info(const std::string& source, const std::string& msg) const { log("INFO", source, msg); }
        void warning(const std::string& source, const std::string& msg) const { log("WARNING", source, msg); }
        void error(const std::string& source, const std::string& msg) const { log("ERROR", source, msg); }
    };
}
