#include <iostream>
#include <string>
#include <iomanip> // Thu vi?n can l? b?ng

using namespace std;

// Kh?i t?o Stack b?ng m?ng ký t?
char stack_arr[10001];
int n = 0;

// ===== Các thao tác Stack =====
void push(char x) {
    if (n < 10001) stack_arr[n++] = x;
} 

void pop() {
    if (n >= 1) --n; 
} 

char top() {
    return (n > 0) ? stack_arr[n - 1] : '\0'; 
} 

bool isEmpty() {
    return n == 0;
}

// ===== Ti?n ích hi?n th? Stack d?ng chu?i =====
string stackToString() {
    if (n == 0) return "[ rong ]";
    string s = "[ Day: ";
    // In t? dáy (0) lên d?nh (n-1) cho d? nhìn
    for (int i = 0; i < n; i++) {
        s += stack_arr[i];
        if (i != n - 1) s += " | ";
    }
    s += " ] Dinh";
    return s;
}

// ===== Các hàm ki?m tra (T?i uu) =====
int uuTien(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}

bool laToanTu(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '^');
}

bool laToanHang(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
}

// ===== Hàm in tiêu d? b?ng =====
void printHeader() {
    cout << "\n>> BANG QUA TRINH CHUYEN DOI TRUNG TO SANG HAU TO\n";
    cout << left << setw(6)  << "Buoc"
                 << setw(10) << "Ky tu"
                 << setw(28) << "Stack (Day -> Dinh)"
                 << "Bieu thuc hau to\n";
    for (int i = 0; i < 65; i++) cout << '-';
    cout << '\n';
}

// ===== Hàm chuy?n d?i =====
string chuyendoi(string s) {
    n = 0; // Reset stack
    string result = "";
    int buoc = 0;

    printHeader();
    cout << left << setw(6) << "0" << setw(10) << "Khoi tao" << setw(28) << stackToString() << result << '\n';

    for (int i = 0; i < s.length(); i++) {
        char c = s[i];

        // B? qua kho?ng tr?ng
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') continue;

        buoc++;
        string hanhDong = "";

        if (laToanHang(c)) {
            result += c;
            hanhDong = "Them vao KQ";
        }
        else if (c == '(') {
            push(c);
            hanhDong = "Push '('";
        }
        else if (c == ')') {
            while (!isEmpty() && top() != '(') {
                result += top();
                pop();
            }
            if (!isEmpty()) pop(); // B? d?u '('
            hanhDong = "Pop toi '('";
        }
        else if (laToanTu(c)) {
            while (!isEmpty() && uuTien(top()) >= uuTien(c)) {
                if (c == '^' && top() == '^') break; // ^ k?t h?p ph?i
                result += top();
                pop();
            }
            push(c);
            hanhDong = "Push toan tu";
        }

        // In tr?ng thái sau m?i bu?c
        cout << left << setw(6)  << buoc
                     << setw(10) << c
                     << setw(28) << stackToString()
                     << result << '\n';
    }

    // Pop các toán t? còn l?i
    while (!isEmpty()) {
        buoc++;
        result += top();
        char tmp = top();
        pop();
        cout << left << setw(6)  << buoc
                     << setw(10) << "(Ket thuc)"
                     << setw(28) << stackToString()
                     << result << " (Pop " << tmp << ")\n";
    }

    for (int i = 0; i < 65; i++) cout << '-';
    cout << '\n';

    return result;
}

// ===== main =====
int main() {
    string trungto;
    cout << "Nhap bieu thuc trung to (vd: A+B*C-(D/E^F)*G): \n";
    getline(cin, trungto);

    string hauto = chuyendoi(trungto);
    
    cout << "=> Bieu thuc hau to la: " << hauto << "\n";

    return 0;
}
