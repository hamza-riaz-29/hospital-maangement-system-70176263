// Patient.h  -  The basic data object (OOP: class, encapsulation, constructor)
#ifndef PATIENT_H
#define PATIENT_H

#include <string>
using namespace std;

class Patient {
private:
    int id;
    string name;
    int age;
    string disease;
    string status;   // "Waiting" or "Treated"

public:
    Patient(int id, string name, int age, string disease, string status = "Waiting") {
        this->id = id;
        this->name = name;
        this->age = age;
        this->disease = disease;
        this->status = status;
    }

    // Getters
    int getId() const         { return id; }
    string getName() const    { return name; }
    int getAge() const        { return age; }
    string getDisease() const { return disease; }
    string getStatus() const  { return status; }

    // Setter
    void setStatus(string s)  { status = s; }

    // Convert this patient into a JSON object so the web page can read it
    string toJSON() const {
        return "{\"id\":" + to_string(id) +
               ",\"name\":\"" + escape(name) + "\"" +
               ",\"age\":" + to_string(age) +
               ",\"disease\":\"" + escape(disease) + "\"" +
               ",\"status\":\"" + status + "\"}";
    }

private:
    // Makes text safe to put inside JSON quotes
    static string escape(const string& s) {
        string out;
        for (char c : s) {
            if (c == '"' || c == '\\') out += '\\';
            if (c == '\n' || c == '\r') continue;
            out += c;
        }
        return out;
    }
};

#endif
