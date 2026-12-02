# Owner: Abdullah
#
# For every input x algorithm, run sa_run 5 times as separate processes, keep
# the median, skip naive above 10^5, write results/results.csv.
#
# sa_run prints one CSV line per run: algorithm,input,n,time_ms,peak_extra_mb
#
# Usage (from the project folder, after `make`):
#   python3 scripts/benchmark.py

import csv
import os
import statistics
import subprocess
import sys

# Add "dc3" and "sais" here once they are implemented.
ALGOS = ["naive", "pd"]

RUNS = 5                  # runs per (input, algorithm); we keep the median
NAIVE_MAX_N = 100000      # naive is too slow above 10^5
TIMEOUT_SECONDS = 600     # give up on a single run after 10 minutes

# Paths, relative to the project folder (the parent of scripts/).
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SA_RUN = os.path.join(ROOT, "build", "sa_run")
DATA_DIR = os.path.join(ROOT, "data")
RESULTS_FILE = os.path.join(ROOT, "results", "results.csv")

HEADER = ["algorithm", "input", "n", "time_ms", "peak_extra_mb"]


def run_once(algo, input_path):
    """Run sa_run once. Returns (n, time_ms, peak_extra_mb), or None if it failed."""
    try:
        result = subprocess.run([SA_RUN, algo, input_path],
                                capture_output=True, text=True, timeout=TIMEOUT_SECONDS)
    except subprocess.TimeoutExpired:
        print(f"  TIMEOUT after {TIMEOUT_SECONDS}s")
        return None
    if result.returncode != 0:
        print(f"  ERROR: {result.stderr.strip()}")
        return None

    # The last line printed is the CSV line: algorithm,input,n,time_ms,peak_extra_mb
    fields = result.stdout.strip().splitlines()[-1].split(",")
    return int(fields[2]), float(fields[3]), float(fields[4])


def main():
    if not os.path.exists(SA_RUN):
        sys.exit("error: build/sa_run not found, run `make` first")

    inputs = sorted(f for f in os.listdir(DATA_DIR) if f.endswith(".txt"))
    if not inputs:
        sys.exit("error: no .txt files in data/, run scripts/generate_inputs.py first")

    with open(RESULTS_FILE, "w", newline="") as out:
        writer = csv.writer(out)
        writer.writerow(HEADER)

        for name in inputs:
            input_path = os.path.join(DATA_DIR, name)
            # Every byte of the file is one character, so n = file size.
            n = os.path.getsize(input_path)

            for algo in ALGOS:
                if algo == "naive" and n > NAIVE_MAX_N:
                    continue

                print(f"{algo:6s} {name} (n={n}) ...", flush=True)
                times = []
                memories = []
                for _ in range(RUNS):
                    measurement = run_once(algo, input_path)
                    if measurement is None:
                        break
                    _, time_ms, peak_extra_mb = measurement
                    times.append(time_ms)
                    memories.append(peak_extra_mb)

                if len(times) < RUNS:
                    print(f"  skipped {algo} on {name}")
                    continue

                time_median = statistics.median(times)
                memory_median = statistics.median(memories)
                writer.writerow([algo, name, n, f"{time_median:.3f}", f"{memory_median:.3f}"])
                out.flush()   # save each row right away, so a crash keeps earlier results
                print(f"  median {time_median:.3f} ms, {memory_median:.3f} MB")

    print(f"wrote {RESULTS_FILE}")


if __name__ == "__main__":
    main()
