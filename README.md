# CS 210 Portfolio: Corner Grocer Item Tracker

**Author:** Jean Gardy Theodore
**Course:** CS 210, Programming Languages (SNHU)
**Language:** C++ (Visual Studio)

## What is in this repository

- `main.cpp`: the menu, input validation, and program flow
- `GroceryTracker.h` and `GroceryTracker.cpp`: the class that loads, counts, looks up, and prints the items
- `CS210_Project_Three_Input_File.txt`: the day's purchase list (one item per line)
- `frequency.dat`: the backup file the program creates
- `CornerGrocer_Documentation.docx`: my design and functionality write-up

## Reflection

### Summarize the project and what problem it was solving.

Corner Grocer wanted to know how often each item is purchased so it could organize its produce section. The program reads a list of purchased items from a text file, counts how many times each one appears, and automatically writes the counts to a backup file, `frequency.dat`. A menu then lets the user look up one item's frequency, print every item with its count, or print a histogram that shows each count as a row of asterisks. I built the program around a `GroceryTracker` class that holds the data and does the work, and `main.cpp` only handles the menu.

### What did you do particularly well?

I kept the program organized around one class with a clear job. The public methods load the file, write the backup file, look up an item, and print the frequency list and histogram. The data stays private, so `main.cpp` cannot change the counts by accident. I used a `std::map`, which keeps the items sorted by name, so the output is alphabetical without any extra sorting code. I also handled problems instead of letting the program crash: a missing input file gives a clear message, the menu rejects anything that is not 1 to 4, and lookups ignore capitalization, so "peas", "PEAS", and "Peas" all match.

### Where could you enhance your code? How would these improvements make your code more efficient, secure, and so on?

- **Multi-word items:** the program reads one word at a time and capitalizes only the first letter, so an item like "green beans" would be split into two items. Reading each line with `getline` and capitalizing each word would handle those, and it would make the program more accurate on real store data.
- **Large histograms:** an item bought thousands of times would print a very long row of asterisks. A scale, such as one asterisk for every ten purchases, would keep the output readable.
- **Cleanup:** `GroceryTracker.cpp` has a stray `#pragma once` that belongs only in header files. The code also uses `endl`, which flushes the output every time, and `'\n'` is faster for larger outputs.
- **Reusable file names and testing:** the file names are fixed constants. Letting the user choose the input file, and adding a few unit tests for counting and case matching, would make the program easier to reuse and check.

### Which pieces of the code did you find most challenging to write, and how did you overcome this? What tools or resources are you adding to your support network?

The hardest part was designing the class so that `main.cpp` stayed small. I had to decide what belonged in the class and what belonged in the menu, and keep the user's input handling separate from the counting logic. Reading menu input safely was also tricky, because mixing `cin >>` and `getline` can leave a stray newline in the input. Reading every menu choice with `getline` and checking it avoided that problem. I worked through problems by testing small pieces, running the program in the Visual Studio debugger, and checking the C++ reference documentation for the `map` and file stream functions. I'm adding the Visual Studio debugger, cppreference.com, and my instructor and classmates to my support network.

### What skills from this project will be particularly transferable to other projects or course work?

Separating a program into a class and a main file is useful in any language. File input and output, validating user input, and handling errors without crashing apply to almost any program I write. Choosing the right data structure, here a map for counting, also carries over. Writing the design documentation taught me to explain my choices, which helps when working on a team.

### How did you make this program maintainable, readable, and adaptable?

Each file and method has a header comment that says what it does, and I used in-line comments and consistent names such as `LoadItems`, `WriteBackupFile`, and `GetItemFrequency`. Because the counting lives in `GroceryTracker`, changes to how items are counted or printed happen in one place without touching the menu. The class could also be reused with a different input file or user interface. Constants for the file names are defined at the top of `main.cpp`, so they are easy to find and change.
