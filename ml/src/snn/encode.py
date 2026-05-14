"""Poisson spike encoder for continuous-valued features."""

from __future__ import annotations

import numpy as np


def poisson_encode(
    x: np.ndarray, timesteps: int = 20, scale: float = 1.0
) -> np.ndarray:
    """Encode a 1D feature vector into a binary spike tensor.

    Output shape is (timesteps, len(x)). Each feature is treated as a
    rate; higher values produce more spikes. Values are clipped to [0, 1].
    """
    x = np.asarray(x).astype(float)
    x = (x - x.min()) / (x.ptp() + 1e-9)
    rates = np.clip(x * scale, 0.0, 1.0)
    spikes = np.random.rand(timesteps, len(x)) < rates[None, :]
    return spikes.astype(np.uint8)


if __name__ == "__main__":
    import numpy as _np

    a = _np.linspace(0, 1, 10)
    s = poisson_encode(a, timesteps=30)
    print(s.shape)
