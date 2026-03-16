#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <functional>
#include <iostream>
#include <map>
#include <queue>
#include <string>
#include <vector>

using namespace std;

enum class Side;
struct Order;
struct MatchResult;
struct Trade;
struct OrderBook;
void printOrders(const deque<Order> &orders);
void printTrades(const std::vector<Trade> &trades);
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

struct MatchResult {
  vector<Trade> trades;
  uint32_t remainingQuantity;
};

struct OrderBook {
  std::map<uint64_t, deque<Order>, std::greater<uint64_t>> bids;
  std::map<uint64_t, deque<Order>> asks;
  std::vector<Trade> history;
  uint64_t id = 0;

  uint64_t voidGetId() { return id++; }

  void addOrder(Side side, uint64_t price, uint32_t quantity) {
    Order newOrder = {voidGetId(), side, price, quantity};
    
    MatchResult result = findTrades(newOrder);
    this->history.insert(history.end(), result.trades.begin(), result.trades.end());
    deque<Order> *orders;
    newOrder.quantity = result.remainingQuantity;
    if(newOrder.quantity == 0) return;
    if (side == Side::SELL) {
      orders = &this->asks[price];
    } else if (side == Side::BUY) {
      orders = &this->bids[price];
    }
    orders->push_back(newOrder);
  }

  MatchResult findTrades(Order order) {
    vector<Trade> trades;

    auto processMatches = [&](auto &ordersMap, bool isAsks) {
      for (auto &[price, queue] : ordersMap) {
        if (isAsks && order.price < price)
          break;
        if (!isAsks && order.price > price)
          break;

        for (auto &analysedOrder : queue) {
          if (order.quantity == 0)
            break;

          uint64_t buyId = (order.side == Side::BUY) ? order.id : analysedOrder.id;
          uint64_t sellId = (order.side == Side::BUY) ? analysedOrder.id : order.id;

          uint32_t tradeQty = std::min(order.quantity, analysedOrder.quantity);
          order.quantity -= tradeQty;
          analysedOrder.quantity -= tradeQty;

          trades.push_back({buyId, sellId, analysedOrder.price, tradeQty});
        }

        queue.erase(
            std::remove_if(queue.begin(), queue.end(),
                           [](const Order &o) { return o.quantity == 0; }),
            queue.end());
      }
    };

    if (order.side == Side::BUY) {
      processMatches(this->asks, true);
    } else {
      processMatches(this->bids, false);
    }

    return {trades, order.quantity};
  }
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
  for (const OrderOffer &orderOffer : orders) {
    mathysINStock->addOrder(orderOffer.side, orderOffer.price,
                            orderOffer.quantity);
  }

  std::cout << "\n=== REMAINING ORDERS ===\n";
  std::cout << "type" << "\t" << "price" << "\t" << "quantity";
  std::cout << "\n";
  for (auto asks : mathysINStock->asks) {
    deque<Order> queue = asks.second;
    printOrders(queue);
  }
  for (auto asks : mathysINStock->bids) {
    deque<Order> queue = asks.second;
    printOrders(queue);
  }
  
  std::cout << "\n=== TRADE HISTORY ===\n";
  printTrades(mathysINStock->history);
  
  return 0;
}

void printOrders(const deque<Order> &orders) {
  for (Order order : orders) {
    std::string sideStr = (order.side == Side::BUY) ? "BUY" : "SELL";
    std::cout << sideStr << "\t" << order.price << "\t" << order.quantity;
    std::cout << "\n";
  }
};

void printTrades(const std::vector<Trade>& trades) {
  std::cout << "buyId" << "\t" << "sellId" << "\t" << "price" << "\t" << "qty" << "\n";
  for (const auto& trade : trades) {
    std::cout << trade.buyOrderId << "\t" << trade.sellOrderId << "\t" 
              << trade.price << "\t" << trade.quantity << "\n";
  }
  std::cout << "====================\n\n";
};

void addOrder(OrderBook *orderBook, Side side, uint64_t price,
              uint32_t quantity) {
  orderBook->addOrder(side, price, quantity);
}
