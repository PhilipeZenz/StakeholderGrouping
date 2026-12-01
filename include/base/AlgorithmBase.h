#pragma once

#include <functional>
#include <iostream>
#include <ostream>

#include "AlgorithmInput.h"
#include "AlgorithmEnum.h"
#include "../../src/util/ConsoleHelper.h"

#define OUTPUT(func, ...) output([&](std::ostream& s) { func(s, __VA_ARGS__); })

#define OUTPUT0(func) output([&](std::ostream& s) { func(s); })

#if defined(_DEBUG) || !defined(NDEBUG)
#define IFDEBUG(...) __VA_ARGS__
#define IFRELEASE(...)
#else
#define IFDEBUG(...) 
#define IFRELEASE(...) __VA_ARGS__
#endif

/// <summary>
/// Base class for all algorithm implementations.
/// </summary>
class AlgorithmBase
{
  public:
    virtual bool run(const AlgorithmInput& input, int* const chosenObjects) = 0;
    virtual const char* name() = 0;
    virtual AlgorithmEnum algorithmEnum() = 0;
    void enableOutput(std::ostream* pOutStream, bool pBreakOnOutput = false)
    {
        outputEnabled = true;
        outStream = pOutStream;
        breakOnOutput = pBreakOnOutput;
    }
    void disableOutput() { outputEnabled = false; }

  protected:
    void output(const std::function<void(std::ostream&)>& func) const
    {
        if constexpr (debug)
        {
            if (outputEnabled)
            {
                func(*outStream);
                if (breakOnOutput)
                {
                    waitForEnter();
                }
            }
        }
    }

  private:
    std::ostream* outStream = nullptr;
    bool outputEnabled = false;
    bool breakOnOutput = false;
#if defined(_DEBUG) || !defined(NDEBUG)
    inline static constexpr bool debug = true;
#else
    inline static constexpr bool debug = false;
#endif
};
