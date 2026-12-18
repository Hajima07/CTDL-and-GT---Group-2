#include <iostream>
using namespace std;

int n;
int kq[15];     
bool dd[15];    
void xuat() {
    for (int j = 1; j <= n; j++) {
        cout << kq[j] << " ";
    }
    cout << "\n";
}

void quaylui(int i) {
    if (i > n) {
        xuat(); 
        return;
    }
   
    for (int j = 1; j <= n; j++) {
        if (!dd[j]) {       
            kq[i] = j;      
            dd[j] = true;   
            
            quaylui(i + 1);
            
            dd[j] = false;  
    }
}
}

int main() {
    cout << "Nhap n: ";
    cin >> n;
    quaylui(1);
    return 0;
}
