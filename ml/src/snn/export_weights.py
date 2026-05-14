"""Export PyTorch checkpoint weights as a C header for firmware.

This writes a simple flattened array of floats as `snn_weights.h` in the
firmware include directory. It's intentionally minimal — for real deployment
you'll want fixed-point quantisation and shape metadata.
"""

from __future__ import annotations

import argparse
import os

import torch


def export(checkpoint: str, out_header: str):
    state = torch.load(checkpoint, map_location="cpu")
    # flatten all parameter tensors into one float array
    floats = []
    for _, v in state.items():
        arr = v.detach().cpu().numpy().ravel().astype(float)
        floats.extend(arr.tolist())

    os.makedirs(os.path.dirname(out_header), exist_ok=True)
    with open(out_header, "w") as f:
        f.write("// Generated SNN weights header\n")
        f.write("#pragma once\n\n")
        f.write(f"#define SNN_WEIGHTS_LEN {len(floats)}\n\n")
        f.write("static const float SNN_WEIGHTS[SNN_WEIGHTS_LEN] = {\n")
        for i, val in enumerate(floats):
            f.write(f"{val:.8e}f,")
            if (i + 1) % 8 == 0:
                f.write("\n")
        f.write("\n};\n")
    print(f"Wrote header to {out_header}")


def cli():
    p = argparse.ArgumentParser()
    p.add_argument("checkpoint")
    p.add_argument("--out", default="firmware/include/snn_weights.h")
    args = p.parse_args()
    export(args.checkpoint, args.out)


if __name__ == "__main__":
    cli()
