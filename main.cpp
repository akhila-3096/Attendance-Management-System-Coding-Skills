#include <cctype>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

using namespace std;

const int TABLE_SIZE = 101;

enum AttendanceStatus {
    PRESENT = 1,
    ABSENT = 2,
    LATE = 3
};

struct AttendanceRecord {
    string date;
    AttendanceStatus status;
    AttendanceRecord* next;

    AttendanceRecord(const string& dateValue, AttendanceStatus statusValue)
        : date(dateValue), status(statusValue), next(nullptr) {}
};

struct Student {
    int rollNo;
    string name;
    string course;
    AttendanceRecord* attendanceHead;
    Student* next;

    Student(int rollValue, const string& nameValue, const string& courseValue)
        : rollNo(rollValue), name(nameValue), course(courseValue),
          attendanceHead(nullptr), next(nullptr) {}
};

struct ReportRow {
    int rollNo;
    string name;
    int present;
    int absent;
    int late;
    int total;
    double percentage;
};

class StudentHashTable {
private:
    Student* table[TABLE_SIZE];
    int studentCount;

    int hashFunction(int rollNo) const {
        int index = rollNo % TABLE_SIZE;
        return index < 0 ? index + TABLE_SIZE : index;
    }

    void deleteAttendanceList(AttendanceRecord* head) {
        while (head != nullptr) {
            AttendanceRecord* next = head->next;
            delete head;
            head = next;
        }
    }

public:
    StudentHashTable() : studentCount(0) {
        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i] = nullptr;
        }
    }

    ~StudentHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            Student* current = table[i];
            while (current != nullptr) {
                Student* next = current->next;
                deleteAttendanceList(current->attendanceHead);
                delete current;
                current = next;
            }
        }
    }

    int size() const {
        return studentCount;
    }

    Student* searchStudent(int rollNo) const {
        int index = hashFunction(rollNo);
        Student* current = table[index];

        while (current != nullptr) {
            if (current->rollNo == rollNo) {
                return current;
            }
            current = current->next;
        }

        return nullptr;
    }

    bool addStudent(int rollNo, const string& name, const string& course) {
        if (searchStudent(rollNo) != nullptr) {
            return false;
        }

        int index = hashFunction(rollNo);
        Student* newStudent = new Student(rollNo, name, course);
        newStudent->next = table[index];
        table[index] = newStudent;
        studentCount++;
        return true;
    }

    bool updateStudent(int rollNo, const string& name, const string& course) {
        Student* student = searchStudent(rollNo);
        if (student == nullptr) {
            return false;
        }

        student->name = name;
        student->course = course;
        return true;
    }

    bool deleteStudent(int rollNo) {
        int index = hashFunction(rollNo);
        Student* current = table[index];
        Student* previous = nullptr;

        while (current != nullptr) {
            if (current->rollNo == rollNo) {
                if (previous == nullptr) {
                    table[index] = current->next;
                } else {
                    previous->next = current->next;
                }

                deleteAttendanceList(current->attendanceHead);
                delete current;
                studentCount--;
                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }

    bool markAttendance(int rollNo, const string& date, AttendanceStatus status) {
        Student* student = searchStudent(rollNo);
        if (student == nullptr) {
            return false;
        }

        AttendanceRecord* current = student->attendanceHead;
        while (current != nullptr) {
            if (current->date == date) {
                return false;
            }
            current = current->next;
        }

        AttendanceRecord* record = new AttendanceRecord(date, status);
        record->next = student->attendanceHead;
        student->attendanceHead = record;
        return true;
    }

    bool changeAttendance(int rollNo, const string& date, AttendanceStatus status) {
        Student* student = searchStudent(rollNo);
        if (student == nullptr) {
            return false;
        }

        AttendanceRecord* current = student->attendanceHead;
        while (current != nullptr) {
            if (current->date == date) {
                current->status = status;
                return true;
            }
            current = current->next;
        }

        return false;
    }

    void listStudents() const {
        if (studentCount == 0) {
            cout << "\nNo students available.\n";
            return;
        }

        cout << "\n"
             << left << setw(12) << "Roll No"
             << setw(25) << "Name"
             << setw(20) << "Course" << "\n";
        cout << string(57, '-') << "\n";

        Student** students = new Student*[studentCount];
        int count = collectStudents(students);
        sortStudentsByRoll(students, count);

        for (int i = 0; i < count; i++) {
            cout << left << setw(12) << students[i]->rollNo
                 << setw(25) << students[i]->name
                 << setw(20) << students[i]->course << "\n";
        }

        delete[] students;
    }

    void showStudentHistory(int rollNo) const {
        Student* student = searchStudent(rollNo);
        if (student == nullptr) {
            cout << "\nStudent not found.\n";
            return;
        }

        cout << "\nStudent: " << student->name << " (" << student->rollNo << ")\n";
        if (student->attendanceHead == nullptr) {
            cout << "No attendance records found.\n";
            return;
        }

        cout << left << setw(15) << "Date" << setw(12) << "Status" << "\n";
        cout << string(27, '-') << "\n";

        AttendanceRecord* current = student->attendanceHead;
        while (current != nullptr) {
            cout << left << setw(15) << current->date
                 << setw(12) << statusToText(current->status) << "\n";
            current = current->next;
        }
    }

    void dateWiseReport(const string& date) const {
        bool found = false;

        cout << "\nAttendance Report For " << date << "\n";
        cout << left << setw(12) << "Roll No"
             << setw(25) << "Name"
             << setw(12) << "Status" << "\n";
        cout << string(49, '-') << "\n";

        Student** students = new Student*[studentCount];
        int count = collectStudents(students);
        sortStudentsByRoll(students, count);

        for (int i = 0; i < count; i++) {
            AttendanceRecord* record = findRecord(students[i], date);
            if (record != nullptr) {
                found = true;
                cout << left << setw(12) << students[i]->rollNo
                     << setw(25) << students[i]->name
                     << setw(12) << statusToText(record->status) << "\n";
            }
        }

        delete[] students;

        if (!found) {
            cout << "No attendance marked on this date.\n";
        }
    }

    void pendingStudentsForDate(const string& date) const {
        if (studentCount == 0) {
            cout << "\nNo students available.\n";
            return;
        }

        Student** queue = new Student*[studentCount];
        int front = 0;
        int rear = -1;

        for (int i = 0; i < TABLE_SIZE; i++) {
            Student* current = table[i];
            while (current != nullptr) {
                if (findRecord(current, date) == nullptr) {
                    queue[++rear] = current;
                }
                current = current->next;
            }
        }

        if (rear < front) {
            cout << "\nAll students have attendance marked for " << date << ".\n";
            delete[] queue;
            return;
        }

        sortStudentsByRoll(queue, rear + 1);

        cout << "\nPending Students For " << date << "\n";
        cout << left << setw(12) << "Roll No"
             << setw(25) << "Name"
             << setw(20) << "Course" << "\n";
        cout << string(57, '-') << "\n";

        while (front <= rear) {
            Student* student = queue[front++];
            cout << left << setw(12) << student->rollNo
                 << setw(25) << student->name
                 << setw(20) << student->course << "\n";
        }

        delete[] queue;
    }

    void overallReport() const {
        if (studentCount == 0) {
            cout << "\nNo students available.\n";
            return;
        }

        ReportRow* rows = new ReportRow[studentCount];
        int index = 0;

        for (int i = 0; i < TABLE_SIZE; i++) {
            Student* current = table[i];
            while (current != nullptr) {
                rows[index++] = buildReportRow(current);
                current = current->next;
            }
        }

        sortReportByPercentage(rows, index);

        cout << "\nOverall Attendance Report\n";
        cout << left << setw(10) << "Roll"
             << setw(22) << "Name"
             << setw(9) << "Present"
             << setw(8) << "Absent"
             << setw(7) << "Late"
             << setw(8) << "Total"
             << setw(10) << "%" << "\n";
        cout << string(74, '-') << "\n";

        for (int i = 0; i < index; i++) {
            cout << left << setw(10) << rows[i].rollNo
                 << setw(22) << rows[i].name
                 << setw(9) << rows[i].present
                 << setw(8) << rows[i].absent
                 << setw(7) << rows[i].late
                 << setw(8) << rows[i].total
                 << fixed << setprecision(2) << setw(10) << rows[i].percentage << "\n";
        }

        delete[] rows;
    }

    int collectStudents(Student** students) const {
        int index = 0;
        for (int i = 0; i < TABLE_SIZE; i++) {
            Student* current = table[i];
            while (current != nullptr) {
                students[index++] = current;
                current = current->next;
            }
        }
        return index;
    }

    static string statusToText(AttendanceStatus status) {
        if (status == PRESENT) {
            return "Present";
        }
        if (status == ABSENT) {
            return "Absent";
        }
        return "Late";
    }

private:
    AttendanceRecord* findRecord(Student* student, const string& date) const {
        AttendanceRecord* current = student->attendanceHead;
        while (current != nullptr) {
            if (current->date == date) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }

    ReportRow buildReportRow(Student* student) const {
        ReportRow row;
        row.rollNo = student->rollNo;
        row.name = student->name;
        row.present = 0;
        row.absent = 0;
        row.late = 0;
        row.total = 0;
        row.percentage = 0.0;

        AttendanceRecord* current = student->attendanceHead;
        while (current != nullptr) {
            if (current->status == PRESENT) {
                row.present++;
            } else if (current->status == ABSENT) {
                row.absent++;
            } else {
                row.late++;
            }
            row.total++;
            current = current->next;
        }

        if (row.total > 0) {
            row.percentage = ((row.present + (row.late * 0.5)) * 100.0) / row.total;
        }

        return row;
    }

    void sortStudentsByRoll(Student** students, int count) const {
        for (int i = 0; i < count - 1; i++) {
            int minIndex = i;
            for (int j = i + 1; j < count; j++) {
                if (students[j]->rollNo < students[minIndex]->rollNo) {
                    minIndex = j;
                }
            }
            if (minIndex != i) {
                Student* temp = students[i];
                students[i] = students[minIndex];
                students[minIndex] = temp;
            }
        }
    }

    void sortReportByPercentage(ReportRow* rows, int count) const {
        for (int i = 0; i < count - 1; i++) {
            int bestIndex = i;
            for (int j = i + 1; j < count; j++) {
                if (rows[j].percentage > rows[bestIndex].percentage) {
                    bestIndex = j;
                } else if (rows[j].percentage == rows[bestIndex].percentage &&
                           rows[j].rollNo < rows[bestIndex].rollNo) {
                    bestIndex = j;
                }
            }
            if (bestIndex != i) {
                ReportRow temp = rows[i];
                rows[i] = rows[bestIndex];
                rows[bestIndex] = temp;
            }
        }
    }
};

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearInput();
            return value;
        }
        cout << "Enter a valid number.\n";
        clearInput();
    }
}

