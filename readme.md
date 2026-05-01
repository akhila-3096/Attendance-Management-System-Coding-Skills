# Attendance Management System Using DSA

A console-based C++ project that manages students and attendance using only in-memory data structures.

## DSA Used

- Hash table with separate chaining for fast student search by roll number
- Singly linked list for each student's attendance history
- Array-style traversal for reports and statistics
- Selection sort for sorted attendance reports
- Queue-style pending list for students who have not been marked on a selected date

## Features

- Add, search, update, and delete students
- Mark attendance as Present, Absent, or Late
- Prevent duplicate attendance for the same student and date
- View a student's complete attendance history
- Generate date-wise attendance reports
- Generate sorted overall attendance percentage reports
- Show pending students for a selected date

## Build And Run

```bash
g++ -std=c++17 src/main.cpp -o attendance
./attendance
```

On Windows PowerShell:

```powershell
g++ -std=c++17 src/main.cpp -o attendance.exe
.\attendance.exe
```

## Login

This is a DSA-only demo project, so login is hard-coded:

- Username: `admin`
- Password: `admin123`

