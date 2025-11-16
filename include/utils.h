#pragma once

#include <string>
#include <vector>
#include <memory>
#include <stdexcept>
#include <sstream>

namespace utils {

/// String utilities
class StringUtils {
public:
    /// Split string by delimiter
    /// @param str String to split
    /// @param delimiter Delimiter character
    /// @return Vector of substrings
    static std::vector<std::string> split(const std::string& str, char delimiter);
    
    /// Trim whitespace from string
    /// @param str String to trim
    /// @return Trimmed string
    static std::string trim(const std::string& str);
    
    /// Convert string to uppercase
    /// @param str String to convert
    /// @return Uppercase string
    static std::string to_upper(const std::string& str);
    
    /// Check if string is numeric
    /// @param str String to check
    /// @return true if numeric, false otherwise
    static bool is_numeric(const std::string& str);
};

/// Error handling wrapper
class ScopeGuard {
public:
    using CleanupFunc = std::function<void()>;
    
    explicit ScopeGuard(CleanupFunc cleanup) : cleanup_(std::move(cleanup)) {}
    
    ~ScopeGuard() {
        if (cleanup_) {
            try {
                cleanup_();
            } catch (...) {
                // Suppress exceptions in destructor
            }
        }
    }
    
    // Prevent copying
    ScopeGuard(const ScopeGuard&) = delete;
    ScopeGuard& operator=(const ScopeGuard&) = delete;
    
    // Allow moving
    ScopeGuard(ScopeGuard&& other) noexcept : cleanup_(std::move(other.cleanup_)) {
        other.cleanup_ = nullptr;
    }

private:
    CleanupFunc cleanup_;
};

/// Configuration validation
class ConfigValidator {
public:
    /// Validate port number
    /// @param port Port to validate
    /// @throws std::invalid_argument if port is invalid
    static void validate_port(int port);
    
    /// Validate cache size
    /// @param size Cache size to validate
    /// @throws std::invalid_argument if size is invalid
    static void validate_cache_size(int size);
    
    /// Validate cache policy
    /// @param policy Policy to validate (LRU, LFU, ARC)
    /// @throws std::invalid_argument if policy is invalid
    static void validate_cache_policy(const std::string& policy);
};

} // namespace utils
