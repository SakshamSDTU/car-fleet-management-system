#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>
#include <string>
using namespace std;

class Car {
public:
    int id;
    string name;
    string brand;
    double rentPerDay;
    bool available;

    Car(int id, string name, string brand, double rentPerDay, bool available)
        : id(id), name(name), brand(brand), rentPerDay(rentPerDay), available(available) {}

    string toString() {
        stringstream ss;
        ss << id << "," << name << "," << brand << "," << rentPerDay << "," << available;
        return ss.str();
    }
};

class CarFleet {
    vector<Car> cars;

public:
    void loadCars() {
        cars.clear();
        ifstream file("data/cars.txt");
        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string id, name, brand, rent, avail;
            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, brand, ',');
            getline(ss, rent, ',');
            getline(ss, avail, ',');
            cars.push_back(Car(stoi(id), name, brand, stod(rent), stoi(avail)));
        }
        file.close();
    }

    void saveCars() {
        ofstream file("data/cars.txt");
        for (auto &car : cars)
            file << car.toString() << "\n";
        file.close();
    }

    void displayCars(bool showAll = true) {
        cout << left << setw(5) << "ID" << setw(20) << "Car Name" << setw(15)
             << "Brand" << setw(12) << "Rent/Day" << setw(12) << "Status" << endl;
        cout << string(65, '-') << endl;

        for (auto &car : cars) {
            if (showAll || car.available) {
                cout << left << setw(5) << car.id
                     << setw(20) << car.name
                     << setw(15) << car.brand
                     << setw(12) << car.rentPerDay
                     << setw(12) << (car.available ? "Available" : "Rented")
                     << endl;
            }
        }
        cout << endl;
    }

    void addCar() {
        int id; string name, brand; double rent;
        cout << "Enter Car ID: "; cin >> id;
        cout << "Enter Car Name: "; cin.ignore(); getline(cin, name);
        cout << "Enter Brand: "; getline(cin, brand);
        cout << "Enter Rent per day: "; cin >> rent;
        cars.push_back(Car(id, name, brand, rent, true));
        saveCars();
        cout << "Car added successfully!\n";
    }

    void removeCar() {
        int id;
        cout << "Enter Car ID to remove: ";
        cin >> id;
        for (auto it = cars.begin(); it != cars.end(); ++it) {
            if (it->id == id) {
                cars.erase(it);
                saveCars();
                cout << "Car removed successfully!\n";
                return;
            }
        }
        cout << "Car not found!\n";
    }

    void updateCarRate() {
        int id; double newRate;
        cout << "Enter Car ID to update rate: ";
        cin >> id;
        cout << "Enter new rate: ";
        cin >> newRate;
        for (auto &car : cars) {
            if (car.id == id) {
                car.rentPerDay = newRate;
                saveCars();
                cout << "Rate updated successfully!\n";
                return;
            }
        }
        cout << "Car not found!\n";
    }

    void rentCar() {
        int id;
        cout << "Enter Car ID to rent: ";
        cin >> id;
        for (auto &car : cars) {
            if (car.id == id) {
                if (car.available) {
                    car.available = false;
                    saveCars();
                    cout << "\nYou have successfully rented the " << car.name << " (" << car.brand << ")!\n";
                    cout << "Rent per day: Rs." << fixed << setprecision(2) << car.rentPerDay << "\n";
                    cout << "Please remember to return the car on time.\n";
                } else {
                    cout << "Sorry, this car is already rented.\n";
                }
                return;
            }
        }
        cout << "Car not found!\n"; 
    }

    void returnCar() {
        int id;
        cout << "Enter Car ID to return: ";
        cin >> id;
        for (auto &car : cars) {
            if (car.id == id) {
                if (!car.available) {
                    int days;
                    cout << "For how many days did you rent the " << car.name << "? ";
                    cin >> days;

                    double totalAmount = days * car.rentPerDay;
                    car.available = true;
                    saveCars();

                    cout << "\nCar returned successfully!\n";
                    cout << "Car: " << car.name << " (" << car.brand << ")\n";
                    cout << "Rent per day: Rs." << fixed << setprecision(2) << car.rentPerDay << endl;
                    cout << "Total days: " << days << endl;
                    cout << "--------------------------------------\n";
                    cout << "Total Amount to Pay: Rs." << fixed << setprecision(2) << totalAmount << endl;
                    cout << "--------------------------------------\n";
                    cout << "Thank you for using our service!\n";
                } else {
                    cout << "This car was not rented.\n";
                }
                return;
            }
        }
        cout << "Car not found!\n";
    }
};

// Base Class
class User {
protected:
    string username;
    string password;
    string role;

public:
    User(string u, string p, string r) : username(u), password(p), role(r) {}
    virtual void menu(CarFleet &fleet) = 0; // pure virtual
    string getRole() { return role; }
    virtual ~User() {}
};

// Derived Class: Admin
class Admin : public User {
public:
    Admin(string u, string p) : User(u, p, "admin") {}
    void menu(CarFleet &fleet) override {
        int choice;
        do {
            cout << "\n===== ADMIN MENU =====\n";
            cout << "1. View All Cars\n2. Add Car\n3. Remove Car\n4. Update Car Rent\n5. Logout\n";
            cout << "Enter choice: ";
            cin >> choice;
            switch (choice) {
                case 1: fleet.displayCars(); break;
                case 2: fleet.addCar(); break;
                case 3: fleet.removeCar(); break;
                case 4: fleet.updateCarRate(); break;
                case 5: cout << "Logging out...\n"; break;
                default: cout << "Invalid choice!\n";
            }
        } while (choice != 5);
    }
};

// Derived Class: Customer
class Customer : public User {
public:
    Customer(string u, string p) : User(u, p, "customer") {}
    void menu(CarFleet &fleet) override {
        int choice;
        do {
            cout << "\n===== CUSTOMER MENU =====\n";
            cout << "1. View Available Cars\n2. Rent Car\n3. Return Car\n4. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;
            switch (choice) {
                case 1: fleet.displayCars(false); break;
                case 2: fleet.rentCar(); break;
                case 3: fleet.returnCar(); break;
                case 4: cout << "\nThank you for visiting! Have a great day.\n"; break;
                default: cout << "Invalid choice!\n";
            }
        } while (choice != 4);
    }
};

// Authentication System
class AuthSystem {
public:
    User* login() {
        string uname, pass;
        cout << "\n===== LOGIN =====\n";
        cout << "Username: "; cin >> uname;
        cout << "Password: "; cin >> pass;

        if (uname == "admin" && pass == "123") {
            cout << "\nWelcome Admin!\n";
            return new Admin(uname, pass);
        } 
        else if (uname == "cst" && pass == "123") {
            cout << "\nWelcome Customer!\n";
            return new Customer(uname, pass);
        } 
        else {
            cout << "Invalid credentials!\n";
            return nullptr;
        }
    }
};

// Main Function
int main() {
    CarFleet fleet;
    fleet.loadCars();
    AuthSystem auth;

    User* loggedIn = nullptr;
    while (!loggedIn)
        loggedIn = auth.login();

    loggedIn->menu(fleet);

    delete loggedIn;
    return 0;
}
