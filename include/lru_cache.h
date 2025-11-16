#pragma once
#include <list>
#include <unordered_map>
#include <string>
#include <chrono>
#include <stdexcept>
#include <memory>

class LRUCache {
public:
    using ItemList = std::list<std::pair<std::string, std::string>>;
    using Iterator = ItemList::iterator;
    using TimePoint = std::chrono::steady_clock::time_point;
    
    /// Constructor
    /// @param capacity Maximum number of items in cache
    /// @throws std::invalid_argument if capacity is 0
    explicit LRUCache(size_t capacity);
    
    /// Destructor
    ~LRUCache() = default;
    
    /// Add or update a key-value pair
    /// @param key The cache key
    /// @param value The cache value
    /// @throws std::invalid_argument if key or value is empty
    void put(const std::string& key, const std::string& value);
    
    /// Retrieve a value by key
    /// @param key The cache key
    /// @param value Output parameter for the value
    /// @return true if found and valid, false otherwise
    bool get(const std::string& key, std::string& value);
    
    /// Remove an item from cache
    /// @param key The cache key to remove
    void erase(const std::string& key) noexcept;
    
    /// Get all items (const reference)
    /// @return const reference to the items list
    const ItemList& get_items() const noexcept { return items_; }
    
    /// Set expiry time for a key (TTL support)
    /// @param key The cache key
    /// @param seconds Time to live in seconds
    void set_expiry(const std::string& key, int seconds);
    
    /// Get cache hit count
    /// @return Number of successful gets
    size_t get_hits() const noexcept { return hits_; }
    
    /// Get cache miss count
    /// @return Number of failed gets
    size_t get_misses() const noexcept { return misses_; }
    
    /// Get current cache size
    /// @return Number of items currently in cache
    size_t size() const noexcept { return map_.size(); }
    
    /// Get cache capacity
    /// @return Maximum capacity
    size_t capacity() const noexcept { return capacity_; }
    
    /// Clear all items from cache
    void clear() noexcept;
    
    // Deleted copy operations for safety
    LRUCache(const LRUCache&) = delete;
    LRUCache& operator=(const LRUCache&) = delete;
    
    // Default move operations
    LRUCache(LRUCache&&) noexcept = default;
    LRUCache& operator=(LRUCache&&) noexcept = default;
    
private:
    size_t capacity_;
    ItemList items_;
    std::unordered_map<std::string, Iterator> map_;
    std::unordered_map<std::string, TimePoint> expiry_;
    size_t hits_ = 0;
    size_t misses_ = 0;
    
    /// Check if an item has expired
    /// @param key The key to check
    /// @return true if expired, false otherwise
    bool is_expired(const std::string& key) const noexcept;
};
