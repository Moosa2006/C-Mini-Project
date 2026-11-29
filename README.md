# MetroPass — Smart Transit Card & Fare Engine

MetroPass is an interactive, console-based C++ application that simulates a campus shuttle and smart transit card fare system. Built strictly using core Object-Oriented Programming (OOP) principles, this project avoids the C++ Standard Template Library (STL) and templates to demonstrate manual heap memory management, raw pointers, hybrid inheritance, runtime polymorphism, custom exception handling, and random-access binary file I/O.

---

## Key Features

- **Dynamic Smart Card Issuance:** Issues Student (50% discount), Staff (30% discount), and Teaching Assistant Hybrid (60% discount) passes with runtime heap allocation for cardholder names.
- **Polymorphic Fare Calculation:** Dynamically computes trip fares at runtime through base-class pointers (`SmartCard*`) based on the passenger's pass tier.
- **Recursive Route Distance Engine:** Calculates travel distance across campus shuttle stations using recursive member functions.
- **Flexible Recharge Modes:** Supports standard recharges, promotional bonus recharges (function overloading), and operator-based credit additions (`operator+`).
- **Crash-Proof Input & Exception Handling:** Validates all user input to prevent `cin` stream failures, handles division-by-zero errors, aborts invalid object creation from within constructors, and uses nested `try-catch` blocks with exception rethrowing.
- **Random-Access Binary Storage:** Writes human-readable summaries to `receipt.txt` and performs $O(1)$ in-place balance updates on fixed-size binary records in `cards.dat` using `seekg`, `seekp`, `tellg`, and `tellp`.

---

## Class Architecture & Inheritance Hierarchy

```text
                       +----------------------+
                       |      SmartCard       |  (Abstract Virtual Base Class)
                       |  - char* holderName  |
                       |  - double balance    |
                       +----------+-----------+
                                  |
                  +---------------+---------------+
                  | (virtual)                     | (virtual)
                  v                               v
        +-------------------+           +-------------------+
        |    StudentCard    |           |     StaffCard     |
        |  (50% Discount)   |           |  (30% Discount)   |
        +---------+---------+           +---------+---------+
                  |                               |
                  +---------------+---------------+
                                  |
                                  v
                  +-------------------------------+
                  |     TeachingAssistantCard     |  (Diamond Problem Resolved)
                  |        (60% Discount)         |
                  +-------------------------------+
```

### Supporting Classes
- **`TransitException`**: Inherits from `std::exception` to provide custom error messages across the application.
- **`FareConfig`**: Demonstrates `const` objects, `const` member functions, and `volatile` member functions for read-only fare rates and simulated hardware gate sensors.
- **`Station`**: Represents individual shuttle stops stored in an array of objects (`Station route[4]`).
- **`CardFileRecord`**: Fixed-size `struct` used for byte-offset calculations in binary file storage.

---

## OOP Concepts Coverage

| Unit | Topic | Implementation in MetroPass |
| :--- | :--- | :--- |
| **1. Objects & Classes** | Arrays in Class & Arrays of Objects | `tripHistory[5]` inside `SmartCard`; `Station route[4]` in `main()` |
| | Static Members | `SmartCard::totalCards` and `SmartCard::getTotalCards()` |
| | Recursive Member Function | `SmartCard::calcDistanceRecursive(int stopsLeft)` |
| | `const` & `volatile` Functions | `FareConfig::getBaseRate() const` and `checkGateSensor() volatile` |
| | Pass by Value & Reference | `displayAuditByValue(CardFileRecord)` and `applyBonusByRef(SmartCard&, double)` |
| **2. Constructors & Destructors** | Default, Parameterized & Deep Copy | Overloaded `SmartCard` constructors with deep-copy heap allocation |
| | Dynamic Constructor & Destructor | `new char[strlen(name) + 1]` in constructor; `delete[] holderName` in destructor |
| | Member Operator Overloading | `operator+` (balance recharge) and `operator==` (ID comparison) |
| | `this` Pointer & Friend Function | `this->cardId` resolution; `friend ostream& operator<<` |
| **3. Inheritance** | Hybrid & Virtual Base Class | `StudentCard` and `StaffCard` virtually inherit `SmartCard` to resolve the Diamond Problem in `TeachingAssistantCard` |
| | Constructor Chaining & Overriding | Explicit base initializer lists and overridden `calculateFare()` methods |
| **4. Polymorphism** | Runtime Polymorphism & Abstract Class | `SmartCard* fleet[10]` invoking pure virtual `calculateFare() = 0` |
| | Virtual Destructor | `virtual ~SmartCard()` ensuring safe cleanup through base-class pointers |
| **5. Exception Handling** | Custom & Standard Exceptions | `TransitException : public std::exception` with multiple `catch` blocks |
| | Constructor & Nested Exceptions | Throwing on negative initial balance; nested `try-catch` with `throw;` rethrow in trip processing |
| | Division by Zero | Group fare split calculator validating against `0` passengers |
| **6. File Handling** | Text & Binary File Streams | `ofstream`/`ifstream` for `receipt.txt`; `fstream` (`ios::binary`) for `cards.dat` |
| | Random Access File Pointers | `seekg`, `tellg`, `seekp`, and `tellp` for in-place disk record updates |

---

## Prerequisites & Compilation

### Requirements
- Any standard C++ compiler (GCC / `g++`, Clang, or MSVC) supporting C++98 or newer.
- Standard headers only: `<iostream>`, `<fstream>`, `<cstring>`, `<exception>`.

### Build and Run

```bash
g++ -Wall MetroPass.cpp -o MetroPass
./MetroPass
```

On Windows (Command Prompt / PowerShell):

```bash
g++ -Wall MetroPass.cpp -o MetroPass.exe
MetroPass.exe
```

---

## Interactive Menu Guide

Once running, the terminal provides seven operations:

1. **Issue New Smart Card**: Create a Student, Staff, or TA Hybrid card. Entering a negative balance tests constructor exception handling.
2. **Take a Shuttle Trip**: Select start and destination stations (1–4) to test recursive distance calculation, polymorphic fare deduction, and nested exception rethrowing on insufficient balance.
3. **Recharge Card**: Add funds using standard recharge, overloaded 10% bonus recharge, or overloaded `operator+`.
4. **Split Group Fare Calculator**: Divide a group fare among passengers; entering `0` triggers the division-by-zero exception handler.
5. **View All Active Cards & Trip History**: Displays all issued cards using the overloaded `<<` operator along with recent trip fares.
6. **Save & Update Card in File**: Exports a text summary to `receipt.txt`, reads it back, writes binary records to `cards.dat`, and updates a selected record directly on disk via `seekg`/`seekp`.
7. **Exit & Clean Up Heap Memory**: Releases all dynamically allocated card objects via virtual destructors and terminates cleanly.

---

## Runtime Generated Files

- **`receipt.txt`**: Human-readable summary of all active smart cards generated via `ofstream`.
- **`cards.dat`**: Binary database storing fixed-size `CardFileRecord` structs for direct byte-offset reads and writes.
