// Hospital.h  -  The main class that uses all the data structures together.
//               It also saves/loads records to a text file (file handling).
#ifndef HOSPITAL_H
#define HOSPITAL_H

#include "LinkedList.h"
#include "Queue.h"
#include "Stack.h"
#include "BST.h"
#include <fstream>
#include <sstream>

class Hospital {
private:
    LinkedList records;     // all patients ever registered
    Queue waitingLine;      // patients waiting for the doctor
    Stack history;          // treated patients, newest on top
    BST nameTree;           // patients sorted / searchable by name
    int nextId;
    string fileName;

    // '|' separates fields in the file, so remove it from user text
    static string clean(string s) {
        for (char& c : s) if (c == '|' || c == '\n' || c == '\r') c = ' ';
        return s;
    }

    // Puts a patient into every structure it belongs to
    void addToStructures(Patient* p) {
        records.insert(p);
        nameTree.insert(p);
        if (p->getStatus() == "Waiting") waitingLine.enqueue(p);
        else history.push(p);
        if (p->getId() >= nextId) nextId = p->getId() + 1;
    }

public:
    Hospital(string file) {
        nextId = 1;
        fileName = file;
        loadFromFile();
    }

    // ---------- main operations ----------
    Patient* addPatient(string name, int age, string disease) {
        Patient* p = new Patient(nextId, clean(name), age, clean(disease));
        addToStructures(p);
        saveToFile();
        return p;
    }

    // Doctor treats the patient at the front of the queue
    Patient* treatNext() {
        Patient* p = waitingLine.dequeue();
        if (p == nullptr) return nullptr;
        p->setStatus("Treated");
        history.push(p);
        saveToFile();
        return p;
    }

    // ---------- data for the web page ----------
    string allPatientsJSON()          { return records.toJSON(); }
    string queueJSON()                { return waitingLine.toJSON(); }
    string historyJSON()              { return history.toJSON(); }
    string sortedJSON()               { return nameTree.sortedJSON(); }
    string searchName(string name)    { return nameTree.searchByName(name); }
    Patient* searchId(int id)         { return records.findById(id); }

    string statsJSON() {
        return "{\"total\":" + to_string(records.size()) +
               ",\"waiting\":" + to_string(waitingLine.size()) +
               ",\"treated\":" + to_string(history.size()) +
               ",\"treeHeight\":" + to_string(nameTree.height()) + "}";
    }

    // ---------- file handling ----------
    // Format of each line:  id|name|age|disease|status
    void saveToFile() {
        ofstream out(fileName);
        // Walk the linked list so the order of registration is kept
        for (ListNode* cur = records.getHead(); cur != nullptr; cur = cur->next) {
            Patient* p = cur->data;
            out << p->getId() << "|" << p->getName() << "|" << p->getAge() << "|"
                << p->getDisease() << "|" << p->getStatus() << "\n";
        }
    }

    void loadFromFile() {
        ifstream in(fileName);
        if (!in) return;                 // no file yet = first run
        string line;
        while (getline(in, line)) {
            stringstream ss(line);
            string id, name, age, disease, status;
            if (getline(ss, id, '|') && getline(ss, name, '|') && getline(ss, age, '|') &&
                getline(ss, disease, '|') && getline(ss, status)) {
                try {
                    addToStructures(new Patient(stoi(id), name, stoi(age), disease, status));
                } catch (...) { /* skip a broken line */ }
            }
        }
    }
};

#endif
