/*
 * ╔══════════════════════════════════════════════════════════════╗
 * ║          STUDENT MANAGEMENT SYSTEM — C++                    ║
 * ║   File Handling | Menu-Driven | Persistent Storage          ║
 * ╚══════════════════════════════════════════════════════════════╝
 */

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>
#include <sstream>
#include <climits>
#include <cstring>

using namespace std;

// ─────────────────────────────────────────────
//  CONSTANTS
// ─────────────────────────────────────────────
const string DATA_FILE    = "students.dat";
const string BACKUP_FILE  = "students_backup.dat";
const int    COL_W        = 18;

// ─────────────────────────────────────────────
//  STUDENT STRUCTURE
// ─────────────────────────────────────────────
struct Student {
    int    id;
    char   name[50];
    char   course[40];
    int    year;          // 1 – 4
    float  gpa;           // 0.0 – 4.0
    char   email[60];
    char   phone[15];
};

// ─────────────────────────────────────────────
//  COLOUR / UI HELPERS  (ANSI escape codes)
// ─────────────────────────────────────────────
namespace clr {
    const string RESET   = "\033[0m";
    const string BOLD    = "\033[1m";
    const string CYAN    = "\033[36m";
    const string GREEN   = "\033[32m";
    const string YELLOW  = "\033[33m";
    const string RED     = "\033[31m";
    const string MAGENTA = "\033[35m";
    const string BLUE    = "\033[34m";
    const string WHITE   = "\033[97m";
    const string DIM     = "\033[2m";
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pause() {
    cout << "\n" << clr::DIM << "  Press Enter to continue..." << clr::RESET;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void printLine(const string& c = "\xe2\x94\x80", int len = 68) {
    cout << clr::DIM;
    for (int i = 0; i < len; i++) cout << c;
    cout << clr::RESET << "\n";
}

void printHeader(const string& title) {
    clearScreen();
    cout << "\n";
    printLine("=");
    cout << clr::BOLD << clr::CYAN
         << "  ◆ " << title
         << clr::RESET << "\n";
    printLine("=");
    cout << "\n";
}

void printSuccess(const string& msg) {
    cout << "\n  " << clr::GREEN << "✔  " << msg << clr::RESET << "\n";
}

void printError(const string& msg) {
    cout << "\n  " << clr::RED << "✘  " << msg << clr::RESET << "\n";
}

void printInfo(const string& msg) {
    cout << "\n  " << clr::YELLOW << "ℹ  " << msg << clr::RESET << "\n";
}

// ─────────────────────────────────────────────
//  INPUT HELPERS
// ─────────────────────────────────────────────
string getStringInput(const string& prompt) {
    string val;
    cout << clr::CYAN << "  " << prompt << clr::RESET;
    getline(cin, val);
    return val;
}

int getIntInput(const string& prompt, int lo = INT_MIN, int hi = INT_MAX) {
    int val;
    while (true) {
        cout << clr::CYAN << "  " << prompt << clr::RESET;
        if (cin >> val && val >= lo && val <= hi) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        printError("Invalid input. Please try again.");
    }
}

float getFloatInput(const string& prompt, float lo = 0.0f, float hi = 4.0f) {
    float val;
    while (true) {
        cout << clr::CYAN << "  " << prompt << clr::RESET;
        if (cin >> val && val >= lo && val <= hi) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        printError("Invalid input. Enter a value between " +
                   to_string((int)lo) + " and " + to_string((int)hi) + ".");
    }
}

// ─────────────────────────────────────────────
//  FILE OPERATIONS
// ─────────────────────────────────────────────
vector<Student> loadAll() {
    vector<Student> list;
    ifstream fin(DATA_FILE, ios::binary);
    if (!fin) return list;
    Student s;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student)))
        list.push_back(s);
    fin.close();
    return list;
}

bool saveAll(const vector<Student>& list) {
    // backup first
    ifstream src(DATA_FILE, ios::binary);
    if (src) {
        ofstream bak(BACKUP_FILE, ios::binary);
        bak << src.rdbuf();
    }
    src.close();

    ofstream fout(DATA_FILE, ios::binary | ios::trunc);
    if (!fout) return false;
    for (const auto& s : list)
        fout.write(reinterpret_cast<const char*>(&s), sizeof(Student));
    fout.close();
    return true;
}

