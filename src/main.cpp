// #include "OrderBook.hpp"
#include "../include/OrderBook.hpp"
#include <chrono>
#include <iostream>
#include <random>
#include <vector>

int main() {
  OrderBook engine;

  const int num_orders = 10'000'000;

  std::mt19937 rng(678);
  std::uniform_int_distribution<int64_t> price_dist(9900, 10100);
  std::uniform_int_distribution<uint32_t> qty_dist(1, 100);
  std::uniform_int_distribution<int> side_dist(0, 1);

  std::cout << "Starting benchmark for " << num_orders << " orders..."
            << std::endl;

  // Start Timer
  auto start = std::chrono::high_resolution_clock::now();

  for (int i = 0; i < num_orders; ++i) {
    bool isBuy = side_dist(rng) == 0;
    int64_t price = price_dist(rng);
    uint32_t qty = qty_dist(rng);

    engine.processOrder(new Order(i, price, qty, isBuy));
  }

  // Stop Timer
  auto end = std::chrono::high_resolution_clock::now();
  auto duration =
      std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

  // Results
  double seconds = duration.count() / 1000.0;
  double ops_per_sec = num_orders / seconds;
  double ns_per_op = (duration.count() * 1000000.0) / num_orders;

  std::cout << "--- JetStream Benchmark Results ---" << std::endl;
  std::cout << "Total Time: " << seconds << "s" << std::endl;
  std::cout << "Throughput: " << ops_per_sec << " orders/sec" << std::endl;
  std::cout << "Avg Latency: " << ns_per_op << " ns/order" << std::endl;

  return 0;
}
