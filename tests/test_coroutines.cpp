#include <gtest/gtest.h>
#include "core/coroutines/Task.h"
#include "core/coroutines/FutureAwaiter.h"
#include <string>

TEST(TaskTest, CoroutineReturnsValue)
{
    coroutines::task<int> t = []() -> coroutines::task<int> {
        co_return 42;
    }();

    EXPECT_TRUE(t.await_ready());
    EXPECT_EQ(t.await_resume(), 42);
}

TEST(TaskTest, CoroutineReturnsString)
{
    coroutines::task<std::string> t = []() -> coroutines::task<std::string> {
        co_return "hello";
    }();

    EXPECT_TRUE(t.await_ready());
    EXPECT_EQ(t.await_resume(), "hello");
}

TEST(TaskTest, CoroutineChaining)
{
    auto inner = []() -> coroutines::task<int> {
        co_return 10;
    };

    auto outer = [&]() -> coroutines::task<int> {
        auto val = co_await inner();
        co_return val + 5;
    };

    auto t = outer();
    EXPECT_EQ(t.await_resume(), 15);
}

TEST(FutureAwaiterTest, ReadyFuture)
{
    std::promise<int> p;
    p.set_value(99);
    auto f = p.get_future();

    coroutines::FutureAwaiter<int> awaiter(std::move(f));
    EXPECT_TRUE(awaiter.await_ready());
    EXPECT_EQ(awaiter.await_resume(), 99);
}
