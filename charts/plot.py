#!/usr/bin/env python3
"""
算法设计与分析实验 - 图表生成脚本
生成排序比较次数图和 0-1 背包执行时间图
"""
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
import numpy as np
import csv
import os

# 设置中文字体
plt.rcParams['font.sans-serif'] = ['SimHei', 'Microsoft YaHei', 'DejaVu Sans']
plt.rcParams['axes.unicode_minus'] = False

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
PROJECT_DIR = os.path.dirname(BASE_DIR)
DATA_DIR = os.path.join(PROJECT_DIR, 'src', 'data')
CHARTS_DIR = BASE_DIR

os.makedirs(CHARTS_DIR, exist_ok=True)

# ============================================================
# 图1: 排序算法比较次数 vs 输入规模
# ============================================================
def plot_sorting_comparisons():
    sizes = []
    bubble = []
    merge = []
    quick = []

    csv_path = os.path.join(DATA_DIR, 'sorting_comparisons.csv')
    with open(csv_path, 'r') as f:
        reader = csv.DictReader(f)
        for row in reader:
            sizes.append(int(row['size']))
            bubble.append(int(row['bubble_sort']))
            merge.append(int(row['merge_sort']))
            quick.append(int(row['quick_sort']))

    sizes = np.array(sizes)
    bubble = np.array(bubble)
    merge = np.array(merge)
    quick = np.array(quick)

    fig, axes = plt.subplots(2, 2, figsize=(14, 12))

    # 子图1: 线性坐标（全部算法）
    ax = axes[0, 0]
    ax.plot(sizes, bubble, 'o-', color='#e74c3c', linewidth=2, markersize=6, label='冒泡排序 O(n²)')
    ax.plot(sizes, merge, 's-', color='#2ecc71', linewidth=2, markersize=6, label='合并排序 O(n log n)')
    ax.plot(sizes, quick, '^-', color='#3498db', linewidth=2, markersize=6, label='快速排序 O(n log n)')
    ax.set_xlabel('输入规模 n', fontsize=12)
    ax.set_ylabel('比较次数', fontsize=12)
    ax.set_title('排序算法比较次数 (线性坐标)', fontsize=14)
    ax.legend(fontsize=10)
    ax.grid(True, alpha=0.3)

    # 子图2: 对数坐标
    ax = axes[0, 1]
    ax.loglog(sizes, bubble, 'o-', color='#e74c3c', linewidth=2, markersize=6, label='冒泡排序 O(n²)')
    ax.loglog(sizes, merge, 's-', color='#2ecc71', linewidth=2, markersize=6, label='合并排序 O(n log n)')
    ax.loglog(sizes, quick, '^-', color='#3498db', linewidth=2, markersize=6, label='快速排序 O(n log n)')
    ax.set_xlabel('输入规模 n (log)', fontsize=12)
    ax.set_ylabel('比较次数 (log)', fontsize=12)
    ax.set_title('排序算法比较次数 (双对数坐标)', fontsize=14)
    ax.legend(fontsize=10)
    ax.grid(True, alpha=0.3)

    # 子图3: 只展示 O(n log n) 算法（线性坐标）
    ax = axes[1, 0]
    ax.plot(sizes, merge, 's-', color='#2ecc71', linewidth=2, markersize=6, label='合并排序')
    ax.plot(sizes, quick, '^-', color='#3498db', linewidth=2, markersize=6, label='快速排序')
    # 理论值 n log2(n)
    theo = sizes * np.log2(sizes)
    ax.plot(sizes, theo, '--', color='gray', linewidth=1.5, alpha=0.7, label='理论 n log₂ n')
    ax.set_xlabel('输入规模 n', fontsize=12)
    ax.set_ylabel('比较次数', fontsize=12)
    ax.set_title('O(n log n) 算法 vs 理论值', fontsize=14)
    ax.legend(fontsize=10)
    ax.grid(True, alpha=0.3)

    # 子图4: 理论对比 n² vs n log n（仅冒泡和合并）
    ax = axes[1, 1]
    ax.plot(sizes, bubble / (sizes * sizes), 'o-', color='#e74c3c', linewidth=2, markersize=6, label='冒泡/ n²')
    ax.plot(sizes, merge / (sizes * np.log2(sizes)), 's-', color='#2ecc71', linewidth=2, markersize=6, label='合并/ n log n')
    ax.plot(sizes, quick / (sizes * np.log2(sizes)), '^-', color='#3498db', linewidth=2, markersize=6, label='快速/ n log n')
    ax.set_xlabel('输入规模 n', fontsize=12)
    ax.set_ylabel('比较次数 / 理论复杂度', fontsize=12)
    ax.set_title('归一化比较 (常数因子分析)', fontsize=14)
    ax.legend(fontsize=10)
    ax.grid(True, alpha=0.3)

    plt.suptitle('排序算法性能对比分析', fontsize=16, fontweight='bold')
    plt.tight_layout()
    path = os.path.join(CHARTS_DIR, 'sorting_comparisons.png')
    plt.savefig(path, dpi=150, bbox_inches='tight')
    plt.close()
    print(f'[OK] {path}')


