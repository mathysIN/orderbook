#include <cstdint>
#include <cstdio>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

enum class Side;
struct Order;
struct Trade;
struct OrderBook;
void printOrders(const deque<Order>& orders);
void addOrder(OrderBook *orderBook, Side side, uint64_t price,
              uint32_t quantity);

enum class Side { BUY, SELL };

struct OrderOffer {
  Side side;
  uint64_t price;
  uint32_t quantity;
};

struct Order {
  uint64_t id;
  Side side;
  uint64_t price;
  uint32_t quantity;
};

struct Trade {
  uint64_t buyOrderId;
  uint64_t sellOrderId;
  uint64_t price;
  uint64_t quantity;
};

struct OrderBook {
  std::map<uint64_t, deque<Order>> bids;
  std::map<uint64_t, deque<Order>> asks;
  uint64_t id = 0;

  uint64_t voidGetId() { return id++; }

  void addOrder(Side side, uint64_t price, uint32_t quantity) {
    Order newOrder = {voidGetId(), side, price, quantity};
    deque<Order> *orders;
    if (side == Side::SELL) {
      orders = &this->asks[price];
    } else if (side == Side::BUY) {
      orders = &this->bids[price];
    }
    orders->push_back(newOrder);
  }

  // void findTrade(Order order) {
  //   uint64_t index = 0;
  //   uint64_t foundPrice = 0;
  //   deque<Order> *orders;
  //   while (this->asks.size() < index) {
  //     orders = *this->asks[index];
  //   };
  // }
};

int main() {
  std::map<std::string, OrderBook> market;
  // mathysIN stock market
  OrderBook *mathysINStock = &market["min"];
  std::vector<OrderOffer> orders = {{Side::BUY, 50, 100},
                                    {Side::BUY, 49, 200},
                                    {Side::SELL, 48, 150},
                                    {Side::SELL, 51, 75},
                                    {Side::BUY, 52, 100}};
  for(const OrderOffer& orderOffer : orders)
  {
    mathysINStock->addOrder(orderOffer.side, orderOffer.price, orderOffer.quantity);
  }

  for(auto asks : mathysINStock->asks) {
    deque<Order> queue = asks.second;
    printOrders(queue);
  }
  for(auto asks : mathysINStock->bids) {
    deque<Order> queue = asks.second;
    printOrders(queue);
  }
  return 0;
}

void printOrders(const deque<Order>& orders) {
    std::cout << "type" << "\t" << "price" << "\t" << "quantity"; 
    std::cout << "\n";
    for(Order order : orders) {
      std::string sideStr = (order.side == Side::BUY) ? "BUY" : "SELL";
      std::cout << sideStr << "\t" << order.price << "\t" << order.quantity; 
      std::cout << "\n";
    }
};

void addOrder(OrderBook *orderBook, Side side, uint64_t price,
              uint32_t quantity) {
  orderBook->addOrder(side, price, quantity);
}
