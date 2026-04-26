#ifndef PATIENT_H
#define PATIENT_H
#include <iostream>
#include <string>
using namespace std;

class Patient {

private: //encapsulation
    string name;
    int age;
    float temperature;
    int heartRate;

public:
    // function over loading
    void setData() {
        name = "Unknown";
        age = 0;  ///default constructor
        temperature = 0;
        heartRate = 0;
    }

    void setData(string n, int a, float t, int hr) {
        name = n;
        age = a;
        temperature = t; //parametrized constructor
        heartRate = hr;
    }

    void setData(string n) {
        name = n;
        cout << "Enter age: ";
        cin >> age;
        cout << "Enter temperature: ";
        cin >> temperature;
        cout << "Enter heart rate: ";
        cin >> heartRate;
    }
 // getters
    string getName() const { return name; }
    int getAge() const { return age; }
    float getTemperature() const { return temperature; }
    int getHeartRate() const { return heartRate; }
  // medical status
    string getTempStatus() const {
        if (temperature < 35) return "Hypothermia";
        else if (temperature <= 37.2) return "Normal";
        else if (temperature > 37.5) return "Fever";
        else return "Slightly Abnormal";
    }

    string getHRStatus() const {
        if (heartRate < 60) return "Low";
        else if (heartRate <= 75) return "Normal";
        else return "Fast";
    }

    string getOverallStatus() const {
        if (getTempStatus() != "Normal" || getHRStatus() != "Normal")
            return "Needs Attention";
        return "Stable";
    }

    string getSeverity() const {
        if (temperature >= 39 || heartRate >= 120)
            return "CRITICAL";
        else if (temperature > 37.5 || heartRate > 75)
            return "MODERATE";
        return "NORMAL";
    } 
    // operator overloading
    //+
    Patient operator+(const Patient& p) const {
        Patient temp;
        temp.name = "Combined";
        temp.age = (age + p.age) / 2;
        temp.temperature = (temperature + p.temperature) / 2;
        temp.heartRate = (heartRate + p.heartRate) / 2;
        return temp;
    }
    // -
    Patient operator-(const Patient& p) const {
        Patient temp;
        temp.name = "Difference";
        temp.age = age - p.age;
        temp.temperature = temperature - p.temperature;
        temp.heartRate = heartRate - p.heartRate;
        return temp;
    }

    bool operator<(const Patient& p) const {
        return heartRate < p.heartRate;
    }

    bool operator==(const Patient& p) const {
        return (temperature == p.temperature && heartRate == p.heartRate);
    }
};

#endif