int nextID(const vector<Student>& list) {
    int maxID = 1000;
    for (const auto& s : list)
        if (s.id > maxID) maxID = s.id;
    return maxID + 1;
}

bool idExists(const vector<Student>& list, int id) {
    for (const auto& s : list)
        if (s.id == id) return true;
    return false;
}

// ─────────────────────────────────────────────
//  DISPLAY HELPERS
// ─────────────────────────────────────────────
string gpaGrade(float gpa) {
    if (gpa >= 3.7f) return "A+";
    if (gpa >= 3.3f) return "A ";
    if (gpa >= 3.0f) return "A-";
    if (gpa >= 2.7f) return "B+";
    if (gpa >= 2.3f) return "B ";
    if (gpa >= 2.0f) return "B-";
    if (gpa >= 1.0f) return "C ";
    return "F ";
}

string gpaColor(float gpa) {
    if (gpa >= 3.5f) return clr::GREEN;
    if (gpa >= 2.5f) return clr::YELLOW;
    return clr::RED;
}

void printTableHeader() {
    cout << clr::BOLD << clr::WHITE;
    cout << "  " << left
         << setw(6)  << "ID"
         << setw(22) << "Name"
         << setw(20) << "Course"
         << setw(6)  << "Year"
         << setw(8)  << "GPA"
         << setw(7)  << "Grade"
         << "\n";
    cout << clr::RESET;
    printLine();
}

void printStudentRow(const Student& s) {
    cout << "  " << left
         << clr::BLUE  << setw(6)  << s.id        << clr::RESET
         << clr::WHITE << setw(22) << s.name       << clr::RESET
         << clr::DIM   << setw(20) << s.course     << clr::RESET
         << clr::CYAN  << setw(6)  << ("Y" + to_string(s.year)) << clr::RESET
         << gpaColor(s.gpa) << setw(8) << fixed << setprecision(2) << s.gpa << clr::RESET
         << clr::YELLOW << setw(7) << gpaGrade(s.gpa) << clr::RESET
         << "\n";
}

void printStudentCard(const Student& s) {
    printLine("-");
    auto field = [](const string& label, const string& value) {
        cout << "  " << clr::DIM << setw(12) << left << label
             << clr::RESET << clr::WHITE << value << clr::RESET << "\n";
    };
    field("ID",      to_string(s.id));
    field("Name",    s.name);
    field("Course",  s.course);
    field("Year",    "Year " + to_string(s.year));
    field("Email",   s.email);
    field("Phone",   s.phone);
    cout << "  " << clr::DIM << setw(12) << left << "GPA"
         << clr::RESET
         << gpaColor(s.gpa) << clr::BOLD
         << fixed << setprecision(2) << s.gpa
         << "  (" << gpaGrade(s.gpa) << ")"
         << clr::RESET << "\n";
    printLine("-");
}

// ─────────────────────────────────────────────
//  CORE OPERATIONS
// ─────────────────────────────────────────────

// 1. ADD STUDENT
void addStudent() {
    printHeader("ADD NEW STUDENT");
    auto list = loadAll();

    Student s;
    s.id = nextID(list);
    cout << "  " << clr::DIM << "Auto-assigned ID: "
         << clr::CYAN << clr::BOLD << s.id << clr::RESET << "\n\n";

    string name = getStringInput("Full Name       : ");
    if (name.empty()) { printError("Name cannot be empty."); pause(); return; }
    strncpy(s.name, name.c_str(), 49); s.name[49] = '\0';

    string course = getStringInput("Course / Major  : ");
    if (course.empty()) { printError("Course cannot be empty."); pause(); return; }
    strncpy(s.course, course.c_str(), 39); s.course[39] = '\0';

    s.year = getIntInput("Year (1-4)      : ", 1, 4);
    s.gpa  = getFloatInput("GPA (0.0-4.0)   : ", 0.0f, 4.0f);

    string email = getStringInput("Email           : ");
    strncpy(s.email, email.c_str(), 59); s.email[59] = '\0';

    string phone = getStringInput("Phone           : ");
    strncpy(s.phone, phone.c_str(), 14); s.phone[14] = '\0';

    list.push_back(s);
    if (saveAll(list))
        printSuccess("Student added successfully!  (ID: " + to_string(s.id) + ")");
    else
        printError("Failed to save record.");
    pause();
}

