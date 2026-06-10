import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import matplotlib.font_manager as fm

# --- 1. 設定字體 (標楷體 + Times New Roman) ---
font_path = "C:\\Windows\\Fonts\\kaiu.ttf" 
prop = fm.FontProperties(fname=font_path)
plt.rcParams['font.serif'] = ['Times New Roman']
plt.rcParams['font.family'] = 'serif'

# --- 2. 建立資料 (根據你的 Excel 右圖數值) ---
# 橫軸模型名稱
models = ['whisper large', 'whisper taiwanese Tv0.9', 'whisper taiwanese Tv ai', 'Target']

# 縱軸台語句子 (根據左圖文字)
sentences = [
    "烏鴉食水", "飛誠久嘛飛誠遠", "感覺真喙焦", "內底有寡水", 
    "趕緊共喙襯入去", "猶原食袂著水"
]

# 右圖 Excel 數據 (填入前 6 列)
data = [
    [0.16, 0.6, 0.4, 1.0],
    [0.264, 0.653, 0.653, 1.0],
    [0.201, 0.843, 0.763, 1.0],
    [0.281, 0.76, 0.642, 1.0],
    [0.181, 0.738, 0.647, 1.0],
    [0.2174, 0.7188, 0.621, 1.0]
]

df = pd.DataFrame(data, index=sentences, columns=models)

# --- 3. 繪製熱點圖 ---
plt.figure(figsize=(10, 8))

# cmap 使用左圖的深藍色調 'YlGnBu' 或 'Blues'
# annot=True 會在格子裡顯示數值，fmt=".3f" 保留小數點
sns.heatmap(df, annot=True, fmt=".3f", cmap="YlGnBu", vmin=0, vmax=1)

# --- 4. 設定圖表細節 ---
plt.title("烏鴉食水 ASR Heatmap", fontproperties=prop, fontsize=16)
plt.xlabel("Model", fontsize=12)
plt.ylabel("Sentence", fontproperties=prop, fontsize=12)

# 修正 Y 軸的中文字體
plt.yticks(fontproperties=prop, rotation=0)
plt.xticks(rotation=45)

plt.tight_layout()

# --- 5. 儲存與顯示 ---
plt.savefig("ASR_Heatmap_Result.png", dpi=300)
plt.show()