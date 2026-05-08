"""Analyse power logs (placeholder)."""
from pathlib import Path
import numpy as np

def main():
    p = Path('power/logs/session_power.csv')
    if not p.exists():
        print('No power log found at', p)
        return
    data = np.genfromtxt(p, delimiter=',', skip_header=1)
    avg_logic = data[:,2].mean()
    print(f'Average logic current (A): {avg_logic:.3f}')

if __name__ == '__main__':
    main()
