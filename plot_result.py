import pandas as pd
import numpy as np
import matplotlib.pyplot as plt

# 1. Đọc dữ liệu thô từ tệp CSV do chương trình C++ xuất ra
df = pd.read_csv("millerrabin_raw.csv")

# Quy đổi thời gian từ micro-giây (us) sang mili-giây (ms) theo yêu cầu báo cáo
df["Time_ms"] = df["Time_us"] / 1000.0

# Tính giá trị trung bình theo từng mức kích thước (Digits) và kịch bản (Scenario)
summary = df.groupby(["Digits", "Scenario"], as_index=False).agg(
    Mean_Time_ms=("Time_ms", "mean"),
    Std_Time_ms=("Time_ms", "std"),
    Mean_Ops=("BasicOps", "mean"),
    Std_Ops=("BasicOps", "std")
)

# Tách dữ liệu cho 3 kịch bản
best_df = summary[summary["Scenario"] == "best"].sort_values("Digits")
rand_df = summary[summary["Scenario"] == "random"].sort_values("Digits")
worst_df = summary[summary["Scenario"] == "worst"].sort_values("Digits")

digits = worst_df["Digits"].values

# 2. Xây dựng đường lý thuyết O(log n) ~ c * d (với d là số chữ số ~ log10(n))
# Khớp hằng số c dựa trên điểm thực nghiệm ở kích thước lớn nhất (19 chữ số) của Worst-case
c_time = worst_df["Mean_Time_ms"].iloc[-1] / digits[-1]
theory_time_ms = c_time * digits

c_ops = worst_df["Mean_Ops"].iloc[-1] / digits[-1]
theory_ops = c_ops * digits

# Cấu hình giao diện chung cho đồ thị học thuật
plt.rcParams["font.sans-serif"] = "DejaVu Sans"
plt.rcParams["axes.edgecolor"] = "#333333"
plt.rcParams["axes.linewidth"] = 0.8

# ĐỒ THỊ 1: THỜI GIAN THỰC THI (ms) VÀ ĐƯỜNG LÝ THUYẾT O(log n)
plt.figure(figsize=(9, 5.5), dpi=300)

plt.plot(best_df["Digits"], best_df["Mean_Time_ms"], marker="s", linewidth=2,
         color="#2ca02c", label="Best-case (Số chẵn - O(1))")
plt.plot(rand_df["Digits"], rand_df["Mean_Time_ms"], marker="^", linewidth=2,
         color="#1f77b4", label="Random-case (Số lẻ ngẫu nhiên)")
plt.plot(worst_df["Digits"], worst_df["Mean_Time_ms"], marker="o", linewidth=2.2,
         color="#d62728", label="Worst-case (Số nguyên tố - Thực nghiệm)")

# Vẽ chồng đường lý thuyết O(log n)
plt.plot(digits, theory_time_ms, linestyle="--", linewidth=2,
         color="#ff7f0e", label=f"Đường lý thuyết O(log n) [c = {c_time:.4f}]")

plt.title("Đánh giá thời gian thực thi của giải thuật Miller-Rabin (k = 20)", fontsize=13, fontweight="bold", pad=12)
plt.xlabel("Kích thước đầu vào - Số chữ số thập phân (d ≈ log10(n))", fontsize=11)
plt.ylabel("Thời gian thực thi trung bình (ms)", fontsize=11)
plt.xticks(digits)
plt.grid(True, linestyle=":", alpha=0.6)
plt.legend(frameon=True, fontsize=9.5, loc="upper left")
plt.tight_layout()
plt.savefig("plot_time_complexity.png")
plt.close()

# ĐỒ THỊ 2: SỐ PHÉP TOÁN CƠ BẢN (MulMod) VÀ ĐƯỜNG LÝ THUYẾT O(log n)
plt.figure(figsize=(9, 5.5), dpi=300)

plt.plot(best_df["Digits"], best_df["Mean_Ops"], marker="s", linewidth=2,
         color="#2ca02c", label="Best-case (Số chẵn - 0 phép toán)")
plt.plot(rand_df["Digits"], rand_df["Mean_Ops"], marker="^", linewidth=2,
         color="#1f77b4", label="Random-case (Số lẻ ngẫu nhiên)")
plt.plot(worst_df["Digits"], worst_df["Mean_Ops"], marker="o", linewidth=2.2,
         color="#d62728", label="Worst-case (Số nguyên tố - Thực nghiệm)")

# Vẽ chồng đường lý thuyết O(log n)
plt.plot(digits, theory_ops, linestyle="--", linewidth=2,
         color="#9467bd", label=f"Đường lý thuyết O(log n) [c = {c_ops:.2f}]")

plt.title("Đánh giá số phép toán cơ bản (MulMod) của giải thuật Miller-Rabin (k = 20)", fontsize=13, fontweight="bold", pad=12)
plt.xlabel("Kích thước đầu vào - Số chữ số thập phân (d ≈ log10(n))", fontsize=11)
plt.ylabel("Số phép nhân mô-đun trung bình (lần gọi MulMod)", fontsize=11)
plt.xticks(digits)
plt.grid(True, linestyle=":", alpha=0.6)
plt.legend(frameon=True, fontsize=9.5, loc="upper left")
plt.tight_layout()
plt.savefig("plot_operations_complexity.png")
plt.close()

print("HOAN THANH! Da xuat 2 do thi: 'plot_time_complexity.png' va 'plot_operations_complexity.png'.")