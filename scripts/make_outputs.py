from pathlib import Path

import matplotlib.pyplot as plt
import pandas as pd
from openpyxl import load_workbook
from openpyxl.styles import Font, PatternFill
from openpyxl.utils import get_column_letter


ROOT_DIR = Path(__file__).resolve().parents[1]
RESULT_DIR = ROOT_DIR / "result"
DATA_DIR = ROOT_DIR / "data"
FIGURE_DIR = ROOT_DIR / "figure"

SORT_RESULT = RESULT_DIR / "sort_result.csv"
RECURSIVE_SIZE = RESULT_DIR / "recursive_size.csv"
KNAPSACK_RESULT = RESULT_DIR / "knapsack_result.csv"
KNAPSACK_SMALL_RESULT = RESULT_DIR / "knapsack_small_result.csv"
ITEMS_1000 = DATA_DIR / "items_1000.csv"

EXCEL_OUTPUT = DATA_DIR / "算法实验数据.xlsx"
SORT_FIGURE = FIGURE_DIR / "sort_compare.png"
KNAPSACK_TIME_FIGURE = FIGURE_DIR / "knapsack_time_compare.png"
KNAPSACK_SMALL_FIGURE = FIGURE_DIR / "knapsack_small_compare.png"


def setup_matplotlib() -> None:
    plt.rcParams["font.sans-serif"] = [
        "Microsoft YaHei",
        "SimHei",
        "Arial Unicode MS",
        "DejaVu Sans",
    ]
    plt.rcParams["axes.unicode_minus"] = False


def require_inputs() -> None:
    required_files = [
        SORT_RESULT,
        RECURSIVE_SIZE,
        KNAPSACK_RESULT,
        KNAPSACK_SMALL_RESULT,
        ITEMS_1000,
    ]

    missing = [str(path) for path in required_files if not path.exists()]
    if missing:
        raise FileNotFoundError("Missing input files: " + ", ".join(missing))


def read_dataframes() -> dict[str, pd.DataFrame]:
    return {
        "排序比较次数": pd.read_csv(SORT_RESULT),
        "递归子问题规模": pd.read_csv(RECURSIVE_SIZE),
        "背包主实验": pd.read_csv(KNAPSACK_RESULT),
        "背包小规模实验": pd.read_csv(KNAPSACK_SMALL_RESULT),
        "1000个物品数据": pd.read_csv(ITEMS_1000),
    }


def write_excel(sheets: dict[str, pd.DataFrame]) -> None:
    DATA_DIR.mkdir(parents=True, exist_ok=True)

    with pd.ExcelWriter(EXCEL_OUTPUT, engine="openpyxl") as writer:
        for sheet_name, dataframe in sheets.items():
            dataframe.to_excel(writer, sheet_name=sheet_name, index=False)

    workbook = load_workbook(EXCEL_OUTPUT)
    header_fill = PatternFill("solid", fgColor="D9EAF7")
    header_font = Font(bold=True)

    for worksheet in workbook.worksheets:
        worksheet.freeze_panes = "A2"
        worksheet.auto_filter.ref = worksheet.dimensions

        for cell in worksheet[1]:
            cell.fill = header_fill
            cell.font = header_font

        for column_cells in worksheet.columns:
            max_length = 0
            column_letter = get_column_letter(column_cells[0].column)
            for cell in column_cells:
                value = "" if cell.value is None else str(cell.value)
                if len(value) > max_length:
                    max_length = len(value)
            worksheet.column_dimensions[column_letter].width = min(max(max_length + 2, 10), 28)

    workbook.save(EXCEL_OUTPUT)


def plot_sort_compare(sort_df: pd.DataFrame) -> None:
    plt.figure(figsize=(9, 5.5))
    plt.plot(sort_df["n"], sort_df["bubble_count"], marker="o", label="Bubble sort")
    plt.plot(sort_df["n"], sort_df["merge_count"], marker="s", label="Merge sort")
    plt.plot(sort_df["n"], sort_df["quick_count"], marker="^", label="Quick sort")
    plt.xscale("log")
    plt.yscale("log")
    plt.xlabel("Input size n")
    plt.ylabel("Comparison count")
    plt.title("Sorting comparison counts")
    plt.grid(True, which="both", linestyle="--", linewidth=0.5, alpha=0.6)
    plt.legend()
    plt.tight_layout()
    plt.savefig(SORT_FIGURE, dpi=180)
    plt.close()


def plot_knapsack_time_compare(knapsack_df: pd.DataFrame) -> None:
    ok_df = knapsack_df[knapsack_df["status"] == "OK"].copy()
    ok_df["time_ms"] = pd.to_numeric(ok_df["time_ms"], errors="coerce")

    plt.figure(figsize=(10, 6))
    for (algorithm, capacity), group in ok_df.groupby(["algorithm", "capacity"]):
        group = group.sort_values("n")
        label = f"{algorithm}, C={capacity}"
        plt.plot(group["n"], group["time_ms"], marker="o", label=label)

    plt.xscale("log")
    plt.xlabel("Item count n")
    plt.ylabel("Time (ms)")
    plt.title("Greedy and 1D DP knapsack time comparison")
    plt.grid(True, which="both", linestyle="--", linewidth=0.5, alpha=0.6)
    plt.legend(fontsize=8)
    plt.tight_layout()
    plt.savefig(KNAPSACK_TIME_FIGURE, dpi=180)
    plt.close()


def plot_knapsack_small_compare(small_df: pd.DataFrame) -> None:
    plot_df = small_df.copy()
    plot_df["time_ms"] = pd.to_numeric(plot_df["time_ms"], errors="coerce")

    plt.figure(figsize=(9, 5.5))
    for (algorithm, capacity), group in plot_df.groupby(["algorithm", "capacity"]):
        group = group.sort_values("n")
        label = f"{algorithm}, C={capacity}"
        plt.plot(group["n"], group["time_ms"], marker="o", label=label)

    plt.xlabel("Item count n")
    plt.ylabel("Time (ms)")
    plt.title("Brute force and backtracking small-scale time comparison")
    plt.grid(True, linestyle="--", linewidth=0.5, alpha=0.6)
    plt.legend(fontsize=8)
    plt.tight_layout()
    plt.savefig(KNAPSACK_SMALL_FIGURE, dpi=180)
    plt.close()


def main() -> None:
    setup_matplotlib()
    require_inputs()
    FIGURE_DIR.mkdir(parents=True, exist_ok=True)

    sheets = read_dataframes()
    write_excel(sheets)
    plot_sort_compare(sheets["排序比较次数"])
    plot_knapsack_time_compare(sheets["背包主实验"])
    plot_knapsack_small_compare(sheets["背包小规模实验"])

    print(f"Excel written: {EXCEL_OUTPUT}")
    print(f"Figure written: {SORT_FIGURE}")
    print(f"Figure written: {KNAPSACK_TIME_FIGURE}")
    print(f"Figure written: {KNAPSACK_SMALL_FIGURE}")


if __name__ == "__main__":
    main()
