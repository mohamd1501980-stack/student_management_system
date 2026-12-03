// Student Management System v2 - Improved console UI (colors, boxes, tables)
// Compile: g++ -std=c++17 student_management_v2.cpp -o sms
// Uses the same students.txt format as v1, so your old data still works.
#define NOMINMAX
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <limits>
#include <cctype>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

struct Student {
    int id;
    string name;
    int age;
    string major;
    double gpa;
};

const string DB_FILE = "students.txt";
const int W = 62; // banner width

namespace C {
    const string RST = "\033[0m", BLD = "\033[1m", DIM = "\033[2m";
    const string RED = "\033[31m", GRN = "\033[32m", YEL = "\033[33m";
    const string BLU = "\033[34m", MAG = "\033[35m", CYN = "\033[36m";
}

// ---------- Console helpers ----------
void initConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(h, &mode)) SetConsoleMode(h, mode | 0x0004); // enable ANSI colors
#endif
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

string rep(const string& s, int n) {
    string r;
    for (int i = 0; i < n; ++i) r += s;
    return r;
}

string cut(const string& s, size_t n) {
    return s.size() > n ? s.substr(0, n - 2) + ".." : s;
}

void banner(const string& title) {
    clearScreen();
    int pad = (W - 2 - (int)title.size()) / 2;
    int rest = W - 2 - pad - (int)title.size();
    cout << C::CYN << "╔" << rep("═", W - 2) << "╗\n";
    cout << "║" << string(pad, ' ') << C::BLD << C::YEL << title << C::RST << C::CYN
         << string(rest, ' ') << "║\n";
    cout << "╚" << rep("═", W - 2) << "╝" << C::RST << "\n\n";
}

void ok(const string& m)   { cout << "\n  " << C::GRN << "✔ " << m << C::RST << "\n"; }
void err(const string& m)  { cout << "\n  " << C::RED << "✘ " << m << C::RST << "\n"; }
void note(const string& m) { cout << "\n  " << C::YEL << "• " << m << C::RST << "\n"; }

