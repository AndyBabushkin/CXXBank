#pragma once

#include <future>
#include <coroutine>
#include <thread>
#include <utility>

namespace coroutines
{

template<typename T>
struct FutureAwaiter
{
    std::future<T> future;

    explicit FutureAwaiter(std::future<T> f) : future(std::move(f)) {}

    bool await_ready() { return future.wait_for(std::chrono::seconds(0)) == std::future_status::ready; }

    void await_suspend(std::coroutine_handle<> h)
    {
        std::thread([this, h]() mutable {
            future.wait();
            h.resume();
        }).detach();
    }

    T await_resume() { return future.get(); }
};

} // namespace coroutines
