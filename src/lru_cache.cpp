#include "lru_cache.h"
#include <chrono>
#include <stdexcept>

LRUCache::LRUCache(size_t capacity) : capacity_(capacity) {
    if (capacity == 0) {
        throw std::invalid_argument("LRUCache capacity must be greater than 0");
    }
}

void LRUCache::put(const std::string& key, const std::string& value) {
    if (key.empty()) {
        throw std::invalid_argument("Cache key cannot be empty");
    }
    if (value.empty()) {
        throw std::invalid_argument("Cache value cannot be empty");
    }
        map_.erase(it);
        expiry_.erase(key);
    }
    
    items_.push_front({key, value});
    map_[key] = items_.begin();
    
    // Evict oldest item if capacity exceeded
    if (map_.size() > capacity_) {
        auto last_it = items_.end();
        --last_it;
        const auto& evicted_key = last_it->first;
        expiry_.erase(evicted_key);
        map_.erase(evicted_key);
        items_.pop_back();
    }
}

bool LRUCache::get(const std::string& key, std::string& value) {
    auto it = map_.find(key);
    if (it == map_.end()) {
        ++misses_;
        return false;
    }
    
    // Check TTL
    if (is_expired(key)) {
        erase(key);
        ++misses_;
        return false;
    }
    
    // Move to front (most recently used)
    items_.splice(items_.begin(), items_, it->second);
    value = it->second->second;
    ++hits_;
    return true;
}

bool LRUCache::is_expired(const std::string& key) const noexcept {
    auto it = expiry_.find(key);
    if (it != expiry_.end()) {
        return std::chrono::steady_clock::now() > it->second;
    }
    return false;
}

void LRUCache::erase(const std::string& key) noexcept {
    auto it = map_.find(key);
    if (it != map_.end()) {
        items_.erase(it->second);
        map_.erase(it);
        expiry_.erase(key);
    }
}

void LRUCache::set_expiry(const std::string& key, int seconds) {
    if (seconds <= 0) {
        throw std::invalid_argument("TTL must be positive");
    }
    expiry_[key] = std::chrono::steady_clock::now() + std::chrono::seconds(seconds);
}

void LRUCache::clear() noexcept {
    items_.clear();
    map_.clear();
    expiry_.clear();
    hits_ = 0;
    misses_ = 0;
}
