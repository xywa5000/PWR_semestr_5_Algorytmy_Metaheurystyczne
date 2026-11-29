"""
Visualization tools for TSP tours, convergence curves, and solver comparisons.
"""

from pathlib import Path
from typing import List, Optional, Tuple, Dict
import pandas as pd
import matplotlib.pyplot as plt


def parse_tsp_coordinates(tsp_file: Path) -> Dict[int, Tuple[float, float]]:
    """Extracts node coordinates (1-based index) from a .tsp file."""
    coords = {}
    with open(tsp_file, "r") as f:
        in_coords = False
        for line in f:
            line = line.strip()
            if not line:
                continue
            if line == "NODE_COORD_SECTION":
                in_coords = True
                continue
            if line == "EOF" or line.startswith("EOF"):
                break
            if in_coords:
                parts = line.split()
                if len(parts) >= 3:
                    node_id = int(parts[0])
                    x = float(parts[1])
                    y = float(parts[2])
                    coords[node_id] = (x, y)
    return coords


def plot_tour(
    dataset_file: Path,
    tour_csv: Path,
    output_png: Optional[Path] = None,
    title: Optional[str] = None
) -> plt.Figure:
    """Plots the 2D Euclidean tour connecting the cities."""
    coords = parse_tsp_coordinates(dataset_file)
    tour_df = pd.read_csv(tour_csv)

    fig, ax = plt.subplots(figsize=(8, 8))

    # Plot all cities
    xs = [coord[0] for coord in coords.values()]
    ys = [coord[1] for coord in coords.values()]
    ax.scatter(xs, ys, color="crimson", s=30, zorder=4, label="Cities")

    # Connect tour edges
    total_cost = 0.0
    for _, row in tour_df.iterrows():
        u = int(row["from_node"])
        v = int(row["to_node"])
        cost = float(row["edge_cost"]) if "edge_cost" in row else 0.0
        total_cost += cost

        x_coords = [coords[u][0], coords[v][0]]
        y_coords = [coords[u][1], coords[v][1]]
        ax.plot(x_coords, y_coords, color="royalblue", alpha=0.7, linewidth=1.2, zorder=3)

    # Highlight start city
    first_node = int(tour_df.iloc[0]["from_node"])
    ax.scatter([coords[first_node][0]], [coords[first_node][1]], color="gold", s=100, edgecolors="black", zorder=5, label="Start City")

    title_str = title or f"TSP Tour: {dataset_file.stem} (Cost: {total_cost:.2f})"
    ax.set_title(title_str, fontsize=13, fontweight="bold")
    ax.set_xlabel("X coordinate")
    ax.set_ylabel("Y coordinate")
    ax.grid(True, linestyle="--", alpha=0.5)
    ax.legend(loc="upper right")

    plt.tight_layout()
    if output_png:
        output_png.parent.mkdir(parents=True, exist_ok=True)
        fig.savefig(output_png, dpi=200)
        print(f"Saved tour plot to {output_png}")
    return fig


def plot_convergence(
    convergence_csv_paths: List[Path],
    labels: List[str],
    output_png: Optional[Path] = None,
    title: str = "Solver Convergence"
) -> plt.Figure:
    """Plots convergence curves (cost vs iteration) for one or multiple solvers."""
    fig, ax = plt.subplots(figsize=(9, 5))

    for path, label in zip(convergence_csv_paths, labels):
        if not path.exists():
            continue
        df = pd.read_csv(path)
        ax.plot(df["iteration"], df["best_cost"], label=label, linewidth=1.5)

    ax.set_title(title, fontsize=13, fontweight="bold")
    ax.set_xlabel("Iteration / Epoch")
    ax.set_ylabel("Best Cost")
    ax.grid(True, linestyle="--", alpha=0.5)
    ax.legend(loc="upper right")

    plt.tight_layout()
    if output_png:
        output_png.parent.mkdir(parents=True, exist_ok=True)
        fig.savefig(output_png, dpi=200)
        print(f"Saved convergence plot to {output_png}")
    return fig


def plot_solver_comparison(
    benchmark_summary_csv: Path,
    output_png: Optional[Path] = None
) -> plt.Figure:
    """Plots comparative bar charts of solvers across datasets."""
    df = pd.read_csv(benchmark_summary_csv)
    pivoted = df.pivot(index="dataset", columns="solver", values="best_cost_mean")

    fig, ax = plt.subplots(figsize=(10, 6))
    pivoted.plot(kind="bar", ax=ax, width=0.8)

    ax.set_title("Mean Solution Cost by Solver and Dataset", fontsize=14, fontweight="bold")
    ax.set_xlabel("Dataset")
    ax.set_ylabel("Mean Cost (lower is better)")
    ax.grid(True, linestyle="--", alpha=0.5, axis="y")
    plt.xticks(rotation=0)
    plt.legend(title="Solver")

    plt.tight_layout()
    if output_png:
        output_png.parent.mkdir(parents=True, exist_ok=True)
        fig.savefig(output_png, dpi=200)
        print(f"Saved solver comparison to {output_png}")
    return fig
