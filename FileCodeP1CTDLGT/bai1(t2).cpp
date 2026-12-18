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

string mangToString(int A[], int n, int i = -1) {
    string s = "[ ";
    for (int k = 0; k < n; k++) {
        if (k < i) s += "(" + intToStr(A[k]) + ") ";
        else       s += intToStr(A[k]) + " ";
    }
    s += "]";
    return s;
}

void printRow(const string& action, int A[], int n, int i) {
    cout << left
         << setw(6)  << buoc
         << setw(36) << action
         << mangToString(A, n, i) << '\n';
}

// ===== Thu?t toán =====

void sxchon(int A[], int n) {
    cout << "\n>> BANG SAP XEP CHON\n";
    cout << left << setw(6) << "Buoc"
                 << setw(36) << "Thao Tac"
                 << "Mang A\n";
    line('-', 72);

    // Bu?c 0
    buoc = 0;
    printRow("Khoi tao", A, n, 0);
    line('-', 72);

    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++)
            if (A[j] < A[min_idx]) min_idx = j;

        buoc++;
        if (min_idx != i) {
            string action = "Doi A[" + intToStr(i) + "] <-> A[" + intToStr(min_idx) + "]";
            int temp = A[i]; A[i] = A[min_idx]; A[min_idx] = temp;
            printRow(action, A, n, i + 1);
        } else {
            printRow("Giu nguyen A[" + intToStr(i) + "]", A, n, i + 1);
        }
    }
}

// ===== main =====

int main() {
    int A[100], n;
    cout << "Nhap n: "; cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "A[" << i << "] = "; cin >> A[i];
    }

    int mangGoc[100];
    for (int i = 0; i < n; i++) mangGoc[i] = A[i];

    sxchon(A, n);

    line('-', 72);
    cout << "\n>> KET QUA\n";
    cout << left << setw(20) << "Mang ban dau:"    << mangToString(mangGoc, n) << '\n';
    cout << left << setw(20) << "Mang sau sap xep:" << mangToString(A, n) << '\n';

    return 0;
}
