#pragma once
#include <cstddef>
#include <functional>
#include <future>
#include <mutex>
#include <queue>
#include <semaphore>
#include <thread>
#include <type_traits>
#include <utility>
#include <vector>

namespace conc {

class thread_pool {
public:
    explicit thread_pool(std::size_t threads = std::thread::hardware_concurrency())
    {
        if (threads == 0)
            threads = 1;
        workers_.reserve(threads);
        for (std::size_t i = 0; i < threads; ++i)
            workers_.emplace_back([this] { run(); });
    }

    thread_pool(const thread_pool&) = delete;
    thread_pool& operator=(const thread_pool&) = delete;

    // Finishes everything already queued. The jthreads join when workers_ is destroyed.
    ~thread_pool() { ready_.release(static_cast<std::ptrdiff_t>(workers_.size())); }

    template <class F, class... Args>
    auto enqueue(F&& f, Args&&... args)
    {
        using result = std::invoke_result_t<std::decay_t<F>, std::decay_t<Args>...>;
        std::packaged_task<result()> task(
            [f = std::forward<F>(f), ... args = std::forward<Args>(args)]() mutable -> result {
                return std::invoke(std::move(f), std::move(args)...);
            });
        auto future = task.get_future();
        {
            std::lock_guard lock(mutex_);
            tasks_.emplace(std::move(task));
        }
        ready_.release();
        return future;
    }

private:
    void run()
    {
        while (true) {
            ready_.acquire();
            std::move_only_function<void()> task;
            {
                std::lock_guard lock(mutex_);
                // One permit per task, so an empty queue means the destructor woke us.
                if (tasks_.empty())
                    return;
                task = std::move(tasks_.front());
                tasks_.pop();
            }
            task();
        }
    }

    std::mutex mutex_;
    std::counting_semaphore<> ready_ { 0 };
    std::queue<std::move_only_function<void()>> tasks_;
    std::vector<std::jthread> workers_; // last, so it is destroyed first
};

} // namespace conc
