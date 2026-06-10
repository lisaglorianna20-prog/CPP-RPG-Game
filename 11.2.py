import matplotlib.font_manager as fm
import matplotlib.pyplot as plt
import seaborn as sns

# 1. Menyiapkan data 'averange similarity' dari baris terakhir tabel Excel Anda
models = [
    "Whisper Small",
    "Whisper Large",
    "Whisper Taiwanese\nTvC",  # Menggunakan \n agar teks turun kebawah jika terlalu panjang
    "Whisper Taiwanese\nTai",
    "AI模型",  # Contoh jika ada teks Mandarin agar tidak error kotak-kotak
]

# Nilai average similarity diambil dari baris terakhir Excel Anda
# (Untuk 'AI模型' saya beri contoh nilai 1.0000 sesuai gambar bar chart Anda)
similarity_values = [0.2248, 0.2174, 0.7188, 0.6210, 1.0000]

# 2. Mengatur Font agar mendukung karakter Mandarin/Taiwanese (Mencegah kotak kosong)
# Kode ini otomatis mencari font 'Microsoft JhengHei' atau 'SimSun' di komputer
font_set = False
for f in fm.fontManager.ttflist:
    if f.name in ["Microsoft JhengHei", "SimSun", "PingFang HK", "Arial Unicode MS"]:
        plt.rcParams["font.family"] = f.name
        font_set = True
        break
if not font_set:
    plt.rcParams["font.family"] = "sans-serif"  # Fallback jika tidak ketemu

# 3. Membuat grafik batang
plt.figure(figsize=(10, 6))

# Membuat bar chart dengan warna biru solid yang mirip dengan gambar
bars = plt.bar(
    models,
    similarity_values,
    color="#4a72b2",
    edgecolor="black",
    width=0.8,
)

# 4. Menambahkan angka di dalam batang (Labeling)
for bar in bars:
    height = bar.get_height()
    # Menaruh teks di tengah-tengah tinggi batang
    plt.text(
        bar.get_x() + bar.get_width() / 2.0,
        height / 2.0,
        f"{height:.4f}",  # Format 4 angka di belakang koma
        ha="center",
        va="center",
        color="white",
        fontweight="bold",
        fontsize=11,
    )

# 5. Mengatur dekorasi sumbu X, Y, dan Judul
plt.title("Average Similarity of Models", fontsize=16, pad=15)
plt.ylabel("Average Similarity", fontsize=12)
plt.xlabel("Models", fontsize=12, labelpad=10)

# Mengatur batas sumbu Y dari 0.0 sampai 1.0
plt.ylim(0.0, 1.0)

# Merapikan tata letak agar tidak ada teks yang terpotong
plt.tight_layout()

# 6. Menampilkan grafik
plt.show()