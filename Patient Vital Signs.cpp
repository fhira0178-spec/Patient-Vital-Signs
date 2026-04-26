#include "Patient.h"
#include <vector>
#include <iomanip>
#include <algorithm>

using namespace std;

int main() {

    int n;
    cout << "Enter the number of patients : ";
    cin >> n;

    vector<Patient> patients(n); //create n patient objects (dynamic memory)

    string name;
    int age;
    float temp;
    int hr;

    for (int i = 0; i < n; i++) {

        cout << "\nPatient " << i + 1 << endl;

        cout << "Name: ";
        cin >> name;

        cout << "Age: ";
        cin >> age;

        cout << "Temperature: ";
        cin >> temp;

        cout << "Heart Rate: ";
        cin >> hr;

        patients[i].setData(name, age, temp, hr); // store data in object 
    }

    //patient record 
    cout << "\n===== PATIENT RECORD TABLE =====\n\n";

    cout << left
        << setw(15) << "Name"
        << setw(10) << "Age"
        << setw(15) << "Temperature"
        << setw(15) << "Heart Rate"
        << endl;

    cout << string(60, '-') << endl;

    for (auto& p : patients) {
        cout << left
            << setw(15) << p.getName()
            << setw(10) << p.getAge()
            << setw(15) << p.getTemperature()
            << setw(15) << p.getHeartRate()
            << endl;
    }

    // vital check table 
    cout << "\n===== VITAL STATUS =====\n\n";

    cout << left
        << setw(15) << "Name"
        << setw(15) << "Temp Status"
        << setw(25) << "HR Status"
        << setw(20) << "Severity"
        << endl;

    cout << string(90, '-') << endl;

    for (auto& p : patients) {

        string sev = p.getSeverity();

        cout << left
            << setw(15) << p.getName()
            << setw(15) << p.getTempStatus()
            << setw(25) << p.getHRStatus();

        if (sev == "CRITICAL")
            cout << setw(20) << "CRITICAL!!";
        else if (sev == "MODERATE")
            cout << setw(20) << "MODERATE";
        else
            cout << setw(20) << "NORMAL";

        cout << endl;
    }

    //combined average
    Patient combined = patients[0];

    for (int i = 1; i < n; i++) {
        combined = combined + patients[i];
    }

    cout << "\n===== Hospital Combined Average =====\n";
    cout << "Temperature: " << combined.getTemperature() << endl;
    cout << "Heart Rate: " << combined.getHeartRate() << endl;

    cout << "\n===== Patient Variation Report =====\n";

    for (auto& p : patients) {

        Patient diff = p - combined;

        cout << p.getName()
            << " -> Temp diff: " << diff.getTemperature()
            << ", HR diff: " << diff.getHeartRate()
            << endl;
    }

    //current update
    int stable = 0, attention = 0;

    for (auto& p : patients) {
        if (p.getOverallStatus() == "Stable")
            stable++;
        else
            attention++;
    }

    cout << "\n===== HOSPITAL STATUS =====\n";

    if (attention > stable)
        cout << "Doctors need to be MORE ACTIVE!!!!\n";
    else if (stable > attention)
        cout << "Doctors can REST\n";
    else
        cout << "Balanced workload\n";

    cout << "Stable: " << stable << " | Attention: " << attention << endl;

    return 0;
}