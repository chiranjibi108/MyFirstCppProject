#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

// Structure to store patient details
struct Patient {
    int id;
    string name;
    int age;
    string disease;
};

// Global vector to store patients in memory
vector<Patient> patients;

// Function to load patients from file
void loadFromFile() {
    patients.clear();
    ifstream file("patient.txt");
    if (!file.is_open()) return;

    Patient p;
    while (file >> p.id) {
        file.ignore();
        getline(file, p.name, ',');
        file >> p.age;
        file.ignore();
        getline(file, p.disease);
        patients.push_back(p);
    }
    file.close();
}

// Function to save all patients to file
void saveToFile() {
    ofstream file("patient.txt");
    for (auto &p : patients) {
        file << p.id << "," << p.name << "," << p.age << "," << p.disease << "\n";
    }
    file.close();
}

// Add a new patient
void addPatient() {
    Patient p;
    cout << "Enter Patient ID: ";
    cin >> p.id;
    cin.ignore();
    cout << "Enter Name: ";
    getline(cin, p.name);
    cout << "Enter Age: ";
    cin >> p.age;
    cin.ignore();
    cout << "Enter Disease: ";
    getline(cin, p.disease);

    patients.push_back(p);
    saveToFile();
    cout << "✅ Patient added successfully!\n";
}

// View all patients
void viewPatients() {
    if (patients.empty()) {
        cout << "No patient records found.\n";
        return;
    }

    for (const auto &p : patients) {
        cout << "\nID: " << p.id
             << "\nName: " << p.name
             << "\nAge: " << p.age
             << "\nDisease: " << p.disease << "\n";
    }
}

// Search patient by ID
void searchPatient() {
    int id;
    cout << "Enter Patient ID to search: ";
    cin >> id;

    for (const auto &p : patients) {
        if (p.id == id) {
            cout << "\n✅ Patient Found:\n";
            cout << "Name: " << p.name << "\nAge: " << p.age << "\nDisease: " << p.disease << "\n";
            return;
        }
    }
    cout << "❌ Patient not found.\n";
}

// Delete patient by ID
void deletePatient() {
    int id;
    cout << "Enter Patient ID to delete: ";
    cin >> id;

    for (auto it = patients.begin(); it != patients.end(); ++it) {
        if (it->id == id) {
            patients.erase(it);
            saveToFile();
            cout << "✅ Patient deleted successfully.\n";
            return;
        }
    }
    cout << "❌ Patient not found.\n";
}

// Menu-driven main function
int main() {
    loadFromFile();
    int choice;

    do {
        cout << "\n=== Hospital Management System ===\n";
        cout << "1. Add Patient\n2. View Patients\n3. Search Patient\n4. Delete Patient\n5. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "❌ Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1: addPatient(); break;
            case 2: viewPatients(); break;
            case 3: searchPatient(); break;
            case 4: deletePatient(); break;
            case 5: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 5);

    return 0;
}