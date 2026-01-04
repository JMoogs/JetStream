#pragma once
#include <cstdint>

struct Order {
    // The order ID
    uint64_t orderId;
    // The price. We store prices as their representation in cents.
    int64_t price;
    // The quantity
    uint32_t quantity;
    // True for buy orders
    bool isBuyOrder;

    // The next order in the queue
    Order* next = nullptr;
    // The previous roder in the queue
    Order* prev = nullptr;

    public:
        Order(uint64_t id, int64_t p, uint32_t q, bool buy) : orderId(id), price(p), quantity(q), isBuyOrder(buy) {};
};
