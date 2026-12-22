# Thực nghiệm Đánh giá Hiệu năng Giải thuật Kiểm tra Số nguyên tố Miller-Rabin

Dự án thực nghiệm thuộc học phần **Thiết kế và Phân tích Thuật toán**, tập trung cài đặt, kiểm thử tính đúng đắn và đo lường độ phức tạp thời gian thực tế của giải thuật xác suất **Miller-Rabin** so với lý thuyết $O(k \log n)$.

* **Sinh viên thực hiện:** Lê Bửu Phát (MSSV: 2551010174)
* **Ngôn ngữ & Công cụ:** C++ (C++11/14/17, trình biên dịch `g++`), Python 3.12 (`pandas`, `matplotlib`, `numpy`)
* **Tham số thực nghiệm:** Số vòng lặp kiểm tra $k = 20$ (xác suất sai số $\le 4^{-20}$), hạt giống cố định `FIXED_SEED = 42` đảm bảo tính tái tạo dữ liệu.

---

## 1. Cấu trúc Thư mục Dự án

```text
├── mrsource.cpp                     # Mã nguồn C++ chính (cài đặt Miller-Rabin, sinh test & đo hiệu năng)
├── plot_result.py                   # Script Python xử lý số liệu CSV và xuất đồ thị đối chiếu lý thuyết
├── millerrabin_raw.csv              # Dữ liệu đo đạc thô (675 lượt chạy: 9 bậc x 3 kịch bản x 5 mẫu x 5 lần lặp)
├── plot_time_complexity.png         # Đồ thị thời gian thực thi trung bình (ms) theo kích thước đầu vào
├── plot_operations_complexity.png   # Đồ thị số phép nhân mô-đun cơ bản (MulMod) theo kích thước đầu vào
├── tests/                           # Thư mục chứa 28 tệp dữ liệu đầu vào (sinh tự động với Seed = 42)
│   ├── correctness.txt              # 10 trường hợp biên, hợp số, số nguyên tố và số Carmichael (561, 1729, 8911)
│   └── test_d<3..19>_<scenario>.txt # 27 tệp đánh giá hiệu năng (9 bậc lẻ từ 3 đến 19 chữ số x 3 kịch bản: best, random, worst)
├── bailuyentap/                     # 3 bài giải thuật luyện tập mở rộng (đối chiếu Sàng nguyên tố & Miller-Rabin)
│   ├── leetcode204.cpp              # LeetCode 204: Đếm số nguyên tố < n (Sàng Eratosthenes cơ bản)
│   ├── spoj_primegenerator.cpp      # SPOJ PRIME1: Liệt kê số nguyên tố trên đoạn [m, n] (Segmented Sieve)
│   └── spoj_primeornot.cpp          # SPOJ PON: Kiểm tra số nguyên tố lớn đến 2^63 - 1 (Miller-Rabin tất định)
└── sschung/                         # Thư mục thực nghiệm đối chiếu chung 4 giải thuật của cả nhóm
    ├── compare_summary.cpp          # Mã nguồn C++17 đo đồng bộ 4 giải thuật (Naive, Sqrt, Step +6, Miller-Rabin)
    ├── compare_raw_trials.csv       # Dữ liệu đo đạc thô từng lần chạy trên cùng một cấu hình phần cứng
    ├── compare_summary.csv          # Bảng tổng hợp thời gian thực thi trung bình (ns) qua các kịch bản
    ├── plot_compare_all.py          # Script Python trực quan hóa biểu đồ đối chiếu chung
    └── do_thi_so_sanh_chung.png     # Đồ thị so sánh hiệu năng tổng thể 4 giải thuật trên thang Log
```

---

## 2. Hướng dẫn Biên dịch và Tái tạo Thực nghiệm

### Bước 1: Chạy chương trình C++ (Sinh dữ liệu & Đo hiệu năng Miller-Rabin)

Biên dịch tệp `mrsource.cpp` bằng trình biên dịch `g++`:

```bash
g++ -O2 -std=c++17 mrsource.cpp -o mrsource
```

Chạy tệp thực thi tùy theo môi trường terminal:

* **Windows (Command Prompt / `cmd`):** `mrsource.exe`
* **Windows (PowerShell):** `.\mrsource.exe`
* **Linux / macOS / Git Bash:** `./mrsource`

Chương trình sẽ tự động thực hiện tuần tự 3 tác vụ (trên Windows, nhấn phím bất kỳ sau khi hiện thông báo hoàn thành để kết thúc):

