#!/usr/bin/env python3

import argparse
import random
import subprocess
import tempfile
from pathlib import Path


def generate_skewed(size):
    return b"A" * int(size * 0.90) + b"B" * int(size * 0.10)


def generate_uniform(size):
    return bytes(i % 256 for i in range(size))


def generate_text(size):
    sample = (
        b"Huffman coding is a lossless compression algorithm. "
        b"It assigns variable-length codes to symbols. "
    )

    return (sample * ((size // len(sample)) + 1))[:size]


def generate_random(size):
    rng = random.Random(42)
    return bytes(rng.randrange(256) for _ in range(size))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument(
        "--analyzer",
        default="./build/analyze_entropy",
        help="Path to entropy analyzer executable",
    )
    parser.add_argument(
        "--size",
        type=int,
        default=1024 * 1024,
        help="Dataset size in bytes",
    )

    args = parser.parse_args()

    analyzer = Path(args.analyzer)

    if not analyzer.exists():
        raise SystemExit(
            f"Analyzer executable not found: {analyzer}"
        )

    datasets = {
        "skewed": generate_skewed,
        "uniform": generate_uniform,
        "text": generate_text,
        "random": generate_random,
    }

    with tempfile.TemporaryDirectory(
        prefix="huffman_entropy_experiment_"
    ) as temp_dir:

        temp_path = Path(temp_dir)

        for name, generator in datasets.items():
            data = generator(args.size)
            file_path = temp_path / f"{name}.bin"

            file_path.write_bytes(data)

            print(f"\n{'=' * 60}")
            print(f"Dataset: {name}")
            print(f"Size: {len(data)} bytes")
            print("=" * 60)

            subprocess.run(
                [str(analyzer.resolve()), str(file_path)],
                check=True,
            )


if __name__ == "__main__":
    main()