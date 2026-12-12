#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

// Bước 1: Sàng Eratosthenes thông thường để tìm các số nguyên tố <= sqrt(10^9) ~ 31623
vector<int> simpleSieve(int limit) {
    vector<bool> is_prime(limit + 1, true);
    vector<int> primes;
    is_prime[0] = is_prime[1] = false;

    for (int i = 2; i * i <= limit; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= limit; j += i) {
                is_prime[j] = false;
            }
        }
    }

    for (int i = 2; i <= limit; ++i) {
        if (is_prime[i]) {
            primes.push_back(i);
        }
    }
    return primes;
}

// Bước 2: Sàng trên đoạn [m, n] bằng cách ánh xạ chỉ số về [0, n - m]
void segmentedSieve(long long m, long long n, const vector<int>& base_primes) {
    long long range_size = n - m + 1;
    vector<bool> is_prime(range_size, true);

    // Xử lý trường hợp biên m = 1 (số 1 không phải số nguyên tố)
    if (m == 1) {
        is_prime[0] = false;
    }

    for (long long p : base_primes) {
        if (p * p > n) break;

        // Tìm bội số nhỏ nhất của p nằm trong đoạn [m, n] (và không nhỏ hơn p * p)
        long long start = max(p * p, ((m + p - 1) / p) * p);

        // Đánh dấu các bội của p trong đoạn [m, n]
        for (long long j = start; j <= n; j += p) {
            is_prime[j - m] = false;
        }
    }

    // In kết quả các số nguyên tố tìm được
    for (long long i = 0; i < range_size; ++i) {
        if (is_prime[i]) {
            cout << (m + i) << '\n';
        }
    }
}

int main() {
    // Tối ưu tốc độ nhập xuất theo cảnh báo của đề bài
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // Tiền xử lý 1 lần duy nhất các số nguyên tố cơ sở đến căn bậc hai của 10^9
    const int MAX_SQRT = 31623;
    vector<int> base_primes = simpleSieve(MAX_SQRT);

    int t;
    if (!(cin >> t)) return 0;

    for (int tc = 0; tc < t; ++tc) {
        long long m, n;
        cin >> m >> n;

        // In dòng trống ngăn cách giữa các bộ test
        if (tc > 0) {
            cout << '\n';
        }

        segmentedSieve(m, n, base_primes);
    }

    return 0;
}