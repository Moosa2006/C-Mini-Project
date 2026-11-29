#include <iostream>
#include <fstream>
#include <cstring>
#include <exception>

using namespace std;

// ============================================================================
// UNIT 5c & 5d: Custom Exception Class inheriting from std::exception
// ============================================================================
class TransitException : public exception {
private:
    char errorMsg[120]; // Unit 1c: Array inside a class
public:
    TransitException(const char* msg) {
        strcpy(errorMsg, msg);
    }
    const char* what() const throw() {
        return errorMsg;
    }
};

// ============================================================================
// UNIT 1h & 2c: Const and Volatile Member Functions & Const Objects
// ============================================================================
class FareConfig {
private:
    const double baseRatePerStop;
    volatile bool gateSensorActive; // Simulates external hardware gate flag
public:
    FareConfig(double rate) : baseRatePerStop(rate), gateSensorActive(true) {}

    // Unit 1h: Const member function
    double getBaseRate() const {
        return baseRatePerStop;
    }

    // Unit 1h: Volatile member function
    bool checkGateSensor() volatile {
        return gateSensorActive;
    }
};

// ============================================================================
// UNIT 1d: Simple Class used for Array of Objects
// ============================================================================
class Station {
private:
    int stationCode;
    char stationName[30];
public:
    Station() : stationCode(0) {
        strcpy(stationName, "Unknown");
    }
    void setStation(int code, const char* name) {
        stationCode = code;
        strcpy(stationName, name);
    }
    void displayStation() const {
        cout << "[" << stationCode << "] " << stationName;
    }
};

// Struct used for fixed-size random access file operations (Unit 6e)
struct CardFileRecord {
    int id;
    double balance;
};

// ============================================================================
// UNIT 1, 2, 4: Abstract Base Class with Dynamic Memory, Recursion & Operators
// ============================================================================
class SmartCard {
protected:
    int cardId;
    char* holderName;          // Unit 2d: Dynamic memory pointer
    double balance;
    double tripHistory[5];     // Unit 1c: Array inside a class
    int tripCount;
    static int totalCards;     // Unit 1e: Static data member

public:
    // Unit 2a & 2b: Default Constructor
    SmartCard() : cardId(0), holderName(NULL), balance(0.0), tripCount(0) {
        for (int i = 0; i < 5; i++) tripHistory[i] = 0.0;
    }

    // Unit 2a, 2b, 2d, 2g, 5e: Dynamic Parameterized Constructor with Exception
    SmartCard(int id, const char* name, double initialBalance) {
        if (initialBalance < 0) {
            // Unit 5e: Throwing exception inside a constructor
            throw TransitException("Constructor Error: Initial balance cannot be negative!");
        }
        this->cardId = id;             // Unit 2g: 'this' pointer resolving naming conflict
        this->balance = initialBalance;
        this->tripCount = 0;
        for (int i = 0; i < 5; i++) tripHistory[i] = 0.0;

        // Unit 2d: Dynamic memory allocation
        this->holderName = new char[strlen(name) + 1];
        strcpy(this->holderName, name);

        totalCards++;
    }

    // Unit 2a: Deep Copy Constructor
    SmartCard(const SmartCard& other) {
        cardId = other.cardId;
        balance = other.balance;
        tripCount = other.tripCount;
        for (int i = 0; i < 5; i++) tripHistory[i] = other.tripHistory[i];

        if (other.holderName != NULL) {
            holderName = new char[strlen(other.holderName) + 1];
            strcpy(holderName, other.holderName);
        } else {
            holderName = NULL;
        }
        totalCards++;
    }

    // Unit 2e & 4e: Virtual Destructor
    virtual ~SmartCard() {
        delete[] holderName;
    }

    // Unit 1e: Static Member Function
    static int getTotalCards() {
        return totalCards;
    }

    // Unit 1f: Recursive Member Function (2.5 km per stop)
    double calcDistanceRecursive(int stopsLeft) const {
        if (stopsLeft <= 0) return 0.0;
        return 2.5 + calcDistanceRecursive(stopsLeft - 1);
    }

    // Unit 1g & 4a: Function Overloading (Member Functions)
    void recharge(double amount) {
        if (amount <= 0) throw TransitException("Recharge amount must be greater than 0!");
        balance += amount;
    }

    void recharge(double amount, double bonusPercent) {
        if (amount <= 0) throw TransitException("Recharge amount must be greater than 0!");
        double totalAdd = amount + (amount * bonusPercent / 100.0);
        balance += totalAdd;
    }

    // Unit 4d: Pure Virtual Function (Makes SmartCard an Abstract Class)
    virtual double calculateFare(int stops, double baseRate) const = 0;
    virtual const char* getCardType() const = 0;

