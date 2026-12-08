#!/usr/bin/env python3
"""Plot the five-column median results produced by scripts/benchmark.py."""
import argparse
import csv
import math
from collections import defaultdict
from pathlib import Path
import re
import statistics

ROOT = Path(__file__).resolve().parents[1]
EXPECTED = {"algorithm", "input", "n", "time_ms", "peak_extra_mb"}


def describe(filename: str) -> tuple[str, int | None]:
    name = Path(filename).name
    match = re.fullmatch(r"random_s(\d+)_n\d+\.txt", name)
    if match:
        return "random", int(match.group(1))
    match = re.fullmatch(r"(aaaa|periodic|fib)_n\d+\.txt", name)
    if match:
        return {"aaaa": "repetitive", "periodic": "periodic", "fib": "fibonacci"}[match.group(1)], None
    match = re.fullmatch(r"(english|dna)_\d+MB\.txt", name)
    if match:
        return match.group(1), 4 if match.group(1) == "dna" else None
    return Path(name).stem, None


def project_naive_random(n0: float, t0: float, n: float) -> float:
    """Projected naive time on random text, from a measured point (n0, t0).
    Model: O(n log n) comparisons, each reading about log n characters -> n (log n)^2."""
    return t0 * (n / n0) * (math.log(n) / math.log(n0)) ** 2


def project_naive_repetitive(n0: float, t0: float, n: float) -> float:
    """Projected naive time on repetitive text, from a measured point (n0, t0).
    Model: O(n log n) comparisons, each reading up to n characters -> n^2 log n."""
    return t0 * (n / n0) ** 2 * (math.log(n) / math.log(n0))


