"""Minimal snn model placeholder (snnTorch-free stub).
"""
from typing import Any
import numpy as np

class SimpleSNN:
    def __init__(self, input_dim: int = 24, num_classes: int = 6):
        self.input_dim = input_dim
        self.num_classes = num_classes
        self.weights = np.zeros((num_classes, input_dim), dtype=float)

    def forward(self, x: np.ndarray) -> np.ndarray:
        return x.dot(self.weights.T)
