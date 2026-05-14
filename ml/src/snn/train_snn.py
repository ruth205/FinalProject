"""Minimal SNN training loop placeholder.

This script trains (or simulates training) and saves a PyTorch checkpoint
that `export_weights.py` can load. It's intentionally lightweight so it can
run on CI without GPUs.
"""

from __future__ import annotations

import argparse
import os

import torch

from ml.src.snn.model import build_model


def train(infile: str | None, out: str = "ml/data/models/snn.pth", epochs: int = 5):
    # This is a tiny synthetic training loop to produce a checkpoint
    input_dim = 24
    n_classes = 6
    model = build_model(input_dim, n_classes)
    device = torch.device("cpu")
    model.to(device)
    optimizer = torch.optim.Adam(model.parameters(), lr=1e-3)
    loss_fn = torch.nn.CrossEntropyLoss()

    # Create synthetic data if none provided
    if infile is None:
        X = torch.randn(200, input_dim)
        y = torch.randint(0, n_classes, (200,))
    else:
        # real data loading not implemented — keep placeholder
        X = torch.randn(200, input_dim)
        y = torch.randint(0, n_classes, (200,))

    model.train()
    for epoch in range(epochs):
        optimizer.zero_grad()
        outp = model(X)
        loss = loss_fn(outp, y)
        loss.backward()
        optimizer.step()
        print(f"Epoch {epoch+1}/{epochs} loss={loss.item():.4f}")

    os.makedirs(os.path.dirname(out), exist_ok=True)
    torch.save(model.state_dict(), out)
    print(f"Saved checkpoint to {out}")


def cli():
    p = argparse.ArgumentParser()
    p.add_argument("--infile", default=None)
    p.add_argument("--out", default="ml/data/models/snn.pth")
    p.add_argument("--epochs", type=int, default=5)
    args = p.parse_args()
    train(args.infile, args.out, epochs=args.epochs)


if __name__ == "__main__":
    cli()
