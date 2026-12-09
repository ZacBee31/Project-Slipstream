#include <iostream>
#include "orderbook.h"
#include "libslipstream_codec.h"


int main()
{
    OrderBook ob;
    const OrderID orderid = 1;
    std::cout << "here" << std::endl;
    ob.AddOrder(std::make_shared<Order>(OrderType::GoodTillCancel, orderid, Side::Buy, 100, 10));
    std::cout << "adding order of ID: " << orderid << std::endl;
    std::cout << "orderbook size after adding this order: " << ob.Size() << std::endl;

    ob.CancelOrder(orderid);
    std::cout << "Cancelling order of ID: " << orderid << std::endl;
    std::cout << "orderbook size after cancelling this order: " << ob.Size() << std::endl;

    return 0;

}


