#include <iostream>

#include "Modes.h"

int main(int argc, char* argv[])
{
    if (argc > 1)
    {
        for (int i = 1; i < argc; ++i)
        {
            Modes::run(argv[i]);
        }    
    }
    else
    { 
        while (true)
        {
            std::cout << "Choose what to do:\n\n";
            Modes::print();
            std::cout << "> ";

            std::string input;
            std::getline(std::cin, input);
            std::istringstream stream(input);
            std::string mode;
            while (stream >> mode)
            {
                Modes::run(mode.c_str());
                std::cout << "\n\n";
            }
        }
    }
}
