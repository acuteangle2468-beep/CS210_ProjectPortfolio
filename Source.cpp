#include <iostream>
#include <fstream>
#include <string>
#include <set>
#include <limits>
#include "GroceryItem.h"

using std::cin;
using std::cout;
using std::endl;

// Reads inventory.txt and returns a set of GroceryItem with frequencies
std::set<GroceryItem> readInventory(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) {
        throw std::runtime_error("Could not open input file: " + filename);
    }

    std::set<GroceryItem> items;
    std::string word;

    while (in >> word) {
        // Make a probe object with just the name
        GroceryItem probe(word);

        // See if it's already in the set
        auto it = items.find(probe);
        if (it != items.end()) {
            // Copy existing, remove, update, re-insert (set elements are const)
            GroceryItem existing(it->getName(), it->getQuantity());
            items.erase(it);
            existing.addItem();
            items.insert(existing);
        }
        else {
            // First occurrence
            GroceryItem first(word, 1);
            items.insert(first);
        }
    }
    return items;
}

// Writes the frequencies to frequency.dat (backup)
void writeBackup(const std::set<GroceryItem>& items,
    const std::string& outname = "frequency.dat") {
    std::ofstream out(outname);
    if (!out) {
        throw std::runtime_error("Could not write backup file: " + outname);
    }
    for (const auto& item : items) {
        out << item.getName() << ' ' << item.getQuantity() << '\n';
    }
}

// Menu helpers
void searchForItem(const std::set<GroceryItem>& items) {
    cout << "Enter the name of the item to search for:\n";
    std::string name;
    cin >> name;

    auto it = items.find(GroceryItem(name));
    if (it != items.end()) {
        cout << it->getName() << ' ' << it->getQuantity() << '\n';
    }
    else {
        cout << name << " 0\n";
    }
}

void displayAllFrequencies(const std::set<GroceryItem>& items) {
    for (const auto& item : items) {
        cout << item.getName() << ' ' << item.getQuantity() << '\n';
    }
}

void printHistogram(const std::set<GroceryItem>& items) {
    for (const auto& item : items) {
        cout << item.getName() << ' ';
        for (int i = 0; i < item.getQuantity(); ++i) cout << '*';
        cout << '\n';
    }
}

// Input-safe menu read
int readMenuChoice() {
    int choice;
    while (true) {
        if (cin >> choice && choice >= 1 && choice <= 4) return choice;
        cout << "Please enter a valid choice (1-4): ";
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

int main() {
    try {
        // 1) Build frequencies from input file each time program starts
        const std::string inputFile = "Inventory.txt"; // make sure this name matches your file
        auto items = readInventory(inputFile);

        // 2) Write backup file without user intervention
        writeBackup(items, "frequency.dat");

        // 3) Menu loop
        while (true) {
            cout << "\n1. Search for an item\n"
                << "2. Display all frequencies\n"
                << "3. Print histogram\n"
                << "4. Exit\n"
                << "Select choice: ";

            int choice = readMenuChoice();
            cout << '\n';

            if (choice == 1) {
                searchForItem(items);
            }
            else if (choice == 2) {
                displayAllFrequencies(items);
            }
            else if (choice == 3) {
                printHistogram(items);
            }
            else { // 4
                break;
            }
        }
    }
    catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
