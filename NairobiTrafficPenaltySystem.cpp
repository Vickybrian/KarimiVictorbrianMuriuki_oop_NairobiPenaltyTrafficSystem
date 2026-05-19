#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

// ============================================================
// BASE CLASS: Vehicle
// OOP Concept: Encapsulation - data is private/protected
//              Abstraction   - hides implementation details
// ============================================================
class Vehicle {
protected:
    // Protected so derived classes can access these directly
    string plate, owner, type;
    double fineMultiplier; // multiplier applied to base fine

public:
    // Constructor: initializes all vehicle attributes
    Vehicle(string p, string o, string t, double m)
        : plate(p), owner(o), type(t), fineMultiplier(m) {}

    // Virtual destructor: ensures derived class destructors are called
    // Important when deleting via a base class pointer
    virtual ~Vehicle() {}

    // Getters: provide controlled access to private data (encapsulation)
    string getPlate() { return plate; }
    string getType()  { return type;  }

    // Virtual function: allows polymorphism
    // Each derived class will override this with its own fine calculation
    virtual double calculateFine(double base) { return base * fineMultiplier; }

    // Virtual display: can be overridden by derived classes
    virtual void display() {
        cout << "  Plate: " << plate << " | Owner: " << owner << " | Type: " << type << endl;
    }
};

// ============================================================
// DERIVED CLASS: Motorcycle
// OOP Concept: Inheritance - inherits from Vehicle
//              Polymorphism - overrides calculateFine()
// ============================================================
class Motorcycle : public Vehicle {
public:
    // Calls base class constructor with type "Motorcycle" and 0.8 multiplier
    // Motorcycles get a 20% discount on fines
    Motorcycle(string p, string o)
        : Vehicle(p, o, "Motorcycle", 0.8) {}

    // Override: motorcycles pay 80% of the base fine
    double calculateFine(double base) override { return base * fineMultiplier; }
};

// ============================================================
// DERIVED CLASS: PrivateCar
// OOP Concept: Inheritance, Polymorphism
// ============================================================
class PrivateCar : public Vehicle {
public:
    // Multiplier of 1.0 means private cars pay the standard fine
    PrivateCar(string p, string o)
        : Vehicle(p, o, "Private Car", 1.0) {}

    // Override: private cars pay the full base fine
    double calculateFine(double base) override { return base * fineMultiplier; }
};

// ============================================================
// DERIVED CLASS: PSV (Public Service Vehicle)
// OOP Concept: Inheritance, Polymorphism
// ============================================================
class PSV : public Vehicle {
public:
    // Multiplier of 1.5 means PSVs pay 50% more (public safety responsibility)
    PSV(string p, string o)
        : Vehicle(p, o, "PSV", 1.5) {}

    // Override: PSVs pay 150% of the base fine
    double calculateFine(double base) override { return base * fineMultiplier; }
};

// ============================================================
// CLASS: Penalty
// OOP Concept: Encapsulation - groups related penalty data together
// ============================================================
class Penalty {
public:
    string violation; // type of traffic offence
    string date;      // date the penalty was issued
    double amount;    // actual fine amount after multiplier applied
    bool paid;        // whether the fine has been settled
    string paymentDate; // date the fine was paid

    // Constructor: sets up a new penalty record
    Penalty(string v, string d, double a)
        : violation(v), date(d), amount(a), paid(false), paymentDate("N/A") {}

    // Displays a single penalty record
    void display() {
        cout << fixed << setprecision(2);
        cout << "  " << violation << " | Ksh " << amount
             << " | Issued: " << date
             << " | " << (paid ? "PAID on " + paymentDate : "UNPAID") << endl;
    }
};

// ============================================================
// CLASS: Driver
// OOP Concept: Composition - Driver HAS-A Vehicle (not IS-A)
//              Encapsulation - data hidden behind methods
// ============================================================
class Driver {
    string license, name;
    Vehicle* vehicle;          // pointer to vehicle (composition)
    vector<Penalty> penalties; // list of all penalties issued to this driver

public:
    // Constructor: takes a pointer to a Vehicle object
    Driver(string l, string n, Vehicle* v)
        : license(l), name(n), vehicle(v) {}

