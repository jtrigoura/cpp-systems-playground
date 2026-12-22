#pragma once
#include <cstddef>
#include <memory>
#include <new>
#include <type_traits>
#include <typeinfo>

namespace lib {

// Holds a value of any copyable type. Small ones live in the object, the rest on the heap.
class any {
    static constexpr std::size_t inline_size = sizeof(void*) * 4;

    template <class U>
    static constexpr bool fits_inline = sizeof(U) <= inline_size && alignof(U) <= alignof(std::max_align_t);

public:
    any() = default;
    any(const any&) = delete;
    any& operator=(const any&) = delete;

    template <class T>
    explicit any(const T& value)
        : type_(&typeid(T))
    {
        if constexpr (fits_inline<T>) {
            std::construct_at(reinterpret_cast<T*>(storage_), value);
            destroy_ = [](any& a) { std::destroy_at(std::launder(reinterpret_cast<T*>(a.storage_))); };
        } else {
            heap_ = new T(value);
            destroy_ = [](any& a) { delete static_cast<T*>(a.heap_); };
        }
    }

    ~any()
    {
        if (destroy_)
            destroy_(*this);
    }

    bool has_value() const noexcept { return type_ != nullptr; }

    template <class T>
    const T& cast() const
    {
        if (!type_ || *type_ != typeid(T))
            throw std::bad_cast {};
        if constexpr (fits_inline<T>)
            return *std::launder(reinterpret_cast<const T*>(storage_));
        else
            return *static_cast<const T*>(heap_);
    }

private:
    union {
        alignas(std::max_align_t) std::byte storage_[inline_size];
        void* heap_;
    };
    void (*destroy_)(any&) = nullptr;
    const std::type_info* type_ = nullptr;
};

} // namespace lib
