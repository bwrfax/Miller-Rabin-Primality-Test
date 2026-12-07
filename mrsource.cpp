#include <iostream>
#include <vector> // Lưu trữ danh sách testCases
#include <random> // sinh số ngẫu nhiên 64bit (mt19937_64) cho cơ số a
#include <chrono> // Lấy mốc thời gian thực làm seed và bấm giờ chạy thuật toán (microseconds)
#include <iomanip>
#include <cmath> // Sử dụng hàm sqrt() để tính độ lệch chuẩn theo yêu cầu tiểu luận
#include <string>
#include <fstream> // Đọc/Ghi tệp bộ test (.txt) và xuất file dữ liệu thô (.csv)
#include <direct.h> // Hỗ trợ hàm _mkdir("tests") tạo thư mục trên Win

using namespace std;

// Hạt giống cố định đảm bảo tính tái tạo dữ liệu theo yêu cầu
const uint64_t FIXED_SEED = 42;
mt19937_64 rng(FIXED_SEED);

// Hàm sinh số ngẫu nhiên trong đoạn [low, hight]
uint64_t RandomRange(uint64_t low, uint64_t high)
{
    uniform_int_distribution<uint64_t> dist(low, high);
    return dist(rng);
}

// Hàm nhân mô-đun an toàn: Tính (a*b) % mod mà không bị tràn số 64bit
// Dùng phép nhân nhị phân để tương thích cả Visual Studio với DevC++
uint64_t opCount = 0; // Biến toàn cục đếm số lần gọi phép nhân mô-đun
uint64_t MulMod(uint64_t a, uint64_t b, uint64_t mod)
{
    opCount++; // Ghi nhận 1 phép toán cơ bản
    uint64_t res = 0;
    a %= mod;
    while (b > 0)
    {
        if (b % 2 == 1)
        {
            res = (res + a) % mod;
        }
        a = (a * 2) % mod;
        b >>= 1;
    }
    return res;
}

// Hàm 1: Lũy thừa nhị phân - Tính (base^exp) % mod
uint64_t PowerMod(uint64_t base, uint64_t exp, uint64_t mod)
{
    uint64_t result = 1;
    base %= mod;
    while (exp > 0)
    {
        if (exp % 2 == 1)
        {
            result = MulMod(result, base, mod);
        }
        exp /= 2;
        base = MulMod(base, base, mod);
    }
    return result;
}

// Hàm 2: Thuật toán kiểm tra tính nguyên tố Miller-Rabin
bool MillerRabin(uint64_t n, int k = 20)
{
    // Khối 1: Xử lý các trường hợp biên cơ bản
    if (n <= 1 || n == 4) return false;
    if (n <= 3) return true;
    if (n % 2 == 0) return false;

    // Khối 2: Phân tích n - 1 = 2^s * d (với d lẻ)
    uint64_t d = n - 1;
    int s = 0;
    while (d % 2 == 0)
    {
        d /= 2;
        s++;
    }

    // Khối 3: Lặp k lần kiểm tra với các cơ số ngẫu nhiên
    for (int i = 1; i <= k; i++)
    {
        uint64_t a = RandomRange(2, n - 2);
        uint64_t x = PowerMod(a, d, n);
        
        // Thỏa mãn điều kiện 1 (x0 == 1) hoặc điều kiện 2 ngay tại x0 (x0 == n - 1)
        if (x == 1 || x == n - 1)
        {
            continue;
        }

        // Bình phương liên tiếp s - 1 lần để tìm  n - 1
        bool isWitness = true;
        for (int r = 1; r <= s - 1; r++)
        {
            x = MulMod(x, x, n);
            if (x == 1)
            {
                return false;
            }
            if (x == n - 1)
            {
                isWitness = false; // thỏa mãn điều kiện 2
                break;
            }
        }
        if (isWitness)
        {
            return false; // Hết chuỗi không gặp n - 1 -> chắc chắn là hợp số
        }
    }
    
    return true; // Vượt qua cả k lần thử -> Nhiều khả năng là số nguyên tố
}

// Hàm phụ trợ 1: Sinh số nguyên lẻ ngẫu nhiên nằm trong đoạn [low, high]
uint64_t GeneratedRandomOdd(uint64_t low, uint64_t high)
{
    uint64_t val = RandomRange(low, high);
    if (val % 2 == 0)
    {
        val = (val < high) ? val + 1 : val - 1; // Đảm bảo luôn sinh ra số lẻ để tránh bị lọc ở khối 1
    }
    return val;
}

