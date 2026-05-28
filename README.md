# 算法设计与分析实验

## 项目简介

本项目是《算法设计与分析》课程课外实验代码部分，主要完成排序算法实验和 0-1 背包问题实验。

排序实验用于比较不同排序算法在不同输入规模下的比较次数，并记录递归算法的子问题规模。0-1 背包实验分别实现贪心法、动态规划法、蛮力法和回溯法，用于比较不同算法的结果和运行时间。

实验结果以 CSV 文件保存，并提供 Python 脚本整理为 Excel 文件和图表，方便后续写实验报告和进行数据分析。

## 项目结构

```text
algorithm_lab/
├── main.c
├── sort.c
├── sort.h
├── knapsack.c
├── knapsack.h
├── utils.c
├── utils.h
├── scripts/
│   └── make_outputs.py
├── data/
│   ├── items_1000.csv
│   └── 算法实验数据.xlsx
├── result/
│   ├── sort_result.csv
│   ├── recursive_size.csv
│   ├── knapsack_result.csv
│   ├── knapsack_small_result.csv
│   └── knapsack_selected_items.csv
├── figure/
│   ├── sort_compare.png
│   ├── knapsack_time_compare.png
│   └── knapsack_small_compare.png
└── 算法设计与分析实验-2026年春季学期.pdf
```

## 实现算法

### 排序算法

- 冒泡排序
- 合并排序
- 快速排序

排序实验统计不同规模下的比较次数。对于合并排序和快速排序，还记录递归过程中的子问题规模。

### 0-1 背包算法

- 贪心法：按照 `value / weight` 比值从高到低选择物品。
- 动态规划法：使用一维 DP 数组，`dp[c]` 表示容量为 `c` 时的最大价值。
- 蛮力法：枚举所有物品选择状态。
- 回溯法：使用深度优先搜索，并在当前重量超过容量时剪枝。

动态规划部分没有使用二维数组，而是使用一维 DP，避免在大规模容量下出现内存占用过大的问题。一维 DP 的时间复杂度仍为 `O(nC)`，当物品数量和容量同时很大时运行时间会很长，因此主实验中对 `n > 10000` 的动态规划测试使用 `SKIPPED` 策略。

蛮力法和回溯法的复杂度接近 `O(2^n)`，不适合大规模数据，所以只用于小规模正确性和性能验证。

## 编译方法

项目使用 C 语言编写，可用 `gcc` 编译：

```bash
gcc -std=c11 -Wall -Wextra -O2 main.c sort.c utils.c knapsack.c -o algorithm_experiment.exe
```

## 运行方法

编译完成后运行：

```bash
./algorithm_experiment.exe
```

在 Windows PowerShell 中也可以使用：

```powershell
.\algorithm_experiment.exe
```

程序运行后会自动生成排序实验、背包实验和小规模验证实验的 CSV 结果文件。

## Python 数据整理脚本使用方法

Python 脚本用于读取实验结果 CSV，生成 Excel 文件和图表。

运行命令：

```bash
python scripts/make_outputs.py
```

脚本依赖：

- pandas
- matplotlib
- openpyxl

## 输出文件说明

### CSV 数据文件

- `result/sort_result.csv`  
  排序算法比较次数统计，字段为：
  `n,bubble_count,merge_count,quick_count`

- `result/recursive_size.csv`  
  合并排序和快速排序的递归子问题规模记录，字段为：
  `algorithm,n,sub_problem_size`

- `result/knapsack_result.csv`  
  0-1 背包主实验结果，字段为：
  `algorithm,n,capacity,total_value,total_weight,time_ms,status`

- `result/knapsack_small_result.csv`  
  蛮力法和回溯法小规模验证结果，字段为：
  `algorithm,n,capacity,total_value,total_weight,time_ms`

- `result/knapsack_selected_items.csv`  
  贪心法、蛮力法和回溯法选中物品明细，字段为：
  `algorithm,n,capacity,item_id,weight,value`

- `data/items_1000.csv`  
  随机生成的 1000 个物品数据，字段为：
  `id,weight,value`

### Excel 文件

- `data/算法实验数据.xlsx`

Excel 中包含以下工作表：

- 排序比较次数
- 递归子问题规模
- 背包主实验
- 背包小规模实验
- 1000个物品数据

## 图表说明

- `figure/sort_compare.png`  
  冒泡排序、合并排序、快速排序比较次数对比折线图。

- `figure/knapsack_time_compare.png`  
  贪心法和一维动态规划法执行时间对比图，只绘制 `status=OK` 的记录。

- `figure/knapsack_small_compare.png`  
  蛮力法和回溯法小规模执行时间对比图。

## 实验环境

- 操作系统：Windows
- 编译器：gcc
- C 语言标准：C11
- Python：Python 3
- Python 库：pandas、matplotlib、openpyxl

