"""Simple EMG visualisation utilities for raw session CSVs."""

from __future__ import annotations

import argparse

import matplotlib.pyplot as plt
import pandas as pd


def plot_emg(infile: str):
    df = pd.read_csv(infile)
    emg_cols = [c for c in df.columns if c.startswith("emg")]
    t = df["time"] if "time" in df.columns else range(len(df))
    plt.figure(figsize=(10, 6))
    for i, col in enumerate(emg_cols):
        plt.subplot(len(emg_cols), 1, i + 1)
        plt.plot(t, df[col])
        plt.title(col)
    plt.tight_layout()
    plt.show()


def cli():
    p = argparse.ArgumentParser()
    p.add_argument("infile")
    args = p.parse_args()
    plot_emg(args.infile)


if __name__ == "__main__":
    cli()
