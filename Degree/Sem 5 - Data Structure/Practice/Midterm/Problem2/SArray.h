#pragma once
#include <cstddef>
#include <iterator>
#include <cassert>

// Forward declaration of standalone iterator template
template<typename T>
class StridedIterator;

template<typename T>
class StridedArray
{
private:
    T* fElements;
    size_t fSize;
    size_t fStep;

public:
    using iterator = StridedIterator<T>;

    // Allocates fElements of size aSize, copies elements from aArray if non-null,
    // and stores aStep (asserts aStep >= 1)
    StridedArray(const T* aArray = nullptr, size_t aSize = 0, size_t aStep = 1) noexcept;
    ~StridedArray() noexcept;

    // Rule of Six: Disable copy semantics
    StridedArray(const StridedArray&) = delete;
    StridedArray& operator=(const StridedArray&) = delete;

    size_t size() const noexcept;
    size_t step() const noexcept;

    // Array indexers (use assert to check aIndex < fSize)
    T& operator[](size_t aIndex) noexcept;
    const T& operator[](size_t aIndex) const noexcept;

    iterator begin() const noexcept;
    iterator end() const noexcept;

    friend class StridedIterator<T>;
};

template<typename T>
class StridedIterator
{
private:
    const StridedArray<T>* fTarget;
    size_t fIndex;

public:
    using iterator_category = std::forward_iterator_tag;
    using value_type        = T;
    using difference_type   = std::ptrdiff_t;
    using pointer           = const T*;
    using reference         = const T&;

    StridedIterator(const StridedArray<T>* aTarget = nullptr, size_t aIndex = 0) noexcept;

    const T& operator*() const noexcept;
    StridedIterator& operator++() noexcept;
    StridedIterator operator++(int) noexcept;
    bool operator==(const StridedIterator& aOther) const noexcept;
};