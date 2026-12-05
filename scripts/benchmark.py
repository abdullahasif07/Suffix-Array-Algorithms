# Owner: Abdullah (runner and timing); Sakina (planned input selection)
#
# Run the selected project experiment with 5 fresh processes per input/algorithm
# and save median time and memory to the repo's five-column results CSV.

import argparse
import csv
import os
import re
import statistics
import subprocess
import sys

ALGOS = ["naive", "pd", "dc3", "sais"]
RUNS = 5
NAIVE_MAX_N = 100000
TIMEOUT_SECONDS = 600

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SA_RUN = os.path.join(ROOT, "build", "sa_run")
DATA_DIR = os.path.join(ROOT, "data")
DEFAULT_RESULTS = os.path.join(ROOT, "results", "results.csv")
HEADER = ["algorithm", "input", "n", "time_ms", "peak_extra_mb"]


def selected_inputs(experiment):
    names = [name for name in os.listdir(DATA_DIR) if name.endswith(".txt")]
    scaling = {n for n in names if re.fullmatch(r"random_s4_n\d+\.txt", n)}
    alphabet = {f"random_s{size}_n1000000.txt" for size in (2, 4, 26, 256)}
    text_type = {
        "random_s4_n1000000.txt", "aaaa_n1000000.txt", "periodic_n1000000.txt",
        "fib_n1000000.txt", "english_1MB.txt", "dna_1MB.txt",
    }
    groups = {
        "scaling": scaling,
        "alphabet": alphabet,
        "text-type": text_type,
    }
    wanted = set().union(*groups.values()) if experiment == "all" else groups[experiment]
    missing = sorted(wanted - set(names))
    if missing:
        sys.exit("missing planned input files; run scripts/generate_inputs.py first: " + ", ".join(missing))
    return sorted(wanted)


def run_once(algo, input_path):
    try:
        result = subprocess.run([SA_RUN, algo, input_path], capture_output=True,
                                text=True, timeout=TIMEOUT_SECONDS)
    except subprocess.TimeoutExpired:
        print(f"  TIMEOUT after {TIMEOUT_SECONDS}s", flush=True)
        return None
    if result.returncode != 0:
        print(f"  ERROR: {result.stderr.strip()}", flush=True)
        return None
    fields = result.stdout.strip().splitlines()[-1].split(",")
    return int(fields[2]), float(fields[3]), float(fields[4])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--experiment", choices=["all", "scaling", "alphabet", "text-type"], default="all")
    parser.add_argument("--output", default=DEFAULT_RESULTS, help="CSV destination (default: results/results.csv)")
    args = parser.parse_args()

    if not os.path.exists(SA_RUN):
        sys.exit("error: build/sa_run not found; build the project first")
    inputs = selected_inputs(args.experiment)
    os.makedirs(os.path.dirname(os.path.abspath(args.output)), exist_ok=True)

    with open(args.output, "w", newline="", encoding="utf-8") as out:
        writer = csv.writer(out)
        writer.writerow(HEADER)
        for name in inputs:
            input_path = os.path.join(DATA_DIR, name)
            n = os.path.getsize(input_path)
            scaling_random4 = bool(re.fullmatch(r"random_s4_n\d+\.txt", name))
            for algo in ALGOS:
                # Naive is only included in the planned random alphabet-4 scaling
                # experiment and only up to 100,000 symbols.
                if algo == "naive" and (not scaling_random4 or n > NAIVE_MAX_N):
                    continue

                print(f"{algo:6s} {name} (n={n:,}) ...", flush=True)
                times, memories = [], []
                for _ in range(RUNS):
                    measurement = run_once(algo, input_path)
                    if measurement is None:
                        break
                    _, elapsed, peak = measurement
                    times.append(elapsed)
                    memories.append(peak)
                if len(times) != RUNS:
                    print(f"  skipped {algo} on {name}: incomplete runs", flush=True)
                    continue
                time_median = statistics.median(times)
                memory_median = statistics.median(memories)
                writer.writerow([algo, name, n, f"{time_median:.3f}", f"{memory_median:.3f}"])
                out.flush()
                print(f"  median {time_median:.3f} ms, {memory_median:.3f} MB extra", flush=True)

    print(f"wrote {args.output}")


if __name__ == "__main__":
    main()
