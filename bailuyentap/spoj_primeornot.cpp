#include <iostream>

using namespace std;

using ull = unsigned long long;

// Nhân mô-đun nhị phân (a * b) % mod tránh tràn số 64-bit
ull mulmod(ull a, ull b, ull mod) {
    ull res = 0;
    a %= mod;
    while (b > 0) {
        if (b & 1) res = (res + a) % mod;
        a = (a * 2) % mod;
        b >>= 1;
    }
    return res;
}

// Lũy thừa mô-đun nhị phân (base^exp) % mod
ull powmod(ull base, ull exp, ull mod) {
    ull res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) res = mulmod(res, base, mod);
        base = mulmod(base, base, mod);
        exp >>= 1;
    }
    return res;
}

// Kiểm tra nhân chứng hợp số với n - 1 = d * 2^s
bool checkComposite(ull n, ull a, ull d, int s) {
    ull x = powmod(a, d, n);
    if (x == 1 || x == n - 1) return true;

    for (int r = 1; r < s; ++r) {
        x = mulmod(x, x, n);
        if (x == n - 1) return true;
    }
    return false;
}

// Kiểm tra nguyên tố Miller-Rabin tất định (chính xác 100% với n < 2^64)
bool isPrime(ull n) {
    if (n < 2) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0) return false;

    // Phân tích n - 1 = d * 2^s (d lẻ)
    ull d = n - 1;
    int s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        s++;
    }

    // 12 cơ số nguyên tố cố định cho số nguyên 64-bit
    static const ull bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (ull a : bases) {
        if (a >= n) break;
        if (!checkComposite(n, a, d, s)) return false;
    }
    return true;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        ull n;
        cin >> n;
        cout << (isPrime(n) ? "YES\n" : "NO\n");
    }
    return 0;
}