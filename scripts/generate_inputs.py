#!/usr/bin/env python3
"""Generate synthetic byte texts and prepare Pizza&Chili English/DNA prefixes."""
import argparse
import gzip
import random
from pathlib import Path
from urllib.request import urlretrieve

ROOT = Path(__file__).resolve().parents[1]
DATA = ROOT / "data"
SIZES = [10**3, 10**4, 10**5, 10**6, 10**7]
SOURCES = {
    "english.50MB.gz": "https://pizzachili.dcc.uchile.cl/texts/nlang/english.50MB.gz",
    "dna.50MB.gz": "https://pizzachili.dcc.uchile.cl/texts/dna/dna.50MB.gz",
}


def write_bytes(name: str, data: bytes) -> None:
    path = DATA / name
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)
    print(f"  {name} ({len(data):,} bytes)")


def download_sources() -> dict[str, Path]:
    raw = DATA / "raw"
    raw.mkdir(parents=True, exist_ok=True)
    paths = {}
    for name, url in SOURCES.items():
        path = raw / name
        if not path.exists():
            print(f"Downloading {name} ...", flush=True)
            try:
                urlretrieve(url, path)
            except Exception as exc:
                path.unlink(missing_ok=True)
                raise RuntimeError(f"Could not download {name}: {exc}") from exc
        paths[name] = path
    return paths


def generate_synthetic(sizes: list[int], seed: int) -> None:
    rng = random.Random(seed)
    print("Generating random texts ...")
    for alphabet in (2, 4, 26, 256):
        for n in sizes:
            data = bytes(rng.randrange(alphabet) for _ in range(n))
            write_bytes(f"random_s{alphabet}_n{n}.txt", data)

    print("Generating repetitive, periodic, and Fibonacci texts ...")
    for n in sizes:
        write_bytes(f"aaaa_n{n}.txt", b"a" * n)
        write_bytes(f"periodic_n{n}.txt", (b"abc" * ((n + 2) // 3))[:n])
        a, b = b"0", b"01"
        while len(b) < n:
            a, b = b, (b + a)[:n]
        write_bytes(f"fib_n{n}.txt", b[:n])


def generate_real(paths: dict[str, Path]) -> None:
    print("Preparing Pizza&Chili English and DNA prefixes ...")
    with gzip.open(paths["english.50MB.gz"], "rb") as source:
        english = source.read(10 * 1024 * 1024)
    for size_mb in (1, 10):
        length = size_mb * 1_000_000
        write_bytes(f"english_{size_mb}MB.txt", english[:length])

    with gzip.open(paths["dna.50MB.gz"], "rb") as source:
        dna_raw = source.read()
    dna_upper = dna_raw.upper()
    dna = bytes(ch for ch in dna_upper if ch in b"ACGT")
    for size_mb in (1, 10):
        length = size_mb * 1_000_000
        prefix = dna[:length]
        if len(prefix) < length:
            raise RuntimeError(f"DNA corpus has only {len(prefix):,} A/C/G/T symbols")
        write_bytes(f"dna_{size_mb}MB.txt", prefix)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--sizes", type=int, nargs="+", default=SIZES,
                        help="synthetic lengths (default: 1000 10000 100000 1000000 10000000)")
    parser.add_argument("--seed", type=int, default=600)
    parser.add_argument("--skip-real", action="store_true", help="only generate synthetic inputs")
    args = parser.parse_args()
    if any(n < 0 for n in args.sizes):
        parser.error("all sizes must be non-negative")
    generate_synthetic(args.sizes, args.seed)
    if not args.skip_real:
        try:
            generate_real(download_sources())
        except (OSError, RuntimeError) as exc:
            print(f"WARNING: real-text inputs were not prepared: {exc}")
            print("Synthetic inputs are ready. Place the corpus .gz files in data/raw/ and rerun to prepare English/DNA.")
    print("Input generation complete.")


if __name__ == "__main__":
    main()
