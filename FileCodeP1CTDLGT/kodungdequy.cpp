#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
using namespace std;

int n;
int X[15];       // M?ng hoán v?
bool used[15];   // M?ng dánh d?u
int buoc = 0;
int soNghiem = 0;

// M?ng luu l?i các nghi?m d? in ra cu?i
int dsNghiem[100000][15];

// ===== Ti?n ích =====

void line(char c = '-', int len = 78) {
    for (int i = 0; i < len; i++) cout << c;
    cout << '\n';
}

string intToStr(int x) {
    ostringstream oss;
    oss << x;
    return oss.str();
}

string mangX() {
    string s = "[ ";
    for (int i = 1; i <= n; i++) {
        if (X[i] == 0) s += "_";
        else            s += intToStr(X[i]);
        if (i != n) s += " ";
    }
    s += " ]";
    return s;
}

string mangUsed() {
    string s = "[ ";
    for (int i = 1; i <= n; i++) {
        s += (used[i] ? "T" : "F");
        if (i != n) s += " ";
    }
    s += " ]";
    return s;
}

void printHeader() {
    cout << left
         << setw(6)  << "Buoc"
         << setw(22) << "Thao Tac"
         << setw(18) << "Mang Hoan vi X"
         << setw(18) << "Mang used"
         << "Ket qua\n";
    line('-', 78);
}

void printRow(const string& action, const string& ketqua = "") {
    buoc++;
    cout << left
         << setw(6)  << buoc
         << setw(22) << action
         << setw(18) << mangX()
         << setw(18) << mangUsed()
         << ketqua << '\n';
}

void printPhaseTitle(const string& title) {
    cout << "\n>> " << title << '\n';
}

// ===== Quay lui =====

void quaylui(int i) {
    if (i > n) {
        soNghiem++;
        
        // T?o chu?i k?t qu? cho c?t "Ket qua"
        string kqStr = "";
        for (int k = 1; k <= n; k++) {
            kqStr += intToStr(X[k]);
            if (k != n) kqStr += " ";
        }
        
        printRow("XUAT nghiem", kqStr);

        // Luu nghi?m vào m?ng d? in ? b?ng cu?i
        for (int k = 1; k <= n; k++) {
            dsNghiem[soNghiem][k] = X[k];
        }
        return;
    }

    for (int j = 1; j <= n; j++) {
        if (!used[j]) {
            X[i] = j;
            used[j] = true;
            printRow("GAN X[" + intToStr(i) + "]=" + intToStr(j));

            quaylui(i + 1);

            used[j] = false;
            X[i] = 0;
            printRow("QUAY LUI bo " + intToStr(j));
        }
    }
}

// ===== main =====

int main() {
    cout << "Nhap n: ";
    cin >> n;
    
    // Bu?c 0: Kh?i t?o
    buoc = 0;
    cout << left
         << setw(6)  << 0
         << setw(22) << "Khoi Tao"
         << setw(18) << mangX()
         << setw(18) << mangUsed()
         << '\n';

    quaylui(1);

    line('-', 78);

    // ===== IN K?T QU? CU?I =====
    printPhaseTitle("KET QUA ");
    cout << left << setw(8) << "STT" << "Hoan vi\n";
    line('-', 30);

    for (int k = 1; k <= soNghiem; k++) {
        cout << left << setw(8) << k;
        for (int j = 1; j <= n; j++) {
            cout << dsNghiem[k][j] << " ";
        }
        cout << '\n';
    }


    return 0;
}
