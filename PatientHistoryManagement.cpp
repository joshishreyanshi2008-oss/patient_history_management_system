
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
#include <limits>
using namespace std;

// Structure to store date
struct Date {
    int day;
    int month;
    int year;
};

// Structure to store one patient visit
struct Visit {
    Date visitDate;
    string diagnosis;
    string medicine;
    float fee;
};

// Patient class
class Patient {
private:
    string patientName;
    string patientID;

    Visit visits[100];  // Array to store visits
    int visitCount;

public:

    // Constructor
    Patient(string name, string id) {
        patientName = name;
        patientID = id;
        visitCount = 0;
    }

    // Function to add a new visit
    void addVisit() {

        if (visitCount >= 100) {
            cout << "Visit limit reached!" << endl;
            return;
        }

        Visit v;

        cout << "\nEnter visit date (DD MM YYYY): ";
        cin >> v.visitDate.day
            >> v.visitDate.month
            >> v.visitDate.year;

        // Check date
        if (cin.fail() ||
            v.visitDate.day < 1 || v.visitDate.day > 31 ||
            v.visitDate.month < 1 || v.visitDate.month > 12 ||
            v.visitDate.year < 1) {

            cout << "Invalid date!" << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter diagnosis code: ";
        getline(cin, v.diagnosis);

        cout << "Enter prescribed medicine: ";
        getline(cin, v.medicine);

        cout << "Enter consultation fee: ";
        cin >> v.fee;

        if (cin.fail() || v.fee < 0) {
            cout << "Invalid fee!" << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        // Open file in append mode
        ofstream file("patient_history.txt", ios::app);

        if (!file) {
            cout << "Unable to open file!" << endl;
            return;
        }

        // Save visit details in the file
        file << patientName << "|"
             << patientID << "|"
             << v.visitDate.day << "|"
             << v.visitDate.month << "|"
             << v.visitDate.year << "|"
             << v.diagnosis << "|"
             << v.medicine << "|"
             << v.fee << endl;

        file.close();

        // Store visit in the array
        visits[visitCount] = v;
        visitCount++;

        cout << "\nVisit added successfully!" << endl;
    }

    // Function to load previous history from file
    void loadHistory() {

        ifstream file("patient_history.txt");

        if (!file) {
            cout << "\nNo previous history found." << endl;
            return;
        }

        string line;

        while (getline(file, line)) {

            stringstream ss(line);

            string name, id;
            string day, month, year;
            string diagnosis, medicine, fee;

            // Read each field from the file
            if (!getline(ss, name, '|') ||
                !getline(ss, id, '|') ||
                !getline(ss, day, '|') ||
                !getline(ss, month, '|') ||
                !getline(ss, year, '|') ||
                !getline(ss, diagnosis, '|') ||
                !getline(ss, medicine, '|') ||
                !getline(ss, fee)) {

                cout << "Skipping incorrect record." << endl;
                continue;
            }

            // Load only the current patient's records
            if (id != patientID) {
                continue;
            }

            try {

                Visit v;

                v.visitDate.day = stoi(day);
                v.visitDate.month = stoi(month);
                v.visitDate.year = stoi(year);
                v.diagnosis = diagnosis;
                v.medicine = medicine;
                v.fee = stof(fee);

                // Check loaded record
                if (v.visitDate.day < 1 ||
                    v.visitDate.day > 31 ||
                    v.visitDate.month < 1 ||
                    v.visitDate.month > 12 ||
                    v.visitDate.year < 1 ||
                    v.fee < 0) {

                    cout << "Skipping invalid record." << endl;
                    continue;
                }

                if (visitCount < 100) {
                    visits[visitCount] = v;
                    visitCount++;
                }
            }

            catch (...) {
                cout << "Skipping malformed record." << endl;
            }
        }

        file.close();
    }

    // Function to display complete medical history
    void displayHistory() {

        if (visitCount == 0) {
            cout << "\nNo medical history available." << endl;
            return;
        }

        cout << "\n========== PATIENT MEDICAL HISTORY ==========\n";

        cout << "Patient Name: " << patientName << endl;
        cout << "Patient ID: " << patientID << endl;

        cout << "\n";

        cout << left << setw(14) << "Date"
             << setw(18) << "Diagnosis"
             << setw(20) << "Medicine"
             << "Fee" << endl;

        cout << "----------------------------------------------------------\n";

        for (int i = 0; i < visitCount; i++) {

            cout << right << setfill('0')
                 << setw(2) << visits[i].visitDate.day << "-";

            cout << setw(2) << visits[i].visitDate.month << "-";

            cout << setw(4) << visits[i].visitDate.year;

            cout << setfill(' ') << "  ";

            cout << left << setw(18) << visits[i].diagnosis
                 << setw(20) << visits[i].medicine
                 << visits[i].fee << endl;
        }

        cout << "----------------------------------------------------------\n";
    }

    // Function to find the most frequent diagnosis
    void findMostFrequentDiagnosis() {

        if (visitCount == 0) {
            cout << "\nNo records available." << endl;
            return;
        }

        int maxCount = 0;
        string mostFrequent;

        for (int i = 0; i < visitCount; i++) {

            int count = 0;

            for (int j = 0; j < visitCount; j++) {

                if (visits[i].diagnosis == visits[j].diagnosis) {
                    count++;
                }
            }

            if (count > maxCount) {
                maxCount = count;
                mostFrequent = visits[i].diagnosis;
            }
        }

        cout << "\nMost Frequent Diagnosis: "
             << mostFrequent << endl;

        cout << "Number of Visits: "
             << maxCount << endl;
    }

    // Function to calculate total consultation fees
    void calculateTotalFees() {

        if (visitCount == 0) {
            cout << "\nNo records available." << endl;
            return;
        }

        float total = 0;

        for (int i = 0; i < visitCount; i++) {
            total = total + visits[i].fee;
        }

        cout << "\nTotal Consultation Fees: Rs. "
             << fixed << setprecision(2) << total << endl;
    }
};


// Main function
int main() {

    string name, id;

    cout << "========================================\n";
    cout << " PATIENT MEDICAL HISTORY RECORD KEEPER\n";
    cout << "========================================\n";

    cout << "\nEnter patient name: ";
    getline(cin, name);

    cout << "Enter patient ID: ";
    getline(cin, id);

    // Create patient object
    Patient p1(name, id);

    // Load old records
    p1.loadHistory();

    int choice;

    do {

        cout << "\n\n============== MAIN MENU ==============\n";

        cout << "1. Add New Visit\n";
        cout << "2. View Medical History\n";
        cout << "3. Find Most Frequent Diagnosis\n";
        cout << "4. Calculate Total Fees\n";
        cout << "5. Exit\n";

        cout << "\nEnter your choice: ";

        if (!(cin >> choice)) {

            cout << "Please enter a valid number." << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            choice = 0;
            continue;
        }

        switch (choice) {

            case 1:
                p1.addVisit();
                break;

            case 2:
                p1.displayHistory();
                break;

            case 3:
                p1.findMostFrequentDiagnosis();
                break;

            case 4:
                p1.calculateTotalFees();
                break;

            case 5:
                cout << "\nThank you for using the system!" << endl;
                break;

            default:
                cout << "\nInvalid choice! Try again." << endl;
        }

    } while (choice != 5);

    return 0;
}
