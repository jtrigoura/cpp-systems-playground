#pragma once
#include <mutex>
#include <optional>
#include <shared_mutex>
#include <string>
#include <unordered_map>
#include <utility>

namespace conc {

// Many readers or one writer.
class concurrent_cache {
public:
    std::optional<int> get(const std::string& key) const
    {
        std::shared_lock lock(mutex_);
        const auto it = values_.find(key);
        if (it == values_.end())
            return std::nullopt;
        return it->second;
    }

    void set(std::string key, int value)
    {
        std::lock_guard lock(mutex_);
        values_[std::move(key)] = value;
    }

    // get() followed by set() would lose updates.
    void add(const std::string& key, int delta)
    {
        std::lock_guard lock(mutex_);
        values_[key] += delta;
    }

    bool set_if_absent(std::string key, int value)
    {
        {
            std::shared_lock lock(mutex_);
            if (values_.contains(key))
                return false;
        }
        // shared_mutex cannot upgrade, so another thread may get in here. emplace checks again.
        std::lock_guard lock(mutex_);
        return values_.emplace(std::move(key), value).second;
    }

    void transfer(concurrent_cache& to, const std::string& key)
    {
        if (this == &to)
            return;
        // Locks both without deadlock, whatever order other threads use.
        std::scoped_lock lock(mutex_, to.mutex_);
        const auto it = values_.find(key);
        if (it == values_.end())
            return;
        to.values_[key] = it->second;
        values_.erase(it);
    }

private:
    mutable std::shared_mutex mutex_;
    std::unordered_map<std::string, int> values_;
};

} // namespace conc
