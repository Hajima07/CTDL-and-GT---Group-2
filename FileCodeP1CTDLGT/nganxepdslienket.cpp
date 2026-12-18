#include <iostream>
#include <iomanip>
#include <string>
#include <sstream> // Thu vi?n d? chuy?n s? thành chu?i an toàn
using namespace std;

struct node {
    int data;
    struct node *next;
};

typedef struct node node;
typedef node* NodePtr;

// ===== Hàm chuy?n s? nguyên sang chu?i (An toàn cho m?i compiler) =====
string intToStr(int x) {
    ostringstream oss;
    oss << x;
    return oss.str();
}

// ===== Các thao tác co b?n =====

NodePtr makeNode(int x) {
    NodePtr p = new node();
    p->data = x; 
    p->next = NULL;
    return p;
}

void push(NodePtr &top, int x) {
    NodePtr p = makeNode(x);
    p->next = top;
    top = p;
}

bool pop(NodePtr &top, int &val) {
    if (top == NULL) return false;
    val = top->data;
    NodePtr tmp = top;
    top = top->next;
    delete tmp;
    return true;
}

int Top(NodePtr top) {
    return (top != NULL) ? top->data : -1;
}

int size(NodePtr top) {
    int cnt = 0;
    while (top != NULL) { 
        cnt++; 
        top = top->next; 
    }
    return cnt;
}

// ===== Ti?n ích hi?n th? b?ng =====

string stackToString(NodePtr top) {
    if (top == NULL) return "[ rong ]";
    string s = "[ Dinh: ";
    while (top != NULL) {
        s += intToStr(top->data); 
        if (top->next != NULL) s += " -> ";
        top = top->next;
    }
    s += " :Day ]";
    return s;
}

void line(char c = '-', int len = 70) {
    for (int i = 0; i < len; i++) cout << c;
    cout << '\n';
}

void printHeader() {
    cout << left << setw(6) << "Buoc"
                 << setw(18) << "Thao Tac"
                 << setw(30) << "Stack (Dinh -> Day)"
                 << "Ket Qua\n";
    line('-', 70);
}

// Hàm nh?n vào string thay vì int d? tránh l?i setw + to_string
void printRow(int step, string action, NodePtr top, string result) {
    cout << left << setw(6) << step
                 << setw(18) << action
                 << setw(30) << stackToString(top)
                 << result << '\n';
}

// ===== main =====

int main() {
    NodePtr nx = NULL;
    int buoc = 0; 
    
    cout << ">> BANG THEO DOI CAC BUOC THAO TAC TREN STACK\n";
    printHeader();
    printRow(buoc, "Khoi tao", nx, "Stack rong");

    while (true) {
        cout << "\n--- MENU ---\n";
        cout << "1. push | 2. pop | 3. top | 4. size | 0. Thoat\n";
        int lc; 
        cout << "Chon: ";
        cin >> lc;
        
        if (lc == 1) {
            int x; 
            cout << "nhap x: "; 
            cin >> x;
            push(nx, x);
            buoc++;
            printRow(buoc, "Push " + intToStr(x), nx, "Thanh cong");
        }
        else if (lc == 2) {
            int val;
            buoc++;
            if (pop(nx, val)) {
                printRow(buoc, "Pop", nx, "Lay ra: " + intToStr(val));
            } else {
                printRow(buoc, "Pop", nx, "Loi: Stack rong!");
            }
        }
        else if (lc == 3) {
            buoc++;
            if (nx == NULL) {
                printRow(buoc, "Top", nx, "empty");
            } else {
                printRow(buoc, "Top", nx, "Dinh = " + intToStr(Top(nx)));
            }
        }
        else if (lc == 4) {
            buoc++;
            printRow(buoc, "Size", nx, intToStr(size(nx)));
        }
        else {
            cout << "\n>> KET THUC CHUONG TRINH\n";
            line('=', 70);
            break; 
        }
    }
    return 0;
}
