#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
using namespace std;

const int MAXN = 60;

long long memo[MAXN + 1][MAXN + 1];   // -1: chua tinh
int N;                                // n cua bai toan, dung de in bang

// In bang memo: o chua tinh hien dau "-"
void inbang(ofstream &fout) {
    fout << setw(5) << "n\\k";
    for (int j = 0; j <= N; j++) fout << setw(6) << j;
    fout << '\n';
    for (int i = 0; i <= N; i++) {
        fout << setw(5) << i;
        for (int j = 0; j <= N; j++) {
            if (j <= i && memo[i][j] != -1) fout << setw(6) << memo[i][j];
            else fout << setw(6) << "-";
        }
        fout << '\n';
    }
}

// Tinh to hop bang de quy co nho (tinh chat tam giac Pascal)
long long tohop(int n, int k) {
    if (memo[n][k] != -1) return memo[n][k];

    if (k == 0 || k == n) {
        memo[n][k] = 1;
        return 1;
    }

    memo[n][k] = tohop(n - 1, k - 1) + tohop(n - 1, k);
    return memo[n][k];
}

int main() {
    ifstream fin("tohop.txt");
    ofstream fout("outtest5.txt");

    if (!fin.is_open() || !fout.is_open()) {
        cout << "Khong mo duoc file!";
        return 1;
    }

    int n, k;
    fin >> n >> k;

    if (n < 0 || n > MAXN || k < 0 || k > n) {
        fout << "Du lieu khong hop le!";
    }
    else {
        N = n;
        memset(memo, -1, sizeof(memo));

        long long kq = tohop(n, k);

        fout << "Bang memo (\"-\" la o chua tinh):\n";
        inbang(fout);
        fout << "\nKet qua to hop: C(" << n << "," << k << ") = " << kq << "\n";
    }

    fin.close();
    fout.close();
    return 0;
}
