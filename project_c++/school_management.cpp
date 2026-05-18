/*
  School Management System (C++) — بدون OOP
  يحقق متطلبات:
  - Users: إضافة/حذف/تفعيل/تعطيل/إحصائيات + فحص اسم فريد
  - Employees: CRUD للطلاب + بحث + تقارير
  - استخدام: Functions, Structs, Arrays, Pointers, File Handling
  - مكتبة مخصصة mylib.h
  - تحقق المدخلات حسب الشروط
  - تخزين كل العمليات في ملفات users.txt و students.txt
*/

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>
#include "mylib.h"
using namespace std;

// =======================
// هياكل البيانات
// =======================
struct User {
    string username;   // فريد
    string password;
    string userType;   // Admin / Employee
    string phone;
    bool status;       // true=active, false=inactive
};

struct Student {
    int id;
    string name;
    string grade;      // الصف/الدرجة
    float average;     // المعدل
};

// =======================
// ثوابت أسماء الملفات
// =======================
const string USERS_FILE   = "users.txt";
const string STUDENTS_FILE= "students.txt";

// =======================
// أدوات قراءة/كتابة الملفات
// =======================

// تحميل جميع المستخدمين إلى مصفوفة (vector) — استخدام المؤشرات لاحقًا
void loadUsers(vector<User>& users) {
    users.clear();
    ifstream in(USERS_FILE);
    User u;
    // تنسيق السطر: username password userType phone status
    while (in >> u.username >> u.password >> u.userType >> u.phone >> u.status) {
        users.push_back(u);
    }
    in.close();
}

// حفظ جميع المستخدمين (إعادة كتابة الملف بالكامل)
void saveUsers(const vector<User>& users) {
    ofstream out(USERS_FILE, ios::trunc);
    for (const User& u : users) {
        out << u.username << " " << u.password << " " << u.userType << " "
            << u.phone << " " << u.status << "\n";
    }
    out.close();
}

// تحميل جميع الطلاب
void loadStudents(vector<Student>& students) {
    students.clear();
    ifstream in(STUDENTS_FILE);
    Student s;
    // تنسيق السطر: id name grade average
    while (in >> s.id >> s.name >> s.grade >> s.average) {
        students.push_back(s);
    }
    in.close();
}

// حفظ جميع الطلاب
void saveStudents(const vector<Student>& students) {
    ofstream out(STUDENTS_FILE, ios::trunc);
    for (const Student& s : students) {
        out << s.id << " " << s.name << " " << s.grade << " " << s.average << "\n";
    }
    out.close();
}

// =======================
// دوال مساعدة للمستخدمين
// =======================

// فحص أن اسم المستخدم فريد — وإظهار الرسالة المطلوبة عند التكرار
bool isUniqueUsername(const vector<User>& users, const string& uname) {
    for (const User& u : users) {
        if (u.username == uname) {
            cout << "The username is found\n"; // الرسالة المطلوبة
            return false;
        }
    }
    return true;
}

// إضافة مستخدم (Admin فقط)
void addUser(vector<User>& users) {
    User u;
    cout << "Enter username (letters only): ";
    cin >> u.username;
    if (!validateUsername(u.username)) {
        cout << "Invalid username.\n";
        return;
    }
    if (!isUniqueUsername(users, u.username)) return;

    cout << "Enter password: ";
    cin >> u.password;

    cout << "Enter user type (Admin/Employee): ";
    cin >> u.userType;
    string t = toLower(u.userType);
    if (!(t == "admin" || t == "employee")) {
        cout << "Invalid user type.\n";
        return;
    }
    // تطبيع القيمة
    u.userType = (t == "admin" ? "Admin" : "Employee");

    cout << "Enter phone (9 digits, starts 73/77/78/71): ";
    cin >> u.phone;
    if (!validatePhone(u.phone)) {
        cout << "Invalid phone number.\n";
        return;
    }

    u.status = true; // افتراضي نشط
    users.push_back(u);
    saveUsers(users);
    cout << "User added successfully.\n";
}

// حذف مستخدم بالاسم
void removeUser(vector<User>& users) {
    string uname;
    cout << "Enter username to remove: ";
    cin >> uname;
    bool removed = false;
    for (size_t i = 0; i < users.size(); ++i) {
        if (users[i].username == uname) {
            users.erase(users.begin() + static_cast<long>(i));
            removed = true;
            break;
        }
    }
    if (removed) {
        saveUsers(users);
        cout << "User removed.\n";
    } else {
        cout << "User not found.\n";
    }
}

