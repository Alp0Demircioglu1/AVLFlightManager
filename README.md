Flight Management System using AVL Trees
Usage

Compile and run the program:

gcc flightsApp.c avltree.c -o flightsApp
./flightsApp


The program reads flight data from the input file, inserts records into an AVL Tree, and processes the requested operations while maintaining a balanced structure.

Purpose

This project simulates a flight information management system where flight records must be stored and accessed efficiently.
By using an AVL Tree, the system ensures balanced data storage, fast searching, and efficient updates even as the dataset grows.

Implementation

Flight data is read from an external dataset file and inserted into a self-balancing AVL Tree.
During insertion, the tree automatically performs rotations when necessary to maintain balance. This guarantees logarithmic-time search and insertion operations throughout the execution.

Data Structures and Modules

AVL Tree Module (avltree.c, avltree.h)
Implements the self-balancing binary search tree logic, including rotations and balancing operations.

Application Module (flightsApp.c)
Handles input reading, tree operations, and output processing.

Input Dataset (sampleData.txt)
Provides example flight records used during program execution.
