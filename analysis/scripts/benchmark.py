"""
Automated benchmark runner for TSP Metaheuristics.
Runs solvers across multiple datasets, computes statistics, and exports CSV summaries.
"""

import argparse
import subprocess
import re
import sys
from pathlib import Path
from typing import Dict, List, Any, Optional
import pandas as pd


REPO_ROOT = Path(__file__).resolve().parents[2]
BIN_CLI = REPO_ROOT / "bin" / "tsp_cli.exe"
DATASETS_DIR = REPO_ROOT / "datasets"
RESULTS_DIR = REPO_ROOT / "analysis" / "results"


def ensure_cli_built() -> Path:
    if not BIN_CLI.exists():
        print(f"Error: Executable not found at {BIN_CLI}. Building via scripts/build.ps1 ...")
        cmd = ["powershell", "-ExecutionPolicy", "Bypass", "-File", str(REPO_ROOT / "scripts" / "build.ps1")]
        subprocess.run(cmd, check=True)
    return BIN_CLI


def run_single_experiment(
    dataset_path: Path,
    solver: str,
    init: str = "mst",
    seed: int = 42,
    extra_args: Optional[List[str]] = None,
    export_prefix: Optional[str] = None
) -> Dict[str, Any]:
    """Runs a single execution of tsp_cli and parses its structured output."""
    ensure_cli_built()
    RESULTS_DIR.mkdir(parents=True, exist_ok=True)

    cmd = [
        str(BIN_CLI),
        str(dataset_path),
        "--solver", solver,
        "--init", init,
        "--seed", str(seed)
    ]
    if export_prefix:
        cmd.extend(["--export", export_prefix])
    if extra_args:
        cmd.extend(extra_args)

    result = subprocess.run(cmd, capture_output=True, text=True, check=True)
    stdout = result.stdout

    # Parse output metrics using regex
    cost_match = re.search(r"Best Cost:\s+([\d\.]+)", stdout)
    iter_match = re.search(r"Iterations:\s+(\d+)", stdout)
    dur_match = re.search(r"Duration:\s+([\d\.e\-\+]+)\s+s", stdout)
    init_match = re.search(r"Initial tour .*? cost:\s+([\d\.]+)", stdout)

    best_cost = float(cost_match.group(1)) if cost_match else None
    iterations = int(iter_match.group(1)) if iter_match else None
    duration = float(dur_match.group(1)) if dur_match else None
    init_cost = float(init_match.group(1)) if init_match else None

    return {
        "dataset": dataset_path.stem,
        "solver": solver,
        "init": init,
        "seed": seed,
        "init_cost": init_cost,
        "best_cost": best_cost,
        "improvement_pct": ((init_cost - best_cost) / init_cost * 100.0) if (init_cost and best_cost) else 0.0,
        "iterations": iterations,
        "duration_sec": duration,
        "tour_csv": str(RESULTS_DIR / f"{export_prefix}_tour.csv") if export_prefix else None,
        "conv_csv": str(RESULTS_DIR / f"{export_prefix}_convergence.csv") if export_prefix else None,
    }


def run_benchmark_suite(
    dataset_names: List[str],
    solvers: List[str],
    repeats: int = 3,
    init: str = "mst",
    export_runs: bool = True
) -> pd.DataFrame:
    """Runs full benchmark suite across multiple instances and solvers with repeats."""
    records = []
    print(f"Starting benchmark suite: {len(dataset_names)} datasets, {len(solvers)} solvers, {repeats} repeats each...")

    for ds_name in dataset_names:
        ds_path = DATASETS_DIR / ds_name if ds_name.endswith(".tsp") else DATASETS_DIR / f"{ds_name}.tsp"
        if not ds_path.exists():
            print(f"Warning: Dataset {ds_path} not found. Skipping.")
            continue

        for solver in solvers:
            print(f"  [RUNNING] {ds_path.stem} | Solver: {solver:10s} ({repeats} runs) ...", end="", flush=True)
            for r in range(repeats):
                seed = 1000 + r * 73
                export_prefix = f"{ds_path.stem}_{solver}_r{r}" if export_runs else None
                rec = run_single_experiment(ds_path, solver, init=init, seed=seed, export_prefix=export_prefix)
                records.append(rec)
            print(" DONE")

    df = pd.DataFrame(records)
    summary_path = RESULTS_DIR / "benchmark_runs_all.csv"
    df.to_csv(summary_path, index=False)
    print(f"\nAll run data saved to {summary_path}")

    # Aggregated summary
    agg = df.groupby(["dataset", "solver"]).agg(
        init_cost=("init_cost", "mean"),
        best_cost_min=("best_cost", "min"),
        best_cost_mean=("best_cost", "mean"),
        best_cost_std=("best_cost", "std"),
        improvement_mean_pct=("improvement_pct", "mean"),
        duration_mean_sec=("duration_sec", "mean"),
        iterations_mean=("iterations", "mean")
    ).reset_index()

    agg_path = RESULTS_DIR / "benchmark_summary.csv"
    agg.to_csv(agg_path, index=False)
    print(f"Aggregated summary saved to {agg_path}")
    return agg


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Run TSP Metaheuristics benchmark suite.")
    parser.add_argument("--datasets", nargs="+", default=["10.tsp", "131.tsp", "237.tsp"], help="List of TSP datasets")
    parser.add_argument("--solvers", nargs="+", default=["ls_best", "sa", "ts", "ga"], help="Solvers to test")
    parser.add_argument("--repeats", type=int, default=3, help="Number of repetitions per configuration")
    parser.add_argument("--init", default="mst", choices=["mst", "random"], help="Initial solution method")

    args = parser.parse_args()
    summary_df = run_benchmark_suite(args.datasets, args.solvers, repeats=args.repeats, init=args.init)
    print("\n--- BENCHMARK SUMMARY ---")
    print(summary_df.to_string(index=False))
