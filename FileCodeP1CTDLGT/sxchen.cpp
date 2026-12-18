#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
using namespace std;

int buoc = 0;

// ===== Ti?n ích =====

void line(char c = '-', int len = 72) {
    for (int i = 0; i < len; i++) cout << c;
    cout << '\n';
}

string intToStr(int x) {
    ostringstream oss;
    oss << x;
    return oss.str();
}

// M?ng A, do?n t? 0 d?n i-1 là dã s?p x?p (s? du?c b?c trong ngo?c tròn)
string mangToString(int A[], int n, int i = -1) {
    string s = "[ ";
    for (int k = 0; k < n; k++) {
        if (k < i) s += "(" + intToStr(A[k]) + ") ";
        else       s += intToStr(A[k]) + " ";
    }
    s += "]";
    return s;
}

void printRow(const string& action, int A[], int n, int i, const string& keyStr = "") {
    cout << left
         << setw(6)  << buoc
         << setw(6)  << keyStr
         << setw(26) << action
         << mangToString(A, n, i) << '\n';
}

// ===== Thu?t toán =====

void sxchen(int A[], int n) {
    cout << "\n>> BANG SAP XEP CHEN (INSERTION SORT)\n";
    cout << left << setw(6) << "Buoc"
                 << setw(6) << "Khoa"
                 << setw(26) << "Thao Tac"
                 << "Mang A\n";
    line('-', 72);

    // Bu?c 0: Kh?i t?o (ph?n t? d?u tiên coi nhu dã s?p x?p)
    buoc = 0;
    printRow("Khoi tao", A, n, 1);
    line('-', 72);

    for (int i = 1; i < n; i++) {
        int x = A[i];
        int j = i - 1;
        
        // Ð?y các ph?n t? l?n hon x sang ph?i
        while (j >= 0 && A[j] > x) {
            A[j + 1] = A[j];
            j = j - 1;
        }
        A[j + 1] = x;

        buoc++;
        string action = "Chen x vao vi tri " + intToStr(j + 1);
        printRow(action, A, n, i + 1, intToStr(x));
    }
}

// ===== main =====

int main() {
    int A[100], n;
    cout << "Nhap n: ";
    cin >> n;
    
    for (int i = 0; i < n; i++) {
        cout << "A[" << i << "] = ";
        cin >> A[i];
    }

    // Luu m?ng ban d?u
    int mangGoc[100];
    for (int i = 0; i < n; i++) mangGoc[i] = A[i];

    sxchen(A, n);

    line('-', 72);
    cout << "\n>> KET QUA \n";
    cout << left << setw(20) << "Mang ban dau:"    << mangToString(mangGoc, n) << '\n';
    cout << left << setw(20) << "Mang sau sap xep:" << mangToString(A, n) << '\n';

    return 0;
}