    // Destructor: frees the vehicle from heap memory when driver is deleted
    ~Driver() { delete vehicle; }

    // Getters
    string getLicense()   { return license;   }
    string getName()      { return name;      }
    Vehicle* getVehicle() { return vehicle;   }
    vector<Penalty>& getPenalties() { return penalties; }

    // Issues a penalty to this driver
    // Polymorphism in action: calculateFine() behaves differently per vehicle type
    void addPenalty(string violation, double baseFine, string date) {
        double actual = vehicle->calculateFine(baseFine); // polymorphic call
        penalties.push_back(Penalty(violation, date, actual));
        cout << "\n  Penalty issued! Fine: Ksh " << fixed << setprecision(2) << actual << endl;
    }

    // Calculates total unpaid fines for this driver
    double totalUnpaid() {
        double total = 0;
        for (auto& p : penalties) if (!p.paid) total += p.amount;
        return total;
    }

    // Displays full driver profile including all penalties
    void display() {
        cout << "\n  Driver : " << name << " | License: " << license;
        vehicle->display(); // polymorphic call - displays correct vehicle type
        cout << "  Total Unpaid: Ksh " << fixed << setprecision(2) << totalUnpaid() << endl;
        for (auto& p : penalties) p.display(); // show all penalties
    }
};

// ============================================================
// FILE HANDLING: Save all driver records to a text file
// OOP Concept: Demonstrates file I/O in C++
// ============================================================
void saveToFile(vector<Driver*>& drivers) {
    ofstream file("records.txt"); // open file for writing
    for (auto& d : drivers) {
        // Write driver and vehicle info on one line
        file << d->getName() << "," << d->getLicense() << ","
             << d->getVehicle()->getType() << "," << d->getVehicle()->getPlate() << "\n";
        // Write each penalty below the driver
        for (auto& p : d->getPenalties())
            file << "  PENALTY: " << p.violation << " | Ksh "
                 << p.amount << " | " << p.date << " | "
                 << (p.paid ? "PAID" : "UNPAID") << "\n";
    }
    file.close(); // always close the file after writing
    cout << "\n  Records saved to records.txt" << endl;
}

// ============================================================
// HELPER: Search for a driver by license number
// Returns a pointer to the driver, or nullptr if not found
// ============================================================
Driver* findDriver(vector<Driver*>& drivers, string license) {
    for (auto& d : drivers) if (d->getLicense() == license) return d;
    return nullptr; // driver not found
}

// HELPER: Show violation options and return selected violation and fine
void violationMenu(string& v, double& fine) {
    cout << "\n  1. Speeding         - Ksh 3000"
         << "\n  2. No Seatbelt      - Ksh 1000"
         << "\n  3. Drunk Driving    - Ksh 10000"
         << "\n  4. Wrong Lane       - Ksh 2000"
         << "\n  5. No License       - Ksh 5000"
         << "\n  Choice: ";
    int c; cin >> c; cin.ignore();
    // Set violation name and base fine based on user choice
    switch(c) {
        case 1: v = "Speeding";      fine = 3000;  break;
        case 2: v = "No Seatbelt";   fine = 1000;  break;
        case 3: v = "Drunk Driving"; fine = 10000; break;
        case 4: v = "Wrong Lane";    fine = 2000;  break;
        case 5: v = "No License";    fine = 5000;  break;
        default: v = "General";      fine = 1000;  // fallback
    }
}