1. Khởi tạo thư mục `tests/` và xuất 28 tệp bộ test với `Seed = 42`.
2. Kiểm thử tính đúng đắn trên `tests/correctness.txt` (kết quả đạt **10/10** trường hợp, loại bỏ hoàn toàn các số giả nguyên tố Carmichael).
3. Đo thời gian thực thi (độ phân giải nanoseconds quy đổi sang $\mu\text{s}$) và đếm số lần gọi phép toán cơ bản `MulMod`, xuất toàn bộ dữ liệu thô ra `millerrabin_raw.csv`.

### Bước 2: Chạy Script Python (Vẽ biểu đồ đánh giá Miller-Rabin)

Cài đặt các thư viện cần thiết (nếu chưa có) và chạy script xuất 2 đồ thị (`plot_time_complexity.png`, `plot_operations_complexity.png`):

```bash
pip install pandas matplotlib numpy
python plot_result.py
```

### Bước 3: Chạy Thực nghiệm Đối chiếu chung 4 Giải thuật (Thư mục `sschung/`)

Để đối chiếu đồng bộ hiệu năng trên cùng một máy tính giữa 4 giải thuật của nhóm (**Vét cạn thuần túy** $O(n)$, **Vét cạn căn bậc hai** $O(\sqrt{n})$, **Cải tiến Bước nhảy +6** ($6k \pm 1$) và **Miller-Rabin** $O(k \log n)$):

```bash
cd sschung
g++ -O2 -std=c++17 compare_summary.cpp -o compare_summary
```

Chạy tệp thực thi tùy theo môi trường terminal:

* **Windows (Command Prompt / `cmd`):** `compare_summary.exe`
* **Windows (PowerShell):** `.\compare_summary.exe`
* **Linux / macOS / Git Bash:** `./compare_summary`

Sau khi chương trình hoàn tất, chạy script Python để xuất biểu đồ `do_thi_so_sanh_chung.png`:

```bash
python plot_compare_all.py
```

---

## 3. Kết quả Thực nghiệm & Nhận xét

### Biểu đồ Thời gian Thực thi (ms)

![Đồ thị thời gian thực thi Miller-Rabin](plot_time_complexity.png)

### Biểu đồ Số phép toán cơ bản (`MulMod`)

![Đồ thị số phép toán cơ bản Miller-Rabin](plot_operations_complexity.png)

### Đối chiếu với Phân tích Lý thuyết

* **Trường hợp tốt nhất (`Best-case` - Số chẵn):** Giải thuật dừng ngay tại bước kiểm tra tính chẵn/lẻ đầu tiên với `0` phép toán `MulMod` và thời gian xấp xỉ $0.05 - 0.09\,\mu\text{s}$ trên mọi kích thước đầu vào $\rightarrow$ Khớp hoàn toàn với độ phức tạp hằng số $O(1)$.
* **Trường hợp ngẫu nhiên (`Random-case` - Số lẻ ngẫu nhiên):** Phần lớn hợp số bị phát hiện và loại bỏ ngay từ 1–2 cơ sở ngẫu nhiên đầu tiên, giúp số phép toán cơ bản duy trì ở mức thấp (vài chục phép nhân mô-đun).
* **Trường hợp xấu nhất (`Worst-case` - Số nguyên tố lớn):** Giải thuật buộc phải chạy trọn vẹn $k = 20$ vòng lặp kiểm tra. Cả thời gian thực thi lẫn số lần gọi `MulMod` đều tăng tuyến tính theo số chữ số $d \approx \log_{10}(n)$, bám sát đường tiệm cận lý thuyết $O(k \log n)$ (với phép nhân mô-đun nhị phân làm tổng số thao tác bit đạt $O(k \log^2 n)$).

### Biểu đồ So sánh Hiệu năng Tổng thể 4 Giải thuật (Cả nhóm)

![Đồ thị so sánh hiệu năng tổng thể 4 giải thuật](sschung/do_thi_so_sanh_chung.png)

* **Nhận xét tổng hợp:** Khi kích thước số nguyên tăng lên $19$ chữ số ($n \approx 9.22 \times 10^{18}$), các thuật toán chia thử tất định ($O(\sqrt{n})$ và $6k \pm 1$) bùng nổ theo hàm mũ của số bit (mất từ $8.75\text{ s}$ đến $38.65\text{ s}$ cho một lần kiểm tra), trong khi **Miller-Rabin** duy trì tốc độ ổn định ở mức $\approx 1.50\text{ ms}$ – nhanh hơn gấp hàng nghìn đến hàng chục nghìn lần.