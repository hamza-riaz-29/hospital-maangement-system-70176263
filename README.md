# Hospital Patient Management System
Data Structures project. **Real-life problem:** a clinic registers patients, keeps them
in a waiting line for the doctor, keeps a treatment history, and searches records.

- **Frontend (GUI):** HTML + CSS + JavaScript (`frontend/`)
- **Backend:** C++ (`backend/`), a small web server built with the single-file library
  [cpp-httplib](https://github.com/yhirose/cpp-httplib) (`httplib.h`, already included)

## How to run
```bash
cd backend
# Linux / Mac
g++ -std=c++17 main.cpp -o server -pthread
./server
# Windows (MinGW)
g++ -std=c++17 main.cpp -o server.exe -lws2_32
server.exe
```
Open **http://localhost:8080** in a browser. Start the server from inside the `backend`
folder, because it loads the page from `../frontend`.
Patients are saved in `backend/patients.txt` and loaded again the next time it starts.

## Data structures used
| Structure | File | Used for | Main operations |
|---|---|---|---|
| Singly Linked List | `LinkedList.h` | All patient records, in the order they were added | insert at end O(1), search by ID O(n), traversal |
| Queue (linked) | `Queue.h` | Doctor's waiting line, first come first served | enqueue O(1), dequeue O(1) |
| Stack (linked) | `Stack.h` | Treatment history, newest on top | push O(1), pop O(1) |
| Binary Search Tree | `BST.h` | Search by name, A to Z listing | insert, search O(log n) average, in-order traversal (recursion) |

**Flow:** *Add patient* goes into the Linked List and the BST, and is enqueued.
*Treat next* dequeues the front patient, marks them Treated, and pushes them onto the Stack.

## OOP and programming fundamentals
- **Classes and objects:** `Patient`, `LinkedList`, `Queue`, `Stack`, `BST`, `Hospital`
- **Encapsulation:** private data members with public getters and setters
- **Constructors and destructors:** destructors free all nodes (dynamic memory with `new` / `delete`)
- **Composition:** `Hospital` contains one of each data structure
- **Pointers, structs, loops, recursion** (BST), **file handling** (`fstream`), **input validation**

## API (what the page calls)
| Method | URL | Does |
|---|---|---|
| GET | `/api/patients` | Linked List traversal |
| GET | `/api/sorted` | BST in-order (A to Z) |
| GET | `/api/queue` | Waiting queue |
| GET | `/api/history` | History stack |
| GET | `/api/search?name=Ali` or `?id=3` | BST / Linked List search |
| GET | `/api/stats` | Counts and tree height |
| POST | `/api/add` (name, age, disease) | Register a patient |
| POST | `/api/treat` | Dequeue and push |
