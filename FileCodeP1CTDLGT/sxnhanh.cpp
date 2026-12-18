#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
using namespace std;

int buoc = 0;

// ===== Ti?n ích =====

void line(char c = '-', int len = 80) {
    for (int i = 0; i < len; i++) cout << c;
    cout << '\n';
}

string intToStr(int x) {
    ostringstream oss;
    oss << x;
    return oss.str();
}

// In m?ng A, dánh d?u do?n [low..high] b?ng ngo?c vuông
string mangToString(int A[], int n, int low = -1, int high = -1) {
    string s = "[ ";
    for (int k = 0; k < n; k++) {
        if (k == low) s += "[ ";
        s += intToStr(A[k]);
        if (k == high) s += " ]";
        s += " ";
    }
    if (low == -1 && high == -1) s += "]";
    return s;
}

void printRow(int depth, const string& range, const string& pivot, 
              const string& action, int A[], int n, int low, int high) {
    cout << left
         << setw(6)  << buoc
         << setw(6)  << depth
         << setw(10) << range
         << setw(8)  << pivot
         << setw(28) << action
         << mangToString(A, n, low, high) << '\n';
}

// ===== Thu?t toán =====

int partition(int A[], int n, int low, int high, int depth) {
    int pivot = A[high];
    int j = low - 1;

    buoc++;
    printRow(depth, "[" + intToStr(low) + ".." + intToStr(high) + "]", 
             intToStr(pivot), "Chon chot A[" + intToStr(high) + "]=" + intToStr(pivot), 
             A, n, low, high);

    for (int i = low; i <= high - 1; i++) {
        if (A[i] <= pivot) {
            j++;
            int temp = A[i];
            A[i] = A[j];
            A[j] = temp;
        }
    }
    
    int temp = A[j + 1];
    A[j + 1] = A[high];
    A[high] = temp;

    buoc++;
    printRow(depth, "[" + intToStr(low) + ".." + intToStr(high) + "]", 
             intToStr(pivot), "Chot ve vi tri " + intToStr(j + 1), 
             A, n, low, high);

    return j + 1;
}

void sxnhanh(int A[], int n, int low, int high, int depth = 0) {
    if (low < high) {
        int pi = partition(A, n, low, high, depth);
        sxnhanh(A, n, low, pi - 1, depth + 1);
        sxnhanh(A, n, pi + 1, high, depth + 1);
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

    int mangGoc[100];
    for (int i = 0; i < n; i++) mangGoc[i] = A[i];

    cout << "\n>> BANG SAP XEP NHANH (QUICK SORT)\n";
    cout << left << setw(6) << "Buoc"
                 << setw(6) << "Muc"
                 << setw(10) << "Doan"
                 << setw(8) << "Chot"
                 << setw(28) << "Thao Tac"
                 << "Mang A\n";
    line('-', 80);

    // Bu?c 0
    buoc = 0;
    printRow(0, "0.." + intToStr(n - 1), "-", "Khoi tao", A, n, 0, n - 1);
    line('-', 80);

    sxnhanh(A, n, 0, n - 1);

    line('-', 80);
    cout << "\n>> KET QUA \n";
    cout << left << setw(20) << "Mang ban dau:"    << mangToString(mangGoc, n) << '\n';
    cout << left << setw(20) << "Mang sau sap xep:" << mangToString(A, n) << '\n';

    return 0;
}
