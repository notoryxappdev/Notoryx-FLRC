# Bounded Queue

`notoryx::flrc::BoundedQueue<T, Capacity>` is a fixed-capacity FIFO intended for packet handoff between radio callbacks and the main event loop.

## Guarantees

- Capacity is fixed at compile time.
- No heap allocation occurs in queue operations.
- Entries are returned in FIFO order.
- A push to a full queue returns `false`; existing entries are never overwritten.
- A pop from an empty queue returns `false`.
- Wraparound is handled without shifting entries.
- `clear()` resets the queue for reuse.

## Concurrency

The queue is **not thread-safe**. Do not call it concurrently from an ISR and a task, or from multiple tasks, without an external synchronization strategy. The eventual SX128x adapter must either serialize access or provide an ISR-safe queue implementation appropriate to its target RTOS and callback model.

## Example

```cpp
notoryx::flrc::BoundedQueue<Packet, 8> pending;
Packet packet{};

if (!pending.try_push(packet)) {
    // Apply an explicit backpressure/drop policy and increment a counter.
}

if (pending.try_pop(packet)) {
    // Process the oldest queued packet.
}
```

The queue deliberately does not choose a drop-oldest, retry, or packet-priority policy. Those decisions belong to the caller and should be observable through diagnostics.
