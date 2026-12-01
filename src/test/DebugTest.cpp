#include "../../include/test/DebugTest.h"

#include <chrono>
#include <iostream>

#include "../output/CoreOut.h"
#include "../util/ConsoleHelper.h"

void DebugTest::run()
{
    CoreOut::algorithms(std::cout, algorithms);

    for (size_t i = 0; i < algorithms.size(); ++i)
    {
        algorithms[i]->enableOutput(&std::cout, breakOnOutput);
    }

    AlgorithmInputGeneratorParams params;

    inputGenerator.reset(startSeed);
    while (std::optional<AlgorithmInput> input = inputGenerator.nextInput(params))
    {
        CoreOut::algorithmInput(std::cout, *input);
        int* chosenObjects = new int[input->numStakeholders];
        for (size_t i = 0; i < algorithms.size(); ++i)
        {
            std::cout << algorithms[i]->name() << '\n';
            CoreOut::separator(std::cout);
            bool solvable = algorithms[i]->run(*input, chosenObjects);
            CoreOut::separator(std::cout);
            if (solvable)
            {  
                CoreOut::chosenObjects(std::cout, *input, chosenObjects);
            }
            else
            {
                CoreOut::notSolvable(std::cout);
            }
            if (breakOnOutput)
            {
                waitForEnter();
            }
        }

        delete[] chosenObjects;
    }
}
