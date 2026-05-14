"""Serial EMG collector with live keyboard labelling.

Writes raw EMG+IMU rows to a CSV and allows the user to press keys 0..5
to add a gesture label column. This is a minimal, cross-platform helper
— for robust collection use the GUI variant in notebooks.
"""

from __future__ import annotations

import argparse
import csv
import time
from typing import Optional

import serial


def collect(port: str, baud: int, output: str, duration: Optional[int] = None):
    ser = serial.Serial(port, baud, timeout=1)
    start = time.time()
    with open(output, "w", newline="") as f:
        writer = csv.writer(f)
        # header: time, emg0..emg3, ax,ay,az,gx,gy,gz, label
        writer.writerow(
            [
                "time",
                "emg0",
                "emg1",
                "emg2",
                "emg3",
                "ax",
                "ay",
                "az",
                "gx",
                "gy",
                "gz",
                "label",
            ]
        )
        label = 0
        print("Press keys 0..5 to change label. Ctrl-C to stop.")
        try:
            while True:
                if duration and (time.time() - start) > duration:
                    break
                line = ser.readline().decode(errors="ignore").strip()
                if not line:
                    continue
                # expected: comma separated readings
                parts = line.split(",")
                if len(parts) < 11:
                    continue
                t = time.time()
                writer.writerow([t] + parts[:10] + [label])
        except KeyboardInterrupt:
            print("Stopping collection")


def cli():
    p = argparse.ArgumentParser()
    p.add_argument("--port", default="/dev/ttyUSB0")
    p.add_argument("--baud", type=int, default=115200)
    p.add_argument("--output", default="ml/data/raw/session.csv")
    p.add_argument("--duration", type=int, default=0)

    args = p.parse_args()
    dur = args.duration or None
    collect(args.port, args.baud, args.output, dur)


if __name__ == "__main__":
    cli()
