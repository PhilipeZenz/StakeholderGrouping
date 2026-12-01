#pragma once

#include <assert.h>
#include <utility>

#include "BitSetBase.h"

/// <summary>
/// A BitSet implementation that works completely on the heap.
/// </summary>
class BitSetDynamic : public BitSetBase
{
  public:

    BitSetDynamic(size_t capacity)
        : BitSetBase(capacity)
        , words(numWords > 0 ? new Word[numWords] : nullptr)
    {
        wordPtr = words;
        clear();
    }

    BitSetDynamic(const BitSetDynamic& bitSet)
        : BitSetBase(bitSet)
        , words(numWords > 0 ? new Word[numWords] : nullptr)
    {
        wordPtr = words;
        memcpy(wordPtr, bitSet.wordPtr, numWords * bytesPerWord);
    }

    BitSetDynamic operator=(const BitSetDynamic& bitSet) = delete;

    BitSetDynamic(BitSetDynamic&& bitSet) noexcept
        : BitSetBase(bitSet)
        , words(std::exchange(bitSet.words, nullptr))
    {
        wordPtr = words;
    }

    BitSetDynamic operator=(BitSetDynamic&& bitSet) = delete;

    ~BitSetDynamic() { delete[] words; }

  private:
    Word* words;
};