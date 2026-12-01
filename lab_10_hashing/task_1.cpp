#include <iostream>
#include <iomanip>
#include <string>

// ============================================================================
// Data Structure Lab - Lab 10 (Hash Functions)
// Task 1: Hospital Patient Registration System (Linear Probing Hash Table)
// ============================================================================

class Patient {
public:
    int patientID;
    std::string patientName;
    std::string disease;
    bool isOccupied;

    Patient() : patientID(-1), patientName(""), disease(""), isOccupied(false) {}

    Patient(int id, const std::string& name, const std::string& dis)
        : patientID(id), patientName(name), disease(dis), isOccupied(true) {}
};

class PatientHashTable {
private:
    static const int TABLE_SIZE = 10;
    Patient table[TABLE_SIZE];

    int hashFunction(int patientID) const {
        return patientID % TABLE_SIZE;
    }

public:
    void insert(int patientID, const std::string& patientName, const std::string& disease) {
        int hashIndex = hashFunction(patientID);
        int index = hashIndex;
        int probes = 0;

        while (table[index].isOccupied && probes < TABLE_SIZE) {
            index = (index + 1) % TABLE_SIZE;
            probes++;
        }

        if (probes == TABLE_SIZE) {
            std::cout << "Hash Table is full! Cannot insert Patient ID " << patientID << ".\n";
            return;
        }

        table[index] = Patient(patientID, patientName, disease);

        if (probes == 0) {
            std::cout << "Inserted Patient " << patientID << " (" << patientName
                      << ") at index " << index << " [Hash: " << hashIndex << "]\n";
        } else {
            std::cout << "Inserted Patient " << patientID << " (" << patientName
                      << ") at index " << index << " [Hash: " << hashIndex
                      << ", Linear Probing steps: " << probes << "]\n";
        }
    }

    void display() const {
        std::cout << "\n--- Final Hash Table (Hospital Patient Registration) ---\n";
        std::cout << std::left << std::setw(8) << "Index"
                  << std::setw(14) << "Patient ID"
                  << std::setw(18) << "Patient Name"
                  << std::setw(16) << "Disease" << "\n";
        std::cout << std::string(56, '-') << "\n";

        for (int i = 0; i < TABLE_SIZE; ++i) {
            std::cout << std::left << std::setw(8) << i;
            if (table[i].isOccupied) {
                std::cout << std::setw(14) << table[i].patientID
                          << std::setw(18) << table[i].patientName
                          << std::setw(16) << table[i].disease << "\n";
            } else {
                std::cout << "[Empty]\n";
            }
        }
    }
};

int main() {
    std::cout << "========================================================\n";
    std::cout << "    HOSPITAL PATIENT REGISTRATION SYSTEM (HASHING)      \n";
    std::cout << "========================================================\n\n";

    PatientHashTable hashTable;

    hashTable.insert(201, "Ahmed", "Fever");
    hashTable.insert(211, "Sara", "Flu");
    hashTable.insert(221, "Ali", "Diabetes");
    hashTable.insert(205, "Hassan", "Allergy");
    hashTable.insert(215, "Ayesha", "Asthma");
    hashTable.insert(208, "Bilal", "Fever");

    hashTable.display();

    return 0;
}
