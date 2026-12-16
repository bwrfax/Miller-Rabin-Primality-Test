#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <iomanip>
#include <cstdint>

using namespace std;
using namespace std::chrono;

// ============================================================================
// DO DAC SO SANH CHUNG 4 GIAI THUAT KIEM TRA SO NGUYEN TO (DE 8)
// Moi truong C++17 (-O2), bo du lieu co seed co dinh (SEED = 42)
//   1. Naive Brute Force: O(n)           [Cao Ba Thai]
//   2. Sqrt Brute Force:  O(sqrt(n))     [Cao Ba Thai]
//   3. Step +6 (6k +- 1): O(sqrt(n)/3)   [Tran Dong Khue]
//   4. Miller-Rabin:      O(k log^3 n)   [Le Buu Phat, k = 20]
// ============================================================================

int isPrimeNaive(uint64_t n) {
    if (n <= 1) return 0;
    if (n > 20000000ULL) return -1;
    for (uint64_t d = 2; d < n; ++d) {
        if (n % d == 0) return 0;
    }
    return 1;
}

int isPrimeSqrt(uint64_t n) {
    if (n <= 1) return 0;
    for (uint64_t d = 2; d <= n / d; ++d) {
        if (n % d == 0) return 0;
    }
    return 1;
}

int isPrimeStep6(uint64_t n) {
    if (n < 2) return 0;
    if (n <= 3) return 1;
    if (n % 2 == 0 || n % 3 == 0) return 0;
    for (uint64_t i = 5; i <= n / i; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return 0;
    }
    return 1;
}

uint64_t mulMod(uint64_t a, uint64_t b, uint64_t mod) {
    uint64_t res = 0;
    a %= mod;
    while (b > 0) {
        if (b & 1ULL) {
            if (res >= mod - a) res -= (mod - a);
            else res += a;
        }
        if (a >= mod - a) a -= (mod - a);
        else a += a;
        b >>= 1ULL;
    }
    return res;
}

uint64_t powerMod(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1ULL) result = mulMod(result, base, mod);
        exp >>= 1ULL;
        if (exp > 0) base = mulMod(base, base, mod);
    }
    return result;
}

int millerRabin(uint64_t n, int k = 20, uint64_t seed = 42) {
    if (n <= 1 || n == 4) return 0;
    if (n <= 3) return 1;
    if (n % 2 == 0) return 0;

    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1ULL) == 0) {
        d >>= 1ULL;
        ++s;
    }

    static mt19937_64 rng(seed);
    uniform_int_distribution<uint64_t> dist(2, n - 2);

    for (int i = 0; i < k; ++i) {
        uint64_t a = dist(rng);
        uint64_t x = powerMod(a, d, n);
        if (x == 1 || x == n - 1) continue;

        bool isWitness = true;
        for (int r = 1; r < s; ++r) {
            x = mulMod(x, x, n);
            if (x == 1) return 0;
            if (x == n - 1) {
                isWitness = false;
                break;
            }
        }
        if (isWitness) return 0;
    }
    return 1;
}

template <typename Func>
double measureTimeNs(Func fn, const vector<uint64_t>& samples, int inner_repeats) {
    volatile int sink = 0;
    auto t0 = steady_clock::now();
    for (int rep = 0; rep < inner_repeats; ++rep) {
        for (uint64_t val : samples) {
            int res = fn(val);
            if (res == -1) return -1.0;
            sink ^= res;
        }
    }
    auto t1 = steady_clock::now();
    double total_ns = duration_cast<nanoseconds>(t1 - t0).count();
    return total_ns / (static_cast<double>(inner_repeats) * samples.size());
}

