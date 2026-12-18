#include <iostream>
#include <string>
#include <cmath>

using namespace std;

// Khai báo Stack th? công lýu s? nguyên
int n = 0, stack[10001];

void push(int x) {
    stack[n] = x;
    ++n; 
} 

void pop() {
    if (n >= 1)
    --n; 
} 

int top() {
    return stack[n-1]; 
} 

int size() {
    return n; 
}  

// Hàm ki?m tra xem k? t? có ph?i là toán t? hay không
bool ktratoantu(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '^');
}

// Hàm ki?m tra kho?ng tr?ng th? công
bool ktrakhoangtrang(char c) {
    return (c == ' ' || c == '\t' || c == '\n' || c == '\r');
}

long long tinhgiatri(string s) {
    n = 0; // Reset stack

    for (int i = 0; i < s.length(); i++) {
        char c = s[i];

        // B? qua kho?ng tr?ng
        if (ktrakhoangtrang(c)) continue;

        // N?u g?p s? có nhi?u ch? s?
        if (c >= '0' && c <= '9') {
            long long num = 0;
            // Ð?c liên ti?p các k? t? s? ð? t?o thành m?t s? nguyên hoàn ch?nh
            while (i < s.length() && s[i] >= '0' && s[i] <= '9') {
                num = num * 10 + (s[i] - '0');
                i++;
            }
            i--; // Tr? l?i 1 bý?c v? v?ng l?p for s? t? tãng i
            push(num);
        }
        // N?u là toán t?
        else if (ktratoantu(c)) {
            long long b = top(); pop(); // L?y toán h?ng th? 2
            long long a = top(); pop(); // L?y toán h?ng th? 1
            long long ketqua = 0;

            if (c == '+') ketqua = a + b;
            else if (c == '-') ketqua = a - b;
            else if (c == '*') ketqua = a * b;
            else if (c == '/') ketqua = a / b;
            else if (c == '^') ketqua = pow(a, b);

            push(ketqua);
        }
    }

    return top();
}

int main() {

    string hauto;
    cout << "Nhap bieu thuc hau to (vd: 23*5+ týõng ?ng 2*3+5): \n";
    getline(cin, hauto);

    long long kqua = tinhgiatri(hauto);
    
    cout << "Gia tri cua bieu thuc hau to la: " << kqua << "\n";

    return 0;
}
