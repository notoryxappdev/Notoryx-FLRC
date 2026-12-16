#include "notoryx_flrc/bounded_queue.hpp"

#include <cstdlib>
#include <iostream>

namespace {
int failures = 0;

void expect(bool condition, const char* name) {
    if (!condition) {
        std::cerr << "FAIL: " << name << '\n';
        ++failures;
    }
}

void test_empty_and_capacity() {
    notoryx::flrc::BoundedQueue<int, 3> queue;
    expect(queue.capacity() == 3, "capacity reported");
    expect(queue.size() == 0, "new queue is empty");
    expect(queue.empty(), "empty state reported");
    expect(!queue.full(), "new queue not full");

    int value = 0;
    expect(!queue.try_pop(value), "pop from empty queue rejected");
}

void test_fifo_order_and_full_behavior() {
    notoryx::flrc::BoundedQueue<int, 3> queue;
    expect(queue.try_push(10), "first push succeeds");
    expect(queue.try_push(20), "second push succeeds");
    expect(queue.try_push(30), "third push succeeds");
    expect(queue.full(), "queue reports full");
    expect(queue.size() == 3, "full queue size correct");
    expect(!queue.try_push(40), "overflow rejected without overwriting");

    int value = 0;
    expect(queue.try_pop(value) && value == 10, "first item pops in FIFO order");
    expect(queue.try_pop(value) && value == 20, "second item pops in FIFO order");
    expect(queue.try_pop(value) && value == 30, "third item pops in FIFO order");
    expect(queue.empty(), "queue empty after draining");
}

void test_wraparound() {
    notoryx::flrc::BoundedQueue<int, 3> queue;
    int value = 0;
    queue.try_push(1);
    queue.try_push(2);
    queue.try_pop(value);
    expect(value == 1, "first item removed before wraparound");
    queue.try_push(3);
    queue.try_push(4);
    expect(queue.full(), "queue can fill after head and tail wrap");
    expect(queue.try_pop(value) && value == 2, "wrapped FIFO item 2");
    expect(queue.try_pop(value) && value == 3, "wrapped FIFO item 3");
    expect(queue.try_pop(value) && value == 4, "wrapped FIFO item 4");
}

void test_clear() {
    notoryx::flrc::BoundedQueue<int, 2> queue;
    queue.try_push(5);
    queue.try_push(6);
    queue.clear();
    expect(queue.empty(), "clear resets queue size");
    expect(queue.try_push(7), "queue reusable after clear");
    int value = 0;
    expect(queue.try_pop(value) && value == 7, "post-clear value is correct");
}

}  // namespace

int main() {
    test_empty_and_capacity();
    test_fifo_order_and_full_behavior();
    test_wraparound();
    test_clear();

    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\n";
        return EXIT_FAILURE;
    }
    std::cout << "All bounded queue tests passed\n";
    return EXIT_SUCCESS;
}
