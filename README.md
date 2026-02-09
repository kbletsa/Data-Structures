# Data Structures Performance Comparison

## Project Overview
This project implements and benchmarks five different data structures to store consecutive word pairs (bigrams) from a text file and track their frequency of occurrence. The primary goal is to compare the computational efficiency of each structure regarding **construction time** (insertion) and **search time** (retrieval).

## Implemented Data Structures
1.  **Unsorted Array:** Uses dynamic resizing and linear search.
2.  **Sorted Array:** Maintains order upon every insertion using binary search and shifting elements.
3.  **Binary Search Tree (BST):** A standard recursive implementation.
4.  **AVL Tree:** A self-balancing binary search tree to ensure $O(\log n)$ operations.
5.  **Hash Table:** Uses Open Addressing with Linear Probing and the `djb2` hash function.

## Key Features
* **Text Processing:** Reads an input file, cleans non-alphabetic characters, and identifies word pairs (e.g., "hello-world").
* **Performance Metrics:** Measures execution time using the C++ `chrono` library (high-precision clock) for both structure population and searching.
* **Randomized Search:** Generates a random subset of existing pairs (Set Q) to test search performance across all structures.
* **Output Analysis:** detailed logs of construction and search times are exported to `output.txt` for comparison.