// Cấu trúc dữ liệu & Hàm phụ trợ 2: Định nghĩa 9 mức kích thước đầu vào (3->19 chữ số)
struct TestLevel
{
    int digits;
    uint64_t low;
    uint64_t high;
    vector<uint64_t>worstCasePrimes; // 5 số nguyên tố chuẩn cho trường hợp xấu nhất
};

vector<TestLevel> GetLevels()
{
    return {
        {3,  100ULL,                 999ULL,                 {977ULL, 983ULL, 991ULL, 997ULL, 967ULL}},
        {5,  10000ULL,               99999ULL,               {99961ULL, 99971ULL, 99989ULL, 99991ULL, 99929ULL}},
        {7,  1000000ULL,             9999999ULL,             {9999943ULL, 9999971ULL, 9999973ULL, 9999991ULL, 9999937ULL}},
        {9,  100000000ULL,           999999999ULL,           {999999883ULL, 999999893ULL, 999999929ULL, 999999937ULL, 999999797ULL}},
        {11, 10000000000ULL,         99999999999ULL,         {99999999907ULL, 99999999947ULL, 99999999977ULL, 99999999989ULL, 99999999877ULL}},
        {13, 1000000000000ULL,       9999999999999ULL,       {9999999999937ULL, 9999999999971ULL, 9999999999991ULL, 9999999999899ULL, 9999999999883ULL}},
        {15, 100000000000000ULL,     999999999999999ULL,     {999999999999947ULL, 999999999999989ULL, 999999999999913ULL, 999999999999883ULL, 999999999999863ULL}},
        {17, 10000000000000000ULL,   99999999999999999ULL,   {99999999999999977ULL, 99999999999999997ULL, 99999999999999961ULL, 99999999999999943ULL, 99999999999999919ULL}},
        {19, 1000000000000000000ULL, 9000000000000000000ULL, {1000000000000000003ULL, 1000000000000000009ULL, 1000000000000000031ULL, 1000000000000000079ULL, 2305843009213693951ULL}}
    };
}

// Hàm phụ trợ 3: Tự động sinh ra 28 tệp dữ liệu đầu vào thư mục tests
void GenerateAllTests(const vector<TestLevel>& levels)
{
    _mkdir("tests"); // Tạo thư mục tests/ nếu chưa tồn tại
    rng.seed(FIXED_SEED); // Đặt lại seed cố định
    
    // 1. Tạo tệp kiểm tra tính đúng đắn (cấu trúc mỗi dòng: <giá trị> <đáp án: 1=NT, 0=Hợp số>)
    ofstream fCorrect("tests/correctness.txt");
    vector<pair<uint64_t, int>> correctCases =
    {
        {1, 0}, {2, 1}, {4, 0}, {13, 1}, {21, 0},
        {561, 0}, {1729, 0}, {8911, 0}, {1000000007ULL, 1}, {2305843009213693951ULL, 1}
    };
    for (const auto& c : correctCases)
    {
        fCorrect << c.first << " " << c.second << "\n";
    }
    fCorrect.close();

    // 2. Tạo 27 tệp test theo 9 mức kích thước x 3 kịch bản (mỗi tệp chứa 5 bộ dữ liệu)
    for (const auto& lv : levels)
    {
        string prefix = "tests/test_d" + to_string(lv.digits) + "_";

        // kịch bản 1: Best-case (Số chẵn -> thuật toán dừng ngay ở bước kiểm tra chẳn lẻ/ 0(1))
        ofstream fBest(prefix + "best.txt");
        for(int i = 0; i < 5; i++)
        {
            uint64_t val = RandomRange(lv.low, lv.high);
            if(val % 2 != 0) val = (val < lv.high) ? val + 1 : val - 1;
            fBest << val << "\n";
        }
        fBest.close();

        // kịch bản 2: Random-case (Số lẻ ngẫu nhiên -> gọi lại Hàm phụ trợ 1)
        ofstream fRand(prefix + "random.txt");
        for(int i = 0; i < 5; i++)
        {
            fRand << GeneratedRandomOdd(lv.low, lv.high) << "\n";
        }
        fRand.close();

        // kịch bản 3: Worst-case (Số nguyên tố thực sự -> ép thuật toán chạy trọn vẹn k vòng lặp)
        ofstream fWorst(prefix + "worst.txt");
        for(uint64_t p : lv.worstCasePrimes)
        {
            fWorst << p << "\n";
        }
        fWorst.close();
    }
    cout << "[1/3] Da xong 28 tep du lieu trong thu muc 'tests/' (Seed =  " << FIXED_SEED << ").\n";
}

