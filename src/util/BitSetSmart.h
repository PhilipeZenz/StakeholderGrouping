#pragma once

#include <assert.h>
#include <bit>

#include "BitSetBase.h"
#include "BitSetDynamic.h"
#include "BitSetStatic.h"

/// <summary>
/// A BitSet implementation that partially lives on the stack
/// but can be extended to the heap.
/// </summary>
/// <typeparam name="T">Number of bits stored on the stack.</typeparam>
template <int T> class BitSetSmart
{
  public:
    BitSetSmart(size_t capacity)
        : StackBitSet(capacity > BitSetStatic<T>::numBits ? BitSetStatic<T>::numBits : capacity)
        , HeapBitSet(capacity > BitSetStatic<T>::numBits ? capacity - BitSetStatic<T>::numBits : 0)
    {
    }

    BitSetSmart(const BitSetSmart& bitSet)
        : StackBitSet(bitSet.StackBitSet)
        , HeapBitSet(bitSet.HeapBitSet)
    {
    }

    BitSetSmart operator=(const BitSetSmart& bitSet) = delete;

    BitSetSmart(BitSetSmart&& bitSet) noexcept
        : StackBitSet(std::move(bitSet.StackBitSet))
        , HeapBitSet(std::move(bitSet.HeapBitSet))
    {
    }

    BitSetSmart operator=(BitSetSmart&& bitSet) = delete;

    ~BitSetSmart() {}

    int size() const { return StackBitSet.size() + HeapBitSet.size(); }

    int sizeAfterAdd(const BitSetSmart& other) const
    {
        return StackBitSet.sizeAfterAdd(other.StackBitSet) + HeapBitSet.sizeAfterAdd(other.HeapBitSet);
    }

    bool empty() const { return StackBitSet.empty() && HeapBitSet.empty(); }

    bool contains(const int value) const
    {
        return value < numStaticBits ? StackBitSet.contains(value) : HeapBitSet.contains(value - numStaticBits);
    }

    bool intersectsWith(const BitSetSmart& other) const
    {
        return StackBitSet.intersectsWith(other.StackBitSet) || HeapBitSet.intersectsWith(other.HeapBitSet);
    }

    bool subsetOf(const BitSetSmart& superSet) const
    {
        return StackBitSet.subsetOf(superSet.StackBitSet) && HeapBitSet.subsetOf(superSet.HeapBitSet);
    }

    bool supersetOf(const BitSetSmart& subSet) const
    {
        return StackBitSet.supersetOf(subSet.StackBitSet) && HeapBitSet.supersetOf(subSet.HeapBitSet);
    }

    int first() const
    {
        int first = StackBitSet.first();
        if (first == -1)
        {
            first = HeapBitSet.first() + numStaticBits;
        }
        return first;
    }

    void all(int* const data, const int outSize) const
    {
        assert(outSize == this->size());
        assert(outSize == StackBitSet.size() + HeapBitSet.size());
        int stackSize = StackBitSet.size();
        StackBitSet.all(data, stackSize);
        HeapBitSet.all(data + stackSize, outSize - stackSize);
        for (int i = stackSize; i < outSize; ++i)
        {
            data[i] += numStaticBits;
        }
    }

    void add(const int value)
    {
        if (value < numStaticBits)
        {
            StackBitSet.add(value);
        }
        else
        {
            HeapBitSet.add(value - numStaticBits);
        }
    }

    void add(const BitSetSmart& other)
    {
        StackBitSet.add(other.StackBitSet);
        HeapBitSet.add(other.HeapBitSet);
    }

    void remove(const BitSetSmart& other)
    {
        StackBitSet.remove(other.StackBitSet);
        HeapBitSet.remove(other.HeapBitSet);
    }

    void remove(const int value)
    {
        if (value < numStaticBits)
        {
            StackBitSet.remove(value);
        }
        else
        {
            HeapBitSet.remove(value - numStaticBits);
        }
    }

    void intersect(const BitSetSmart& other)
    {
        StackBitSet.intersect(other.StackBitSet);
        HeapBitSet.intersect(other.HeapBitSet);
    }

    void invert()
    {
        StackBitSet.invert();
        HeapBitSet.invert();
    }

    void clear()
    {
        StackBitSet.clear();
        HeapBitSet.clear();
    }

  private:
    BitSetStatic<T> StackBitSet;
    BitSetDynamic HeapBitSet;
    static constexpr int numStaticBits = static_cast<int>(BitSetStatic<T>::numBits);
};