string readLine(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

bool isLeapYear(int year) {
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

bool isValidDate(const string& date) {
    if (date.length() != 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            continue;
        }
        if (!isdigit(static_cast<unsigned char>(date[i]))) {
            return false;
        }
    }

    int year;
    int month;
    int day;
    char dashOne;
    char dashTwo;
    stringstream stream(date);
    stream >> year >> dashOne >> month >> dashTwo >> day;

    if (year < 1900 || month < 1 || month > 12 || day < 1) {
        return false;
    }

    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) {
        daysInMonth[2] = 29;
    }

    return day <= daysInMonth[month];
}

string readDate() {
    while (true) {
        string date = readLine("Enter date (YYYY-MM-DD): ");
        if (isValidDate(date)) {
            return date;
        }
        cout << "Invalid date format or date value.\n";
    }
}

AttendanceStatus readStatus() {
    while (true) {
        cout << "\n1. Present\n2. Absent\n3. Late\n";
        int choice = readInt("Choose status: ");
        if (choice >= 1 && choice <= 3) {
            return static_cast<AttendanceStatus>(choice);
        }
        cout << "Invalid status choice.\n";
    }
}

bool login() {
    cout << "Attendance Management System\n";
    cout << string(29, '=') << "\n";

    for (int attempts = 3; attempts >= 1; attempts--) {
        string username = readLine("Username: ");
        string password = readLine("Password: ");

        if (username == "admin" && password == "admin123") {
            cout << "\nLogin successful.\n";
            return true;
        }

        cout << "Invalid login. Attempts left: " << attempts - 1 << "\n\n";
    }

    return false;
}

