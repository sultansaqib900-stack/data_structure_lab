#include <iostream>
#include <iomanip>
#include <string>

// ============================================================================
// Data Structure Lab - Lab 10 (Hash Functions)
// Task 3: University Course Registration System (Linear Probing Hash Table)
// ============================================================================

class Registration {
public:
    int registrationID;
    std::string studentName;
    std::string courseCode;
    bool isOccupied;

    Registration() : registrationID(-1), studentName(""), courseCode(""), isOccupied(false) {}

    Registration(int id, const std::string& name, const std::string& code)
        : registrationID(id), studentName(name), courseCode(code), isOccupied(true) {}
};

class RegistrationHashTable {
private:
    static const int TABLE_SIZE = 10;
    Registration table[TABLE_SIZE];

    int hashFunction(int registrationID) const {
        return registrationID % TABLE_SIZE;
    }

public:
    void insert(int registrationID, const std::string& studentName, const std::string& courseCode) {
        int hashIndex = hashFunction(registrationID);
        int index = hashIndex;
        int probes = 0;

        while (table[index].isOccupied && probes < TABLE_SIZE) {
            index = (index + 1) % TABLE_SIZE;
            probes++;
        }

        if (probes == TABLE_SIZE) {
            std::cout << "Hash Table is full! Cannot insert Registration ID " << registrationID << ".\n";
            return;
        }

        table[index] = Registration(registrationID, studentName, courseCode);

        if (probes == 0) {
            std::cout << "Inserted Registration " << registrationID << " (" << studentName
                      << ") at index " << index << " [Hash: " << hashIndex << "]\n";
        } else {
            std::cout << "Inserted Registration " << registrationID << " (" << studentName
                      << ") at index " << index << " [Hash: " << hashIndex
                      << ", Linear Probing steps: " << probes << "]\n";
        }
    }

    void display() const {
        std::cout << "\n--- Final Hash Table (University Course Registration) ---\n";
        std::cout << std::left << std::setw(8) << "Index"
                  << std::setw(18) << "Registration ID"
                  << std::setw(16) << "Student Name"
                  << std::setw(14) << "Course Code" << "\n";
        std::cout << std::string(56, '-') << "\n";

        for (int i = 0; i < TABLE_SIZE; ++i) {
            std::cout << std::left << std::setw(8) << i;
            if (table[i].isOccupied) {
                std::cout << std::setw(18) << table[i].registrationID
                          << std::setw(16) << table[i].studentName
                          << std::setw(14) << table[i].courseCode << "\n";
            } else {
                std::cout << "[Empty]\n";
            }
        }
    }
};

int main() {
    std::cout << "========================================================\n";
    std::cout << "    UNIVERSITY COURSE REGISTRATION SYSTEM (HASHING)     \n";
    std::cout << "========================================================\n\n";

    RegistrationHashTable hashTable;

    hashTable.insert(401, "Usman", "CS101");
    hashTable.insert(411, "Fatima", "AI201");
    hashTable.insert(421, "Hamza", "SE301");
    hashTable.insert(406, "Zain", "CS102");
    hashTable.insert(416, "Maryam", "AI202");
    hashTable.insert(426, "Hassan", "SE302");
    hashTable.insert(408, "Ayesha", "CS103");

    hashTable.display();

    return 0;
}