# ============================================================
# 图2: 0-1 背包 - 按算法分类，不同容量的时间对比
# ============================================================
def plot_knapsack_time():
    # 读取数据
    data = {}  # (algo, cap) -> ([items], [time])
    csv_path = os.path.join(DATA_DIR, 'knapsack_results.csv')
    with open(csv_path, 'r') as f:
        reader = csv.DictReader(f)
        for row in reader:
            algo = row['algorithm']
            cap = int(row['capacity'])
            items = int(row['items'])
            time_ms = float(row['time_ms'])
            key = (algo, cap)
            if key not in data:
                data[key] = ([], [])
            data[key][0].append(items)
            data[key][1].append(time_ms)

    caps = [10000, 100000, 1000000]
    cap_labels = ['10K', '100K', '1M']
    algos = ['DP', 'Greedy', 'Backtrack']
    colors = {'DP': '#3498db', 'Greedy': '#e67e22', 'Backtrack': '#9b59b6'}
    markers = {'DP': 'o', 'Greedy': 's', 'Backtrack': '^'}

    # 图A: DP 详细分析（所有容量）
    fig, axes = plt.subplots(2, 2, figsize=(14, 12))

    ax = axes[0, 0]
    for cap, cl in zip(caps, cap_labels):
        key = ('DP', cap)
        if key in data:
            x, y = data[key]
            ax.plot(x, y, 'o-', linewidth=2, markersize=5, label=f'DP (C={cl})')
    ax.set_xlabel('物品数量 n', fontsize=12)
    ax.set_ylabel('执行时间 (ms)', fontsize=12)
    ax.set_title('动态规划法 - 不同背包容量', fontsize=14)
    ax.legend(fontsize=10)
    ax.grid(True, alpha=0.3)

    # 图B: Greedy 详细分析（所有容量）
    ax = axes[0, 1]
    for cap, cl in zip(caps, cap_labels):
        key = ('Greedy', cap)
        if key in data:
            x, y = data[key]
            ax.plot(x, y, 's-', linewidth=2, markersize=5, label=f'Greedy (C={cl})')
    ax.set_xlabel('物品数量 n', fontsize=12)
    ax.set_ylabel('执行时间 (ms)', fontsize=12)
    ax.set_title('贪心法 - 不同背包容量', fontsize=14)
    ax.legend(fontsize=10)
    ax.grid(True, alpha=0.3)

    # 图C: cap=10000 时所有算法对比
    ax = axes[1, 0]
    cap = 10000
    for algo in algos:
        key = (algo, cap)
        if key in data:
            x, y = data[key]
            ax.plot(x, y, marker=markers[algo], color=colors[algo],
                    linewidth=2, markersize=5, label=algo)
    ax.set_xlabel('物品数量 n', fontsize=12)
    ax.set_ylabel('执行时间 (ms)', fontsize=12)
    ax.set_title(f'容量 C={cap} - 各算法对比', fontsize=14)
    ax.legend(fontsize=10)
    ax.grid(True, alpha=0.3)

    # 图D: cap=100000 时 DP vs Greedy
    ax = axes[1, 1]
    cap = 100000
    for algo in ['DP', 'Greedy', 'Backtrack']:
        key = (algo, cap)
        if key in data:
            x, y = data[key]
            ax.plot(x, y, marker=markers[algo], color=colors[algo],
                    linewidth=2, markersize=5, label=algo)
    ax.set_xlabel('物品数量 n', fontsize=12)
    ax.set_ylabel('执行时间 (ms)', fontsize=12)
    ax.set_title(f'容量 C={cap} - DP vs Greedy vs Backtrack', fontsize=14)
    ax.legend(fontsize=10)
    ax.grid(True, alpha=0.3)

    plt.suptitle('0-1 背包问题算法性能对比', fontsize=16, fontweight='bold')
    plt.tight_layout()
    path = os.path.join(CHARTS_DIR, 'knapsack_comparisons.png')
    plt.savefig(path, dpi=150, bbox_inches='tight')
    plt.close()
    print(f'[OK] {path}')

    # ==========================================
    # 图3: 综合大图 - DP 理论 O(n*C) 验证
    # ==========================================
    fig, ax = plt.subplots(figsize=(10, 6))

    for cap, cl in zip(caps, cap_labels):
        key = ('DP', cap)
        if key in data:
            x, y = data[key]
            x = np.array(x)
            y = np.array(y)
            # 归一化: time / (n * C)
            normalized = y / (x * cap)
            ax.plot(x, normalized, 'o-', linewidth=2, markersize=5, label=f'C={cl}')

    ax.set_xlabel('物品数量 n', fontsize=12)
    ax.set_ylabel('时间 / (n × C)  (ms / 操作)', fontsize=12)
    ax.set_title('DP 时间复杂度验证: O(n·C) 常数因子分析', fontsize=14)
    ax.legend(fontsize=10)
    ax.grid(True, alpha=0.3)

    plt.tight_layout()
    path = os.path.join(CHARTS_DIR, 'dp_complexity_verification.png')
    plt.savefig(path, dpi=150, bbox_inches='tight')
    plt.close()
    print(f'[OK] {path}')