    // Unit 1k: Data Abstraction & Encapsulation
    double processTrip(int stops, double baseRate) {
        double fare = calculateFare(stops, baseRate); // Unit 4c: Runtime polymorphism call
        if (balance < fare) {
            throw TransitException("Insufficient Balance! Please recharge your card.");
        }
        balance -= fare;
        if (tripCount < 5) {
            tripHistory[tripCount++] = fare;
        }
        return fare;
    }

    void showTripHistory() const {
        cout << "   Last " << tripCount << " Trip Fares: ";
        if (tripCount == 0) cout << "None";
        for (int i = 0; i < tripCount; i++) {
            cout << "Rs." << tripHistory[i] << " ";
        }
        cout << endl;
    }

    int getId() const { return cardId; }
    double getBalance() const { return balance; }
    void setBalance(double b) { balance = b; }

    // Unit 2f: Operator Overloading using Member Functions (+ and ==)
    SmartCard& operator+(double rechargeAmount) {
        this->balance += rechargeAmount;
        return *this;
    }

    bool operator==(const SmartCard& other) const {
        return this->cardId == other.cardId;
    }

    // Unit 2h & 4b: Friend Function & Non-Member Operator Overloading
    friend ostream& operator<<(ostream& out, const SmartCard& c);
};

// Unit 1i: Scope Resolution Operator
int SmartCard::totalCards = 0;

ostream& operator<<(ostream& out, const SmartCard& c) {
    out << "Card #" << c.cardId
        << " | Holder: " << (c.holderName ? c.holderName : "N/A")
        << " | Type: " << c.getCardType()
        << " | Balance: Rs." << c.balance;
    return out;
}

// ============================================================================
// UNIT 3a - 3g: Hybrid & Virtual Inheritance (Diamond Problem Resolved)
// ============================================================================
class StudentCard : virtual public SmartCard {
protected:
    double studentDiscount; // Unit 3g: Protected access control
public:
    StudentCard(int id, const char* name, double bal)
        : SmartCard(id, name, bal), studentDiscount(0.50) {}

    // Unit 3f: Function Overriding
    double calculateFare(int stops, double baseRate) const {
        return (stops * baseRate) * (1.0 - studentDiscount);
    }
    const char* getCardType() const { return "Student Pass (50% Off)"; }
};

class StaffCard : virtual public SmartCard {
protected:
    double staffDiscount;
public:
    StaffCard(int id, const char* name, double bal)
        : SmartCard(id, name, bal), staffDiscount(0.30) {}

    double calculateFare(int stops, double baseRate) const {
        return (stops * baseRate) * (1.0 - staffDiscount);
    }
    const char* getCardType() const { return "Staff Pass (30% Off)"; }
};

// Unit 3b, 3c, 3d, 3e: Multiple/Hybrid Inheritance with Virtual Base Class
class TeachingAssistantCard : public StudentCard, public StaffCard {
public:
    TeachingAssistantCard(int id, const char* name, double bal)
        : SmartCard(id, name, bal),
          StudentCard(id, name, bal),
          StaffCard(id, name, bal) {}

    double calculateFare(int stops, double baseRate) const {
        return (stops * baseRate) * 0.40; // 60% combined discount
    }
    const char* getCardType() const { return "TA Hybrid Pass (60% Off)"; }
};

// ============================================================================
// UNIT 1j: Passing Objects by Value and by Reference
// ============================================================================
void displayAuditByValue(CardFileRecord rec) {
    cout << "[Pass-by-Value Audit] Disk Record ID: " << rec.id
         << " | Balance: Rs." << rec.balance << endl;
}

void applyBonusByRef(SmartCard& card, double bonus) {
    card + bonus; // Uses overloaded member operator+
}

// ============================================================================
// SAFE INPUT HELPERS (Prevents cin infinite loop on invalid/text input)
// ============================================================================
int readIntSafe() {
    int val;
    cin >> val;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        throw TransitException("Invalid Input: Expected a whole number!");
    }
    cin.ignore(10000, '\n'); // Clear leftover newline for future getline() calls
    return val;
}

double readDoubleSafe() {
    double val;
    cin >> val;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        throw TransitException("Invalid Input: Expected a numeric amount!");
    }
    cin.ignore(10000, '\n');
    return val;
}

int findCardIndex(SmartCard* fleet[], int count, int searchId) {
    for (int i = 0; i < count; i++) {
        if (fleet[i] != NULL && fleet[i]->getId() == searchId) {
            return i;
        }
    }
    return -1;
}