// تفعيل/تعطيل مستخدم
void setUserStatus(vector<User>& users, bool active) {
    string uname;
    cout << "Enter username: ";
    cin >> uname;
    bool ok = false;
    for (User& u : users) {
        if (u.username == uname) {
            u.status = active;
            ok = true;
            break;
        }
    }
    if (ok) {
        saveUsers(users);
        cout << (active ? "User activated.\n" : "User deactivated.\n");
    } else {
        cout << "User not found.\n";
    }
}

// إحصائيات النظام: عدد المستخدمين، عدد الطلاب، وعدّ حسب النوع
void showStats(const vector<User>& users, const vector<Student>& students) {
    int admins = 0, employees = 0, activeUsers = 0;
    for (const User& u : users) {
        if (u.userType == "Admin") ++admins;
        else if (u.userType == "Employee") ++employees;
        if (u.status) ++activeUsers;
    }
    cout << "\n=== System Statistics ===\n";
    cout << "Total users: " << users.size() << "\n";
    cout << "Active users: " << activeUsers << "\n";
    cout << "Admins: " << admins << "\n";
    cout << "Employees: " << employees << "\n";
    cout << "Total student records: " << students.size() << "\n";
}

// تسجيل الدخول (يعيد نوع المستخدم إن نجح، أو نص فارغ إن فشل)
// استخدام المؤشرات: نمرر مؤشر للمستخدم الحالي إن أردنا (اختياري هنا)
string login(const vector<User>& users) {
    string uname, pass;
    cout << "\n=== Login ===\n";
    cout << "Username: ";
    cin >> uname;
    cout << "Password: ";
    cin >> pass;

    for (const User& u : users) {
        if (u.username == uname && u.password == pass) {
            if (!u.status) {
                cout << "User is inactive.\n";
                return "";
            }
            return u.userType; // Admin أو Employee
        }
    }
    cout << "Invalid credentials.\n";
    return "";
}

// =======================
// دوال إدارة الطلاب (Employee)
// =======================

// إضافة طالب
void addStudent(vector<Student>& students) {
    Student s;
    cout << "Enter student ID (int): ";
    cin >> s.id;

    // فحص عدم تكرار ID
    for (const Student& st : students) {
        if (st.id == s.id) {
            cout << "ID already exists.\n";
            return;
        }
    }

    cout << "Enter student name (no spaces): ";
    cin >> s.name;

    cout << "Enter grade/class (e.g., G10): ";
    cin >> s.grade;

    cout << "Enter average score (float): ";
    cin >> s.average;

    students.push_back(s);
    saveStudents(students);
    cout << "Student added.\n";
}

// حذف طالب
void deleteStudent(vector<Student>& students) {
    int id;
    cout << "Enter student ID to delete: ";
    cin >> id;
    bool removed = false;
    for (size_t i = 0; i < students.size(); ++i) {
        if (students[i].id == id) {
            students.erase(students.begin() + static_cast<long>(i));
            removed = true;
            break;
        }
    }
    if (removed) {
        saveStudents(students);
        cout << "Student deleted.\n";
    } else {
        cout << "Student not found.\n";
    }
}

// تحديث طالب
void updateStudent(vector<Student>& students) {
    int id;
    cout << "Enter student ID to update: ";
    cin >> id;
    bool found = false;
    for (Student& s : students) {
        if (s.id == id) {
            found = true;
            cout << "New name (no spaces): ";
            cin >> s.name;
            cout << "New grade: ";
            cin >> s.grade;
            cout << "New average: ";
            cin >> s.average;
            break;
        }
    }
    if (found) {
        saveStudents(students);
        cout << "Student updated.\n";
    } else {
        cout << "Student not found.\n";
    }
}

// عرض طالب واحد
void viewStudent(const vector<Student>& students) {
    int id;
    cout << "Enter student ID: ";
    cin >> id;
    for (const Student& s : students) {
        if (s.id == id) {
            cout << "\nID: " << s.id
                 << "\nName: " << s.name
                 << "\nGrade: " << s.grade
                 << "\nAverage: " << s.average << "\n";
            return;
        }
    }
    cout << "Student not found.\n";
}

// عرض جميع الطلاب — جدول
void viewAllStudents(const vector<Student>& students) {
    cout << left << setw(8) << "ID"
         << setw(16) << "Name"
         << setw(10) << "Grade"
         << setw(10) << "Average" << "\n";
    cout << string(48, '-') << "\n";
    for (const Student& s : students) {
        cout << left << setw(8) << s.id
             << setw(16) << s.name
             << setw(10) << s.grade
             << setw(10) << s.average << "\n";
    }
}

