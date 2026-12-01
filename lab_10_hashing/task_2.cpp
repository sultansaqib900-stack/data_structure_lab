#include <iostream>
#include <iomanip>
#include <string>

// ============================================================================
// Data Structure Lab - Lab 10 (Hash Functions)
// Task 2: Library Book Management System (Linear Probing Hash Table)
// ============================================================================

class Book {
public:
    int bookID;
    std::string bookTitle;
    std::string authorName;
    bool isOccupied;

    Book() : bookID(-1), bookTitle(""), authorName(""), isOccupied(false) {}

    Book(int id, const std::string& title, const std::string& author)
        : bookID(id), bookTitle(title), authorName(author), isOccupied(true) {}
};

class BookHashTable {
private:
    static const int TABLE_SIZE = 10;
    Book table[TABLE_SIZE];

    int hashFunction(int bookID) const {
        return bookID % TABLE_SIZE;
    }

public:
    void insert(int bookID, const std::string& bookTitle, const std::string& authorName) {
        int hashIndex = hashFunction(bookID);
        int index = hashIndex;
        int probes = 0;

        while (table[index].isOccupied && probes < TABLE_SIZE) {
            index = (index + 1) % TABLE_SIZE;
            probes++;
        }

        if (probes == TABLE_SIZE) {
            std::cout << "Hash Table is full! Cannot insert Book ID " << bookID << ".\n";
            return;
        }

        table[index] = Book(bookID, bookTitle, authorName);

        if (probes == 0) {
            std::cout << "Inserted Book " << bookID << " (" << bookTitle
                      << ") at index " << index << " [Hash: " << hashIndex << "]\n";
        } else {
            std::cout << "Inserted Book " << bookID << " (" << bookTitle
                      << ") at index " << index << " [Hash: " << hashIndex
                      << ", Linear Probing steps: " << probes << "]\n";
        }
    }

    void display() const {
        std::cout << "\n--- Final Hash Table (Library Book Management) ---\n";
        std::cout << std::left << std::setw(8) << "Index"
                  << std::setw(10) << "Book ID"
                  << std::setw(26) << "Book Title"
                  << std::setw(18) << "Author Name" << "\n";
        std::cout << std::string(62, '-') << "\n";

        for (int i = 0; i < TABLE_SIZE; ++i) {
            std::cout << std::left << std::setw(8) << i;
            if (table[i].isOccupied) {
                std::cout << std::setw(10) << table[i].bookID
                          << std::setw(26) << table[i].bookTitle
                          << std::setw(18) << table[i].authorName << "\n";
            } else {
                std::cout << "[Empty]\n";
            }
        }
    }
};

int main() {
    std::cout << "==============================================================\n";
    std::cout << "       LIBRARY BOOK MANAGEMENT SYSTEM (HASHING)               \n";
    std::cout << "==============================================================\n\n";

    BookHashTable hashTable;

    hashTable.insert(301, "Data Structures", "Mark Allen");
    hashTable.insert(311, "C++ Programming", "Bjarne");
    hashTable.insert(321, "Database Systems", "Elmasri");
    hashTable.insert(305, "Computer Networks", "Tanenbaum");
    hashTable.insert(315, "Operating Systems", "Galvin");
    hashTable.insert(308, "Artificial Intelligence", "Russell");

    hashTable.display();

    return 0;
}
