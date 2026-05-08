"""Design Butterworth filter coefficients.

This is a minimal placeholder that prints example coefficients.
"""
from typing import Tuple

def design_butterworth(low_hz: float = 20.0, high_hz: float = 500.0, fs: float = 1000.0) -> Tuple[float,float]:
    # Placeholder returns normalized cutoffs
    return low_hz / (fs/2.0), high_hz / (fs/2.0)

def main() -> None:
    a,b = design_butterworth()
    print(f"Design filter: low={a:.4f}, high={b:.4f}")

if __name__ == '__main__':
    main()
