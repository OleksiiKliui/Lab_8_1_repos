#include <iostream>
#include <cstring>
#include <string>

using namespace std;

// ITERATIVE SCAN (char[])


bool containsWhileLettersIterative(const char* s) {
    bool w = false, h = false, i = false, l = false, e = false;

    for (int k = 0; s[k] != '\0'; k++) {
        if (s[k] == 'w') w = true;
        else if (s[k] == 'h') h = true;
        else if (s[k] == 'i') i = true;
        else if (s[k] == 'l') l = true;
        else if (s[k] == 'e') e = true;
    }
    return w && h && i && l && e;
}

void replaceWhileIterative(const char* src, char* dest) {
    int i = 0, j = 0;
    while (src[i] != '\0') {
        if (strncmp(&src[i], "while", 5) == 0) {
            dest[j++] = '*';
            dest[j++] = '*';
            i += 5;
        }
        else {
            dest[j++] = src[i++];
        }
    }
    dest[j] = '\0';
}


// RECURSIVE SCAN (char[])


void collectLettersRecursive(const char* s, bool& w, bool& h, bool& i, bool& l, bool& e) {
    if (*s == '\0') return;

    if (*s == 'w') w = true;
    if (*s == 'h') h = true;
    if (*s == 'i') i = true;
    if (*s == 'l') l = true;
    if (*s == 'e') e = true;

    collectLettersRecursive(s + 1, w, h, i, l, e);
}

bool containsWhileLettersRecursive(const char* s) {
    bool w = false, h = false, i = false, l = false, e = false;
    collectLettersRecursive(s, w, h, i, l, e);
    return w && h && i && l && e;
}


// STANDARD C FUNCTIONS (char[])


bool containsWhileLettersC(const char* s) {
    return strchr(s, 'w') &&
        strchr(s, 'h') &&
        strchr(s, 'i') &&
        strchr(s, 'l') &&
        strchr(s, 'e');
}

void replaceWhileC(const char* src, char* dest) {
    const char* p = src;
    char* d = dest;

    while (*p) {
        if (strncmp(p, "while", 5) == 0) {
            *d++ = '*';
            *d++ = '*';
            p += 5;
        }
        else {
            *d++ = *p++;
        }
    }
    *d = '\0';
}


// (string)


bool containsWhileLettersCpp(const string& s) {
    return s.find('w') != string::npos &&
        s.find('h') != string::npos &&
        s.find('i') != string::npos &&
        s.find('l') != string::npos &&
        s.find('e') != string::npos;
}

string replaceWhileCpp(string s) {
    size_t pos;
    while ((pos = s.find("while")) != string::npos) {
        s.replace(pos, 5, "**");
    }
    return s;
}


// (unit test)


int main() {
    char input[256];
    cout << "Enter string: ";
    cin.getline(input, 256);

    char result[256];

    cout << "\nIterative check: "
        << containsWhileLettersIterative(input) << endl;

    replaceWhileIterative(input, result);
    cout << "Iterative replace: " << result << endl;

    cout << "\nRecursive check: "
        << containsWhileLettersRecursive(input) << endl;

    cout << "\nC-functions check: "
        << containsWhileLettersC(input) << endl;

    replaceWhileC(input, result);
    cout << "C-functions replace: " << result << endl;

    string s(input);
    cout << "\nC++ string check: "
        << containsWhileLettersCpp(s) << endl;

    cout << "C++ string replace: "
        << replaceWhileCpp(s) << endl;

    return 0;
}