// Hàm phụ trợ 4: đọc tệp correctness.txt để kiểm thử tính đúng đắn
void RunCorrectnessFromFile()
{
    ifstream fIn("tests/correctness.txt");
    uint64_t n;
    int expected;
    int total = 0, passed = 0;

    while (fIn >> n >> expected)
    {
        total++;
        bool actual = MillerRabin(n, 20);
        if ((actual ? 1 : 0) == expected) passed++;
    }
    fIn.close();
    cout << "[2/3] Kiem thu tinh dung tu 'tests/correctness.txt': Dat " << passed << "/" << total << " truong hop.\n";
}

// Hàm phụ trợ 5: Đọc bộ test, đo thời gian + đếm phép toán và xuất số liệu thô ra CSV
void RunBenchmarkAndExportCSV(const vector<TestLevel>& levels, int k = 20, int runsPerDataset = 5)
{
    ofstream fCsv("millerrabin_raw.csv");
    // Dòng tiêu đề cột cho file dữ liệu thô CSV
    fCsv << "Digits,Scenario,DatasetID,RunID,InputN,IsPrime,Time_us,BasicOps\n";

    vector<string> scenarios = {"best", "random", "worst"};

    cout << "[3/3] Dang chay thuc nghiem va ghi so lieu tho ra 'millerrabin_raw.csv'...\n\n";
    cout << left << setw(10) << "Chu so"
         << setw(12) << "Kich ban"
         << setw(18) << "TB Thoi gian(us)"
         << setw(18) << "DLC Thoi gian"
         << "TB So phep toan (MulMod)\n";
    cout << string(82, '-') << "\n";

    for (const auto& lv : levels)
    {
        for (const string& sc : scenarios)
        {
            string filePath = "tests/test_d" + to_string(lv.digits) + "_" + sc + ".txt";
            ifstream fTest(filePath);
            if (!fTest.is_open()) 
            {
                cout << "LOI MO FILE: [" << filePath << "]\n";
                continue;
            }

            vector<double> allTimes;
            vector<uint64_t> allOps;
            uint64_t n;
            int datasetId = 0;

            while (fTest >> n)
            {
                datasetId++;
                for (int r = 1; r <= runsPerDataset; r++)
                {
                    opCount = 0; // Reset bộ đếm phép toán trước mỗi lần chạy
                    auto start = chrono::high_resolution_clock::now();
                    bool res = MillerRabin(n, k);
                    auto end = chrono::high_resolution_clock::now();

                    double time_us = chrono::duration_cast<chrono::nanoseconds>(end - start).count() / 1000.0;

                    allTimes.push_back(time_us);
                    allOps.push_back(opCount);

                    // Xuất từng dòng kết quả thô của lần chạy này ra file CSV
                    fCsv << lv.digits << "," << sc << "," << datasetId << "," << r << ","
                         << n << "," << (res ? 1 : 0) << ","
                         << fixed << setprecision(3) << time_us << "," << opCount << "\n";
                }
            }
            fTest.close();

            // Tính Trung bình (Mean) và Độ lệch chuẩn (StdDev) để kiểm tra trên màn hình
            double sumT = 0, sumOp = 0;
            for (size_t i = 0; i < allTimes.size(); i++)
            {
                sumT += allTimes[i];
                sumOp += allOps[i];
            }
            double meanT = sumT / allTimes.size();
            double meanOp = sumOp / allOps.size();

            double sqDiff = 0;
            for (double t : allTimes) sqDiff += (t - meanT) * (t - meanT);
            double stdT = sqrt(sqDiff / (allTimes.size() - 1));

            cout << left << setw(10) << lv.digits
                 << setw(12) << sc
                 << setw(18) << fixed << setprecision(2) << meanT
                 << setw(18) << fixed << setprecision(2) << stdT
                 << fixed << setprecision(1) << meanOp << "\n";
        }
        cout << string(82, '-') << "\n";
    }

    fCsv.close();
    cout << "\nHOAN THANH! Toan bo du lieu tho da duoc luu tai 'millerrabin_raw.csv'.\n";
}

// Hàm chính (main): Điều phối toàn bộ quy trình 3 bước thực nghiệm
int main()
{
    vector<TestLevel> levels = GetLevels();

    GenerateAllTests(levels); // Bước 1: Sinh bộ test
    RunCorrectnessFromFile(); // Bước 2: Kiểm tra tính đúng
    RunBenchmarkAndExportCSV(levels, 20, 5); // Bước 3: Đo hiệu năng & xuất CSV
    
    system("pause");
    return 0;
}