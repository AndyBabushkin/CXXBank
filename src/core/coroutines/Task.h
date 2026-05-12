#pragma once

#include <coroutine>
#include <exception>
#include <utility>

namespace coroutines
{

template<typename T>
class task
{
public:
    struct promise_type
    {
        T value_;
        std::exception_ptr exception_;
        std::coroutine_handle<> continuation_;

        task get_return_object()
        {
            return task(std::coroutine_handle<promise_type>::from_promise(*this));
        }

        std::suspend_never initial_suspend() { return {}; }

        auto final_suspend() noexcept
        {
            struct FinalAwaiter
            {
                std::coroutine_handle<> continuation;

                bool await_ready() noexcept { return false; }

                std::coroutine_handle<> await_suspend(std::coroutine_handle<> h) noexcept
                {
                    if (continuation)
                        return continuation;
                    return std::noop_coroutine();
                }

                void await_resume() noexcept {}
            };

            return FinalAwaiter{continuation_};
        }

        void return_value(T value) { value_ = std::move(value); }
        void unhandled_exception() { exception_ = std::current_exception(); }
    };

    task(std::coroutine_handle<promise_type> h) : handle_(h) {}

    task(task&& other) noexcept : handle_(std::exchange(other.handle_, nullptr)) {}

    task(const task&) = delete;
    task& operator=(const task&) = delete;

    ~task()
    {
        if (handle_) handle_.destroy();
    }

    bool await_ready() { return handle_.done(); }

    void await_suspend(std::coroutine_handle<> continuation)
    {
        handle_.promise().continuation_ = continuation;
    }

    T await_resume()
    {
        if (handle_.promise().exception_)
            std::rethrow_exception(handle_.promise().exception_);
        return std::move(handle_.promise().value_);
    }

private:
    std::coroutine_handle<promise_type> handle_;
};

} // namespace coroutines
