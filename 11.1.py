import matplotlib.font_manager as fm
import matplotlib.pyplot as plt
import pandas as pd
import seaborn as sns

# --- PENGATURAN FONT MANDARIN (Mencegah Teks Kotak-Kotak) ---
font_set = False
for f in fm.fontManager.ttflist:
    if f.name in ["Microsoft JhengHei", "SimSun", "PingFang HK", "Arial Unicode MS"]:
        plt.rcParams["font.family"] = f.name
        font_set = True
        break
if not font_set:
    plt.rcParams["font.family"] = "sans-serif"

# 1. Menyiapkan data Excel (ditambah kolom AI學伴)
data = {
    "sentence/model": [
        "來去讀冊",
        "阿爸阿母再會",
        "我欲來去讀冊",
        "老師教我愛好禮",
        "你好、多謝、真歹勢",
    ],
    "whisper small": [0.165, 0.374, 0.379, 0.305, 0.066],
    "whisper large": [0.160, 0.264, 0.201, 0.281, 0.181],
    "whisper taiwanese  Tv0.9.6e": [0.600, 0.653, 0.843, 0.760, 0.738],
    "whisper taiwanese Tv0.9.7e": [0.400, 0.653, 0.763, 0.642, 0.647],
    "AI學伴": [1.000, 1.000, 1.000, 1.000, 1.000],  # Kolom baru tambahan
}

df = pd.DataFrame(data)
df.set_index("sentence/model", inplace=True)

# 2. Membuat plot heatmap
plt.figure(figsize=(11, 6))

sns.heatmap(
    df,
    annot=True,
    fmt=".4f",  # Menggunakan format 4 desimal seperti gambar baru Anda
    cmap="YlGnBu",
    vmin=0.0,
    vmax=1.0,
    cbar=True,
)

plt.title("烏鴉食水 ASR Heatmap", fontsize=14, pad=15)
plt.xticks(rotation=20, ha="right")
plt.tight_layout()

plt.show()