// ============================================================
// MAIN FUNCTION: Entry point, runs the main menu loop
// ============================================================
int main() {
    vector<Driver*> drivers; // stores all registered drivers on the heap
    int choice;

    cout << "\n====================================";
    cout << "\n  NAIROBI TRAFFIC PENALTY SYSTEM   ";
    cout << "\n====================================" << endl;

    while (true) {
        // Display main menu
        cout << "\n  1. Register Driver"
             << "\n  2. Issue Penalty"
             << "\n  3. View Driver Record"
             << "\n  4. View All Drivers"
             << "\n  5. Save to File"
             << "\n  6. Exit"
             << "\n  Choice: ";
        cin >> choice; cin.ignore();

        if (choice == 1) {
            // --- Register a new driver ---
            string license, name, plate, owner;
            int type;
            cout << "  Name: ";    getline(cin, name);
            cout << "  License: "; getline(cin, license);
            cout << "  Plate: ";   getline(cin, plate);
            cout << "  Owner: ";   getline(cin, owner);
            cout << "  Vehicle (1=Motorcycle, 2=PrivateCar, 3=PSV): ";
            cin >> type; cin.ignore();

            // Create correct vehicle type using inheritance (polymorphism)
            // 'new' allocates on heap - must be deleted later
            Vehicle* v = nullptr;
            if      (type == 1) v = new Motorcycle(plate, owner);
            else if (type == 2) v = new PrivateCar(plate, owner);
            else                v = new PSV(plate, owner);

            drivers.push_back(new Driver(license, name, v));
            cout << "\n  Driver registered!" << endl;

        } else if (choice == 2) {
            // --- Issue a penalty to an existing driver ---
            string license; cout << "  License: "; getline(cin, license);
            Driver* d = findDriver(drivers, license);
            if (!d) { cout << "\n  Driver not found." << endl; continue; }

            string violation, date; double fine;
            violationMenu(violation, fine);  // get violation details
            cout << "  Date (e.g. 2024-11-20): "; getline(cin, date);
            d->addPenalty(violation, fine, date); // fine auto-adjusted by vehicle type

        } else if (choice == 3) {
            // --- View a single driver's full record ---
            string license; cout << "  License: "; getline(cin, license);
            Driver* d = findDriver(drivers, license);
            if (!d) { cout << "\n  Driver not found." << endl; continue; }
            d->display();

        } else if (choice == 4) {
            // --- View all registered drivers ---
            if (drivers.empty()) { cout << "\n  No drivers registered." << endl; continue; }
            for (auto& d : drivers) d->display();

        } else if (choice == 5) {
            // --- Pay a fine for a driver ---
            string license; cout << "  License: "; getline(cin, license);
            Driver* d = findDriver(drivers, license);
            if (!d) { cout << "\n  Driver not found." << endl; continue; }

            // Build a separate list of only unpaid penalties with their real index
            auto& penalties = d->getPenalties();
            vector<int> unpaidIndexes; // stores actual index of each unpaid penalty

            cout << "\n  Unpaid Penalties for " << d->getName() << ":" << endl;
            for (int i = 0; i < penalties.size(); i++) {
                if (!penalties[i].paid) {
                    unpaidIndexes.push_back(i); // track real index
                    cout << "  " << unpaidIndexes.size() << ". "
                         << penalties[i].violation
                         << " | Ksh " << fixed << setprecision(2)
                         << penalties[i].amount << " | " << penalties[i].date << endl;
                }
            }

            // If no unpaid fines exist, notify and go back to menu
            if (unpaidIndexes.empty()) { cout << "\n  No unpaid fines." << endl; continue; }

            // User picks from the clean numbered list (1, 2, 3...)
            cout << "  Enter penalty number to mark as paid: ";
            int pChoice; cin >> pChoice; cin.ignore();
            if (pChoice < 1 || pChoice > unpaidIndexes.size()) {
                cout << "\n  Invalid choice." << endl; continue;
            }

            // Map user choice back to the real penalty index
            int realIndex = unpaidIndexes[pChoice-1];

            // Ask for payment date
            string payDate;
            cout << "  Enter Payment Date (e.g. 2024-11-20): "; getline(cin, payDate);

            // Mark correct penalty as paid and record payment date
            penalties[realIndex].paid = true;
            penalties[realIndex].paymentDate = payDate;
            cout << "\n  [PAID] " << penalties[realIndex].violation
                 << " fine of Ksh " << penalties[realIndex].amount << " marked as paid."
                 << "\n  Remaining unpaid: Ksh " << fixed << setprecision(2)
                 << d->totalUnpaid() << endl;

        } else if (choice == 6) {
            // --- Save all records to file ---
            saveToFile(drivers);

        } else if (choice == 7) {
            // --- Exit and auto-save ---
            saveToFile(drivers);
            cout << "\n  Goodbye!\n" << endl;
            break; // exit the while loop
        }
    }

    // Free all heap memory before program ends (good practice)
    for (auto& d : drivers) delete d;
    return 0;
}
