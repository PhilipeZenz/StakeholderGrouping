#pragma once

#include <stdexcept>
#include <string>

#if defined(_DEBUG) || !defined(NDEBUG)
#define ALGORITHM_ASSERT(condition, message) AlgorithmAssertion::check(condition, message)
#else
#define ALGORITHM_ASSERT(condition, message)
#endif

/// <summary>
/// Call AlgorithmAssertion::check() in any algorithm implementation. Only
/// in debug mode, if the condition is not met, raises an exception that is
/// caught by the ValidationTest.
/// </summary>
class AlgorithmAssertion : public std::runtime_error
{
  public:
    static void check(bool condition, const std::string& message)
    {
        {
            if (!condition)
            {
                throw AlgorithmAssertion(message);
            }
        }
    }

  private:
    AlgorithmAssertion(const std::string& message)
        : std::runtime_error(message)
    {
    }
};
