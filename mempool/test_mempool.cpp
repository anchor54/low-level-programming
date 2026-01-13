#include "mempool.h"
#include "random_number_generator.h"
#include <iostream>

struct Order {
    int id;
    double price;
    int quantity;
    
    Order(int _id, double _price, int _quantity) : id(_id), price(_price), quantity(_quantity) {}
};

int main() {
    MemPool<Order> *mempool = new MemPool<Order>(100);

    for (int i = 0; i < 100; i++) {
        int id = randomInt(1, 100);
        double price = randomDouble(1.0, 100.0);
        int quantity = randomInt(1, 100);
        Order *order = mempool->allocate(id, price, quantity);
        
        if (order == nullptr) {
            std::cout << "Out of memory" << std::endl;
        } else {
            std::cout << "Allocated order with id: " << order->id << std::endl;
        }
    }
    return 0;
}