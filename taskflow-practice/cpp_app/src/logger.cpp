#include "logger.hpp"
#include <fstream>
#include <filesystem>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace taskflow {
    FileLogger::FileLogger(std::string filepath, std::size_t max_bytes)
        : filepath_(std::move(filepath)), max_bytes_(max_bytes) {
        std::filesystem::path p(filepath_);
        if (p.has_parent_path()) {
            std::filesystem::create_directories(p.parent_path());
        }
    }

    void FileLogger::rotate_if_needed() const {
        if (std::filesystem::exists(filepath_) && std::filesystem::file_size(filepath_) >= max_bytes_) {
            std::string backup = filepath_ + ".old";
            std::filesystem::remove(backup);
            std::filesystem::rename(filepath_, backup);
        }
    }

    void FileLogger::log(const std::string& level, const std::string& source, const std::string& message) const {
        rotate_if_needed();
        auto now = std::chrono::system_clock::now();
        std::time_t now_c = std::chrono::system_clock::to_time_t(now);
        std::tm tm_buf{};
        #ifdef _WIN32
            localtime_s(&tm_buf, &now_c);
        #else
            localtime_r(&now_c, &tm_buf);
        #endif
        std::ostringstream ts;
        ts << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S");

        std::ofstream out(filepath_, std::ios::app);
        if (out.is_open()) {
            out << "[" << ts.str() << "] [" << level << "] [" << source << "] " << message << "\n";
        }
    }
}