// 2. DISPLAY ALL
void displayAll() {
    printHeader("ALL STUDENTS");
    auto list = loadAll();
    if (list.empty()) {
        printInfo("No student records found.");
        pause();
        return;
    }
    cout << "  " << clr::DIM << "Total records: "
         << clr::YELLOW << list.size() << clr::RESET << "\n\n";
    printTableHeader();
    for (const auto& s : list)
        printStudentRow(s);
    printLine();
    pause();
}

// 3. SEARCH STUDENT
void searchStudent() {
    printHeader("SEARCH STUDENT");
    cout << "  Search by:\n"
         << "  " << clr::CYAN << "[1]" << clr::RESET << " Student ID\n"
         << "  " << clr::CYAN << "[2]" << clr::RESET << " Name\n"
         << "  " << clr::CYAN << "[3]" << clr::RESET << " Course\n\n";
    int choice = getIntInput("Choice: ", 1, 3);

    auto list = loadAll();
    vector<Student> results;

    if (choice == 1) {
        int id = getIntInput("\n  Enter Student ID: ", 1);
        for (const auto& s : list)
            if (s.id == id) results.push_back(s);
    } else if (choice == 2) {
        string kw = getStringInput("\n  Enter Name (partial): ");
        transform(kw.begin(), kw.end(), kw.begin(), ::tolower);
        for (const auto& s : list) {
            string n = s.name;
            transform(n.begin(), n.end(), n.begin(), ::tolower);
            if (n.find(kw) != string::npos) results.push_back(s);
        }
    } else {
        string kw = getStringInput("\n  Enter Course (partial): ");
        transform(kw.begin(), kw.end(), kw.begin(), ::tolower);
        for (const auto& s : list) {
            string c = s.course;
            transform(c.begin(), c.end(), c.begin(), ::tolower);
            if (c.find(kw) != string::npos) results.push_back(s);
        }
    }

    cout << "\n";
    if (results.empty()) {
        printInfo("No matching records found.");
    } else {
        cout << "  " << clr::GREEN << results.size()
             << " record(s) found:" << clr::RESET << "\n\n";
        for (const auto& s : results) printStudentCard(s);
    }
    pause();
}

// 4. UPDATE STUDENT
void updateStudent() {
    printHeader("UPDATE STUDENT RECORD");
    int id = getIntInput("Enter Student ID to update: ", 1);

    auto list = loadAll();
    int idx = -1;
    for (int i = 0; i < (int)list.size(); i++)
        if (list[i].id == id) { idx = i; break; }

    if (idx == -1) { printError("Student ID not found."); pause(); return; }

    cout << "\n  " << clr::YELLOW << "Current Record:" << clr::RESET << "\n";
    printStudentCard(list[idx]);

    cout << "\n  " << clr::DIM
         << "(Leave blank to keep current value)\n\n" << clr::RESET;

    auto update = [](char* field, int maxLen, const string& prompt) {
        cout << clr::CYAN << "  " << prompt << clr::RESET;
        string val; getline(cin, val);
        if (!val.empty()) {
            strncpy(field, val.c_str(), maxLen - 1);
            field[maxLen - 1] = '\0';
        }
    };

    update(list[idx].name,   50, "Name    [" + string(list[idx].name)   + "]: ");
    update(list[idx].course, 40, "Course  [" + string(list[idx].course) + "]: ");

    cout << clr::CYAN << "  Year [" << list[idx].year << "] (1-4, 0=skip): " << clr::RESET;
    int yr; cin >> yr; cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (yr >= 1 && yr <= 4) list[idx].year = yr;

    cout << clr::CYAN << "  GPA  [" << fixed << setprecision(2)
         << list[idx].gpa << "] (0.0-4.0, -1=skip): " << clr::RESET;
    float gpa; cin >> gpa; cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (gpa >= 0.0f && gpa <= 4.0f) list[idx].gpa = gpa;

    update(list[idx].email, 60, "Email   [" + string(list[idx].email) + "]: ");
    update(list[idx].phone, 15, "Phone   [" + string(list[idx].phone) + "]: ");

    if (saveAll(list))
        printSuccess("Record updated successfully!");
    else
        printError("Failed to update record.");
    pause();
}

