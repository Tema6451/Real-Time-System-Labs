#include <iostream>
#include <thread>
#include <atomic>
#include <functional>
#include <chrono>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

class MyMutex
{
private:
    std::atomic<bool> locked{ false };

public:
    void lock()
    {
        bool expected = false;

        while (!locked.compare_exchange_strong(expected, true))
        {
            expected = false;
            std::this_thread::yield();
        }
    }

    void unlock()
    {
        locked.store(false);
    }
};

int dish1 = 3000;
int dish2 = 3000;
int dish3 = 3000;

int eaten1 = 0;
int eaten2 = 0;
int eaten3 = 0;

bool ready1 = false;
bool ready2 = false;
bool ready3 = false;

MyMutex m;
std::string result;

std::chrono::steady_clock::time_point deadline;

// Вызывается только при захваченном мьютексе
bool finished()
{
    if (result.empty() && std::chrono::steady_clock::now() >= deadline)
    {
        result = "Кук уволился сам!";
    }

    return !result.empty();
}

void fat_man(int& dish, int& eaten, bool& ready, int gluttony)
{
    while (true)
    {
        m.lock();

        if (finished())
        {
            m.unlock();
            break;
        }

        if (ready)
        {
            int portion = gluttony;

            if (portion > dish)
                portion = dish;

            dish -= portion;
            eaten += portion;
            ready = false;

            if (dish == 0)
                result = "Кука уволили";
            else if (eaten1 > 10000 && eaten2 > 10000 && eaten3 > 10000)
                result = "Кук не получил зарплату.";

            if (eaten > 10000)
            {
                m.unlock();
                break;
            }
        }

        m.unlock();
        std::this_thread::yield();
    }
}

void cook(int efficiency_factor)
{
    while (true)
    {
        m.lock();

        if (finished())
        {
            m.unlock();
            break;
        }

        if (!ready1 && !ready2 && !ready3)
        {
            dish1 += efficiency_factor / 3;
            dish2 += efficiency_factor / 3;
            dish3 += efficiency_factor / 3;

            ready1 = eaten1 <= 10000;
            ready2 = eaten2 <= 10000;
            ready3 = eaten3 <= 10000;

            m.unlock();

            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        else
        {
            m.unlock();
            std::this_thread::yield();
        }
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    int variant;

    std::cout << "1 - Fired\n2 - No salary\n3 - Quit\n";
    std::cout << "Variant: ";

    if (!(std::cin >> variant) || variant < 1 || variant > 3)
        return 0;

    const int gluttony = (variant == 3) ? 1 : 1000;
    const int efficiency_factor = (variant == 2) ? 3000 : 3;

    std::cout << "gluttony = " << gluttony << std::endl;
    std::cout << "efficiency_factor = " << efficiency_factor << std::endl;

    deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);

    std::thread t1(fat_man, std::ref(dish1), std::ref(eaten1), std::ref(ready1), gluttony);
    std::thread t2(fat_man, std::ref(dish2), std::ref(eaten2), std::ref(ready2), gluttony);
    std::thread t3(fat_man, std::ref(dish3), std::ref(eaten3), std::ref(ready3), gluttony);
    std::thread t4(cook, efficiency_factor);

    t1.join();
    t2.join();
    t3.join();
    t4.join();

    std::cout << "\nDish 1: " << dish1 << ", eaten: " << eaten1 << std::endl;
    std::cout << "Dish 2: " << dish2 << ", eaten: " << eaten2 << std::endl;
    std::cout << "Dish 3: " << dish3 << ", eaten: " << eaten3 << std::endl;

    std::cout << result << std::endl;

    return 0;
}