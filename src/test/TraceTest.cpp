#include "../../include/test/TraceTest.h"

#include <chrono>
#include <fstream>
#include <iostream>

#include "../output/CoreOut.h"

void TraceTest::run()
{
    CoreOut::algorithms(std::cout, algorithms);

    try
    {
        std::filesystem::create_directories(outDir);
    }
    catch (const std::exception& e)
    {
        std::cerr << "Creating output directory " << outDir << " failed!\n ";
        std::cerr << e.what() << '\n';
        return;
    }

    AlgorithmInputGeneratorParams params;

    inputGenerator.reset();
    while (std::optional<AlgorithmInput> input = inputGenerator.nextInput(params))
    {
        int* chosenObjects = new int[input->numStakeholders];
        for (size_t i = 0; i < algorithms.size(); ++i)
        {
            std::filesystem::path outFilePath = getOutFilePath(params, *input, algorithms[i]);
            std::ofstream outFileStream(outFilePath, std::ios::trunc);

            if (!outFileStream)
            {
                std::cerr << "File " << outFilePath << " could not be creaated!" << '\n';
                return;
            }

            CoreOut::algorithmInput(outFileStream, *input);

            CoreOut::separator(outFileStream);

            algorithms[i]->enableOutput(&outFileStream, false);
            bool solvable = algorithms[i]->run(*input, chosenObjects);

            CoreOut::separator(outFileStream);

            if (solvable)
            {
                CoreOut::chosenObjects(outFileStream, *input, chosenObjects);
            }
            else
            {
                CoreOut::notSolvable(outFileStream);
            }

            std::cout << outFilePath << "\n";
            outFileStream.close();
        }

        delete[] chosenObjects;
    }
}

std::filesystem::path TraceTest::getOutFilePath(
    AlgorithmInputGeneratorParams& params,
    AlgorithmInput& input,
    std::shared_ptr<AlgorithmBase> algorithm)
{
    std::string outFileName;
    outFileName += std::to_string(params.seed);
    outFileName += "O";
    outFileName += std::to_string(input.numObjects);
    outFileName += "S";
    outFileName += std::to_string(input.numStakeholders);
    outFileName += "-";
    outFileName += algorithm->name();
    outFileName += ".txt";

    std::filesystem::path outFilePath = outDir / outFileName;

    return outFilePath;
}
