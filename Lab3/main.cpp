#include <iostream>
#include <thread>
#include <mutex>
#include <string>
#include <functional>

int coins = 101;
int Bob_coins = 0;
int Tom_coins = 0;
std::mutex m;

void coin_sharing(std::string name, int& thief_coins, int& companion_coins)
{
    while (true)
    {
        m.lock();

        if (coins == 0 || (coins == 1 && thief_coins == companion_coins))
        {
            m.unlock();
            break;
        }

        if (thief_coins < companion_coins ||
            (thief_coins == companion_coins && name == "Bob"))
        {
            coins--;
            thief_coins++;

            std::cout << name << " :" << thief_coins << " "
                << companion_coins << " | Left: " << coins << std::endl;
        }

        m.unlock();
    }
}

int main()
{
    std::thread Bob(coin_sharing, "Bob", std::ref(Bob_coins), std::ref(Tom_coins));
    std::thread Tom(coin_sharing, "Tom", std::ref(Tom_coins), std::ref(Bob_coins));

    Bob.join();
    Tom.join();

    std::cout << "\nBob: " << Bob_coins << std::endl;
    std::cout << "Tom: " << Tom_coins << std::endl;
    std::cout << "Dead man: " << coins << std::endl;
    std::cout << "Total: " << Bob_coins + Tom_coins + coins << std::endl;

    return 0;
}
