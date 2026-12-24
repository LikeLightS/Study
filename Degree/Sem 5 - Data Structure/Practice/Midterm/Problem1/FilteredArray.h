#pragma once
#include <cstddef>
#include <functional>
#include <iterator>

// Forward declaration of iterator template for friend declaration
template<typename T, typename Predicate>
class FilteredArrayIterator;

template<typename T, typename Predicate = std::function<bool(const T&)>>
class FilteredArray
{
private:
    T* fElements;
    size_t fCapacity;
    Predicate fPredicate;

public:

    FilteredArray(size_t aCapacity = 0, Predicate aPredicate = [](const T&) { return true; }) noexcept;
    ~FilteredArray() noexcept;

    // Rule of Six: Copy semantics deleted
    FilteredArray(const FilteredArray&) = delete;
    FilteredArray& operator=(const FilteredArray&) = delete;

    size_t capacity() const noexcept;

    // Direct element indexing
    T& operator[](size_t aIndex) noexcept;
    const T& operator[](size_t aIndex) const noexcept;

    // Counts elements satisfying fPredicate
    size_t countValid() const noexcept;
};



// Standalone Iterator Class
template<typename T, typename Predicate = std::function<bool(const T&)>>
class FilteredArrayIterator
{
private:
    const FilteredArray<T, Predicate>* fTarget;
    size_t fIndex;

    // Helper: Advances fIndex until fTarget->fElements[fIndex] satisfies 
    // the predicate or reaches fTarget->fCapacity
    void advanceToValid() noexcept;

public:
    using iterator_category = std::forward_iterator_tag;
    using value_type        = T;
    using difference_type   = std::ptrdiff_t;
    using pointer           = const T*;
    using reference         = const T&;

    FilteredArrayIterator(const FilteredArray<T, Predicate>* aTarget = nullptr, size_t aStart = 0) noexcept;

    const T& operator*() const noexcept;
    FilteredArrayIterator& operator++() noexcept;
    FilteredArrayIterator operator++(int) noexcept;
    bool operator==(const FilteredArrayIterator& aOther) const noexcept;

    FilteredArrayIterator begin() const noexcept;
    FilteredArrayIterator end() const noexcept;
};