"""Log power from INA219 devices (placeholder).

Creates a CSV with timestamp and dummy power readings.
"""
import argparse
import time
from pathlib import Path

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--duration', type=int, default=10)
    parser.add_argument('--output', default='power/logs/session_power.csv')
    args = parser.parse_args()
    out = Path(args.output)
    out.parent.mkdir(parents=True, exist_ok=True)
    with out.open('w') as f:
        f.write('ts,logic_v,logic_a,servo_v,servo_a\n')
        start = time.time()
        while time.time() - start < args.duration:
            ts = time.time()
            f.write(f"{ts:.3f},3.3,0.15,6.6,0.0\n")
            time.sleep(1)
    print('Wrote power log to', out)

if __name__ == '__main__':
    main()