def plot_naive_projection(plt, times, single_runs_path: Path, out_dir: Path) -> None:
    """Naive: measured times (solid) and projected times (dashed) for sizes it was not run on.
    Also writes the projected values to results/naive_projection.csv."""
    if not single_runs_path.exists():
        return
    with single_runs_path.open(newline="", encoding="utf-8") as f:
        single = list(csv.DictReader(f))

    fig, ax = plt.subplots()
    projected_rows = []

    # Random alphabet-4 text: benchmark medians, projection to the larger benchmark sizes,
    # and single unbenchmarked runs at those sizes to check the projection.
    medians = sorted((k[3], v) for k, v in times.items() if k[0] == "naive" and k[1] == "random" and k[2] == 4)
    if medians:
        line, = ax.plot([p[0] for p in medians], [p[1] for p in medians], marker="o", label="random σ=4 (median of 5)")
        n0, t0 = medians[-1]
        targets = [10**6, 10**7]
        proj = [(n0, t0)] + [(n, project_naive_random(n0, t0, n)) for n in targets]
        ax.plot([p[0] for p in proj], [p[1] for p in proj], linestyle="--", marker="o", markerfacecolor="none",
                color=line.get_color(), label="random σ=4 (projected)")
        checks = sorted((int(r["n"]), float(r["time_ms"])) for r in single if r["input"].startswith("random_s4_"))
        if checks:
            ax.plot([p[0] for p in checks], [p[1] for p in checks], linestyle="none", marker="x", markersize=8,
                    color=line.get_color(), label="random σ=4 (single run, check)")
        projected_rows += [("random_s4", n, t) for n, t in proj[1:]]

    # Repetitive texts: single measured runs at 3x10^4 and 10^5, projected to 10^6.
    for prefix, label in (("aaaa", "aaaa"), ("periodic", "periodic"), ("fib", "Fibonacci")):
        pts = sorted((int(r["n"]), float(r["time_ms"])) for r in single if r["input"].startswith(prefix + "_"))
        if not pts:
            continue
        line, = ax.plot([p[0] for p in pts], [p[1] for p in pts], marker="s", label=f"{label} (single runs)")
        n0, t0 = pts[-1]
        t1 = project_naive_repetitive(n0, t0, 10**6)
        ax.plot([n0, 10**6], [t0, t1], linestyle="--", marker="s", markerfacecolor="none",
                color=line.get_color(), label=f"{label} (projected)")
        projected_rows.append((prefix, 10**6, t1))

    ax.axhline(600_000, color="gray", linestyle=":", linewidth=1)
    ax.text(1.1e3, 600_000 * 1.3, "benchmark timeout per run (10 min)", fontsize=8, color="gray")
    ax.set_xscale("log")
    ax.set_yscale("log")
    ax.set_xlabel("Input length (n)")
    ax.set_ylabel("Naive construction time (ms)")
    ax.set_title("Naive: measured (solid) and projected (dashed)")
    ax.grid(True, which="both", alpha=0.25)
    ax.legend(fontsize=7.5, loc="lower right")
    fig.tight_layout()
    fig.savefig(out_dir / "naive_projection.png", dpi=160)
    plt.close(fig)

    with (single_runs_path.parent / "naive_projection.csv").open("w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f, lineterminator="\n")
        writer.writerow(["text", "n", "projected_time_ms", "projected_minutes"])
        for text, n, t in projected_rows:
            writer.writerow([text, n, f"{t:.1f}", f"{t / 60000:.2f}"])


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--csv", type=Path, default=ROOT / "results/results.csv")
    parser.add_argument("--out-dir", type=Path, default=ROOT / "plots")
    parser.add_argument("--naive-runs", type=Path, default=ROOT / "results/naive_single_runs.csv",
                        help="extra single naive runs used for the projection plot")
    args = parser.parse_args()
    with args.csv.open(newline="", encoding="utf-8") as f:
        reader = csv.DictReader(f)
        if not reader.fieldnames or not EXPECTED.issubset(reader.fieldnames):
            raise SystemExit("Expected CSV columns: algorithm,input,n,time_ms,peak_extra_mb")
        rows = list(reader)
    if not rows:
        raise SystemExit("Results CSV contains no data rows")

    # Collapse any duplicate summary rows by median, preserving file/type/alphabet.
    grouped = defaultdict(lambda: {"time": [], "memory": []})
    for row in rows:
        input_type, alphabet = describe(row["input"])
        key = (row["algorithm"], input_type, alphabet, int(row["n"]))
        grouped[key]["time"].append(float(row["time_ms"]))
        grouped[key]["memory"].append(float(row["peak_extra_mb"]))
    times = {k: statistics.median(v["time"]) for k, v in grouped.items()}
    memories = {k: statistics.median(v["memory"]) for k, v in grouped.items()}
    algorithms = sorted({k[0] for k in times})
    args.out_dir.mkdir(parents=True, exist_ok=True)

    try:
        import matplotlib
        matplotlib.use("Agg")
        import matplotlib.pyplot as plt
    except ImportError as exc:
        raise SystemExit("Install matplotlib to generate plots: python3 -m pip install matplotlib") from exc

    # Scaling and normalized-time plots use the planned random, alphabet-4 series.
    for normalized in (False, True):
        fig, ax = plt.subplots()
        for algorithm in algorithms:
            points = sorted((key[3], value) for key, value in times.items()
                            if key[0] == algorithm and key[1] == "random" and key[2] == 4)
            points = [(n, t / n if normalized and n else t) for n, t in points]
            if points:
                line, = ax.plot([p[0] for p in points], [p[1] for p in points], marker="o", label=algorithm)
                # Naive was not run above 10^5: draw its projected time as a dashed line.
                if algorithm == "naive" and not normalized:
                    n0, t0 = points[-1]
                    bigger = sorted({k[3] for k in times if k[1] == "random" and k[2] == 4 and k[3] > n0})
                    if bigger:
                        proj = [(n0, t0)] + [(n, project_naive_random(n0, t0, n)) for n in bigger]
                        ax.plot([p[0] for p in proj], [p[1] for p in proj], linestyle="--", marker="o",
                                markerfacecolor="none", color=line.get_color(), label="naive (projected)")
        ax.set_xscale("log")
        if not normalized:
            ax.set_yscale("log")
        ax.set_xlabel("Input length (n)")
        ax.set_ylabel("Median time per symbol (ms / n)" if normalized else "Median construction time (ms)")
        ax.set_title("Normalized runtime: random alphabet 4" if normalized else "Runtime scaling: random alphabet 4")
        ax.grid(True, which="both", alpha=0.25)
        ax.legend()
        fig.tight_layout()
        fig.savefig(args.out_dir / ("time_per_symbol.png" if normalized else "runtime_scaling.png"), dpi=160)
        plt.close(fig)

    # Alphabet-size bar chart at n=1,000,000, using random inputs.
    target_n = 1_000_000
    alphabets = sorted({k[2] for k in times if k[1] == "random" and k[2] is not None and k[3] == target_n})
    if alphabets:
        present = [a for a in algorithms if any(k[0] == a and k[1] == "random" and k[3] == target_n for k in times)]
        width = 0.8 / max(1, len(present))
        fig, ax = plt.subplots()
        for j, algorithm in enumerate(present):
            vals = [times.get((algorithm, "random", alphabet, target_n), float("nan")) for alphabet in alphabets]
            ax.bar([i - 0.4 + width * (j + 0.5) for i in range(len(alphabets))], vals, width=width, label=algorithm)
        ax.set_xticks(range(len(alphabets)), [str(a) for a in alphabets])
        ax.set(xlabel="Alphabet size", ylabel="Median time (ms)", title=f"Alphabet-size comparison (random, n={target_n:,})")
        ax.legend()
        fig.tight_layout()
        fig.savefig(args.out_dir / "alphabet_size.png", dpi=160)
        plt.close(fig)

    # Text-type bar chart at n=1,000,000. Real samples are generated to this exact length.
    types = sorted({k[1] for k in times if k[3] == target_n})
    if types:
        present = [a for a in algorithms if any(k[0] == a and k[3] == target_n for k in times)]
        width = 0.8 / max(1, len(present))
        fig, ax = plt.subplots()
        for j, algorithm in enumerate(present):
            values = []
            for input_type in types:
                candidates = [v for k, v in times.items()
                              if k[0] == algorithm and k[1] == input_type and k[3] == target_n
                              and (input_type != "random" or k[2] == 4)]
                values.append(statistics.median(candidates) if candidates else float("nan"))
            ax.bar([i - 0.4 + width * (j + 0.5) for i in range(len(types))], values, width=width, label=algorithm)
        ax.set_xticks(range(len(types)), types, rotation=20, ha="right")
        ax.set(xlabel="Text type", ylabel="Median time (ms)", title=f"Text-type comparison (n={target_n:,})")
        ax.legend()
        fig.tight_layout()
        fig.savefig(args.out_dir / "text_type.png", dpi=160)
        plt.close(fig)

    # Peak additional memory by input length, split by input type.
    input_types = sorted({k[1] for k in memories})
    for input_type in input_types:
        fig, ax = plt.subplots()
        for algorithm in algorithms:
            points = sorted((key[3], value) for key, value in memories.items()
                            if key[0] == algorithm and key[1] == input_type
                            and (input_type != "random" or key[2] == 4))
            if points:
                ax.plot([p[0] for p in points], [p[1] for p in points], marker="o", label=algorithm)
        ax.set_xscale("log")
        ax.set_xlabel("Input length (n)")
        ax.set_ylabel("Median additional peak memory (MB)")
        ax.set_title(f"Peak memory: {input_type}")
        ax.grid(True, which="both", alpha=0.25)
        ax.legend()
        fig.tight_layout()
        fig.savefig(args.out_dir / f"memory_{input_type}.png", dpi=160)
        plt.close(fig)

    # Naive measured vs projected times (uses the extra single runs, if present).
    plot_naive_projection(plt, times, args.naive_runs, args.out_dir)

    print(f"Plots saved to {args.out_dir}")


if __name__ == "__main__":
    main()