void seedData(StudentHashTable& students) {
    students.addStudent(101, "Aarav Sharma", "BCA");
    students.addStudent(102, "Diya Patel", "BCA");
    students.addStudent(103, "Kabir Singh", "BSc CS");
    students.markAttendance(101, "2026-05-01", PRESENT);
    students.markAttendance(102, "2026-05-01", LATE);
    students.markAttendance(103, "2026-05-01", ABSENT);
}

void printMenu() {
    cout << "\nAttendance Menu\n";
    cout << "1. Add student\n";
    cout << "2. Search student\n";
    cout << "3. Update student\n";
    cout << "4. Delete student\n";
    cout << "5. List all students\n";
    cout << "6. Mark attendance\n";
    cout << "7. Change attendance\n";
    cout << "8. Student attendance history\n";
    cout << "9. Date-wise report\n";
    cout << "10. Overall report\n";
    cout << "11. Pending students for date\n";
    cout << "0. Exit\n";
}

int main() {
    StudentHashTable students;
    seedData(students);

    if (!login()) {
        cout << "Too many failed attempts. Exiting.\n";
        return 0;
    }

    while (true) {
        printMenu();
        int choice = readInt("Enter choice: ");

        if (choice == 0) {
            cout << "\nThank you for using the system.\n";
            break;
        }

        switch (choice) {
            case 1: {
                int rollNo = readInt("Enter roll number: ");
                string name = readLine("Enter name: ");
                string course = readLine("Enter course: ");

                if (students.addStudent(rollNo, name, course)) {
                    cout << "Student added successfully.\n";
                } else {
                    cout << "Roll number already exists.\n";
                }
                break;
            }
            case 2: {
                int rollNo = readInt("Enter roll number: ");
                Student* student = students.searchStudent(rollNo);

                if (student == nullptr) {
                    cout << "Student not found.\n";
                } else {
                    cout << "\nRoll No: " << student->rollNo << "\n";
                    cout << "Name: " << student->name << "\n";
                    cout << "Course: " << student->course << "\n";
                }
                break;
            }
            case 3: {
                int rollNo = readInt("Enter roll number to update: ");
                string name = readLine("Enter new name: ");
                string course = readLine("Enter new course: ");

                if (students.updateStudent(rollNo, name, course)) {
                    cout << "Student updated successfully.\n";
                } else {
                    cout << "Student not found.\n";
                }
                break;
            }
            case 4: {
                int rollNo = readInt("Enter roll number to delete: ");
                if (students.deleteStudent(rollNo)) {
                    cout << "Student deleted successfully.\n";
                } else {
                    cout << "Student not found.\n";
                }
                break;
            }
            case 5:
                students.listStudents();
                break;
            case 6: {
                int rollNo = readInt("Enter roll number: ");
                string date = readDate();
                AttendanceStatus status = readStatus();

                if (students.markAttendance(rollNo, date, status)) {
                    cout << "Attendance marked successfully.\n";
                } else {
                    cout << "Student not found or attendance already marked for this date.\n";
                }
                break;
            }
            case 7: {
                int rollNo = readInt("Enter roll number: ");
                string date = readDate();
                AttendanceStatus status = readStatus();

                if (students.changeAttendance(rollNo, date, status)) {
                    cout << "Attendance changed successfully.\n";
                } else {
                    cout << "Student or attendance record not found.\n";
                }
                break;
            }
            case 8: {
                int rollNo = readInt("Enter roll number: ");
                students.showStudentHistory(rollNo);
                break;
            }
            case 9: {
                string date = readDate();
                students.dateWiseReport(date);
                break;
            }
            case 10:
                students.overallReport();
                break;
            case 11: {
                string date = readDate();
                students.pendingStudentsForDate(date);
                break;
            }
            default:
                cout << "Invalid choice.\n";
                break;
        }
    }

    return 0;
}
