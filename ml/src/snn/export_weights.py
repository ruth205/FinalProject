"""Export trained SNN weights to C header (placeholder).

Writes `firmware/include/snn_weights.h` when run.
"""
import numpy as np
from pathlib import Path

def export_header(weights: np.ndarray, out: Path):
    out.parent.mkdir(parents=True, exist_ok=True)
    with out.open('w') as f:
        f.write('// Auto-generated SNN weights (placeholder)\n')
        f.write('#pragma once\n\n')
        flat = weights.flatten()
        f.write('static const float SNN_WEIGHTS[] = {')
        f.write(', '.join(f'{v:.6f}f' for v in flat))
        f.write('};\n')
        f.write(f'static const int SNN_WEIGHTS_LEN = {flat.size};\n')

def main():
    W = np.zeros((6,24), dtype=float)
    export_header(W, Path('firmware/include/snn_weights.h'))
    print('Exported placeholder weights to firmware/include/snn_weights.h')

if __name__ == '__main__':
    main()
