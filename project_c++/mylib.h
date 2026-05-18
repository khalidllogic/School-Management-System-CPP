#ifndef MYLIB_H
#define MYLIB_H

#include <string>
#include <cctype>
#include <sstream>
using namespace std;

/*
  دوال التحقق المطلوبة في المشروع:
  - validatePhone: رقم هاتف 9 أرقام ويبدأ بـ 73 أو 77 أو 78 أو 71
  - validateUsername: اسم مستخدم بدون أرقام أو رموز خاصة
  - isNumeric: فحص أن النص رقمي (لشرط "السعر رقمي" إن احتجته)
*/

bool validatePhone(const string& phone) {
    if (phone.size() != 9) return false;
    string prefix = phone.substr(0, 2);
    if (!(prefix == "73" || prefix == "77" || prefix == "78" || prefix == "71")) return false;
    for (char c : phone) if (!isdigit(static_cast<unsigned char>(c))) return false;
    return true;
}

bool validateUsername(const string& username) {
    if (username.empty()) return false;
    for (char c : username) {
        if (!isalpha(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

bool isNumeric(const string& s) {
    if (s.empty()) return false;
    for (char c : s) if (!isdigit(static_cast<unsigned char>(c))) return false;
    return true;
}

/*
  أدوات عامة:
  - trim: إزالة الفراغات من البداية والنهاية
  - toLower: تحويل لنص صغير
*/
string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

string toLower(string s) {
    for (char& c : s) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    return s;
}

#endif
