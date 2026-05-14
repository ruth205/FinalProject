"""Read INA219 power reports from serial and write timestamped CSV."""

from __future__ import annotations

import argparse
import csv
import time

import serial


def log(port: str, baud: int, outfile: str, duration: int | None = None):
    ser = serial.Serial(port, baud, timeout=1)
    start = time.time()
    with open(outfile, "w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow(["time", "shunt_mV", "bus_V", "current_mA", "power_mW"])
        try:
            while True:
                if duration and (time.time() - start) > duration:
                    break
                line = ser.readline().decode(errors="ignore").strip()
                if not line:
                    continue
                # Expect lines like: SHUNT, BUS, CURRENT, POWER
                parts = line.split(",")
                if len(parts) < 4:
                    continue
                writer.writerow([time.time()] + parts[:4])
        except KeyboardInterrupt:
            print("Stopped logging")


def cli():
    p = argparse.ArgumentParser()
    p.add_argument("--port", default="/dev/ttyUSB0")
    p.add_argument("--baud", type=int, default=115200)
    p.add_argument("--out", default="power/logs/session.csv")
    p.add_argument("--duration", type=int, default=0)
    args = p.parse_args()
    dur = args.duration or None
    log(args.port, args.baud, args.out, dur)


if __name__ == "__main__":
    cli()