# ============================================================
# 图4: 背包问题最优值对比 (DP vs Greedy)
# ============================================================
def plot_knapsack_values():
    data = {}
    csv_path = os.path.join(DATA_DIR, 'knapsack_results.csv')
    with open(csv_path, 'r') as f:
        reader = csv.DictReader(f)
        for row in reader:
            algo = row['algorithm']
            cap = int(row['capacity'])
            items = int(row['items'])
            val = float(row['total_value'])
            key = (algo, cap)
            if key not in data:
                data[key] = ([], [])
            data[key][0].append(items)
            data[key][1].append(val)

    fig, axes = plt.subplots(1, 3, figsize=(18, 5))
    caps = [10000, 100000, 1000000]

    for i, cap in enumerate(caps):
        ax = axes[i]
        for algo in ['DP', 'Greedy']:
            key = (algo, cap)
            if key in data:
                x, y = data[key]
                ax.plot(x, y, 'o-', linewidth=1.5, markersize=4, label=algo)
        ax.set_xlabel('物品数量 n', fontsize=11)
        ax.set_ylabel('最大总价值', fontsize=11)
        ax.set_title(f'容量 C={cap} - DP vs Greedy', fontsize=13)
        ax.legend(fontsize=9)
        ax.grid(True, alpha=0.3)

    plt.suptitle('0-1 背包最优值对比 (DP 最优 vs Greedy 近似)', fontsize=15, fontweight='bold')
    plt.tight_layout()
    path = os.path.join(CHARTS_DIR, 'knapsack_values.png')
    plt.savefig(path, dpi=150, bbox_inches='tight')
    plt.close()
    print(f'[OK] {path}')


if __name__ == '__main__':
    print("生成图表中...")
    plot_sorting_comparisons()
    plot_knapsack_time()
    plot_knapsack_values()
    print("\n所有图表生成完毕！")
