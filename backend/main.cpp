// main.cpp  -  Small web server. The HTML page talks to these URLs with fetch().
//
// Build (Linux / Mac):  g++ -std=c++17 main.cpp -o server -pthread
// Build (Windows):      g++ -std=c++17 main.cpp -o server.exe -lws2_32
// Run, then open:       http://localhost:8080

#include "httplib.h"     // single-file HTTP library (cpp-httplib)
#include "Hospital.h"
#include <iostream>

const string JSON = "application/json";

int main() {
    Hospital hospital("patients.txt");
    httplib::Server server;

    // Handle one request at a time, so two requests never change the lists together
    server.new_task_queue = [] { return new httplib::ThreadPool(1); };
    server.set_keep_alive_max_count(1);   // close each connection so the next request isn't blocked

    // Serve the frontend files (index.html, style.css, script.js)
    server.set_mount_point("/", "../frontend");

    // GET /api/patients  -> every record (Linked List traversal)
    server.Get("/api/patients", [&](const httplib::Request&, httplib::Response& res) {
        res.set_content(hospital.allPatientsJSON(), JSON);
    });

    // GET /api/sorted  -> patients A-Z (BST in-order traversal)
    server.Get("/api/sorted", [&](const httplib::Request&, httplib::Response& res) {
        res.set_content(hospital.sortedJSON(), JSON);
    });

    // GET /api/queue  -> waiting line (Queue)
    server.Get("/api/queue", [&](const httplib::Request&, httplib::Response& res) {
        res.set_content(hospital.queueJSON(), JSON);
    });

    // GET /api/history  -> treated patients, newest first (Stack)
    server.Get("/api/history", [&](const httplib::Request&, httplib::Response& res) {
        res.set_content(hospital.historyJSON(), JSON);
    });

    // GET /api/stats  -> counters for the dashboard
    server.Get("/api/stats", [&](const httplib::Request&, httplib::Response& res) {
        res.set_content(hospital.statsJSON(), JSON);
    });

    // GET /api/search?name=Ali   (BST search)
    // GET /api/search?id=3       (Linked List search)
    server.Get("/api/search", [&](const httplib::Request& req, httplib::Response& res) {
        if (req.has_param("id")) {
            Patient* p = nullptr;
            try { p = hospital.searchId(stoi(req.get_param_value("id"))); } catch (...) {}
            res.set_content(p ? "[" + p->toJSON() + "]" : "[]", JSON);
        } else {
            res.set_content(hospital.searchName(req.get_param_value("name")), JSON);
        }
    });

    // POST /api/add   body: name=..&age=..&disease=..
    server.Post("/api/add", [&](const httplib::Request& req, httplib::Response& res) {
        string name = req.get_param_value("name");
        string disease = req.get_param_value("disease");
        int age = 0;
        try { age = stoi(req.get_param_value("age")); } catch (...) {}

        if (name.empty() || disease.empty() || age <= 0 || age > 150) {
            res.status = 400;
            res.set_content("{\"error\":\"Please enter a valid name, age and disease\"}", JSON);
            return;
        }
        Patient* p = hospital.addPatient(name, age, disease);
        res.set_content(p->toJSON(), JSON);
    });

    // POST /api/treat  -> dequeue next patient, push onto history stack
    server.Post("/api/treat", [&](const httplib::Request&, httplib::Response& res) {
        Patient* p = hospital.treatNext();
        if (p == nullptr) {
            res.status = 400;
            res.set_content("{\"error\":\"No patients are waiting\"}", JSON);
            return;
        }
        res.set_content(p->toJSON(), JSON);
    });

    cout << "Hospital server running at http://localhost:8080" << endl;
    server.listen("0.0.0.0", 8080);
    return 0;
}
