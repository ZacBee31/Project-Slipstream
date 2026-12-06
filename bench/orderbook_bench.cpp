#include <iostream>
#include "orderbook.h"
#include <vector>
#include <chrono>
#include <random>
#include <algorithm>
#include <memory>
#include <cstdint>
#include <numeric>
#include <iomanip>

using timeVector = std::vector<std::chrono::nanoseconds>;

std::vector<OrderPointer> GenerateRestingOrders(size_t amount)
{
    std::vector<OrderPointer> orders;
    orders.reserve(amount);
    for (size_t i = 0; i < amount; ++i)
    {
        orders.push_back(std::make_shared<Order>(OrderType::GoodTillCancel, i + 1, Side::Buy, 90 + (i % 10), 100));
    }

    return orders;
}

std::vector<OrderPointer> GenerateMixedOrders(size_t amount)
{
    std::mt19937 gen{42};
    std::uniform_int_distribution<int> priceGen{90, 110};
    std::uniform_int_distribution<int> quantGen{1, 20};
    std::vector<OrderPointer> orders;
    orders.reserve(amount);

    for (size_t i = 0; i < amount; ++i)
    {
        orders.push_back(std::make_shared<Order>(OrderType::GoodTillCancel, i + 1, (i % 2 == 0 ? Side::Buy : Side::Sell), priceGen(gen), quantGen(gen)));
    }

    return orders;
}


void WarmUp(const std::vector<OrderPointer>& orders)
{
    OrderBook ob;
    for (auto& order : orders)
    {
        ob.AddOrder(order);
    }
}

timeVector TimeAddOrders(const std::vector<OrderPointer>& orders)
{
    OrderBook ob;
    timeVector times;
    times.reserve(orders.size());
    for (const auto& order : orders)
    {
        const auto t0 = std::chrono::steady_clock::now();
        ob.AddOrder(order);
        const auto t1 = std::chrono::steady_clock::now();
        times.push_back(std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0));
    }
    return times;
}




int main()
{
    size_t numberOfOrders = 500'000;
    std::vector<OrderPointer> restingOrders = GenerateRestingOrders(numberOfOrders);
    std::vector<OrderPointer> matchingOrders = GenerateMixedOrders(numberOfOrders);
    std::cout << "generated" << std::endl;

    WarmUp(restingOrders);
    std::cout << "warmed up" << std::endl;
    timeVector restingOrderTimes = TimeAddOrders(restingOrders);
    std::ranges::sort(restingOrderTimes);
    std::cout << "p50: "  << restingOrderTimes[restingOrderTimes.size() / 2].count() << " ns" << std::endl;
    std::cout << "p99: "  << restingOrderTimes[restingOrderTimes.size() * 0.99].count() << " ns" << std::endl;
    std::cout << "p99.9: "  << restingOrderTimes[restingOrderTimes.size() * 0.999].count() << " ns" <<std::endl;



    return 0;
}