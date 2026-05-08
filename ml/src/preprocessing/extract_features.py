"""Windowing and simple feature extraction for EMG (placeholder).

Produces a minimal feature CSV for downstream training scripts.
"""
import numpy as np
from pathlib import Path

def extract_dummy():
    # 24 features as README specifies
    return np.zeros(24, dtype=float)

def main():
    out = Path('ml/data/processed/features_example.csv')
    out.parent.mkdir(parents=True, exist_ok=True)
    f = extract_dummy()
    np.savetxt(out, f.reshape(1, -1), delimiter=',')
    print('Wrote example features to', out)

if __name__ == '__main__':
    main()
