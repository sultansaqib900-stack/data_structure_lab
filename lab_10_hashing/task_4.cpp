#include <iostream>
#include <iomanip>
#include <string>

// ============================================================================
// Data Structure Lab - Lab 10 (Hash Functions)
// Task 4: Online Shopping Order Management System (Linear Probing Hash Table)
// ============================================================================

class Order {
public:
    int orderID;
    std::string customerName;
    std::string productName;
    bool isOccupied;

    Order() : orderID(-1), customerName(""), productName(""), isOccupied(false) {}

    Order(int id, const std::string& customer, const std::string& product)
        : orderID(id), customerName(customer), productName(product), isOccupied(true) {}
};

class OrderHashTable {
private:
    static const int TABLE_SIZE = 10;
    Order table[TABLE_SIZE];

    int hashFunction(int orderID) const {
        return orderID % TABLE_SIZE;
    }

public:
    void insert(int orderID, const std::string& customerName, const std::string& productName) {
        int hashIndex = hashFunction(orderID);
        int index = hashIndex;
        int probes = 0;

        while (table[index].isOccupied && probes < TABLE_SIZE) {
            index = (index + 1) % TABLE_SIZE;
            probes++;
        }

        if (probes == TABLE_SIZE) {
            std::cout << "Hash Table is full! Cannot insert Order ID " << orderID << ".\n";
            return;
        }

        table[index] = Order(orderID, customerName, productName);

        if (probes == 0) {
            std::cout << "Inserted Order " << orderID << " (" << customerName
                      << ") at index " << index << " [Hash: " << hashIndex << "]\n";
        } else {
            std::cout << "Inserted Order " << orderID << " (" << customerName
                      << ") at index " << index << " [Hash: " << hashIndex
                      << ", Linear Probing steps: " << probes << "]\n";
        }
    }

    void display() const {
        std::cout << "\n--- Final Hash Table (Online Shopping Order Management) ---\n";
        std::cout << std::left << std::setw(8) << "Index"
                  << std::setw(12) << "Order ID"
                  << std::setw(18) << "Customer Name"
                  << std::setw(16) << "Product Name" << "\n";
        std::cout << std::string(54, '-') << "\n";

        for (int i = 0; i < TABLE_SIZE; ++i) {
            std::cout << std::left << std::setw(8) << i;
            if (table[i].isOccupied) {
                std::cout << std::setw(12) << table[i].orderID
                          << std::setw(18) << table[i].customerName
                          << std::setw(16) << table[i].productName << "\n";
            } else {
                std::cout << "[Empty]\n";
            }
        }
    }
};

int main() {
    std::cout << "======================================================\n";
    std::cout << "   ONLINE SHOPPING ORDER MANAGEMENT SYSTEM (HASHING)  \n";
    std::cout << "======================================================\n\n";

    OrderHashTable hashTable;

    hashTable.insert(501, "Ali", "Laptop");
    hashTable.insert(511, "Ahmed", "Mobile");
    hashTable.insert(521, "Sara", "Headphones");
    hashTable.insert(506, "Bilal", "Keyboard");
    hashTable.insert(516, "Ayesha", "Mouse");
    hashTable.insert(526, "Hassan", "Monitor");
    hashTable.insert(508, "Fatima", "Printer");
    hashTable.insert(518, "Usman", "Tablet");

    hashTable.display();

    return 0;
}
