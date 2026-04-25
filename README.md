# C++ OOP Personnel Management System 👥

A console-based application developed in C++ to manage personal records for different categories of individuals (Employees and Students). This project was built to demonstrate core Object-Oriented Programming (OOP) principles and standard C++ features.

## Technical Highlights
* **Language:** C++
* **OOP Concepts Used:**
  * **Inheritance:** Base class `Om` (Person) extended by derived classes `Angajat` (Employee) and `Student`.
  * **Polymorphism:** Utilizing `virtual` functions for reading and displaying data specific to each object type.
  * **Encapsulation:** Protecting class attributes using `protected` and `private` access modifiers.
* **Standard Template Library (STL):** Utilizing `std::list` for dynamic object storage and `<algorithm>` for data validation.
* **File I/O:** Reading from and writing to external text files using `ifstream` and `ofstream`.
* **Exception Handling:** Basic `try-catch` blocks for input validation (e.g., verifying 13-digit IDs and positive salary values).

## Features
* Add new records manually via the console or bulk import them from a text file.
* View all stored records on the screen or export them back to a file.
* Search for specific individuals by name.
* Alphabetical sorting of the database.
* Delete specific records dynamically from the list.

## How to Run
1. Compile the code using standard C++ compiler (e.g., GCC/G++):
   ```bash
   g++ main.cpp -o management_system
