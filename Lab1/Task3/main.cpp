#include <iostream>
#include <thread>
#include <string>
#include <time.h>

int factorial(int n)
{
    int result = 1;

    for (int i = 2; i <= n; i++)
    {
        result *= i;
    }

    return result;
}

void Func(std::string name)
{
    volatile int n = 10;
    volatile int result = 0;

    for (int i = 0; i < 10000000; i++)
    {
        result = factorial(n);
    }
}

int main()
{
    clock_t start = clock();

    std::thread thread1(Func, "t1");
    std::thread thread2(Func, "t2");

    thread1.join();
    thread2.join();

    clock_t end = clock();
    double parallel = (double)(end - start) / CLOCKS_PER_SEC;

    start = clock();

    Func("s1");
    Func("s2");

    end = clock();
    double sequential = (double)(end - start) / CLOCKS_PER_SEC;

    std::cout << "Parallel: " << parallel << " sec." << std::endl;
    std::cout << "Sequential: " << sequential << " sec." << std::endl;

    return 0;
}
