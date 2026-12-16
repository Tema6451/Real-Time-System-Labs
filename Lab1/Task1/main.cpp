
#include <iostream>
#include <string>

int main()
{
    std::string s = "01234";

    for (unsigned int i = s.size() - 1; i >= 0; i--)
    {
        if (i >= s.size())
        {
            std::cout << "i = " << i << std::endl;
            break;
        }

        std::cout << s[i] << std::endl;
    }

    return 0;
}
