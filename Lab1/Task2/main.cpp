#include <iostream>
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

int main()
{
    volatile int n = 10;
    volatile int result = 0;

    clock_t start = clock();

    for (int i = 0; i < 10000000; i++)
    {
        result = factorial(n);
    }

    clock_t end = clock();
    double seconds = (double)(end - start) / CLOCKS_PER_SEC;

    std::cout << "10! = " << result << std::endl;
    std::cout << "Time: " << seconds << " sec." << std::endl;

    return 0;
}
