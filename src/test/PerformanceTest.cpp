#include "../../include/test/PerformanceTest.h"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <iostream>
#include <string>
#include <string_view>

#include "../output/CoreOut.h"

void PerformanceTest::run()
{
    std::cout << "Benchmarking " << inputGenerator.maxSeed << " test cases.\n\n";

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

    std::filesystem::path outFilePath = outDir / outFileName;
    CsvWriter csvWriter(outFilePath.string(), csvFields);
    if (!csvWriter)
    {
        std::cerr << "File " << outFilePath << " cannot be created!\n ";
        return;
    }

    std::vector<long long> totalDurations(algorithms.size(), 0);

    AlgorithmInputGeneratorParams params;

    inputGenerator.reset();
    while (std::optional<AlgorithmInput> input = inputGenerator.nextInput(params))
    {
        int* result = new int[input->numStakeholders];

        CoreOut::testProgress(std::cout, params.seed, inputGenerator.maxSeed);
        std::cout << " ";
        CoreOut::inputSummary(std::cout, *input);
        std::cout << "\n";

        for (size_t i = 0; i < algorithms.size(); ++i)
        {
            std::shared_ptr<AlgorithmBase>& algorithm = algorithms[i];
            
            std::cout << "    ";
            std::cout << algorithm->name();
            std::cout << " => ";
            AlgorithmEnum algorithmEnum = algorithm->algorithmEnum();
            if (input->numObjects > numObjectCaps.at(algorithmEnum) ||
                input->numStakeholders > numStakeholderCaps.at(algorithmEnum))
            {
                std::cout << " => skipped\n";
                continue;
            }

            long long duration = benchmarkAlgorithm(*input, algorithm, result);

            double durationMs = (double)duration / 1000.0;
            std::cout << durationMs << " ms";
            std::cout << '\n';
            totalDurations[i] += duration;

            CsvData csvData = getCsvData(params, *input, algorithm, duration);
            csvWriter.writeData(csvData);
        }

        std::cout << "\n";

        delete[] result;

        std::next_permutation(&algorithms[0], &algorithms[0] + algorithms.size());
    }

    std::cout << '\n';
    std::cout << "Total Durations:\n";
    for (size_t i = 0; i < algorithms.size(); ++i)
    {
        std::shared_ptr<AlgorithmBase>& algorithm = algorithms[i];
        std::cout << algorithm->name();
        std::cout << " => ";
        double totalDurationMs = (double)totalDurations[i] / 1000.0;
        std::cout << totalDurationMs << " ms";
        std::cout << '\n';
    }

}

long long PerformanceTest::benchmarkAlgorithm(AlgorithmInput& input,
                                              std::shared_ptr<AlgorithmBase>& algorithm,
                                              int* const chosenObjects)
{
    auto start = std::chrono::steady_clock::now();
    algorithm->run(input, chosenObjects);
    auto end = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
}

CsvData PerformanceTest::getCsvData(AlgorithmInputGeneratorParams& params,
                                    AlgorithmInput& input,
                                    std::shared_ptr<AlgorithmBase>& algorithm,
                                    long long duration)
{
    std::unordered_map<std::string_view, std::string> csvData;
    csvData["algorithm"] = algorithm->name();
    csvData["numObjects"] = std::to_string(input.numObjects);
    csvData["numStakeholders"] = std::to_string(input.numStakeholders);
    csvData["time"] = std::to_string(duration);
    csvData["matrixSize"] = std::to_string(input.numObjects * input.numStakeholders);
    csvData["numInterests"] = std::to_string(input.numInterests);
    csvData["numInterestsPerStakeholder"] = std::to_string(static_cast<double>(input.numInterests) / input.numStakeholders);
    csvData["objectStakeholderRatio"] = std::to_string(input.numObjects / (double)input.numStakeholders);
    csvData["ratingDistribution"] = params.ratingDistribution->name();
    csvData["ratingQuantization"] = std::to_string(params.ratingQuantization);
    csvData["numInterestsRangeMin"] = std::to_string(params.numInterestsRange.first);
    csvData["numInterestsRangeMax"] = std::to_string(params.numInterestsRange.second);
    csvData["numInterestsDistribution"] = params.numInterestsDistribution->name();
    csvData["interestDistribution"] = std::to_string(params.interestDistribution);
    csvData["interestRatingCorrelation"] = std::to_string(params.interestRatingCorrelation);

    return csvData;
}
