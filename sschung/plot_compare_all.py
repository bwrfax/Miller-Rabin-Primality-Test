import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

# Cấu hình font hỗ trợ tiếng Việt rõ nét trên Windows
plt.rcParams["font.sans-serif"] = ["DejaVu Sans", "Arial"]
plt.rcParams["axes.unicode_minus"] = False

# Đọc dữ liệu tổng hợp từ C++
df = pd.read_csv("compare_summary.csv")
worst = df[df["scenario"] == "Worst"].copy()

# Quy đổi đơn vị từ nano-giây (ns) sang micro-giây (µs); giá trị -1 (vượt ngưỡng O(n)) chuyển thành NaN
for col in ["naive_ns", "sqrt_ns", "step6_ns", "millerrabin_ns"]:
    worst[col.replace("_ns", "_us")] = np.where(worst[col] > 0, worst[col] / 1000.0, np.nan)

plt.figure(figsize=(10, 6), dpi=300)

plt.plot(worst["d"], worst["naive_us"], marker="o", linewidth=2.2, color="#d62728",
         label="1. Vét cạn thuần túy O(n) [Cao Bá Thái]")
plt.plot(worst["d"], worst["sqrt_us"], marker="s", linewidth=2.2, color="#1f77b4",
         label="2. Vét cạn căn bậc hai O(√n) [Cao Bá Thái]")
plt.plot(worst["d"], worst["step6_us"], marker="^", linewidth=2.2, color="#ff7f0e",
         label="3. Cải tiến Bước nhảy +6 (6k ± 1) [Trần Đồng Khuê]")
plt.plot(worst["d"], worst["millerrabin_us"], marker="D", linewidth=2.4, color="#2ca02c",
         label="4. Ngẫu nhiên Miller-Rabin O(k log³ n) [Lê Bửu Phát]")

plt.yscale("log")
plt.xticks(worst["d"])
plt.xlabel("Kích thước đầu vào — Số chữ số thập phân (d ≈ log10(n))", fontsize=11, fontweight="bold")
plt.ylabel("Thời gian thực thi trung bình (µs — thang Log)", fontsize=11, fontweight="bold")
plt.title("So sánh hiệu năng tổng thể 4 giải thuật Kiểm tra số nguyên tố (Worst-Case)", fontsize=12.5, fontweight="bold", pad=12)
plt.grid(True, which="both", linestyle="--", linewidth=0.6, alpha=0.6)
plt.legend(fontsize=9.5, loc="upper left", frameon=True)
plt.tight_layout()

plt.savefig("do_thi_so_sanh_chung.png", dpi=300)
print("Da xuat thanh cong anh: do_thi_so_sanh_chung.png")