#pragma once

#include <assert.h>
#include <bit>
#include <cstring>

using Word = long long unsigned int;

/// <summary>
/// Base class for different BitSet implementations.
/// </summary>
class BitSetBase
{
  public:
    int size() const
    {
        int size = 0;
        for (size_t i = 0; i < numWords; ++i)
        {
            size += std::popcount(wordPtr[i]);
        }
        return size;
    }

    int sizeAfterAdd(const BitSetBase& other) const
    {
        assert(numWords == other.numWords);
        int sizeAfterAdd = 0;
        for (size_t i = 0; i < numWords; ++i)
        {
            sizeAfterAdd += std::popcount(wordPtr[i] | other.wordPtr[i]);
        }
        return sizeAfterAdd;
    }

    bool empty() const
    {
        for (size_t i = 0; i < numWords; ++i)
        {
            if (wordPtr[i])
            {
                return false;
            }
        }
        return true;
    }

    bool contains(const int value) const
    {
        int arrayIdx = value / bitsPerWord;
        int bitIdx = value % bitsPerWord;
        return wordPtr[arrayIdx] & (1ULL << bitIdx);
    }

    bool intersectsWith(const BitSetBase& other) const
    {
        assert(numWords == other.numWords);
        for (size_t i = 0; i < numWords; ++i)
        {
            if (wordPtr[i] & other.wordPtr[i])
            {
                return true;
            }
        }
        return false;
    }

    bool subsetOf(const BitSetBase& superSet) const
    {
        assert(numWords == superSet.numWords);
        for (size_t i = 0; i < numWords; ++i)
        {
            if (wordPtr[i] & ~(superSet.wordPtr[i]))
            {
                return false;
            }
        }
        return true;
    }

    bool supersetOf(const BitSetBase& subSet) const { return subSet.subsetOf(*this); }

    int first() const
    {
        for (size_t i = 0; i < numWords; ++i)
        {
            unsigned long long int a = wordPtr[i];
            if (a)
            {
                return static_cast<int>(i * bitsPerWord) + std::countr_zero(a);
            }
        }
        return -1;
    }

    void all(int* const dst, const int outSize) const
    {
        assert(outSize == this->size());
        int idx = 0;
        for (size_t i = 0; i < numWords; ++i)
        {
            unsigned long long int a = wordPtr[i];
            while (a)
            {
                assert(idx < outSize);
                dst[idx] = static_cast<int>(i * bitsPerWord) + std::countr_zero(a);
                a &= (a - 1);
                ++idx;
            }
        }
        assert(idx == outSize);
    }

    void add(const int value)
    {
        size_t arrayIdx = value / bitsPerWord;
        assert(arrayIdx < numWords);
        int bitIdx = value % bitsPerWord;
        wordPtr[arrayIdx] |= (1ULL << bitIdx);
    }

    void add(const BitSetBase& other)
    {
        assert(numWords == other.numWords);
        for (size_t i = 0; i < numWords; ++i)
        {
            wordPtr[i] |= other.wordPtr[i];
        }
    }

    void remove(const int value)
    {
        size_t arrayIdx = value / bitsPerWord;
        assert(arrayIdx < numWords);
        int bitIdx = value % bitsPerWord;
        wordPtr[arrayIdx] &= ~(1ULL << bitIdx);
    }

    void remove(const BitSetBase& other)
    {
        assert(numWords == other.numWords);
        for (size_t i = 0; i < numWords; ++i)
        {
            wordPtr[i] &= ~(wordPtr[i] & other.wordPtr[i]);
        }
    }

    void intersect(const BitSetBase& other)
    {
        assert(numWords == other.numWords);
        for (size_t i = 0; i < numWords; ++i)
        {
            wordPtr[i] &= other.wordPtr[i];
        }
    }

    void invert()
    {
        for (size_t i = 0; i < numWords; ++i)
        {
            wordPtr[i] = ~wordPtr[i];
        }
    }

    void clear()
    {
        if (wordPtr != nullptr)
        {
            memset(wordPtr, 0, bytesPerWord * numWords);
        }
    }

  protected:
    static constexpr size_t bytesPerWord = sizeof(Word);
    static constexpr size_t bitsPerWord = bytesPerWord * 8;

    BitSetBase(size_t capacity)
        : numWords(toNextMultipleOfWordSize(capacity) / bitsPerWord)
        , wordPtr(nullptr)
    {
    }

    BitSetBase(const BitSetBase& bitset)
        : numWords(bitset.numWords)
        , wordPtr(nullptr)
    {
    }

    const size_t numWords;

    // The responsibility to set this after the cache
    // has been provided is in the derived class
    Word* wordPtr;

    static constexpr size_t toNextMultipleOfWordSize(size_t capacity)
    {
        int mod = capacity % bitsPerWord;
        if (mod == 0)
        {
            return capacity;
        }
        return capacity + bitsPerWord - mod;
    }
};
