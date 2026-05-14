"""Plot results placeholder — reads CSV of results and plots bar charts."""

from __future__ import annotations

import argparse

import matplotlib.pyplot as plt
import pandas as pd


def plot(infile: str):
    df = pd.read_csv(infile)
    df.plot(kind="bar", x="model", y=[c for c in df.columns if c != "model"])
    plt.tight_layout()
    plt.show()


def cli():
    p = argparse.ArgumentParser()
    p.add_argument("infile")
    args = p.parse_args()
    plot(args.infile)


if __name__ == "__main__":
    cli()
"""Plot results placeholder."""


def main():
    print("Plot results placeholder")


if __name__ == "__main__":
    main()
