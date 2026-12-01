#pragma once

#include <vector>

#include "../../include/base/AlgorithmBase.h"
#include "../../include/base/AlgorithmInput.h"
#include "../../include/test/ValidationTest.h"

namespace CoreOut
{
void wrappedText(std::ostream& outStream, std::string_view text, size_t width, size_t indent);
void algorithms(std::ostream& outStream, const std::vector<std::shared_ptr<AlgorithmBase>>& algorithms);
void algorithmInput(std::ostream& outStream, const AlgorithmInput& input);
void testProgress(std::ostream& outStream, unsigned int currentSeed, unsigned int maxSeed);
void inputSummary(std::ostream& outStream, const AlgorithmInput& input);
void chosenObjects(std::ostream& outStream, const AlgorithmInput& input, const int* const chosenObjects);
void totalRating(std::ostream& outStream, const double totalRating);
void notSolvable(std::ostream& outStream);
void separator(std::ostream& outStream);
void validationTestResultShort(std::ostream& outStream, const ValidationTest::TestResult& result);
void validationTestResultDetailed(std::ostream& outStream, const ValidationTest::TestResult& result);
} // namespace ConsoleOutput
