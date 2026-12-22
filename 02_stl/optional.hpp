#pragma once
#include <cstddef>
#include <memory>
#include <new>
#include <stdexcept>
#include <utility>

namespace lib {

template <class T, bool OnHeap>
class optional_storage;

// Large types: a null pointer means empty, so no flag is needed.
template <class T>
class optional_storage<T, true> {
public:
    optional_storage() = default;
    explicit optional_storage(T value)
        : ptr_(new T(std::move(value)))
    {
    }
    ~optional_storage() { delete ptr_; }

    bool has_value() const noexcept { return ptr_ != nullptr; }
    const T& get() const { return *ptr_; }

private:
    T* ptr_ = nullptr;
};

// Small types: raw bytes plus a flag.
template <class T>
class optional_storage<T, false> {
public:
    optional_storage() = default;
    explicit optional_storage(T value)
    {
        std::construct_at(reinterpret_cast<T*>(bytes_), std::move(value));
        has_value_ = true;
    }
    ~optional_storage()
    {
        if (has_value_)
            std::destroy_at(std::launder(reinterpret_cast<T*>(bytes_)));
    }

    bool has_value() const noexcept { return has_value_; }
    const T& get() const { return *std::launder(reinterpret_cast<const T*>(bytes_)); }

private:
    alignas(T) std::byte bytes_[sizeof(T)];
    bool has_value_ = false;
};

template <class T>
class optional {
public:
    optional() = default;
    optional(T value)
        : storage_(std::move(value))
    {
    }
    optional(const optional&) = delete;
    optional& operator=(const optional&) = delete;

    bool has_value() const noexcept { return storage_.has_value(); }
    explicit operator bool() const noexcept { return has_value(); }
    const T& operator*() const { return storage_.get(); }

    const T& value() const
    {
        if (!has_value())
            throw std::runtime_error("optional is empty");
        return storage_.get();
    }

private:
    optional_storage<T, (sizeof(T) > sizeof(void*))> storage_;
};

} // namespace lib
