#include <iostream>
#include <string>
#include <iomanip>
#include <sstream> // Thu vi?n chuy?n s? thành chu?i an toàn

using namespace std;

// Khai báo Stack
long long stack_arr[10001];
int n = 0;

// ===== Hàm chuy?n s? thành chu?i an toàn cho m?i compiler =====
string intToStr(long long x) {
    ostringstream oss;
    oss << x;
    return oss.str();
}

// ===== Các thao tác Stack =====
void push(long long x) {
    stack_arr[n++] = x;
} 

void pop() {
    if (n >= 1) --n; 
} 

long long top() {
    return stack_arr[n - 1]; 
} 

bool isEmpty() {
    return n == 0;
}

// ===== Hàm tính luy th?a s? nguyên =====
long long luyThua(long long a, long long b) {
    long long res = 1;
    for (int i = 0; i < b; i++) res *= a;
    return res;
}

// ===== Ti?n ích hi?n th? =====
string stackToString() {
    if (n == 0) return "[ rong ]";
    string s = "[ Day: ";
    for (int i = 0; i < n; i++) {
        s += intToStr(stack_arr[i]);
        if (i != n - 1) s += " | ";
    }
    s += " ] Dinh";
    return s;
}

void printHeader() {
    cout << "\n>> BANG QUA TRINH TINH GIA TRI BIEU THUC HAU TO\n";
    cout << left << setw(6)  << "Buoc"
                 << setw(10) << "Ky tu"
                 << setw(15) << "Thao tac"
                 << setw(32) << "Stack (Day -> Dinh)"
                 << "Ghi chu\n";
    for (int i = 0; i < 75; i++) cout << '-';
    cout << '\n';
}

// ===== Hàm tính giá tr? =====
long long tinhgiatri(string s) {
    n = 0; // Reset stack
    int buoc = 0;

    printHeader();

    for (int i = 0; i < s.length(); i++) {
        char c = s[i];

        // B? qua kho?ng tr?ng
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') continue;

        buoc++;

        // N?u g?p s? (có th? nhi?u ch? s?)
        if (c >= '0' && c <= '9') {
            long long num = 0;
            string strNum = "";
            while (i < s.length() && s[i] >= '0' && s[i] <= '9') {
                num = num * 10 + (s[i] - '0');
                strNum += s[i];
                i++;
            }
            i--; // Lùi l?i 1 bu?c
            push(num);
            
            cout << left << setw(6)  << buoc
                         << setw(10) << strNum
                         << setw(15) << "Push so"
                         << setw(32) << stackToString()
                         << "Doc so " << num << '\n';
        }
        // N?u là toán t?
        else {
            long long b = top(); pop(); // L?y toán h?ng 2
            long long a = top(); pop(); // L?y toán h?ng 1
            long long ketqua = 0;
            string pheptoan = "";

            if (c == '+') { ketqua = a + b; pheptoan = "+"; }
            else if (c == '-') { ketqua = a - b; pheptoan = "-"; }
            else if (c == '*') { ketqua = a * b; pheptoan = "*"; }
            else if (c == '/') { ketqua = a / b; pheptoan = "/"; }
            else if (c == '^') { ketqua = luyThua(a, b); pheptoan = "^"; }

            push(ketqua);
            
            cout << left << setw(6)  << buoc
                         << setw(10) << c
                         << setw(15) << "Tinh toan"
                         << setw(32) << stackToString()
                         << intToStr(a) << " " << pheptoan << " " << intToStr(b) << " = " << intToStr(ketqua) << '\n';
        }
    }

    for (int i = 0; i < 75; i++) cout << '-';
    cout << '\n';

    return top();
}

// ===== main =====
int main() {
    string hauto;
    cout << "Nhap bieu thuc hau to (vd: 23*5+ tuong ung 2*3+5): \n";
    getline(cin, hauto);

    long long kqua = tinhgiatri(hauto);
    
    cout << "=> Gia tri cua bieu thuc hau to la: " << kqua << "\n";

    return 0;
}
