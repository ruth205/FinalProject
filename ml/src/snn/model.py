"""SNN model wrapper. Tries to use snntorch; falls back to a simple MLP.

The API exports `build_model(input_dim, n_classes)` which returns an object
with `.forward(x)` and a `.state_dict()` compatible with PyTorch where possible.
"""

from __future__ import annotations

from typing import Any

try:
    import snntorch as snn

    BACKEND = "snntorch"
except Exception:
    BACKEND = "torch_missing"


def build_model(input_dim: int, n_classes: int) -> Any:
    if BACKEND == "snntorch":
        import torch.nn as nn

        class SNN(nn.Module):
            def __init__(self, in_dim, n_out):
                super().__init__()
                self.fc1 = nn.Linear(in_dim, 128)
                self.lif1 = snn.Leaky(beta=0.9)
                self.fc2 = nn.Linear(128, 64)
                self.lif2 = snn.Leaky(beta=0.9)
                self.fc3 = nn.Linear(64, n_out)

            def forward(self, x):
                mem1 = self.lif1(self.fc1(x))
                mem2 = self.lif2(self.fc2(mem1))
                out = self.fc3(mem2)
                return out

        return SNN(input_dim, n_classes)
    else:
        # Simple MLP fallback
        import torch.nn as nn

        class MLP(nn.Module):
            def __init__(self, in_dim, n_out):
                super().__init__()
                self.net = nn.Sequential(
                    nn.Linear(in_dim, 128),
                    nn.ReLU(),
                    nn.Linear(128, 64),
                    nn.ReLU(),
                    nn.Linear(64, n_out),
                )

            def forward(self, x):
                return self.net(x)

        return MLP(input_dim, n_classes)


if __name__ == "__main__":
    m = build_model(24, 6)
    print(m)
