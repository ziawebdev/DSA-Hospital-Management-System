// HOSPITAL MANAGEMENT SYSTEM - DSA PROJECT
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <stack>
#include <vector>
#include <queue>
#include <map>
#include <algorithm>
#include <climits>
#include <ctime>
#include <cstdlib>
#include <iomanip>
using namespace std;

// -------------------- UTILITY FUNCTIONS --------------------
void clearScreen() {
    system("cls");
}

void pressEnter() {
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

void printHeader(string title) {
    cout << "\n------------------------------------------------------------\n";
    cout << "                     " << setw(30) << left << title << "          \n";
    cout << "------------------------------------------------------------\n";
}

void printMenu(string menuTitle, vector<string> options) {
    printHeader(menuTitle);
    for (size_t i = 0; i < options.size(); i++) {
        cout << " " << i + 1 << ". " << options[i] << endl;
    }
    cout << "\nEnter choice (1-" << options.size() << "): ";
}

// -------------------- PATIENT MANAGEMENT --------------------
class Patient {
public:
    int id, age;
    string name, gender, blood, contact;
    stack<string> history;
    Patient* prev, * next;

    Patient(int i, string n, int a, string g, string b, string c)
        : id(i), name(n), age(a), gender(g), blood(b), contact(c), prev(nullptr), next(nullptr) {
    }

    void addRecord(string rec) {
        history.push(rec);
        cout << "Record added successfully\n";
    }

    void showHistory() {
        if (history.empty()) {
            cout << "  No medical history available\n";
            return;
        }

        stack<string> temp = history;
        cout << "\n------------------------------------------------------------\n";
        cout << "                  MEDICAL HISTORY                         \n";
        cout << "------------------------------------------------------------\n";

        int i = 1;
        while (!temp.empty()) {
            cout << " " << i++ << ". " << temp.top() << endl;
            temp.pop();
        }
    }
};

class PatientList {
    Patient* head, * tail;
    int count;

public:
    PatientList() : head(nullptr), tail(nullptr), count(0) {}

    void add(int id, string name, int age, string gender, string blood, string contact) {
        if (find(id)) {
            cout << "Patient with ID " << id << " already exists!\n";
            return;
        }

        Patient* newPat = new Patient(id, name, age, gender, blood, contact);
        if (!head) head = tail = newPat;
        else {
            tail->next = newPat;
            newPat->prev = tail;
            tail = newPat;
        }
        count++;
        cout << "Patient " << name << " added successfully!\n";
    }

    Patient* find(int id) {
        Patient* curr = head;
        while (curr && curr->id != id) curr = curr->next;
        return curr;
    }

    Patient* find(string name) {
        Patient* curr = head;
        while (curr && curr->name != name) curr = curr->next;
        return curr;
    }

    void showAll() {
        printHeader("PATIENT LIST");
        cout << " Total Patients: " << count << "\n";
        cout << "------------------------------------------------------------\n";

        if (count == 0) {
            cout << "  No patients registered yet.\n";
            return;
        }

        Patient* curr = head;
        int i = 1;
        while (curr) {
            cout << " " << i++ << ". ID: " << setw(5) << curr->id
                << " | Name: " << setw(20) << left << curr->name
                << " | Age: " << setw(3) << curr->age
                << " | Blood: " << curr->blood << endl;
            curr = curr->next;
        }
    }

    void remove(int id) {
        Patient* pat = find(id);
        if (!pat) {
            cout << "Patient not found!\n";
            return;
        }

        if (pat->prev) pat->prev->next = pat->next;
        else head = pat->next;

        if (pat->next) pat->next->prev = pat->prev;
        else tail = pat->prev;

        delete pat;
        count--;
        cout << "Patient removed successfully!\n";
    }

    ~PatientList() {
        while (head) {
            Patient* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// -------------------- EMERGENCY QUEUE --------------------
class Emergency {
public:
    int id, severity;
    string name, condition;
    time_t arrival;

    Emergency(int i, string n, int s, string c)
        : id(i), name(n), severity(s), condition(c), arrival(time(0)) {
    }
};

struct EmergencyMaxHeapCompare {
    bool operator()(const Emergency& a, const Emergency& b) const {
        if (a.severity != b.severity)
            return a.severity < b.severity;
        return a.arrival > b.arrival;
    }
};

struct EmergencySortCompare {
    bool operator()(const Emergency& a, const Emergency& b) const {
        if (a.severity != b.severity)
            return a.severity > b.severity;
        return a.arrival < b.arrival;
    }
};

class EmergencyQueue {
    vector<Emergency> heap;

    void heapUp(int i) {
        EmergencyMaxHeapCompare comp;
        while (i > 0) {
            int p = (i - 1) / 2;
            if (comp(heap[p], heap[i])) {
                swap(heap[p], heap[i]);
                i = p;
            }
            else break;
        }
    }

    void heapDown(int i) {
        int n = (int)heap.size();
        EmergencyMaxHeapCompare comp;

        while (true) {
            int l = 2 * i + 1;
            int r = 2 * i + 2;
            int largest = i;

            if (l < n && comp(heap[largest], heap[l]))
                largest = l;
            if (r < n && comp(heap[largest], heap[r]))
                largest = r;

            if (largest != i) {
                swap(heap[i], heap[largest]);
                i = largest;
            }
            else break;
        }
    }

public:
    void add(int id, string name, int severity, string condition) {
        if (severity < 1 || severity > 5) {
            cout << "Severity must be between 1 and 5!\n";
            return;
        }

        heap.emplace_back(id, name, severity, condition);
        heapUp((int)heap.size() - 1);
        cout << "Emergency case added for " << name << "\n";
    }

    Emergency getNext() {
        if (heap.empty()) throw runtime_error("No emergency cases in queue!");
        Emergency next = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) heapDown(0);
        return next;
    }

    void show() {
        printHeader("EMERGENCY QUEUE");
        cout << " Total Cases: " << heap.size() << "\n";
        cout << "------------------------------------------------------------\n";

        if (heap.empty()) {
            cout << "  No emergency cases!\n";
            return;
        }

        vector<Emergency> temp = heap;
        sort(temp.begin(), temp.end(), EmergencySortCompare());

        for (size_t i = 0; i < temp.size(); i++) {
            char timeStr[26];
            ctime_s(timeStr, sizeof(timeStr), &temp[i].arrival);
            string timeStrClean = timeStr;
            if (!timeStrClean.empty() && timeStrClean.back() == '\n')
                timeStrClean.pop_back();

            cout << " " << i + 1 << ". " << setw(20) << left << temp[i].name
                << " | Severity: " << string(temp[i].severity, '*')
                << string(5 - temp[i].severity, '.')
                << " | " << setw(20) << left << temp[i].condition
                << " | " << timeStrClean << endl;
        }
    }

    bool empty() { return heap.empty(); }
    size_t size() { return heap.size(); }
};

// -------------------- HOSPITAL GRAPH --------------------
class HospitalGraph {
    map<string, vector<pair<string, int>>> adj;

public:
    void addDept(string dept) {
        adj[dept] = vector<pair<string, int>>();
    }

    void connect(string a, string b, int d) {
        adj[a].push_back(make_pair(b, d));
        adj[b].push_back(make_pair(a, d));
    }

    void BFS(string start) {
        if (adj.find(start) == adj.end()) {
            cout << "Department '" << start << "' not found!\n";
            return;
        }

        printHeader("BFS TRAVERSAL");
        cout << " Starting from: " << start << "\n";
        cout << "------------------------------------------------------------\n";

        map<string, bool> vis;
        queue<string> q;
        vis[start] = true;
        q.push(start);

        int step = 1;

        while (!q.empty()) {
            string curr = q.front();
            q.pop();
            cout << " Step " << step++ << ": " << curr << endl;

            for (auto& n : adj[curr]) {
                if (!vis[n.first]) {
                    vis[n.first] = true;
                    q.push(n.first);
                }
            }
        }
    }

    void DFS(string start) {
        if (adj.find(start) == adj.end()) {
            cout << "Department '" << start << "' not found!\n";
            return;
        }

        printHeader("DFS TRAVERSAL");
        cout << " Starting from: " << start << "\n";
        cout << "------------------------------------------------------------\n";

        map<string, bool> vis;
        stack<string> st;
        st.push(start);

        int step = 1;

        while (!st.empty()) {
            string curr = st.top();
            st.pop();

            if (!vis[curr]) {
                vis[curr] = true;
                cout << " Step " << step++ << ": " << curr << endl;

                vector<pair<string, int>> neighbors = adj[curr];
                for (auto it = neighbors.rbegin(); it != neighbors.rend(); ++it) {
                    if (!vis[it->first]) {
                        st.push(it->first);
                    }
                }
            }
        }
    }

    vector<string> shortestPath(string start, string end) {
        if (adj.find(start) == adj.end() || adj.find(end) == adj.end()) {
            cout << "One or both departments not found!\n";
            return vector<string>();
        }

        if (start == end) {
            cout << "You're already at " << start << "!\n";
            return { start };
        }

        map<string, int> dist;
        map<string, string> parent;
        map<string, bool> visited;

        for (auto& node : adj) {
            dist[node.first] = INT_MAX;
        }

        using DistNode = pair<int, string>;
        priority_queue<DistNode, vector<DistNode>, greater<DistNode>> pq;

        dist[start] = 0;
        pq.push(make_pair(0, start));

        while (!pq.empty()) {
            string curr = pq.top().second;
            pq.pop();

            if (visited[curr]) continue;
            visited[curr] = true;

            for (auto& neighbor : adj[curr]) {
                int newDist = dist[curr] + neighbor.second;
                if (newDist < dist[neighbor.first]) {
                    dist[neighbor.first] = newDist;
                    parent[neighbor.first] = curr;
                    pq.push(make_pair(newDist, neighbor.first));
                }
            }
        }

        if (dist[end] == INT_MAX) {
            cout << "No path found from " << start << " to " << end << "!\n";
            return vector<string>();
        }

        vector<string> path;
        for (string at = end; at != start; at = parent[at]) {
            path.push_back(at);
        }
        path.push_back(start);
        reverse(path.begin(), path.end());

        return path;
    }

    void showMap() {
        printHeader("HOSPITAL MAP");
        cout << " Departments and Connections:\n";
        cout << "------------------------------------------------------------\n";

        for (auto& dept : adj) {
            cout << " " << setw(15) << left << dept.first << " -> ";
            for (size_t i = 0; i < dept.second.size(); i++) {
                cout << dept.second[i].first << " (" << dept.second[i].second << "m)";
                if (i != dept.second.size() - 1) cout << ", ";
            }
            cout << endl;
        }
    }
};

// -------------------- APPOINTMENT BST --------------------
class Appointment {
public:
    int appID, patID;
    string patName, doc, dept;
    time_t appTime;

    Appointment(int a, int p, string n, string d, string de, time_t t)
        : appID(a), patID(p), patName(n), doc(d), dept(de), appTime(t) {
    }
};

class AppNode {
public:
    Appointment* app;
    AppNode* left, * right;
    AppNode(Appointment* a) : app(a), left(nullptr), right(nullptr) {}
};

class AppointmentBST {
    AppNode* root;

    AppNode* insert(AppNode* node, Appointment* app) {
        if (!node) return new AppNode(app);
        if (app->appTime < node->app->appTime)
            node->left = insert(node->left, app);
        else
            node->right = insert(node->right, app);
        return node;
    }

    void inorder(AppNode* node) {
        if (!node) return;
        inorder(node->left);

        char timeStr[26];
        ctime_s(timeStr, sizeof(timeStr), &node->app->appTime);
        string timeStrClean = timeStr;
        if (!timeStrClean.empty() && timeStrClean.back() == '\n')
            timeStrClean.pop_back();

        cout << " #" << setw(3) << node->app->appID
            << " | Patient: " << setw(20) << left << node->app->patName
            << " | Dr. " << setw(15) << left << node->app->doc
            << " | Dept: " << setw(10) << left << node->app->dept
            << " | Time: " << timeStrClean << endl;

        inorder(node->right);
    }

public:
    AppointmentBST() : root(nullptr) {}

    void add(int aID, int pID, string pName, string doc, string dept, time_t t) {
        Appointment* newApp = new Appointment(aID, pID, pName, doc, dept, t);
        root = insert(root, newApp);
        cout << "Appointment scheduled successfully!\n";
    }

    void showAll() {
        printHeader("APPOINTMENTS");
        if (!root) {
            cout << "  No appointments scheduled.\n";
            return;
        }
        cout << "------------------------------------------------------------\n";
        inorder(root);
    }
};

// -------------------- MEDICINE INVENTORY --------------------
class Medicine {
public:
    int id, qty;
    double price;
    string name, expiry, type;

    Medicine(int i, string n, int q, double p, string e, string t)
        : id(i), name(n), qty(q), price(p), expiry(e), type(t) {
    }

    void show() const {
        cout << " #" << setw(3) << id
            << " | " << setw(20) << left << name
            << " | Qty: " << setw(4) << qty
            << " | Price: $" << setw(6) << fixed << setprecision(2) << price
            << " | Exp: " << expiry
            << " | Type: " << type << endl;
    }
};

class MedicineInventory {
    vector<Medicine> meds;

    void quickSort(int low, int high) {
        if (low < high) {
            int pi = partition(low, high);
            quickSort(low, pi - 1);
            quickSort(pi + 1, high);
        }
    }

    int partition(int low, int high) {
        string pivot = meds[high].name;
        int i = low - 1;
        for (int j = low; j < high; j++) {
            if (meds[j].name <= pivot) {
                i++;
                swap(meds[i], meds[j]);
            }
        }
        swap(meds[i + 1], meds[high]);
        return i + 1;
    }

public:
    void add(int id, string name, int qty, double price, string expiry, string type) {
        if (qty < 0 || price < 0) {
            cout << "Quantity and price must be non-negative!\n";
            return;
        }

        meds.emplace_back(id, name, qty, price, expiry, type);
        cout << "Medicine " << name << " added to inventory.\n";
    }

    void sortByName() {
        if (meds.empty()) {
            cout << "Inventory is empty!\n";
            return;
        }

        cout << "\nSorting medicines by name (Quick Sort)...\n";
        quickSort(0, (int)meds.size() - 1);
        show();
    }

    void sortByQty() {
        if (meds.empty()) {
            cout << "Inventory is empty!\n";
            return;
        }

        cout << "\nSorting medicines by quantity...\n";
        sort(meds.begin(), meds.end(),
            [](const Medicine& a, const Medicine& b) {
                return a.qty < b.qty;
            });
        show();
    }

    void sortByPrice() {
        if (meds.empty()) {
            cout << "Inventory is empty!\n";
            return;
        }

        cout << "\nSorting medicines by price...\n";
        sort(meds.begin(), meds.end(),
            [](const Medicine& a, const Medicine& b) {
                return a.price < b.price;
            });
        show();
    }

    void search(string name) {
        if (meds.empty()) {
            cout << "Inventory is empty!\n";
            return;
        }

        bool found = false;
        for (auto& m : meds) {
            if (m.name == name) {
                cout << "\nMedicine found:\n";
                m.show();
                found = true;
                break;
            }
        }
        if (!found) cout << "Medicine not found!\n";
    }

    void show() {
        printHeader("MEDICINE INVENTORY");
        cout << " Total Medicines: " << meds.size() << "\n";
        cout << "------------------------------------------------------------\n";

        if (meds.empty()) {
            cout << "  Inventory is empty.\n";
            return;
        }

        for (auto& m : meds) m.show();
    }
};

// -------------------- HUFFMAN CODING --------------------
struct HuffNode {
    char ch;
    int freq;
    HuffNode* left, * right;
    HuffNode(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
};

struct HuffCompare {
    bool operator()(HuffNode* a, HuffNode* b) const {
        return a->freq > b->freq;
    }
};

class Huffman {
    HuffNode* root;
    map<char, string> codes;

    void genCodes(HuffNode* node, string code) {
        if (!node) return;
        if (!node->left && !node->right) {
            codes[node->ch] = code;
        }
        genCodes(node->left, code + "0");
        genCodes(node->right, code + "1");
    }

    void deleteTree(HuffNode* node) {
        if (!node) return;
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }

public:
    Huffman() : root(nullptr) {}
    ~Huffman() { deleteTree(root); }

    string compress(string text) {
        if (text.empty()) {
            cout << "Text is empty!\n";
            return "";
        }

        map<char, int> freq;
        for (char c : text) freq[c]++;

        priority_queue<HuffNode*, vector<HuffNode*>, HuffCompare> pq;
        for (auto& f : freq) {
            pq.push(new HuffNode(f.first, f.second));
        }

        if (pq.size() == 1) {
            HuffNode* node = pq.top();
            codes[node->ch] = "0";
            root = node;
        }
        else {
            while (pq.size() > 1) {
                HuffNode* left = pq.top(); pq.pop();
                HuffNode* right = pq.top(); pq.pop();
                HuffNode* parent = new HuffNode('$', left->freq + right->freq);
                parent->left = left;
                parent->right = right;
                pq.push(parent);
            }
            root = pq.top();
            codes.clear();
            genCodes(root, "");
        }

        string encoded;
        for (char c : text) {
            encoded += codes[c];
        }
        return encoded;
    }

    void showCodes() {
        printHeader("HUFFMAN CODES");
        if (codes.empty()) {
            cout << "  No codes generated yet. Compress some text first.\n";
            return;
        }

        cout << " Character -> Code\n";
        cout << "------------------------------------------------------------\n";
        for (auto& c : codes) {
            if (c.first == ' ') cout << " [Space]";
            else if (c.first == '\n') cout << " [Newline]";
            else if (c.first == '\t') cout << " [Tab]";
            else cout << " '" << c.first << "'";

            cout << " -> " << c.second << endl;
        }
    }
};

// -------------------- DISEASE DIAGNOSIS --------------------
class DiseaseGraph {
    map<string, vector<pair<string, int>>> graph;

public:
    void addLink(string symptom, string disease, int prob) {
        graph[symptom].push_back(make_pair(disease, prob));
    }

    void diagnose(string symptom) {
        printHeader("DISEASE DIAGNOSIS");
        cout << " Symptom: " << symptom << "\n";
        cout << "------------------------------------------------------------\n";

        if (graph.find(symptom) == graph.end()) {
            cout << "Symptom '" << symptom << "' not found in database!\n";
            return;
        }

        auto diseases = graph[symptom];
        sort(diseases.begin(), diseases.end(),
            [](const pair<string, int>& a, const pair<string, int>& b) {
                return a.second > b.second;
            });

        cout << " Possible diseases (with probability):\n";
        for (auto& d : diseases) {
            cout << " - " << setw(20) << left << d.first
                << " - " << d.second << "% ";

            // Visual indicator
            int bars = d.second / 10;
            for (int i = 0; i < bars; i++) cout << "#";
            for (int i = bars; i < 10; i++) cout << ".";
            cout << endl;
        }
    }

    void showGraph() {
        printHeader("DISEASE-SYMPTOM GRAPH");
        cout << " Symptom -> Disease (Probability)\n";
        cout << "------------------------------------------------------------\n";

        for (auto& symptom : graph) {
            cout << " " << setw(20) << left << symptom.first << " -> ";
            for (size_t i = 0; i < symptom.second.size(); i++) {
                cout << symptom.second[i].first << " (" << symptom.second[i].second << "%)";
                if (i != symptom.second.size() - 1) cout << ", ";
            }
            cout << endl;
        }
    }
};

// -------------------- MAIN PROGRAM --------------------
void showMainMenu() {
    clearScreen();
    cout << "\n------------------------------------------------------------\n";
    cout << "            HOSPITAL MANAGEMENT SYSTEM                   \n";
    cout << "                   DSA PROJECT                           \n";
    cout << "------------------------------------------------------------\n";
    cout << "\n [1] Patient Management (Doubly Linked List)\n";
    cout << " [2] Emergency Queue (Priority Queue/Heap)\n";
    cout << " [3] Hospital Navigation (Graph + BFS/DFS)\n";
    cout << " [4] Appointment System (BST)\n";
    cout << " [5] Medicine Inventory (Sorting Algorithms)\n";
    cout << " [6] Medical Report Compression (Huffman Coding)\n";
    cout << " [7] Disease Diagnosis (Graph Search)\n";
    cout << " [8] Display All Data Structures\n";
    cout << " [9] Exit\n";
    cout << "\n------------------------------------------------------------\n";
    cout << " Enter your choice (1-9): ";
}

void initHospital(HospitalGraph& h) {
    h.addDept("Emergency");
    h.addDept("ICU");
    h.addDept("OPD");
    h.addDept("Pharmacy");
    h.addDept("Radiology");
    h.addDept("Lab");
    h.addDept("Surgery");
    h.addDept("Cardiology");

    h.connect("Emergency", "ICU", 50);
    h.connect("Emergency", "OPD", 30);
    h.connect("OPD", "Pharmacy", 20);
    h.connect("OPD", "Lab", 25);
    h.connect("ICU", "Surgery", 40);
    h.connect("Surgery", "Cardiology", 35);
    h.connect("Lab", "Radiology", 30);
    h.connect("Pharmacy", "Radiology", 45);
}

void initDiseases(DiseaseGraph& dg) {
    dg.addLink("Fever", "Common Cold", 60);
    dg.addLink("Fever", "Flu", 70);
    dg.addLink("Fever", "COVID-19", 50);
    dg.addLink("Cough", "Common Cold", 80);
    dg.addLink("Cough", "Flu", 75);
    dg.addLink("Cough", "COVID-19", 85);
    dg.addLink("Headache", "Migraine", 90);
    dg.addLink("Chest Pain", "Heart Attack", 95);
    dg.addLink("Shortness of Breath", "Asthma", 85);
    dg.addLink("Shortness of Breath", "COVID-19", 70);
    dg.addLink("Nausea", "Food Poisoning", 90);
}

int main() {
    srand((unsigned int)time(NULL));

    PatientList patients;
    EmergencyQueue emergencies;
    HospitalGraph hospital;
    AppointmentBST appointments;
    MedicineInventory medicines;
    Huffman huffman;
    DiseaseGraph diseases;

    initHospital(hospital);
    initDiseases(diseases);

    // Add sample data
    medicines.add(1, "Paracetamol", 500, 0.5, "2025-12-31", "Painkiller");
    medicines.add(2, "Amoxicillin", 200, 1.2, "2024-06-30", "Antibiotic");
    medicines.add(3, "Ibuprofen", 300, 0.8, "2025-03-31", "Anti-inflammatory");
    medicines.add(4, "Cetirizine", 150, 0.6, "2024-12-31", "Antihistamine");
    medicines.add(5, "Aspirin", 400, 0.4, "2025-09-30", "Anticoagulant");

    patients.add(1001, "John Doe", 35, "Male", "O+", "123-456-7890");
    patients.add(1002, "Jane Smith", 28, "Female", "A+", "987-654-3210");
    patients.add(1003, "Robert Johnson", 45, "Male", "B+", "555-123-4567");

    time_t now = time(NULL);
    appointments.add(1, 1001, "John Doe", "Dr. Wilson", "Cardiology", now + 3600);
    appointments.add(2, 1002, "Jane Smith", "Dr. Miller", "OPD", now + 7200);

    int choice;
    do {
        showMainMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1: { // Patient Management
            clearScreen();
            vector<string> options = {
                "Add New Patient",
                "Search Patient by ID",
                "Search Patient by Name",
                "Show All Patients",
                "Add Medical Record",
                "Remove Patient",
                "View Medical History"
            };

            int subChoice;
            do {
                clearScreen();
                printMenu("PATIENT MANAGEMENT", options);
                cout << " 0. Back to Main Menu\n";
                cout << "\n Choice: ";
                cin >> subChoice;
                cin.ignore();

                switch (subChoice) {
                case 1: {
                    clearScreen();
                    printHeader("ADD NEW PATIENT");
                    int id, age;
                    string name, gender, blood, contact;

                    cout << " Patient ID: ";
                    cin >> id;
                    cin.ignore();

                    cout << " Full Name: ";
                    getline(cin, name);

                    cout << " Age: ";
                    cin >> age;
                    cin.ignore();

                    cout << " Gender: ";
                    getline(cin, gender);

                    cout << " Blood Group: ";
                    getline(cin, blood);

                    cout << " Contact Number: ";
                    getline(cin, contact);

                    patients.add(id, name, age, gender, blood, contact);
                    pressEnter();
                    break;
                }

                case 2: {
                    clearScreen();
                    printHeader("SEARCH PATIENT BY ID");
                    int id;
                    cout << " Enter Patient ID: ";
                    cin >> id;
                    Patient* p = patients.find(id);
                    if (p) {
                        cout << "\nPatient Found:\n";
                        cout << " ID: " << p->id << endl;
                        cout << " Name: " << p->name << endl;
                        cout << " Age: " << p->age << endl;
                        cout << " Gender: " << p->gender << endl;
                        cout << " Blood Group: " << p->blood << endl;
                        cout << " Contact: " << p->contact << endl;
                    }
                    else {
                        cout << "\nPatient not found!\n";
                    }
                    pressEnter();
                    break;
                }

                case 3: {
                    clearScreen();
                    printHeader("SEARCH PATIENT BY NAME");
                    string name;
                    cout << " Enter Patient Name: ";
                    getline(cin, name);
                    Patient* p = patients.find(name);
                    if (p) {
                        cout << "\nPatient Found:\n";
                        cout << " ID: " << p->id << endl;
                        cout << " Name: " << p->name << endl;
                        cout << " Age: " << p->age << endl;
                        cout << " Gender: " << p->gender << endl;
                        cout << " Blood Group: " << p->blood << endl;
                        cout << " Contact: " << p->contact << endl;
                    }
                    else {
                        cout << "\nPatient not found!\n";
                    }
                    pressEnter();
                    break;
                }

                case 4:
                    clearScreen();
                    patients.showAll();
                    pressEnter();
                    break;

                case 5: {
                    clearScreen();
                    printHeader("ADD MEDICAL RECORD");
                    int id;
                    string record;
                    cout << " Patient ID: ";
                    cin >> id;
                    cin.ignore();
                    cout << " Medical Record: ";
                    getline(cin, record);
                    Patient* p = patients.find(id);
                    if (p) {
                        p->addRecord(record);
                    }
                    else {
                        cout << "Patient not found!\n";
                    }
                    pressEnter();
                    break;
                }

                case 6: {
                    clearScreen();
                    printHeader("REMOVE PATIENT");
                    int id;
                    cout << " Enter Patient ID to remove: ";
                    cin >> id;
                    patients.remove(id);
                    pressEnter();
                    break;
                }

                case 7: {
                    clearScreen();
                    printHeader("VIEW MEDICAL HISTORY");
                    int id;
                    cout << " Enter Patient ID: ";
                    cin >> id;
                    Patient* p = patients.find(id);
                    if (p) {
                        p->showHistory();
                    }
                    else {
                        cout << "Patient not found!\n";
                    }
                    pressEnter();
                    break;
                }

                case 0:
                    break;

                default:
                    cout << "\nInvalid choice!\n";
                    pressEnter();
                }
            } while (subChoice != 0);
            break;
        }

        case 2: { // Emergency Queue
            clearScreen();
            vector<string> options = {
                "Add Emergency Case",
                "Process Next Emergency",
                "Show Queue"
            };

            int subChoice;
            do {
                clearScreen();
                printMenu("EMERGENCY QUEUE", options);
                cout << " 0. Back to Main Menu\n";
                cout << "\n Choice: ";
                cin >> subChoice;
                cin.ignore();

                switch (subChoice) {
                case 1: {
                    clearScreen();
                    printHeader("ADD EMERGENCY CASE");
                    int id, severity;
                    string name, condition;

                    cout << " Case ID: ";
                    cin >> id;
                    cin.ignore();

                    cout << " Patient Name: ";
                    getline(cin, name);

                    cout << " Severity (1-5, where 5 is most severe): ";
                    cin >> severity;
                    cin.ignore();

                    cout << " Condition: ";
                    getline(cin, condition);

                    emergencies.add(id, name, severity, condition);
                    pressEnter();
                    break;
                }

                case 2: {
                    clearScreen();
                    printHeader("PROCESS NEXT EMERGENCY");
                    try {
                        Emergency e = emergencies.getNext();
                        cout << "\nPROCESSING EMERGENCY\n";
                        cout << "------------------------------------------------------------\n";
                        cout << " Patient: " << e.name << endl;
                        cout << " Condition: " << e.condition << endl;
                        cout << " Severity: " << e.severity << " ";
                        for (int i = 0; i < e.severity; i++) cout << "*";
                        for (int i = e.severity; i < 5; i++) cout << ".";
                        cout << endl;

                        char timeStr[26];
                        ctime_s(timeStr, sizeof(timeStr), &e.arrival);
                        string timeStrClean = timeStr;
                        if (!timeStrClean.empty() && timeStrClean.back() == '\n')
                            timeStrClean.pop_back();
                        cout << " Arrival Time: " << timeStrClean << endl;
                    }
                    catch (const runtime_error& e) {
                        cout << " " << e.what() << endl;
                    }
                    pressEnter();
                    break;
                }

                case 3:
                    clearScreen();
                    emergencies.show();
                    pressEnter();
                    break;

                case 0:
                    break;

                default:
                    cout << "\nInvalid choice!\n";
                    pressEnter();
                }
            } while (subChoice != 0);
            break;
        }

        case 3: { // Hospital Navigation
            clearScreen();
            vector<string> options = {
                "Show Hospital Map",
                "Find Shortest Path",
                "BFS Traversal",
                "DFS Traversal"
            };

            int subChoice;
            do {
                clearScreen();
                printMenu("HOSPITAL NAVIGATION", options);
                cout << " 0. Back to Main Menu\n";
                cout << "\n Choice: ";
                cin >> subChoice;
                cin.ignore();

                switch (subChoice) {
                case 1:
                    clearScreen();
                    hospital.showMap();
                    pressEnter();
                    break;

                case 2: {
                    clearScreen();
                    printHeader("FIND SHORTEST PATH");
                    string start, end;
                    cout << " From Department: ";
                    getline(cin, start);
                    cout << " To Department: ";
                    getline(cin, end);
                    vector<string> path = hospital.shortestPath(start, end);
                    if (!path.empty()) {
                        cout << "\nShortest Path Found:\n";
                        cout << " ";
                        for (size_t i = 0; i < path.size(); i++) {
                            cout << path[i];
                            if (i != path.size() - 1) cout << " -> ";
                        }
                        cout << endl;

                        // Calculate total distance (simplified)
                        int estimatedTime = path.size() * 2; // 2 minutes per segment
                        cout << "\n Estimated walking time: " << estimatedTime << " minutes\n";
                    }
                    pressEnter();
                    break;
                }

                case 3: {
                    clearScreen();
                    printHeader("BFS TRAVERSAL");
                    string start;
                    cout << " Starting Department: ";
                    getline(cin, start);
                    hospital.BFS(start);
                    pressEnter();
                    break;
                }

                case 4: {
                    clearScreen();
                    printHeader("DFS TRAVERSAL");
                    string start;
                    cout << " Starting Department: ";
                    getline(cin, start);
                    hospital.DFS(start);
                    pressEnter();
                    break;
                }

                case 0:
                    break;

                default:
                    cout << "\nInvalid choice!\n";
                    pressEnter();
                }
            } while (subChoice != 0);
            break;
        }

        case 4: { // Appointments
            clearScreen();
            vector<string> options = {
                "Schedule Appointment",
                "Show All Appointments"
            };

            int subChoice;
            do {
                clearScreen();
                printMenu("APPOINTMENT SYSTEM", options);
                cout << " 0. Back to Main Menu\n";
                cout << "\n Choice: ";
                cin >> subChoice;
                cin.ignore();

                switch (subChoice) {
                case 1: {
                    clearScreen();
                    printHeader("SCHEDULE APPOINTMENT");
                    int appID, patID;
                    string patName, doc, dept;

                    cout << " Appointment ID: ";
                    cin >> appID;
                    cin.ignore();

                    cout << " Patient ID: ";
                    cin >> patID;
                    cin.ignore();

                    cout << " Patient Name: ";
                    getline(cin, patName);

                    cout << " Doctor Name: ";
                    getline(cin, doc);

                    cout << " Department: ";
                    getline(cin, dept);

                    // Schedule for tomorrow at random hour
                    time_t now = time(NULL);
                    time_t tomorrow = now + 86400; // 24 hours later
                    struct tm timeInfo;
                    localtime_s(&timeInfo, &tomorrow);
                    timeInfo.tm_hour = 9 + (rand() % 8); // Between 9 AM and 5 PM
                    timeInfo.tm_min = 0;
                    time_t appointmentTime = mktime(&timeInfo);

                    appointments.add(appID, patID, patName, doc, dept, appointmentTime);
                    pressEnter();
                    break;
                }

                case 2:
                    clearScreen();
                    appointments.showAll();
                    pressEnter();
                    break;

                case 0:
                    break;

                default:
                    cout << "\nInvalid choice!\n";
                    pressEnter();
                }
            } while (subChoice != 0);
            break;
        }

        case 5: { // Medicine Inventory
            clearScreen();
            vector<string> options = {
                "Add Medicine",
                "Sort by Name (Quick Sort)",
                "Sort by Quantity",
                "Sort by Price",
                "Search Medicine",
                "Show Inventory"
            };

            int subChoice;
            do {
                clearScreen();
                printMenu("MEDICINE INVENTORY", options);
                cout << " 0. Back to Main Menu\n";
                cout << "\n Choice: ";
                cin >> subChoice;
                cin.ignore();

                switch (subChoice) {
                case 1: {
                    clearScreen();
                    printHeader("ADD MEDICINE");
                    int id, qty;
                    double price;
                    string name, expiry, type;

                    cout << " Medicine ID: ";
                    cin >> id;
                    cin.ignore();

                    cout << " Medicine Name: ";
                    getline(cin, name);

                    cout << " Quantity: ";
                    cin >> qty;

                    cout << " Price per unit: $";
                    cin >> price;
                    cin.ignore();

                    cout << " Expiry Date (YYYY-MM-DD): ";
                    getline(cin, expiry);

                    cout << " Type/Category: ";
                    getline(cin, type);

                    medicines.add(id, name, qty, price, expiry, type);
                    pressEnter();
                    break;
                }

                case 2:
                    clearScreen();
                    medicines.sortByName();
                    pressEnter();
                    break;

                case 3:
                    clearScreen();
                    medicines.sortByQty();
                    pressEnter();
                    break;

                case 4:
                    clearScreen();
                    medicines.sortByPrice();
                    pressEnter();
                    break;

                case 5: {
                    clearScreen();
                    printHeader("SEARCH MEDICINE");
                    string name;
                    cout << " Enter Medicine Name: ";
                    getline(cin, name);
                    medicines.search(name);
                    pressEnter();
                    break;
                }

                case 6:
                    clearScreen();
                    medicines.show();
                    pressEnter();
                    break;

                case 0:
                    break;

                default:
                    cout << "\nInvalid choice!\n";
                    pressEnter();
                }
            } while (subChoice != 0);
            break;
        }

        case 6: { // Huffman Coding
            clearScreen();
            vector<string> options = {
                "Compress Medical Report",
                "Show Huffman Codes"
            };

            int subChoice;
            do {
                clearScreen();
                printMenu("HUFFMAN CODING", options);
                cout << " 0. Back to Main Menu\n";
                cout << "\n Choice: ";
                cin >> subChoice;
                cin.ignore();

                switch (subChoice) {
                case 1: {
                    clearScreen();
                    printHeader("COMPRESS MEDICAL REPORT");
                    string text;
                    cout << " Enter medical report text:\n ";
                    getline(cin, text);

                    if (text.empty()) {
                        cout << "\nText cannot be empty!\n";
                    }
                    else {
                        string compressed = huffman.compress(text);
                        if (!compressed.empty()) {
                            cout << "\nCompression Successful!\n";
                            cout << "------------------------------------------------------------\n";
                            cout << " Original Text: " << text << "\n";
                            cout << " Original Size: " << text.length() * 8 << " bits\n";
                            cout << " Compressed: " << compressed << "\n";
                            cout << " Compressed Size: " << compressed.length() << " bits\n";

                            double ratio = ((text.length() * 8.0 - compressed.length()) / (text.length() * 8.0)) * 100.0;
                            cout << " Compression Ratio: " << fixed << setprecision(2) << ratio << "%\n";

                            if (ratio > 0) {
                                cout << " Space Saved: " << text.length() * 8 - compressed.length() << " bits\n";
                            }
                        }
                    }
                    pressEnter();
                    break;
                }

                case 2:
                    clearScreen();
                    huffman.showCodes();
                    pressEnter();
                    break;

                case 0:
                    break;

                default:
                    cout << "\nInvalid choice!\n";
                    pressEnter();
                }
            } while (subChoice != 0);
            break;
        }

        case 7: { // Disease Diagnosis
            clearScreen();
            vector<string> options = {
                "Diagnose from Symptom",
                "Show Disease Graph"
            };

            int subChoice;
            do {
                clearScreen();
                printMenu("DISEASE DIAGNOSIS", options);
                cout << " 0. Back to Main Menu\n";
                cout << "\n Choice: ";
                cin >> subChoice;
                cin.ignore();

                switch (subChoice) {
                case 1: {
                    clearScreen();
                    printHeader("DIAGNOSE DISEASE");
                    string symptom;
                    cout << " Available symptoms: Fever, Cough, Headache, Chest Pain,\n";
                    cout << " Shortness of Breath, Nausea\n";
                    cout << "\n Enter symptom: ";
                    getline(cin, symptom);
                    diseases.diagnose(symptom);
                    pressEnter();
                    break;
                }

                case 2:
                    clearScreen();
                    diseases.showGraph();
                    pressEnter();
                    break;

                case 0:
                    break;

                default:
                    cout << "\nInvalid choice!\n";
                    pressEnter();
                }
            } while (subChoice != 0);
            break;
        }

        case 8: { // Show All Data
            clearScreen();
            printHeader("ALL DATA STRUCTURES");
            cout << " Displaying all data structures...\n";
            cout << "------------------------------------------------------------\n";

            patients.showAll();
            cout << "\n------------------------------------------------------------\n";

            emergencies.show();
            cout << "\n------------------------------------------------------------\n";

            hospital.showMap();
            cout << "\n------------------------------------------------------------\n";

            appointments.showAll();
            cout << "\n------------------------------------------------------------\n";

            medicines.show();
            cout << "\n------------------------------------------------------------\n";

            diseases.showGraph();

            pressEnter();
            break;
        }

        case 9: {
            clearScreen();
            printHeader("EXIT");
            cout << " Thank you for using the Hospital Management System!\n";
            cout << " Project by: [Zia Kazmi, Usman Khan, Areeba Nizami]\n";
            cout << " DSA Concepts Demonstrated:\n";
            cout << " - Doubly Linked List (Patients)\n";
            cout << " - Priority Queue/Heap (Emergency)\n";
            cout << " - Graph + BFS/DFS + Dijkstra (Navigation)\n";
            cout << " - Binary Search Tree (Appointments)\n";
            cout << " - Sorting Algorithms (Medicine Inventory)\n";
            cout << " - Huffman Coding (Compression)\n";
            cout << " - Graph Search (Disease Diagnosis)\n";
            cout << "\n Press Enter to exit...";
            cin.get();
            break;
        }

        default:
            cout << "\nInvalid choice! Please enter 1-9.\n";
            pressEnter();
        }
    } while (choice != 9);

    return 0;
}