// بحث طالب بالـ ID
void searchStudentByID(const vector<Student>& students) {
    int id;
    cout << "Enter student ID to search: ";
    cin >> id;
    for (const Student& s : students) {
        if (s.id == id) {
            cout << "Found: " << s.name << " | Grade: " << s.grade
                 << " | Average: " << s.average << "\n";
            return;
        }
    }
    cout << "Student not found.\n";
}

// تقرير أكاديمي: أسماء الطلاب، درجاتهم، وعدد الطلاب في كل درجة
void academicReport(const vector<Student>& students) {
    cout << "\n=== Academic Report ===\n";
    // طباعة الأسماء والدرجات والمعدل
    for (const Student& s : students) {
        cout << left << setw(16) << s.name
             << "Grade: " << setw(8) << s.grade
             << "Average: " << s.average << "\n";
    }
    // عدّ الطلاب في كل درجة (تجميع بسيط)
    // استخدام مصفوفة مؤقتة (Array) + مؤشرات
    const int MAX = 100;
    string grades[MAX];
    int counts[MAX];
    int n = 0;

    for (const Student& s : students) {
        bool found = false;
        for (int i = 0; i < n; ++i) {
            if (grades[i] == s.grade) {
                counts[i]++;
                found = true;
                break;
            }
        }
        if (!found && n < MAX) {
            grades[n] = s.grade;
            counts[n] = 1;
            n++;
        }
    }

    cout << "\nStudents per grade:\n";
    for (int i = 0; i < n; ++i) {
        // مثال لاستخدام المؤشرات: مؤشر على عنصر العدّ
        int* pCount = &counts[i];
        cout << "Grade " << grades[i] << ": " << *pCount << "\n";
    }
}

// =======================
// قوائم النظام
// =======================

void adminMenu(vector<User>& users, vector<Student>& students) {
    int choice;
    do {
        cout << "\n=== Admin Menu ===\n";
        cout << "1. Add user\n";
        cout << "2. Remove user\n";
        cout << "3. Activate user\n";
        cout << "4. Deactivate user\n";
        cout << "5. Show system statistics\n";
        cout << "6. View all students\n";
        cout << "0. Logout\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addUser(users); break;
            case 2: removeUser(users); break;
            case 3: setUserStatus(users, true); break;
            case 4: setUserStatus(users, false); break;
            case 5: showStats(users, students); break;
            case 6: viewAllStudents(students); break;
            case 0: cout << "Logging out...\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

void employeeMenu(vector<User>& users, vector<Student>& students) {
    int choice;
    do {
        cout << "\n=== Employee Menu ===\n";
        cout << "1. Add student\n";
        cout << "2. Delete student\n";
        cout << "3. Update student\n";
        cout << "4. View single student\n";
        cout << "5. View all students\n";
        cout << "6. Search student by ID\n";
        cout << "7. Academic report\n";
        cout << "0. Logout\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(students); break;
            case 2: deleteStudent(students); break;
            case 3: updateStudent(students); break;
            case 4: viewStudent(students); break;
            case 5: viewAllStudents(students); break;
            case 6: searchStudentByID(students); break;
            case 7: academicReport(students); break;
            case 0: cout << "Logging out...\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

// =======================
// الدالة الرئيسية
// =======================
int main() {
    // تحميل البيانات من الملفات
    vector<User> users;
    vector<Student> students;
    loadUsers(users);
    loadStudents(students);

    // إن لم يوجد أي مستخدم، أنشئ Admin افتراضي لتسهيل البداية
    if (users.empty()) {
        User admin;
        admin.username = "admin";
        admin.password = "admin";
        admin.userType = "Admin";
        admin.phone = "771234567";
        admin.status = true;
        users.push_back(admin);
        saveUsers(users);
        cout << "Default admin created (username: admin, password: admin).\n";
    }

    // شاشة الدخول
    while (true) {
        string role = login(users);
        if (role.empty()) {
            // فشل الدخول — أعد المحاولة أو اخرج
            char again;
            cout << "Try again? (y/n): ";
            cin >> again;
            if (tolower(again) != 'y') break;
            continue;
        }

        if (role == "Admin") {
            adminMenu(users, students);
        } else if (role == "Employee") {
            employeeMenu(users, students);
        }

        char cont;
        cout << "Exit program? (y/n): ";
        cin >> cont;
        if (tolower(cont) == 'y') break;
    }

    // حفظ نهائي قبل الخروج
    saveUsers(users);
    saveStudents(students);
    cout << "Goodbye.\n";
    return 0;
}
