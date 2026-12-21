// GroceryTracker.h
// Name: Jean Gardy Theodore
// Date: 12/13/26
// Declares the GroceryTracker class used by the Corner Grocer item-tracking program.

#ifndef GROCERYTRACKER_H
#define GROCERYTRACKER_H

#include <map>
#include <string>

class GroceryTracker {
public:
    // Reads every item from the input file and counts how often each appears.
    // Returns false if the file could not be opened.
    bool LoadItems(const std::string& inputFileName);

    // Writes every item and its frequency to the backup file (frequency.dat).
    // Returns false if the file could not be created.
    bool WriteBackupFile(const std::string& outputFileName) const;

    // Returns how many times the given item was purchased (0 if never).
    int GetItemFrequency(const std::string& item) const;

    // Menu option two: prints each item with its numeric frequency.
    void PrintFrequencies() const;

    // Menu option three: prints each item followed by one '*' per purchase.
    void PrintHistogram() const;

private:
    // Item name -> number of times purchased. A map keeps items sorted by name.
    std::map<std::string, int> itemCounts;

    // Makes lookups case-insensitive (e.g. "potatoes" -> "Potatoes").
    static std::string NormalizeItem(const std::string& item);
};

#endif
#pragma once
