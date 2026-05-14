"""Design Butterworth bandpass filter and print SOS coefficients.

Writes second-order-section coefficients to stdout or a JSON file
so the firmware `snn_weights.h` or config can be generated from them.
"""

from __future__ import annotations

import json
from dataclasses import dataclass
from typing import Sequence

import numpy as np
from scipy import signal


@dataclass
class FilterSpec:
    lowcut: float = 20.0
    # Use slightly below Nyquist by default to avoid SciPy errors when fs
    # is provided (fs/2 == nyquist). Default set to 480 Hz for fs=1000 Hz.
    highcut: float = 480.0
    fs: float = 1000.0
    order: int = 4


def design_butter_sos(spec: FilterSpec) -> np.ndarray:
    # Use SciPy's `fs` parameter so frequencies can be specified in Hz
    sos = signal.butter(
        spec.order,
        [spec.lowcut, spec.highcut],
        btype="bandpass",
        output="sos",
        fs=spec.fs,
    )
    return sos


def sos_to_list(sos: np.ndarray) -> Sequence[Sequence[float]]:
    return sos.tolist()


def main(out: str | None = None) -> None:
    spec = FilterSpec()
    sos = design_butter_sos(spec)
    payload = {
        "spec": spec.__dict__,
        "sos": sos_to_list(sos),
    }

    if out:
        with open(out, "w") as f:
            json.dump(payload, f, indent=2)
        print(f"Wrote SOS to {out}")
    else:
        print(json.dumps(payload, indent=2))


if __name__ == "__main__":
    main()
