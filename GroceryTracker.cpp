// GroceryTracker.cpp
// Name: Jean Gardy Theodore
// Date: 12/13/26
// Implements the GroceryTracker class.

#include "GroceryTracker.h"

#include <cctype>
#include <fstream>
#include <iostream>

using namespace std;

// Converts an item to "Capitalized" form so "PEAS", "peas" and "Peas" match.
string GroceryTracker::NormalizeItem(const string& item) {
    string normalized = item;
    for (size_t i = 0; i < normalized.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(normalized[i]);
        normalized[i] = static_cast<char>(i == 0 ? toupper(c) : tolower(c));
    }
    return normalized;
}

bool GroceryTracker::LoadItems(const string& inputFileName) {
    ifstream inFS(inputFileName);
    if (!inFS.is_open()) {
        return false;
    }

    itemCounts.clear();

    // Each word in the file is one purchased item; count every occurrence.
    string item;
    while (inFS >> item) {
        ++itemCounts[NormalizeItem(item)];
    }

    inFS.close();
    return true;
}

bool GroceryTracker::WriteBackupFile(const string& outputFileName) const {
    ofstream outFS(outputFileName);
    if (!outFS.is_open()) {
        return false;
    }

    // One "item count" pair per line, e.g. "Apples 3".
    for (map<string, int>::const_iterator it = itemCounts.begin(); it != itemCounts.end(); ++it) {
        outFS << it->first << " " << it->second << endl;
    }

    outFS.close();
    return true;
}

int GroceryTracker::GetItemFrequency(const string& item) const {
    map<string, int>::const_iterator it = itemCounts.find(NormalizeItem(item));
    if (it == itemCounts.end()) {
        return 0;   // Item was never purchased.
    }
    return it->second;
}

void GroceryTracker::PrintFrequencies() const {
    for (map<string, int>::const_iterator it = itemCounts.begin(); it != itemCounts.end(); ++it) {
        cout << it->first << " " << it->second << endl;
    }
}

void GroceryTracker::PrintHistogram() const {
    for (map<string, int>::const_iterator it = itemCounts.begin(); it != itemCounts.end(); ++it) {
        cout << it->first << " " << string(it->second, '*') << endl;
    }
}
