#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>

using namespace std;

const int TOTAL_CARS = 25;
const int TOTAL_COMPANIES = 5;
const string ADMIN_PASSWORD = "admin123";
const double FINE_PERCENT = 20;

struct Car {
    int id;
    string brand;
    string model;
    double rentPerDay;
    bool isAvailable;
};

string companies[TOTAL_COMPANIES] = {
    "Toyota", "Honda", "Suzuki", "Hyundai", "Kia"
};

int getInt(string message) {
    int value;
    while (true) {
        cout << message;
        if (cin >> value) {
            cin.ignore(1000, '\n');
            return value;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input. Please enter a number.\n";
    }
}

int findCar(Car cars[], int size, int id) {
    for (int i = 0; i < size; i++) {
        if (cars[i].id == id) {
            return i;
        }
    }
    return -1;
}

void saveAvailability(Car cars[], int size) {
    ofstream file("availability.txt");
    if (!file) {
        cout << "Could not save car availability.\n";
        return;
    }
    for (int i = 0; i < size; i++) {
        file << cars[i].id << " " << cars[i].isAvailable << endl;
    }
    file.close();
}

void loadAvailability(Car cars[], int size) {
    ifstream file("availability.txt");
    if (!file) {
        return;
    }
    int id, status;
    while (file >> id >> status) {
        int index = findCar(cars, size, id);
        if (index != -1) {
            cars[index].isAvailable = (status == 1);
        }
    }
    file.close();
}

double getDiscountPercent(int days) {
    if (days >= 14) {
        return 15;
    }
    else if (days >= 7) {
        return 10;
    }
    return 0;
}

double calculateFine(double rentPerDay, int lateDays) {
    return rentPerDay * FINE_PERCENT / 100 * lateDays;
}

bool adminLogin() {
    string password;
    for (int attempt = 1; attempt <= 3; attempt++) {
        cout << "\nEnter admin password: ";
        getline(cin, password);

        if (password == ADMIN_PASSWORD) {
            cout << "Login successful.\n";
            return true;
        }
        cout << "Wrong password. Attempts left: " << 3 - attempt << endl;
    }
    cout << "Access denied.\n";
    return false;
}

void printHeader() {
    cout << "\n------------------------- CAR LIST -------------------------\n";
    cout << left
        << setw(5) << "ID"
        << setw(15) << "Company"
        << setw(15) << "Model"
        << setw(15) << "Rent/Day"
        << "Status" << endl;
    cout << "------------------------------------------------------------\n";
}

void printCar(Car& car) {
    cout << left
        << setw(5) << car.id
        << setw(15) << car.brand
        << setw(15) << car.model
        << setw(15) << car.rentPerDay;

    if (car.isAvailable) {
        cout << "Available";
    }
    else {
        cout << "Rented";
    }
    cout << endl;
}

void showCars(Car cars[], int size) {
    printHeader();
    for (int i = 0; i < size; i++) {
        printCar(cars[i]);
    }
}

void showCarsByCompany(Car cars[], int size) {
    cout << "\n------- Select Company -------\n";
    for (int i = 0; i < TOTAL_COMPANIES; i++) {
        cout << i + 1 << ". " << companies[i] << endl;
    }

    int choice = getInt("Enter company number: ");
    if (choice < 1 || choice > TOTAL_COMPANIES) {
        cout << "\nInvalid company number.\n";
        return;
    }

    string selected = companies[choice - 1];
    printHeader();
    for (int i = 0; i < size; i++) {
        if (cars[i].brand == selected) {
            printCar(cars[i]);
        }
    }
}

void showCarsSortedByPrice(Car cars[], int size) {
    Car sorted[TOTAL_CARS];
    for (int i = 0; i < size; i++) {
        sorted[i] = cars[i];
    }

    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (sorted[j].rentPerDay > sorted[j + 1].rentPerDay) {
                Car temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }

    cout << "\n(Sorted by rent: lowest to highest)";
    printHeader();
    for (int i = 0; i < size; i++) {
        printCar(sorted[i]);
    }
}

void saveRental(string name, string phone, Car& car, int days, double total) {
    ofstream file("rentals.txt", ios::app);
    if (!file) {
        cout << "Could not save the rental record.\n";
        return;
    }
    file << name << "," << phone << "," << car.brand << " " << car.model
        << "," << days << "," << total << endl;
    file.close();
}

void rentCar(Car cars[], int size) {
    showCars(cars, size);

    int id = getInt("\nEnter car ID to rent: ");
    int index = findCar(cars, size, id);

    if (index == -1) {
        cout << "\nCar not found.\n";
        return;
    }
    if (!cars[index].isAvailable) {
        cout << "\nSorry, this car is already rented.\n";
        return;
    }

    int days = getInt("Enter number of rental days: ");
    if (days <= 0) {
        cout << "\nDays must be greater than 0.\n";
        return;
    }

    string name, phone;
    cout << "Enter customer name: ";
    getline(cin, name);
    cout << "Enter phone number: ";
    getline(cin, phone);

    double subtotal = cars[index].rentPerDay * days;
    double discountPercent = getDiscountPercent(days);
    double discountAmount = subtotal * discountPercent / 100;
    double total = subtotal - discountAmount;

    cars[index].isAvailable = false;
    saveAvailability(cars, size);

    cout << "\n=============== RENTAL BILL ===============\n";
    cout << "Customer Name : " << name << endl;
    cout << "Phone Number  : " << phone << endl;
    cout << "Car           : " << cars[index].brand << " " << cars[index].model << endl;
    cout << "Rental Days   : " << days << endl;
    cout << "Rent Per Day  : Rs. " << cars[index].rentPerDay << endl;
    cout << "-------------------------------------------\n";
    cout << "Subtotal      : Rs. " << subtotal << endl;
    cout << "Discount (" << discountPercent << "%): Rs. " << discountAmount << endl;
    cout << "Total Bill    : Rs. " << total << endl;
    cout << "===========================================\n";

    saveRental(name, phone, cars[index], days, total);
}

void returnCar(Car cars[], int size) {
    int id = getInt("\nEnter car ID to return: ");
    int index = findCar(cars, size, id);

    if (index == -1) {
        cout << "\nCar not found.\n";
        return;
    }
    if (cars[index].isAvailable) {
        cout << "\nThis car was not rented.\n";
        return;
    }

    int lateDays = getInt("Enter number of late days (0 if returned on time): ");
    if (lateDays < 0) {
        cout << "\nLate days cannot be negative.\n";
        return;
    }

    cars[index].isAvailable = true;
    saveAvailability(cars, size);

    cout << "\nCar returned successfully.\n";

    if (lateDays > 0) {
        double finePerDay = cars[index].rentPerDay * FINE_PERCENT / 100;
        double fine = calculateFine(cars[index].rentPerDay, lateDays);

        cout << "\n=============== LATE FINE ===============\n";
        cout << "Car           : " << cars[index].brand << " " << cars[index].model << endl;
        cout << "Late Days     : " << lateDays << endl;
        cout << "Fine Per Day  : Rs. " << finePerDay << endl;
        cout << "-----------------------------------------\n";
        cout << "Total Fine    : Rs. " << fine << endl;
        cout << "=========================================\n";
    }
    else {
        cout << "No fine. Thank you for returning on time.\n";
    }
}

void showHistory() {
    if (!adminLogin()) {
        return;
    }

    ifstream file("rentals.txt");
    if (!file) {
        cout << "\nNo rental records found.\n";
        return;
    }

    string line;
    cout << "\n---- Rental History (Name, Phone, Car, Days, Total) ----\n";
    while (getline(file, line)) {
        cout << line << endl;
    }
    file.close();
}

int main() {
    Car cars[TOTAL_CARS] = {
        
        {1,  "Toyota",  "Corolla",   5000,  true},
        {2,  "Toyota",  "Yaris",     4500,  true},
        {3,  "Toyota",  "Fortuner",  12000, true},
        {4,  "Toyota",  "Hilux",     10000, true},
        {5,  "Toyota",  "Prado",     15000, true},

        {6,  "Honda",   "Civic",     6000,  true},
        {7,  "Honda",   "City",      5000,  true},
        {8,  "Honda",   "BR-V",      7000,  true},
        {9,  "Honda",   "HR-V",      8500,  true},
        {10, "Honda",   "Accord",    9000,  true},

        {11, "Suzuki",  "Alto",      2500,  true},
        {12, "Suzuki",  "Cultus",    3500,  true},
        {13, "Suzuki",  "Swift",     4000,  true},
        {14, "Suzuki",  "Wagon R",   3000,  true},
        {15, "Suzuki",  "Jimny",     7500,  true},

        {16, "Hyundai", "Tucson",    9000,  true},
        {17, "Hyundai", "Elantra",   6500,  true},
        {18, "Hyundai", "Sonata",    8000,  true},
        {19, "Hyundai", "Santa Fe",  11000, true},
        {20, "Hyundai", "Porter",    5500,  true},

        {21, "Kia",     "Sportage",  9500,  true},
        {22, "Kia",     "Picanto",   3000,  true},
        {23, "Kia",     "Stonic",    5500,  true},
        {24, "Kia",     "Sorento",   11500, true},
        {25, "Kia",     "Carnival",  13000, true}
    };

    loadAvailability(cars, TOTAL_CARS);

    int choice;

    cout << "=====================================\n";
    cout << "         CAR RENTAL SYSTEM\n";
    cout << "=====================================\n";

    do {
        cout << "\n--------------- MENU ---------------\n";
        cout << "1. Show All Cars\n";
        cout << "2. Show Cars by Company\n";
        cout << "3. Show Cars by Price (Low to High)\n";
        cout << "4. Rent a Car\n";
        cout << "5. Return a Car\n";
        cout << "6. Rental History (Admin)\n";
        cout << "7. Exit\n";
        cout << "------------------------------------\n";
        choice = getInt("Enter your choice: ");

        switch (choice) {
        case 1:
            showCars(cars, TOTAL_CARS);
            break;
        case 2:
            showCarsByCompany(cars, TOTAL_CARS);
            break;
        case 3:
            showCarsSortedByPrice(cars, TOTAL_CARS);
            break;
        case 4:
            rentCar(cars, TOTAL_CARS);
            break;
        case 5:
            returnCar(cars, TOTAL_CARS);
            break;
        case 6:
            showHistory();
            break;
        case 7:
            saveAvailability(cars, TOTAL_CARS);
            cout << "\nThank you for using the system.\n";
            break;
        default:
            cout << "\nInvalid choice. Please choose 1 to 7.\n";
        }
    } while (choice != 7);

    return 0;
}