// 5. DELETE STUDENT
void deleteStudent() {
    printHeader("DELETE STUDENT RECORD");
    int id = getIntInput("Enter Student ID to delete: ", 1);

    auto list = loadAll();
    int idx = -1;
    for (int i = 0; i < (int)list.size(); i++)
        if (list[i].id == id) { idx = i; break; }

    if (idx == -1) { printError("Student ID not found."); pause(); return; }

    cout << "\n  " << clr::YELLOW << "Record to delete:" << clr::RESET << "\n";
    printStudentCard(list[idx]);

    cout << "  " << clr::RED << clr::BOLD
         << "Confirm deletion? [y/N]: " << clr::RESET;
    char c; cin >> c; cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (c == 'y' || c == 'Y') {
        list.erase(list.begin() + idx);
        if (saveAll(list))
            printSuccess("Record deleted successfully.");
        else
            printError("Failed to delete record.");
    } else {
        printInfo("Deletion cancelled.");
    }
    pause();
}

// 6. STATISTICS
void showStats() {
    printHeader("STATISTICS & ANALYTICS");
    auto list = loadAll();
    if (list.empty()) { printInfo("No data available."); pause(); return; }

    float sumGPA = 0; float maxGPA = 0; float minGPA = 4.0f;
    int yr[5] = {0};
    for (const auto& s : list) {
        sumGPA += s.gpa;
        if (s.gpa > maxGPA) maxGPA = s.gpa;
        if (s.gpa < minGPA) minGPA = s.gpa;
        if (s.year >= 1 && s.year <= 4) yr[s.year]++;
    }
    float avg = sumGPA / list.size();

    cout << "  " << clr::BOLD << "Overview\n" << clr::RESET;
    printLine("-", 40);
    cout << "  " << clr::DIM << left << setw(28) << "Total Students"
         << clr::WHITE << list.size() << clr::RESET << "\n";
    cout << "  " << clr::DIM << setw(28) << "Average GPA"
         << gpaColor(avg) << fixed << setprecision(2) << avg << clr::RESET << "\n";
    cout << "  " << clr::DIM << setw(28) << "Highest GPA"
         << clr::GREEN << maxGPA << clr::RESET << "\n";
    cout << "  " << clr::DIM << setw(28) << "Lowest GPA"
         << clr::RED << minGPA << clr::RESET << "\n";

    cout << "\n  " << clr::BOLD << "Students per Year\n" << clr::RESET;
    printLine("-", 40);
    for (int i = 1; i <= 4; i++) {
        int bars = (list.size() > 0) ? (yr[i] * 20 / list.size()) : 0;
        cout << "  " << clr::DIM << "Year " << i << "  "
             << clr::CYAN;
        for (int b = 0; b < bars; b++) cout << "█";
        cout << clr::RESET << "  " << yr[i] << "\n";
    }

    cout << "\n  " << clr::BOLD << "GPA Distribution\n" << clr::RESET;
    printLine("-", 40);
    int aPlus=0, a=0, b=0, c=0, f=0;
    for (const auto& s : list) {
        if (s.gpa >= 3.7f) aPlus++;
        else if (s.gpa >= 3.0f) a++;
        else if (s.gpa >= 2.0f) b++;
        else if (s.gpa >= 1.0f) c++;
        else f++;
    }
    auto bar = [&](const string& label, int count) {
        int w = (list.size() > 0) ? (count * 20 / list.size()) : 0;
        cout << "  " << clr::DIM << setw(6) << label << clr::RESET
             << clr::GREEN;
        for (int i = 0; i < w; i++) cout << "▪";
        cout << clr::RESET << "  " << count << "\n";
    };
    bar("A+/A ", aPlus); bar("A-/B+", a);
    bar("B/B- ", b);     bar("C    ", c);  bar("F    ", f);
    pause();
}