void pause() {
    cout << "\n  " << C::DIM << "Press Enter to go back..." << C::RST;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string prompt(const string& label) {
    return "  " + C::CYN + "›" + C::RST + " " + label;
}

// ---------- Input ----------
int readInt(const string& label, int minV = 0, int maxV = 1000000) {
    int x;
    while (true) {
        cout << prompt(label);
        if (cin >> x && x >= minV && x <= maxV) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "    " << C::RED << "Invalid input, try again." << C::RST << "\n";
    }
}

double readDouble(const string& label, double minV, double maxV) {
    double x;
    while (true) {
        cout << prompt(label);
        if (cin >> x && x >= minV && x <= maxV) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "    " << C::RED << "Invalid input, try again." << C::RST << "\n";
    }
}

string readLine(const string& label) {
    string s;
    do {
        cout << prompt(label);
        getline(cin, s);
    } while (s.empty());
    return s;
}

bool confirm(const string& label) {
    cout << prompt(label + " (y/n): ");
    string s;
    getline(cin, s);
    return !s.empty() && tolower((unsigned char)s[0]) == 'y';
}

// ---------- Storage ----------
void saveAll(const vector<Student>& v) {
    ofstream out(DB_FILE);
    for (const auto& s : v)
        out << s.id << '|' << s.name << '|' << s.age << '|' << s.major << '|' << s.gpa << '\n';
}

vector<Student> loadAll() {
    vector<Student> v;
    ifstream in(DB_FILE);
    string line;
    while (getline(in, line)) {
        stringstream ss(line);
        string id, name, age, major, gpa;
        getline(ss, id, '|');
        getline(ss, name, '|');
        getline(ss, age, '|');
        getline(ss, major, '|');
        getline(ss, gpa, '|');
        if (id.empty()) continue;
        try { v.push_back({stoi(id), name, stoi(age), major, stod(gpa)}); } catch (...) {}
    }
    return v;
}

int findIndex(const vector<Student>& v, int id) {
    for (size_t i = 0; i < v.size(); ++i)
        if (v[i].id == id) return (int)i;
    return -1;
}

// ---------- Table ----------
const int COLS[5] = {6, 22, 5, 18, 6};

void tableLine(const string& l, const string& m, const string& r) {
    cout << "  " << C::CYN << l;
    for (int i = 0; i < 5; ++i) cout << rep("─", COLS[i] + 2) << (i < 4 ? m : r);
    cout << C::RST << "\n";
}

string gpaColor(double g) {
    if (g >= 3.0) return C::GRN;
    if (g >= 2.0) return C::YEL;
    return C::RED;
}

void printTable(const vector<Student>& list) {
    tableLine("┌", "┬", "┐");
    cout << "  " << C::CYN << "│" << C::RST << C::BLD;
    const char* heads[5] = {"ID", "Name", "Age", "Major", "GPA"};
    for (int i = 0; i < 5; ++i)
        cout << " " << left << setw(COLS[i]) << heads[i] << " " << C::CYN << "│" << C::RST << C::BLD;
    cout << C::RST << "\n";
    tableLine("├", "┼", "┤");
    for (const auto& s : list) {
        stringstream g;
        g << fixed << setprecision(2) << s.gpa;
        cout << "  " << C::CYN << "│" << C::RST
             << " " << left << setw(COLS[0]) << s.id << " " << C::CYN << "│" << C::RST
             << " " << left << setw(COLS[1]) << cut(s.name, COLS[1]) << " " << C::CYN << "│" << C::RST
             << " " << left << setw(COLS[2]) << s.age << " " << C::CYN << "│" << C::RST
             << " " << left << setw(COLS[3]) << cut(s.major, COLS[3]) << " " << C::CYN << "│" << C::RST
             << " " << gpaColor(s.gpa) << left << setw(COLS[4]) << g.str() << C::RST
             << " " << C::CYN << "│" << C::RST << "\n";
    }
    tableLine("└", "┴", "┘");
}

// ---------- Features ----------
void addStudent(vector<Student>& v) {
    banner("ADD NEW STUDENT");
    Student s;
    s.id = readInt("ID            : ", 1);
    if (findIndex(v, s.id) != -1) { err("This ID already exists."); return pause(); }
    s.name  = readLine("Name          : ");
    s.age   = readInt("Age           : ", 5, 100);
    s.major = readLine("Major         : ");
    s.gpa   = readDouble("GPA (0 - 4)   : ", 0.0, 4.0);
    v.push_back(s);
    saveAll(v);
    ok("Student added successfully.");
    pause();
}

void showAll(const vector<Student>& v) {
    banner("ALL STUDENTS");
    if (v.empty()) note("No students yet. Add some from the main menu.");
    else {
        printTable(v);
        cout << "\n  " << C::DIM << "Total: " << v.size() << " student(s)" << C::RST << "\n";
    }
    pause();
}

void searchStudent(const vector<Student>& v) {
    banner("SEARCH");
    cout << "   " << C::CYN << "[1]" << C::RST << " By ID\n";
    cout << "   " << C::CYN << "[2]" << C::RST << " By name\n\n";
    int c = readInt("Choice: ", 1, 2);
    vector<Student> res;
    if (c == 1) {
        int i = findIndex(v, readInt("ID: ", 1));
        if (i != -1) res.push_back(v[i]);
    } else {
        string q = readLine("Name contains: ");
        transform(q.begin(), q.end(), q.begin(), ::tolower);
        for (const auto& s : v) {
            string n = s.name;
            transform(n.begin(), n.end(), n.begin(), ::tolower);
            if (n.find(q) != string::npos) res.push_back(s);
        }
    }
    cout << "\n";
    if (res.empty()) err("No match found.");
    else printTable(res);
    pause();
}

void updateStudent(vector<Student>& v) {
    banner("UPDATE STUDENT");
    int i = findIndex(v, readInt("ID: ", 1));
    if (i == -1) { err("Student not found."); return pause(); }
    cout << "\n";
    printTable({v[i]});
    cout << "\n";
    Student& s = v[i];
    s.name  = readLine("New name     : ");
    s.age   = readInt("New age      : ", 5, 100);
    s.major = readLine("New major    : ");
    s.gpa   = readDouble("New GPA (0-4): ", 0.0, 4.0);
    saveAll(v);
    ok("Student updated.");
    pause();
}

void deleteStudent(vector<Student>& v) {
    banner("DELETE STUDENT");
    int i = findIndex(v, readInt("ID: ", 1));
    if (i == -1) { err("Student not found."); return pause(); }
    cout << "\n";
    printTable({v[i]});
    cout << "\n";
    if (confirm("Delete this student?")) {
        v.erase(v.begin() + i);
        saveAll(v);
        ok("Student deleted.");
    } else note("Cancelled.");
    pause();
}

void sortMenu(vector<Student>& v) {
    banner("SORT STUDENTS");
    cout << "   " << C::CYN << "[1]" << C::RST << " By name (A-Z)\n";
    cout << "   " << C::CYN << "[2]" << C::RST << " By GPA (high to low)\n";
    cout << "   " << C::CYN << "[3]" << C::RST << " By ID\n\n";
    int c = readInt("Choice: ", 1, 3);
    if (c == 1) sort(v.begin(), v.end(), [](const Student& a, const Student& b) { return a.name < b.name; });
    else if (c == 2) sort(v.begin(), v.end(), [](const Student& a, const Student& b) { return a.gpa > b.gpa; });
    else sort(v.begin(), v.end(), [](const Student& a, const Student& b) { return a.id < b.id; });
    saveAll(v);
    showAll(v);
}

void bar(const string& label, int count, int total, const string& color) {
    int len = total ? (count * 30) / total : 0;
    cout << "  " << left << setw(18) << label << color << rep("█", len) << C::DIM
         << rep("░", 30 - len) << C::RST << " " << count << "\n";
}

void statistics(const vector<Student>& v) {
    banner("STATISTICS");
    if (v.empty()) { note("No data yet."); return pause(); }
    double sum = 0;
    const Student* best = &v[0];
    int ex = 0, good = 0, pass = 0, weak = 0;
    for (const auto& s : v) {
        sum += s.gpa;
        if (s.gpa > best->gpa) best = &s;
        if (s.gpa >= 3.5) ex++;
        else if (s.gpa >= 3.0) good++;
        else if (s.gpa >= 2.0) pass++;
        else weak++;
    }
    cout << "  Total students : " << C::BLD << v.size() << C::RST << "\n";
    cout << "  Average GPA    : " << C::BLD << fixed << setprecision(2) << sum / v.size() << C::RST << "\n";
    cout << "  Top student    : " << C::BLD << C::GRN << best->name << C::RST
         << " (" << best->gpa << ")\n\n";
    cout << "  " << C::BLD << "GPA distribution" << C::RST << "\n\n";
    bar("Excellent (3.5+)", ex, (int)v.size(), C::GRN);
    bar("Good (3.0-3.49)", good, (int)v.size(), C::CYN);
    bar("Pass (2.0-2.99)", pass, (int)v.size(), C::YEL);
    bar("Weak (<2.0)", weak, (int)v.size(), C::RED);
    pause();
}

// ---------- Main menu ----------
void menuItem(const string& key, const string& label, const string& color = C::CYN) {
    cout << "   " << color << "[" << C::BLD << key << C::RST << color << "]" << C::RST << "  " << label << "\n";
}

int main() {
    initConsole();
    vector<Student> students = loadAll();
    while (true) {
        banner("STUDENT MANAGEMENT SYSTEM");
        double avg = 0;
        for (const auto& s : students) avg += s.gpa;
        if (!students.empty()) avg /= students.size();
        cout << "  " << C::DIM << "Students: " << C::RST << C::BLD << students.size() << C::RST
             << "     " << C::DIM << "Average GPA: " << C::RST << C::BLD
             << fixed << setprecision(2) << avg << C::RST << "\n\n";
        cout << "  " << C::CYN << rep("─", W - 4) << C::RST << "\n\n";
        menuItem("1", "Add student");
        menuItem("2", "Show all students");
        menuItem("3", "Search");
        menuItem("4", "Update student");
        menuItem("5", "Delete student");
        menuItem("6", "Sort");
        menuItem("7", "Statistics");
        menuItem("0", "Exit", C::RED);
        cout << "\n  " << C::CYN << rep("─", W - 4) << C::RST << "\n\n";
        int c = readInt("Choose an option: ", 0, 7);
        switch (c) {
            case 1: addStudent(students); break;
            case 2: showAll(students); break;
            case 3: searchStudent(students); break;
            case 4: updateStudent(students); break;
            case 5: deleteStudent(students); break;
            case 6: sortMenu(students); break;
            case 7: statistics(students); break;
            case 0:
                cout << "\n  " << C::GRN << "Goodbye!" << C::RST << "\n\n";
                return 0;
        }
    }
}
