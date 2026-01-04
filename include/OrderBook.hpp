#pragma once
#include "Limit.hpp"
#include <algorithm>
#include <cstdint>
#include <functional>
#include <map>
#include <iostream>

class OrderBook {
    private:
        std::map<int64_t, Limit*, std::greater<int64_t>> bids {};
        std::map<int64_t, Limit*> asks {};

    public:

    /**
     * Attempts to match the incoming order against the opposite side of the book.
     * Any remaining quantity is added to the book as a resting order.
     */
        void processOrder(Order* incoming) {
            // Ignore empty orders
            if (incoming->quantity == 0) {
                return;
            }

            if (incoming->isBuyOrder) {
                while (!asks.empty() && incoming->quantity > 0 && incoming->price >= asks.begin()->first) {
                    auto bestAskIt = asks.begin();
                    Limit* targetLimit = bestAskIt->second;

                    // Fill orders
                    while (incoming->quantity > 0 && targetLimit->head != nullptr) {
                        Order* restingOrder = targetLimit->head;
                        uint32_t matchQty = std::min(incoming->quantity, restingOrder->quantity);

                        incoming->quantity -= matchQty;
                        restingOrder->quantity -= matchQty;
                        targetLimit->totalQuantity -= matchQty;

                        std::cout << "TRADE: Order " << incoming->orderId << " matched with "
                                  << restingOrder->orderId << " for " << matchQty
                                  << " units at price " << restingOrder->price << std::endl;

                        if (restingOrder->quantity == 0) {
                            targetLimit->removeOrder(restingOrder);
                            delete restingOrder;
                        }
                    }

                    if (targetLimit->orderCount == 0) {
                        delete targetLimit;
                        asks.erase(bestAskIt);
                    }
                }

                if (incoming->quantity > 0) {
                    auto [it, inserted] = bids.try_emplace(incoming->price, nullptr);
                    if (inserted) {
                        it->second = new Limit(incoming-> price);
                    }
                    it->second->addOrder(incoming);
                }
            } else {
                while (!bids.empty() && incoming->quantity > 0 && incoming->price <= bids.begin()->first) {
                    auto bestBidIt = bids.begin();
                    Limit* targetLimit = bestBidIt->second;

                    while (incoming->quantity > 0 && targetLimit->head != nullptr) {
                        Order* restingOrder = targetLimit->head;
                        uint32_t matchQty = std::min(incoming->quantity, restingOrder->quantity);

                        incoming->quantity -= matchQty;
                        restingOrder->quantity -= matchQty;
                        targetLimit->totalQuantity -= matchQty;

                        std::cout << "TRADE: Order " << incoming->orderId << " matched with "
                                  << restingOrder->orderId << " for " << matchQty
                                  << " units at price " << restingOrder->price << std::endl;

                        if (restingOrder->quantity == 0) {
                            targetLimit->removeOrder(restingOrder);
                            delete restingOrder;
                        }
                    }

                    if (targetLimit->orderCount == 0) {
                        delete targetLimit;
                        bids.erase(bestBidIt);
                    }
                }

                if (incoming->quantity > 0) {
                    auto [it, inserted] = asks.try_emplace(incoming->price, nullptr);
                    if (inserted) {
                        it->second = new Limit(incoming-> price);
                    }
                    it->second->addOrder(incoming);
                }
            }

        }

        ~OrderBook() {
            for (auto& [price, limit] : bids) {
                delete limit;
            }
            for (auto& [price, limit] : asks) {
                delete limit;
            }
        }

};