// 7. EXPORT TO CSV
void exportCSV() {
    printHeader("EXPORT TO CSV");
    auto list = loadAll();
    if (list.empty()) { printInfo("Nothing to export."); pause(); return; }

    string filename = getStringInput("Output filename (e.g. export.csv): ");
    if (filename.empty()) filename = "students_export.csv";

    ofstream fout(filename);
    if (!fout) { printError("Cannot create file: " + filename); pause(); return; }

    fout << "ID,Name,Course,Year,GPA,Grade,Email,Phone\n";
    for (const auto& s : list)
        fout << s.id << ","
             << "\"" << s.name   << "\","
             << "\"" << s.course << "\","
             << s.year << ","
             << fixed << setprecision(2) << s.gpa << ","
             << gpaGrade(s.gpa) << ","
             << "\"" << s.email << "\","
             << "\"" << s.phone << "\"\n";
    fout.close();
    printSuccess("Exported " + to_string(list.size()) + " records to " + filename);
    pause();
}

// ─────────────────────────────────────────────
//  MAIN MENU
// ─────────────────────────────────────────────
void showMenu() {
    cout << "\n";
    cout << clr::BOLD << clr::WHITE;
    cout << "  ╔══════════════════════════════╗\n";
    cout << "  ║   STUDENT MANAGEMENT SYSTEM  ║\n";
    cout << "  ╚══════════════════════════════╝\n\n" << clr::RESET;

    auto opt = [](const string& key, const string& label) {
        cout << "  " << clr::CYAN << clr::BOLD << "[" << key << "]"
             << clr::RESET << "  " << label << "\n";
    };
    opt("1", "Add    Student");
    opt("2", "View   All Students");
    opt("3", "Search Student");
    opt("4", "Update Student");
    opt("5", "Delete Student");
    opt("6", "Statistics");
    opt("7", "Export to CSV");
    cout << "\n";
    opt("0", clr::RED + "Exit" + clr::RESET);
    cout << "\n";
    printLine("-", 40);
}

// ─────────────────────────────────────────────
//  ENTRY POINT
// ─────────────────────────────────────────────
int main() {
    // Seed data (runs only once — skipped if file already exists)
    {
        ifstream check(DATA_FILE, ios::binary);
        if (!check) {
            // Add 3 sample students
            vector<Student> seed;
            auto make = [](int id, const char* name, const char* course,
                           int yr, float gpa,
                           const char* email, const char* phone) -> Student {
                Student s{};
                s.id   = id;
                s.year = yr;
                s.gpa  = gpa;
                strncpy(s.name,   name,   49);
                strncpy(s.course, course, 39);
                strncpy(s.email,  email,  59);
                strncpy(s.phone,  phone,  14);
                return s;
            };
            seed.push_back(make(1001,"Alice Johnson","Computer Science",2,3.85,"alice@uni.edu","555-0101"));
            seed.push_back(make(1002,"Bob Martinez", "Data Engineering", 3,3.20,"bob@uni.edu",  "555-0202"));
            seed.push_back(make(1003,"Carol Singh",  "AI & ML",          1,3.95,"carol@uni.edu","555-0303"));
            saveAll(seed);
        }
    }

    int choice;
    do {
        clearScreen();
        showMenu();
        choice = getIntInput("Select option: ", 0, 7);
        switch (choice) {
            case 1: addStudent();     break;
            case 2: displayAll();     break;
            case 3: searchStudent();  break;
            case 4: updateStudent();  break;
            case 5: deleteStudent();  break;
            case 6: showStats();      break;
            case 7: exportCSV();      break;
            case 0:
                clearScreen();
                cout << "\n  " << clr::GREEN << clr::BOLD
                     << "Goodbye! Data saved.\n\n" << clr::RESET;
                break;
        }
    } while (choice != 0);

    return 0;
}