int main() {
    const uint64_t FIXED_SEED = 42;
    const int MR_K = 20;

    vector<int> digits = {3, 5, 7, 9, 11, 13, 15, 17, 19};

    vector<uint64_t> worst_primes = {
        997ULL,                     // d = 3
        99991ULL,                   // d = 5
        9999991ULL,                 // d = 7
        999999937ULL,               // d = 9
        99999999977ULL,             // d = 11
        9999999999971ULL,           // d = 13
        999999999999989ULL,         // d = 15
        99999999999999997ULL,       // d = 17
        9223372036854775783ULL      // d = 19 (So nguyen to lon nhat < 2^63)
    };

    vector<uint64_t> best_evens = {
        998ULL,
        99992ULL,
        9999992ULL,
        999999938ULL,
        99999999978ULL,
        9999999999972ULL,
        999999999999990ULL,
        99999999999999998ULL,
        9223372036854775784ULL
    };

    mt19937_64 gen(FIXED_SEED);

    ofstream f_raw("compare_raw_trials.csv");
    ofstream f_sum("compare_summary.csv");

    f_raw << "d,scenario,trial,naive_ns,sqrt_ns,step6_ns,millerrabin_ns\n";
    f_sum << "d,scenario,sample_n_or_count,naive_ns,sqrt_ns,step6_ns,millerrabin_ns\n";

    cout << "=== BAT DAU THUC NGHIEM SO SANH CHUNG (SEED = " << FIXED_SEED << ") ===\n";
    cout << left << setw(5) << "d"
         << setw(12) << "Scenario"
         << setw(16) << "Naive(ns)"
         << setw(16) << "Sqrt(ns)"
         << setw(16) << "Step6(ns)"
         << setw(16) << "MR_k20(ns)" << "\n";
    cout << string(81, '-') << "\n";

    for (size_t idx = 0; idx < digits.size(); ++idx) {
        int d = digits[idx];

        uint64_t low = 1;
        for (int i = 1; i < d; ++i) low *= 10ULL;
        uint64_t high = (d == 19) ? 9223372036854775807ULL : (low * 10ULL - 1);
        uniform_int_distribution<uint64_t> dist(low, high);

        // Giam so luong mau ngau nhien o cac bac rat lon (d >= 15) de tranh treo may
        size_t sample_cnt = (d <= 11) ? 50 : ((d <= 15) ? 20 : 10);
        vector<uint64_t> rand_odds;
        while (rand_odds.size() < sample_cnt) {
            uint64_t x = dist(gen) | 1ULL;
            if (x >= low && x <= high) rand_odds.push_back(x);
        }

        if (isPrimeSqrt(worst_primes[idx]) != 1 ||
            isPrimeStep6(worst_primes[idx]) != 1 ||
            millerRabin(worst_primes[idx], MR_K, FIXED_SEED) != 1) {
            cerr << "LOI KIEM THU TAI d = " << d << "\n";
            return 1;
        }

        // So lan lap thich nghi theo do lon d
        int trials = (d <= 15) ? 5 : ((d == 17) ? 2 : 1);
        int rep_naive_rand  = (d <= 5) ? 200 : ((d == 7) ? 3 : 1);
        int rep_naive_worst = (d <= 5) ? 200 : ((d == 7) ? 10 : 1);
        int rep_sqrt_rand   = (d <= 9) ? 200 : ((d == 11) ? 50 : ((d == 13) ? 5 : 1));
        int rep_sqrt_worst  = (d <= 9) ? 2000 : ((d == 11) ? 200 : ((d == 13) ? 20 : ((d == 15) ? 3 : 1)));

        struct CaseData {
            string name;
            vector<uint64_t> data;
            int rep_naive;
            int rep_sqrt;
            int rep_mr;
        };

        vector<CaseData> cases = {
            {"Best",   {best_evens[idx]},   20000,           20000,          20000},
            {"Random", rand_odds,           rep_naive_rand,  rep_sqrt_rand,  200},
            {"Worst",  {worst_primes[idx]}, rep_naive_worst, rep_sqrt_worst, 500}
        };

        for (const auto& c : cases) {
            double sum_naive = 0, sum_sqrt = 0, sum_step6 = 0, sum_mr = 0;
            bool naive_valid = true;

            for (int t = 1; t <= trials; ++t) {
                double t_naive = measureTimeNs([](uint64_t x) { return isPrimeNaive(x); }, c.data, c.rep_naive);
                double t_sqrt  = measureTimeNs([](uint64_t x) { return isPrimeSqrt(x); },  c.data, c.rep_sqrt);
                double t_step6 = measureTimeNs([](uint64_t x) { return isPrimeStep6(x); }, c.data, c.rep_sqrt);
                double t_mr    = measureTimeNs([&](uint64_t x) { return millerRabin(x, MR_K, FIXED_SEED); }, c.data, c.rep_mr);

                if (t_naive < 0) naive_valid = false;
                else sum_naive += t_naive;
                sum_sqrt  += t_sqrt;
                sum_step6 += t_step6;
                sum_mr    += t_mr;

                f_raw << d << "," << c.name << "," << t << ","
                      << fixed << setprecision(2)
                      << (t_naive < 0 ? -1.0 : t_naive) << ","
                      << t_sqrt << "," << t_step6 << "," << t_mr << "\n";
            }

            double avg_naive = naive_valid ? (sum_naive / trials) : -1.0;
            double avg_sqrt  = sum_sqrt / trials;
            double avg_step6 = sum_step6 / trials;
            double avg_mr    = sum_mr / trials;

            f_sum << d << "," << c.name << "," << c.data.size() << ","
                  << fixed << setprecision(2)
                  << avg_naive << "," << avg_sqrt << "," << avg_step6 << "," << avg_mr << "\n";

            cout << left << setw(5) << d
                 << setw(12) << c.name
                 << setw(16) << (avg_naive < 0 ? "N/A (>2e7)" : to_string(static_cast<long long>(avg_naive)))
                 << setw(16) << static_cast<long long>(avg_sqrt)
                 << setw(16) << static_cast<long long>(avg_step6)
                 << setw(16) << static_cast<long long>(avg_mr) << "\n";
            cout.flush();
        }
    }

    f_raw.close();
    f_sum.close();
    cout << "\nDa xuat thanh cong 'compare_raw_trials.csv' va 'compare_summary.csv'!\n";
    return 0;
}