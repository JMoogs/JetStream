#pragma once
#include "Order.hpp"

struct Limit {
    int64_t price;
    uint32_t totalQuantity = 0;
    uint32_t orderCount = 0;

    Order* head = nullptr;
    Order* tail = nullptr;

    explicit Limit(int64_t p) : price(p) {}

    ~Limit() {
        Order* current = head;
        while (current != nullptr) {
            Order* next = current->next;
            delete current;
            current = next;
        }
    }

    /**
     * Adds an order to the limit
     */
    void addOrder(Order* order) {
        if (!head) {
            head = order;
            tail = order;
        } else {
            tail->next = order;
            order->prev = tail;
            tail = order;
        }
        totalQuantity += order->quantity;
        orderCount++;
    }

    /**
     * Removes an order from the limit
     */
    void removeOrder(Order* order) {
        if (order->prev) order->prev->next = order->next;
        if (order->next) order->next->prev = order->prev;

        if (order == head) head = order->next;
        if (order == tail) tail = order->prev;

        totalQuantity -= order->quantity;
        orderCount--;
    }
};
