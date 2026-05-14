"""Simple power analysis utilities: mean, peak, energy estimate."""

from __future__ import annotations

import argparse

import pandas as pd


def analyse(infile: str):
    df = pd.read_csv(infile)
    if "power_mW" in df.columns:
        p = df["power_mW"].astype(float)
        print(f"Mean power (mW): {p.mean():.2f}")
        print(f"Peak power (mW): {p.max():.2f}")
        # energy (mJ) approximate via trapezoid with timestamps in seconds
        if "time" in df.columns:
            t = df["time"].astype(float)
            energy_mJ = (p * (t.diff().fillna(0))).sum()
            print(f"Estimated energy (mJ): {energy_mJ:.2f}")
    else:
        print("power_mW column not found")


def cli():
    p = argparse.ArgumentParser()
    p.add_argument("infile")
    args = p.parse_args()
    analyse(args.infile)


if __name__ == "__main__":
    cli()
