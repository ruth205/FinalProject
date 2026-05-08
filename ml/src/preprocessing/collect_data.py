"""Collect EMG data from serial port and label gestures (placeholder).

This script is a stub for the real collector that reads from `pio device monitor`.
"""
import argparse
from pathlib import Path

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--port', default='/dev/ttyUSB0')
    parser.add_argument('--output', default='ml/data/raw/session_001.csv')
    args = parser.parse_args()
    out = Path(args.output)
    out.parent.mkdir(parents=True, exist_ok=True)
    with out.open('w') as f:
        f.write('timestamp,emg0,emg1,emg2,emg3,label\n')
        f.write('0,0,0,0,0,0\n')
    print(f'Wrote placeholder session to {out}')

if __name__ == '__main__':
    main()
