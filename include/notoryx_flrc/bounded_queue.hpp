#pragma once

#include <array>
#include <cstddef>
#include <type_traits>
#include <utility>

namespace notoryx::flrc {

// Fixed-capacity FIFO for radio/event-loop handoff. It never allocates and
// never overwrites queued entries: try_push returns false when full.
// This type is intentionally not thread-safe; callers must serialize access.
template <typename T, std::size_t Capacity>
class BoundedQueue {
    static_assert(Capacity > 0, "BoundedQueue capacity must be greater than zero");
    static_assert(std::is_default_constructible<T>::value,
                  "BoundedQueue elements must be default constructible");
    static_assert(std::is_copy_assignable<T>::value,
                  "BoundedQueue elements must be copy assignable");

public:
    constexpr std::size_t capacity() const noexcept {
        return Capacity;
    }

    constexpr std::size_t size() const noexcept {
        return size_;
    }

    constexpr bool empty() const noexcept {
        return size_ == 0;
    }

    constexpr bool full() const noexcept {
        return size_ == Capacity;
    }

    bool try_push(const T& value) noexcept(
        std::is_nothrow_copy_assignable<T>::value) {
        if (full()) {
            return false;
        }
        entries_[tail_] = value;
        tail_ = increment(tail_);
        ++size_;
        return true;
    }

    bool try_pop(T& value) noexcept(
        std::is_nothrow_copy_assignable<T>::value) {
        if (empty()) {
            return false;
        }
        value = entries_[head_];
        head_ = increment(head_);
        --size_;
        return true;
    }

    void clear() noexcept {
        head_ = 0;
        tail_ = 0;
        size_ = 0;
    }

private:
    static constexpr std::size_t increment(std::size_t index) noexcept {
        return index + 1 == Capacity ? 0 : index + 1;
    }

    std::array<T, Capacity> entries_{};
    std::size_t head_{0};
    std::size_t tail_{0};
    std::size_t size_{0};
};

}  // namespace notoryx::flrc
