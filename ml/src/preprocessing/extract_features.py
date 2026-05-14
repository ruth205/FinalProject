"""Windowing and feature extraction for EMG + IMU signals.

Produces a CSV of feature vectors suitable for training.
Expected input CSV columns: time, emg0..emg3, ax,ay,az,gx,gy,gz
"""

from __future__ import annotations

import argparse
import math
from typing import List

import numpy as np
import pandas as pd


def rms(x: np.ndarray) -> float:
    return float(np.sqrt(np.mean(x**2)))


def mav(x: np.ndarray) -> float:
    return float(np.mean(np.abs(x)))


def zcr(x: np.ndarray, thresh: float = 0.0) -> int:
    signs = np.sign(x - thresh)
    return int(np.sum(np.abs(np.diff(signs)) > 0))


def wl(x: np.ndarray) -> float:
    return float(np.sum(np.abs(np.diff(x))))


def window_features(emg_window: np.ndarray) -> List[float]:
    # emg_window shape: (n_samples, n_channels)
    feats = []
    for ch in range(emg_window.shape[1]):
        x = emg_window[:, ch]
        feats.extend([rms(x), mav(x), float(zcr(x)), wl(x)])
    return feats


def imu_features(df_window: pd.DataFrame) -> List[float]:
    # Simple IMU stats: mean of accel and gyro
    ax = float(df_window["ax"].mean())
    ay = float(df_window["ay"].mean())
    az = float(df_window["az"].mean())
    gx = float(df_window["gx"].mean())
    gy = float(df_window["gy"].mean())
    # gz intentionally not used in feature vector
    # Roll/pitch/yaw placeholder as means
    roll = math.atan2(ay, az)
    pitch = math.atan2(-ax, math.sqrt(ay * ay + az * az))
    yaw = 0.0
    return [roll, pitch, yaw, ax, ay, az, gx, gy]


def extract(
    infile: str, outfile: str, fs: int = 1000, win_ms: int = 200, overlap: float = 0.5
):
    df = pd.read_csv(infile)
    nwin = int(fs * win_ms / 1000)
    step = int(nwin * (1 - overlap))
    rows = []
    for start in range(0, len(df) - nwin + 1, step):
        win = df.iloc[start:start + nwin]
        emg_cols = [c for c in df.columns if c.startswith("emg")]
        emg_window = win[emg_cols].to_numpy()
        feats = window_features(emg_window)
        imu_feats = imu_features(win)
        feats.extend(imu_feats)
        rows.append(feats)

    # build header
    header = []
    for ch in range(4):
        header.extend([f"ch{ch}_rms", f"ch{ch}_mav", f"ch{ch}_zcr", f"ch{ch}_wl"])
    header.extend(["roll", "pitch", "yaw", "ax", "ay", "az", "gx", "gy"])
    out_df = pd.DataFrame(rows, columns=header)
    out_df.to_csv(outfile, index=False)
    print(f"Wrote features to {outfile}")


def cli():
    p = argparse.ArgumentParser()
    p.add_argument("infile")
    p.add_argument("outfile")
    p.add_argument("--fs", type=int, default=1000)
    p.add_argument("--win", type=int, default=200)
    args = p.parse_args()
    extract(args.infile, args.outfile, fs=args.fs, win_ms=args.win)


if __name__ == "__main__":
    cli()