// ============================================================================
// INTERACTIVE MAIN MENU
// ============================================================================
int main() {
    // Unit 2c & 1h: Const & Volatile objects
    const FareConfig config(10.0); // Rs. 10 per stop
    volatile FareConfig hardwareGate(10.0);

    if (!hardwareGate.checkGateSensor()) {
        cout << "Hardware Gate Sensor Offline!\n";
        return 1;
    }

    // Unit 1d: Array of Objects (4 Campus Shuttle Stations)
    Station route[4];
    route[0].setStation(1, "Main Gate");
    route[1].setStation(2, "Central Library");
    route[2].setStation(3, "Academic Block");
    route[3].setStation(4, "Hostel Complex");

    // Unit 4c: Base class pointer array for Runtime Polymorphism (max 10 cards)
    const int MAX_CARDS = 10;
    SmartCard* fleet[MAX_CARDS];
    for (int i = 0; i < MAX_CARDS; i++) fleet[i] = NULL;
    int activeCount = 0;

    int choice = 0;
    while (true) {
        cout << "\n=============================================\n";
        cout << "   METROPASS INTERACTIVE TRANSIT TERMINAL\n";
        cout << "=============================================\n";
        cout << "Route: ";
        for (int i = 0; i < 4; i++) {
            route[i].displayStation();
            if (i < 3) cout << " <-> ";
        }
        cout << "\nTotal Cards Issued (Static): " << SmartCard::getTotalCards() << "\n";
        cout << "---------------------------------------------\n";
        cout << "1. Issue New Smart Card (Dynamic Constructor)\n";
        cout << "2. Take a Shuttle Trip (Polymorphism & Recursion)\n";
        cout << "3. Recharge Card (Function & Operator Overloading)\n";
        cout << "4. Split Group Fare Calculator (Division-by-Zero Test)\n";
        cout << "5. View All Active Cards & Trip History\n";
        cout << "6. Save & Update Card in File (seekg / seekp Demo)\n";
        cout << "7. Exit & Clean Up Heap Memory\n";
        cout << "Enter choice: ";

        // Outer try-catch (Unit 5b, 5c, 5f)
        try {
            choice = readIntSafe();

            if (choice == 7) break;

            if (choice == 1) {
                if (activeCount >= MAX_CARDS) {
                    throw TransitException("Card registry is full!");
                }
                int id, type;
                char name[50];
                double bal;

                cout << "Enter Card ID (e.g., 101): ";
                id = readIntSafe();
                if (findCardIndex(fleet, activeCount, id) != -1) {
                    throw TransitException("Duplicate Card ID! Card already exists.");
                }

                cout << "Enter Holder Name (spaces allowed): ";
                cin.getline(name, 50);
                if (strlen(name) == 0) {
                    throw TransitException("Holder name cannot be empty!");
                }

                cout << "Select Card Type [1 = Student (50% off), 2 = Staff (30% off), 3 = TA Hybrid (60% off)]: ";
                type = readIntSafe();

                cout << "Enter Initial Balance (Rs.): ";
                bal = readDoubleSafe();

                // Constructor throws TransitException if bal < 0 (Unit 5e)
                if (type == 1)
                    fleet[activeCount] = new StudentCard(id, name, bal);
                else if (type == 2)
                    fleet[activeCount] = new StaffCard(id, name, bal);
                else if (type == 3)
                    fleet[activeCount] = new TeachingAssistantCard(id, name, bal);
                else
                    throw TransitException("Invalid Card Type selected!");

                cout << "Success! Issued -> " << *fleet[activeCount] << endl;
                activeCount++;
            }
            else if (choice == 2) {
                // Unit 5f: Nested try-catch with rethrowing
                try {
                    int id, startSt, endSt;
                    cout << "Enter Card ID: ";
                    id = readIntSafe();
                    int idx = findCardIndex(fleet, activeCount, id);
                    if (idx == -1) throw TransitException("Card ID not found!");

                    cout << "Enter Start Station (1-4): ";
                    startSt = readIntSafe();
                    cout << "Enter Destination Station (1-4): ";
                    endSt = readIntSafe();

                    if (startSt < 1 || startSt > 4 || endSt < 1 || endSt > 4 || startSt == endSt) {
                        throw TransitException("Invalid station selection!");
                    }

                    int stops = (startSt > endSt) ? (startSt - endSt) : (endSt - startSt);

                    // Unit 1f: Recursive distance calculation
                    double dist = fleet[idx]->calcDistanceRecursive(stops);
                    double charged = fleet[idx]->processTrip(stops, config.getBaseRate());

                    cout << "Trip Approved! Stops: " << stops
                         << " | Distance (Recursive): " << dist << " km"
                         << " | Fare Deducted: Rs." << charged
                         << " | Remaining Balance: Rs." << fleet[idx]->getBalance() << endl;
                }
                catch (TransitException& innerErr) {
                    cout << "[Inner Catch Log] Trip Failed: " << innerErr.what() << endl;
                    throw; // Unit 5f: Rethrow to outer catch
                }
            }
            else if (choice == 3) {
                int id, mode;
                double amt;
                cout << "Enter Card ID: ";
                id = readIntSafe();
                int idx = findCardIndex(fleet, activeCount, id);
                if (idx == -1) throw TransitException("Card ID not found!");

                cout << "Enter Recharge Amount (Rs.): ";
                amt = readDoubleSafe();
                cout << "Recharge Mode [1 = Standard, 2 = Festive 10% Bonus (Overloaded), 3 = Operator+]: ";
                mode = readIntSafe();

                if (mode == 1) {
                    fleet[idx]->recharge(amt);
                } else if (mode == 2) {
                    fleet[idx]->recharge(amt, 10.0);
                } else if (mode == 3) {
                    applyBonusByRef(*fleet[idx], amt);
                } else {
                    throw TransitException("Invalid recharge mode!");
                }
                cout << "Updated -> " << *fleet[idx] << endl;
            }
            else if (choice == 4) {
                // Unit 5a: Division by zero exception test
                double totalFare;
                int people;
                cout << "Enter Total Group Fare (Rs.): ";
                totalFare = readDoubleSafe();
                cout << "Enter Number of Passengers (enter 0 to test exception): ";
                people = readIntSafe();

                if (people == 0) {
                    throw TransitException("Division by Zero Error: Cannot divide fare by 0 passengers!");
                }
                cout << "Per-Passenger Split Fare: Rs." << (totalFare / people) << endl;
            }
            else if (choice == 5) {
                if (activeCount == 0) {
                    cout << "No cards issued yet.\n";
                } else {
                    for (int i = 0; i < activeCount; i++) {
                        cout << *fleet[i] << endl;
                        fleet[i]->showTripHistory();
                    }
                }
            }
            else if (choice == 6) {
                if (activeCount == 0) throw TransitException("Issue at least 1 card before file operations!");

                // Unit 6a: Write human-readable report using ofstream
                ofstream outTxt("receipt.txt");
                outTxt << "=== METROPASS SUMMARY ===\n";
                for (int i = 0; i < activeCount; i++) {
                    outTxt << *fleet[i] << "\n";
                }
                outTxt.close();

                // Unit 6b: Read back using ifstream
                cout << "\n--- Contents of receipt.txt (ifstream) ---\n";
                ifstream inTxt("receipt.txt");
                char line[150];
                while (inTxt.getline(line, 150)) {
                    cout << line << endl;
                }
                inTxt.close();

                // Unit 6c, 6d, 6e: Binary fstream with seekg, tellg, seekp, tellp
                fstream dbFile("cards.dat", ios::in | ios::out | ios::binary | ios::trunc);
                if (!dbFile) throw TransitException("Failed to open cards.dat!");

                for (int i = 0; i < activeCount; i++) {
                    CardFileRecord rec = { fleet[i]->getId(), fleet[i]->getBalance() };
                    dbFile.write((char*)&rec, sizeof(CardFileRecord));
                }

                int recordNum;
                double bonusAdd;
                cout << "\nSaved " << activeCount << " records to cards.dat.\n";
                cout << "Enter Record Position (1 to " << activeCount << ") to update in-place via seekp: ";
                recordNum = readIntSafe();

                if (recordNum < 1 || recordNum > activeCount) {
                    dbFile.close();
                    throw TransitException("Record position out of range!");
                }

                int byteOffset = (recordNum - 1) * sizeof(CardFileRecord);

                // Unit 6e: seekg & tellg
                dbFile.seekg(byteOffset, ios::beg);
                cout << "Read pointer (tellg) at byte: " << dbFile.tellg() << endl;

                CardFileRecord target;
                dbFile.read((char*)&target, sizeof(CardFileRecord));
                displayAuditByValue(target); // Unit 1j: Pass by value

                cout << "Enter Bonus Amount (Rs.) to add directly on disk: ";
                bonusAdd = readDoubleSafe();
                target.balance += bonusAdd;

                // Unit 6e: seekp & tellp
                dbFile.seekp(byteOffset, ios::beg);
                cout << "Write pointer (tellp) at byte: " << dbFile.tellp() << endl;
                dbFile.write((char*)&target, sizeof(CardFileRecord));

                // Sync back to RAM object as well
                fleet[recordNum - 1]->setBalance(target.balance);
                cout << "In-Place Disk Update Verified! New Balance: Rs." << target.balance << endl;
                dbFile.close();
            }
            else {
                cout << "Invalid option. Try 1-7.\n";
            }
        }
        catch (TransitException& te) {
            cout << "[TransitException Caught] " << te.what() << endl;
        }
        catch (exception& e) { // Unit 5b & 5c: Multiple catch blocks
            cout << "[Standard Exception Caught] " << e.what() << endl;
        }
    }

    // Unit 2e & 4e: Virtual destructors release all dynamic memory safely
    for (int i = 0; i < activeCount; i++) {
        delete fleet[i];
    }

    cout << "All heap memory freed via Virtual Destructors. Goodbye!\n";
    return 0;
}