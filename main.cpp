// main.cpp
// Name: Jean Gardy Theodore
// Date: 12/13/26
// Corner Grocer item-tracking program. Shows a menu that lets the user look up
// one item's frequency, list all frequencies, or view a histogram.

#include <iostream>
#include <limits>
#include <string>

#include "GroceryTracker.h"

using namespace std;

const string INPUT_FILE_NAME = "CS210_Project_Three_Input_File.txt";
const string BACKUP_FILE_NAME = "frequency.dat";

// Prints the menu choices.
void DisplayMenu() {
    cout << endl;
    cout << "===== Corner Grocer =====" << endl;
    cout << "1. Look up an item's frequency" << endl;
    cout << "2. Print all item frequencies" << endl;
    cout << "3. Print histogram" << endl;
    cout << "4. Exit" << endl;
    cout << "Enter your choice (1-4): ";
}

// Reads a menu choice and validates it. Returns 0 for invalid input.
int GetMenuChoice() {
    string line;
    if (!getline(cin, line)) {
        return 4;   // Input closed (end of file): exit cleanly.
    }
    if (line.size() == 1 && line[0] >= '1' && line[0] <= '4') {
        return line[0] - '0';
    }
    return 0;
}

int main() {
    GroceryTracker tracker;

    // Load the day's purchases; stop if the input file is missing.
    if (!tracker.LoadItems(INPUT_FILE_NAME)) {
        cout << "Error: could not open " << INPUT_FILE_NAME << "." << endl;
        cout << "Place it in the same folder as the program and run again." << endl;
        return 1;
    }

    // Create the backup file automatically at the start (no user input needed).
    if (!tracker.WriteBackupFile(BACKUP_FILE_NAME)) {
        cout << "Warning: could not create " << BACKUP_FILE_NAME << "." << endl;
    }

    int choice = 0;
    while (choice != 4) {
        DisplayMenu();
        choice = GetMenuChoice();
        cout << endl;

        if (choice == 1) {
            string item;
            cout << "Enter the item to look up: ";
            getline(cin, item);
            cout << item << " was purchased " << tracker.GetItemFrequency(item)
                << " time(s)." << endl;
        }
        else if (choice == 2) {
            tracker.PrintFrequencies();
        }
        else if (choice == 3) {
            tracker.PrintHistogram();
        }
        else if (choice == 4) {
            cout << "Goodbye!" << endl;
        }
        else {
            cout << "Invalid choice. Please enter a number from 1 to 4." << endl;
        }
    }

    return 0;
}
