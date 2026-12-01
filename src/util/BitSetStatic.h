#pragma once

#include "BitSetBase.h"
#include <assert.h>
#include <bit>

/// <summary>
/// A static BitSet that lives entirely on the stack.
/// </summary>
/// <typeparam name="T">The number of bits in the BitSet.</typeparam>
template <int T> class BitSetStatic : public BitSetBase
{
  public:
    static constexpr size_t numBits = toNextMultipleOfWordSize(T);
    static constexpr size_t numWordsConst = numBits / bitsPerWord;

    BitSetStatic(size_t capacity)
        : BitSetBase(capacity)
    {
        wordPtr = &words[0];
    }

    BitSetStatic(const BitSetStatic& bitSet)
        : BitSetBase(bitSet)
    {
        wordPtr = &words[0];
        memcpy(wordPtr, bitSet.wordPtr, numWords * bytesPerWord);
    }

    BitSetStatic operator=(const BitSetStatic& bitSet) = delete;

    BitSetStatic(BitSetStatic&& bitSet) noexcept
        : BitSetBase(bitSet)
    {
        wordPtr = &words[0];
        memcpy(wordPtr, bitSet.wordPtr, numWords * bytesPerWord);
    }

    BitSetStatic operator=(BitSetStatic&& bitSet) = delete;
    ~BitSetStatic() {}

  private:
    Word words[numWordsConst] = {0};
};