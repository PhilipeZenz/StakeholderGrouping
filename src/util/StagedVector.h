#pragma once

#include <utility>
#include <cassert>

/// <summary>
/// A vector-like collection with a staging area where newly added values
/// only come available after commit() was called. This allows adding new
/// values while iterating over the StagedVector.
/// </summary>
/// <typeparam name="T"></typeparam>
template <typename T> class StagedVector
{
  public:
    StagedVector(size_t capacity = 10)
        : currentCapacity(capacity)
        , currentSize(0)
        , committedSize(0)
        , removedOffset(0)
        , committedRemovedOffset(0)
        , reallocationRemovedOffset(0)
        , currentBuffer(nullptr) // Lazy initialisation brings performance boost.
                                 // We only reserve the memory once we know that we need it
        , committedBuffer(nullptr)
    {
        assert(capacity > 0);
        assert(!isInitialized());
    }

    StagedVector(const StagedVector&) = delete;
    StagedVector& operator=(const StagedVector&) = delete;

    ~StagedVector()
    {
        clearBuffers();
        ::operator delete[](currentBuffer);
    }

    T* begin() const { return committedBuffer + committedRemovedOffset; }
    T* end() const { return committedBuffer + committedSize; }
    T& operator[](size_t idx)
    {
        assert(isInitialized());
        assert(idx + committedRemovedOffset < committedSize && "access to non committed element!");
        return committedBuffer[idx + committedRemovedOffset];
    }
    inline size_t size() { return committedSize - committedRemovedOffset; }

    void remove(size_t idx)
    {
        assert(isInitialized());
        size_t deleteIdx = idx + committedRemovedOffset;
        assert(deleteIdx >= removedOffset);

        committedBuffer[deleteIdx].~T();
        if (deleteIdx > removedOffset)
        {
            ::new (&committedBuffer[deleteIdx]) T(std::move(committedBuffer[removedOffset]));
            committedBuffer[removedOffset].~T();
        }
        ++removedOffset;
        if (removedOffset - reallocationRemovedOffset > 1024)
        {
            reallocate(1);
        }
    }

    void push_back(T&& val)
    {
        if (!isInitialized())
        {
            init();
        }
        if (removedOffset > reallocationRemovedOffset)
        {
            ::new (&committedBuffer[removedOffset - 1]) T(std::move(val));
            --removedOffset;
        }
        else
        {
            assert(currentSize - reallocationRemovedOffset <= currentCapacity);
            if (currentSize - reallocationRemovedOffset == currentCapacity)
            {
                reallocate(2);
            }
            ::new (&currentBuffer[currentSize - reallocationRemovedOffset]) T(std::move(val));
            currentSize++;
        }
    }

    void commit()
    {
        if (!isInitialized())
        {
            return;
        }
        if (committedBuffer != currentBuffer)
        {
            // The previously commited data is still in the old
            // buffer after reallocate() has been called. First,
            // move it to the current buffer.
            moveElementsInRange(
                committedBuffer, currentBuffer, removedOffset, committedSize, reallocationRemovedOffset);
            ::operator delete[](committedBuffer);
            committedBuffer = currentBuffer;
        }

        currentSize -= reallocationRemovedOffset;
        removedOffset -= reallocationRemovedOffset;
        
        committedSize = currentSize;
        committedRemovedOffset = removedOffset;
        reallocationRemovedOffset = 0;
    }

    void clear()
    {
        clearBuffers();

        committedBuffer = currentBuffer;
        currentSize = committedSize = 0;
        removedOffset = committedRemovedOffset = 0;
        reallocationRemovedOffset = 0;
    }

  private:
    size_t currentCapacity;
    size_t currentSize;
    size_t committedSize;
    size_t removedOffset;
    size_t committedRemovedOffset;
    size_t reallocationRemovedOffset;
    T* currentBuffer;
    T* committedBuffer;

    void reallocate(size_t factor)
    {
        currentCapacity *= factor;

        size_t oldReallocOffset = reallocationRemovedOffset;
        size_t shrink = removedOffset - reallocationRemovedOffset;
        reallocationRemovedOffset += shrink;
        assert(currentCapacity >= shrink);
        currentCapacity -= shrink;

        if (currentCapacity == 0)
        {
            currentCapacity = 10;
        }

        T* newBuffer = static_cast<T*>(::operator new[](sizeof(T) * currentCapacity));

        // For now, only move the new non-commited data. The
        // rest is moved on commit().
        moveElementsInRange(
            currentBuffer,
            newBuffer,
            committedSize - oldReallocOffset,
            currentSize - oldReallocOffset,
            shrink);

        if (currentBuffer != committedBuffer)
        {
            ::operator delete[](currentBuffer);
        }
        currentBuffer = newBuffer;
    }

    void init()
    {
        currentBuffer = static_cast<T*>(::operator new[](sizeof(T) * currentCapacity));
        committedBuffer = currentBuffer;
    }

    inline bool isInitialized() {
        if (currentBuffer == nullptr)
        {
            assert(committedBuffer == nullptr);
            return false;
        }
        return true;
    }

    inline static void destructElementsInRange(T* buffer, size_t start, size_t end) {
        assert(end >= start);
        for (size_t i = start; i < end; ++i)
        {
            buffer[i].~T();
        }
    }

    inline static void moveElementsInRange(T* srcBuffer, T* dstBuffer, size_t srcStart, size_t srcEnd, size_t negativeDstOffset)
    {
        assert(srcEnd >= srcStart);
        for (size_t i = srcStart; i < srcEnd; ++i)
        {
            ::new (&dstBuffer[i - negativeDstOffset]) T(std::move(srcBuffer[i]));
            srcBuffer[i].~T();
        }
    }

    void clearBuffers() {
        if (!isInitialized())
        {
            return;
        }
        if (currentBuffer == committedBuffer)
        {
            // All data is being stored in the same buffer.
            destructElementsInRange(committedBuffer, removedOffset, currentSize);
        }
        else
        {
            // The commited data is stored in the committedBuffer,
            // only the uncommittedData in the currentBuffer.
            destructElementsInRange(committedBuffer, removedOffset, committedSize);
            ::operator delete[](committedBuffer);
            destructElementsInRange(
                currentBuffer, committedSize - reallocationRemovedOffset, currentSize - reallocationRemovedOffset);
        }
    }
};
