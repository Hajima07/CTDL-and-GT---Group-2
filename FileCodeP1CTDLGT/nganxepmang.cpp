#include <iostream>
using namespace std;

int n = 0, stack[10001];

// ===== Các thao tác co b?n trên Stack =====

void push(int x) {
    stack[n] = x;
    ++n; 
} 

void pop() {
    if (n >= 1)
        --n; 
} 

int top() {
    return stack[n - 1]; 
} 

int size() {
    return n; 
}  

// ===== Ti?n ích hi?n th? =====

void line(char c = '-', int len = 40) {
    for (int i = 0; i < len; i++) cout << c;
    cout << "\n";
}

// Hàm in tr?ng thái Stack hi?n t?i
void inStack() {
    cout << "   Stack: [ ";
    if (n == 0) {
        cout << "rong";
    } else {
        cout << "Dinh: ";
        // In t? Ð?nh (n-1) xu?ng Ðáy (0)
        for (int i = n - 1; i >= 0; i--) {
            cout << stack[i];
            if (i > 0) cout << " -> ";
        }
        cout << " :Day";
    }
    cout << " ]\n";
}

// ===== main =====

int main() {
    while (true) {
        cout << "\n>> TRANG THAI STACK HIEN TAI\n";
        inStack();
        line('-', 40);
        
        cout << "1. push\n";
        cout << "2. pop\n";
        cout << "3. top\n";
        cout << "4. size\n";
        cout << "0. Thoat\n";
        line('-', 40);
        
        int lc; 
        cout << "Chon: ";
        cin >> lc;
        
        if (lc == 1) {
            int x; 
            cout << "nhap x: "; 
            cin >> x;
            push(x);
            cout << "-> Da push " << x << "\n";
        }
        else if (lc == 2) {
            if (n == 0) {
                cout << "-> Stack rong, khong the pop!\n";
            } else {
                int val = top();
                pop();
                cout << "-> Da pop " << val << "\n";
            }
        }
        else if (lc == 3) {
            if (n == 0) {
                cout << "-> Ket qua top: empty\n";
            } else {
                cout << "-> Ket qua top: " << top() << "\n";
            }
        }
        else if (lc == 4) {
            cout << "-> Ket qua size: " << size() << "\n";
        }
        else {
            cout << "Thoat chuong trinh.\n";
            break; 
        }
    }
    return 0;
}
