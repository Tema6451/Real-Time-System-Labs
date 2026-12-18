#include <coroutine>
#include <iostream>
#include <chrono>
#include <thread>
#include <string>
#include <iomanip>

struct promise_type
{
    int current_value = 0;

    auto get_return_object()
    {
        return std::coroutine_handle<promise_type>::from_promise(*this);
    }

    std::suspend_always initial_suspend() { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_void() {}
    void unhandled_exception() {}

    std::suspend_always yield_value(int value)
    {
        current_value = value;
        return {};
    }
};

struct task
{
    std::coroutine_handle<promise_type> handle;

    task(std::coroutine_handle<promise_type> h) : handle(h) {}

    task(const task&) = delete;
    task& operator=(const task&) = delete;

    ~task()
    {
        if (handle)
            handle.destroy();
    }

    void resume() { handle.resume(); }
    bool done() const { return handle.done(); }
    int get_value() const { return handle.promise().current_value; }
};

namespace std
{
    template<>
    struct coroutine_traits<task, int>
    {
        using promise_type = ::promise_type;
    };
}

// Корутинная функция
task long_computation(int steps)
{
    for (int i = 1; i <= steps; ++i)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        co_yield i;
    }

    co_return;
}

// Вывод прогресса
void print_progress(int current, int total)
{
    const std::string name = "TIMONOV";
    const int bar_width = 50;

    float percent = static_cast<float>(current) / total * 100.0f;
    int pos = static_cast<int>(percent / 100.0f * bar_width);

    std::string bar(bar_width, ' ');

    for (int i = 0; i < pos; ++i)
    {
        bar[i] = name[i % name.size()];
    }

    if (pos < bar_width)
        bar[pos] = '>';

    std::cout << "\r[" << bar << "] "
        << std::fixed << std::setprecision(1)
        << percent << "%" << std::flush;
}

int main()
{
    constexpr int TOTAL_STEPS = 100;
    auto coro = long_computation(TOTAL_STEPS);

    while (!coro.done())
    {
        coro.resume();

        if (!coro.done())
            print_progress(coro.get_value(), TOTAL_STEPS);

        std::this_thread::yield();
    }

    std::cout << "\nDONE" << std::endl;

    return 0;
}
