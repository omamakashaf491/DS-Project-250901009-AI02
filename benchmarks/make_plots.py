import csv
import os
import sys

import matplotlib
matplotlib.use("Agg")            # draw to files only, no window needed
import matplotlib.pyplot as plt

RESULTS = sys.argv[1] if len(sys.argv) > 1 else "benchmarks/results.csv"
MEMORY = sys.argv[2] if len(sys.argv) > 2 else "benchmarks/memory.csv"
OUT_DIR = "report"

NAMES = {"linked_list": "Linked List", "hash_table": "Hash Table", "avl_tree": "AVL Tree"}
COLORS = {"linked_list": "#d62728", "hash_table": "#2ca02c", "avl_tree": "#1f77b4"}
MARKERS = {"linked_list": "o", "hash_table": "s", "avl_tree": "^"}

# (operation name in the CSV, subplot title)
OPERATIONS = [
    ("insert", "Insert (N records)"),
    ("search", "Search (10,000 queries)"),
    ("update", "Update (10,000 queries)"),
    ("range", "Range query (100 queries)"),
    ("delete", "Delete (5,000 records)"),
    ("mixed", "Mixed workload (10,000 ops)"),
]


def read_csv(path):
    with open(path, newline="") as f:
        return list(csv.DictReader(f))


def series(rows, structure, column, operation=None):
    points = []
    for r in rows:
        if r["structure"] != structure:
            continue
        if operation is not None and r["operation"] != operation:
            continue
        points.append((int(r["n"]), float(r[column])))
    points.sort()
    return [p[0] for p in points], [p[1] for p in points]


def plot_timing(rows):
    fig, axes = plt.subplots(2, 3, figsize=(13, 7))
    for ax, (op, title) in zip(axes.flat, OPERATIONS):
        for s in NAMES:
            xs, ys = series(rows, s, "total_ms", op)
            ys = [max(y, 1e-3) for y in ys]          # log scale cannot show 0
            ax.plot(xs, ys, marker=MARKERS[s], color=COLORS[s], label=NAMES[s])
        ax.set_title(title)
        ax.set_xlabel("N (records)")
        ax.set_ylabel("Total time (ms, log scale)")
        ax.set_yscale("log")
        ax.set_xticks([10000, 25000, 50000, 100000])
        ax.set_xticklabels(["10k", "25k", "50k", "100k"])
        ax.grid(True, which="both", alpha=0.3)
    axes[0][0].legend()
    fig.suptitle("Execution time by operation: Linked List vs Hash Table vs AVL Tree")
    fig.tight_layout()
    path = os.path.join(OUT_DIR, "timing_comparison.png")
    fig.savefig(path, dpi=200)
    plt.close(fig)
    print("Saved", path)


def plot_memory(rows):
    fig, ax = plt.subplots(figsize=(6.5, 4.2))
    for s in NAMES:
        xs, ys = series(rows, s, "structure_mb")
        ax.plot(xs, ys, marker=MARKERS[s], color=COLORS[s], label=NAMES[s])
    ax.set_title("Memory used by the structure itself")
    ax.set_xlabel("N (records)")
    ax.set_ylabel("Memory (MB)")
    ax.set_xticks([10000, 25000, 50000, 100000])
    ax.set_xticklabels(["10k", "25k", "50k", "100k"])
    ax.grid(True, alpha=0.3)
    ax.legend()
    fig.tight_layout()
    path = os.path.join(OUT_DIR, "memory_comparison.png")
    fig.savefig(path, dpi=200)
    plt.close(fig)
    print("Saved", path)


if __name__ == "__main__":
    os.makedirs(OUT_DIR, exist_ok=True)
    plot_timing(read_csv(RESULTS))
    plot_memory(read_csv(MEMORY))