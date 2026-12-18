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

// M?ng A, do?n t? n-i d?n n-1 là dã s?p x?p (du?c b?c trong ngo?c tròn)
string mangToString(int A[], int n, int soDaSapXep = 0) {
    string s = "[ ";
    for (int k = 0; k < n; k++) {
        if (k >= n - soDaSapXep) 
            s += "(" + intToStr(A[k]) + ") "; // Ph?n dã s?p x?p
        else       
            s += intToStr(A[k]) + " ";        // Ph?n chua s?p x?p
    }
    s += "]";
    return s;
}

void printRow(const string& action, int A[], int n, int soDaSapXep, const string& swaps = "") {
    cout << left
         << setw(6)  << buoc
         << setw(8)  << swaps
         << setw(28) << action
         << mangToString(A, n, soDaSapXep) << '\n';
}

// ===== Thu?t toán =====

void sxnbot(int A[], int n) {
    cout << "\n>> BANG SAP XEP NOI BOT (BUBBLE SORT)\n";
    cout << left << setw(6) << "Buoc"
                 << setw(8) << "DoiCho"
                 << setw(28) << "Thao Tac"
                 << "Mang A\n";
    line('-', 72);

    // Bu?c 0: Kh?i t?o
    buoc = 0;
    printRow("Khoi tao", A, n, 0);
    line('-', 72);

    for (int i = 0; i < n - 1; i++) {
        int swaps = 0; // Ð?m s? l?n d?i ch? trong lu?t i
        for (int j = 0; j < n - 1 - i; j++) {
            if (A[j] > A[j + 1]) {
                int temp = A[j];
                A[j] = A[j + 1];
                A[j + 1] = temp;
                swaps++;
            }
        }
        
        buoc++;
        string action = "Ket thuc luot i = " + intToStr(i);
        printRow(action, A, n, i + 1, intToStr(swaps));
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

    sxnbot(A, n);

    line('-', 72);
    cout << "\n>> KET QUA \n";
    cout << left << setw(20) << "Mang ban dau:"    << mangToString(mangGoc, n) << '\n';
    cout << left << setw(20) << "Mang sau sap xep:" << mangToString(A, n) << '\n';

    return 0;
}
