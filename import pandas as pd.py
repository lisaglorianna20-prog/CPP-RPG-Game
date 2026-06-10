import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import matplotlib.font_manager as fm
import os

# --- 設定字體與路徑 ---
# 請確保你的電腦中有此字體路徑，通常 Windows 的標楷體路徑如下
font_path = "C:\\Windows\\Fonts\\kaiu.ttf" 
prop = fm.FontProperties(fname=font_path)
plt.rcParams['font.serif'] = ['Times New Roman']
plt.rcParams['font.family'] = 'serif'

save_path = r"C:\Users\user\Desktop\ASR"
if not os.path.exists(save_path):
    os.makedirs(save_path)

# --- 1. 讀取資料 ---
# 讀取 Excel 的「工作表1」
file_name = "期中考試ASR(M11459011).xlsx"
df = pd.read_excel(file_name, sheet_name="工作表1", header=None)

# --- 2. 處理第一張圖：長條圖 (Bar Chart) ---
def plot_bar_chart(df):
    # 根據需求：橫坐標 B1-F1 (index 0, col 1-5), 內容 B12-F12 (index 11, col 1-5)
    labels = df.iloc[0, 1:6].values
    values = df.iloc[11, 1:6].values
    ylabel_text = df.iloc[11, 0] # A12 的標題

    plt.figure(figsize=(10, 6))
    bars = plt.bar(labels, values, color='skyblue', edgecolor='black')
    
    # 設定標題與標籤 (中英混用處理)
    plt.title("烏鴉食水 Average Similarity of Models", fontproperties=prop, fontsize=16)
    plt.xlabel("Model", fontsize=12)
    plt.ylabel(ylabel_text, fontproperties=prop, fontsize=12)
    
    # 設定縱座標範圍 0-1
    plt.ylim(0, 1)
    
    # 在長條圖中間標示數值
    for bar in bars:
        height = bar.get_height()
        plt.text(bar.get_x() + bar.get_width()/2., height/2,
                 f'{height:.2f}', ha='center', va='center', color='black', fontweight='bold')

    plt.tight_layout()
    plt.savefig(os.path.join(save_path, "ASR(M11459011)-1.png"))
    plt.show()

# --- 3. 處理第二張圖：熱點圖 (Heatmap) ---
def plot_heatmap(df):
    # 橫坐標 B1-F1 (col 1-5), 縱坐標 A2-A11 (row 1-10), 內容 B2-F11
    x_labels = df.iloc[0, 1:6].values
    y_labels = df.iloc[1:11, 0].values
    data_matrix = df.iloc[1:11, 1:6].values.astype(float)

    plt.figure(figsize=(10, 8))
    
    # 繪製熱點圖，設定範圍 0-1
    sns.heatmap(data_matrix, annot=True, fmt=".2f", cmap="YlGnBu", 
                xticklabels=x_labels, yticklabels=y_labels, vmin=0, vmax=1)
    
    # 設定標題與標籤
    plt.title("烏鴉食水 ASR Heatmap", fontproperties=prop, fontsize=16)
    plt.xlabel("Model", fontsize=12)
    plt.ylabel("Sentence", fontsize=12)
    
    # 修正中文字體顯示 (針對 y 軸座標)
    plt.yticks(fontproperties=prop)

    plt.tight_layout()
    plt.savefig(os.path.join(save_path, "ASR(M11459011)-2.png"))
    plt.show()

# --- 執行繪圖 ---
try:
    plot_bar_chart(df)
    plot_heatmap(df)
    print(f"程式執行成功，圖片已儲存至：{save_path}")
except Exception as e:
    print(f"執行過程中發生錯誤：{e}")