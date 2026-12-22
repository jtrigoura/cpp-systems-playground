#pragma once
#include <atomic>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace ptr {

template <class T>
struct default_deleter {
    void operator()(T* p) const noexcept
    {
        static_assert(sizeof(T) > 0, "cannot delete an incomplete type");
        delete p;
    }
};

// Inherits from the deleter so an empty one takes no space.
template <class T, class Deleter>
class control_block : private Deleter {
public:
    control_block(T* p, const Deleter& d)
        : Deleter(d)
        , obj_(p)
    {
    }

    void add_ref() noexcept { count_.fetch_add(1, std::memory_order_relaxed); }

    void release() noexcept
    {
        // acq_rel: the last owner must see every write made by the others.
        if (count_.fetch_sub(1, std::memory_order_acq_rel) == 1) {
            if (obj_)
                static_cast<Deleter&>(*this)(obj_);
            delete this;
        }
    }

    std::size_t use_count() const noexcept { return count_.load(std::memory_order_relaxed); }

private:
    std::atomic<std::size_t> count_ { 1 };
    T* obj_;
};

template <class T, class Deleter = default_deleter<T>>
class shared_ptr {
    static_assert(!std::is_array_v<T>, "arrays are not supported");
    using block = control_block<T, Deleter>;

public:
    shared_ptr() = default;

    explicit shared_ptr(T* p)
        requires std::default_initializable<Deleter>
        : shared_ptr(p, Deleter {})
    {
    }

    shared_ptr(T* p, Deleter d)
        : obj_(p)
    {
        try {
            cb_ = new block(p, d);
        } catch (...) {
            d(p);
            throw;
        }
    }

    shared_ptr(const shared_ptr& other) noexcept
        : obj_(other.obj_)
        , cb_(other.cb_)
    {
        if (cb_)
            cb_->add_ref();
    }

    shared_ptr(shared_ptr&& other) noexcept
        : obj_(other.obj_)
        , cb_(other.cb_)
    {
        other.obj_ = nullptr;
        other.cb_ = nullptr;
    }

    shared_ptr& operator=(const shared_ptr& other) noexcept
    {
        // Add first, in case both share the same block.
        if (other.cb_)
            other.cb_->add_ref();
        if (cb_)
            cb_->release();
        obj_ = other.obj_;
        cb_ = other.cb_;
        return *this;
    }

    shared_ptr& operator=(shared_ptr&& other) noexcept
    {
        if (this != &other) {
            reset();
            obj_ = other.obj_;
            cb_ = other.cb_;
            other.obj_ = nullptr;
            other.cb_ = nullptr;
        }
        return *this;
    }

    ~shared_ptr() { reset(); }

    void reset() noexcept
    {
        if (cb_)
            cb_->release();
        obj_ = nullptr;
        cb_ = nullptr;
    }

    std::size_t use_count() const noexcept { return cb_ ? cb_->use_count() : 0; }
    T* get() const noexcept { return obj_; }
    T& operator*() const { return *obj_; }
    T* operator->() const { return obj_; }
    explicit operator bool() const noexcept { return obj_ != nullptr; }

private:
    T* obj_ = nullptr;
    block* cb_ = nullptr;
};

} // namespace ptr
