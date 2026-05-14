import os

import numpy as np
import pandas as pd

from ml.src.preprocessing.extract_features import extract


def test_extract_features_tmpfile(tmp_path):
    # create synthetic input CSV
    n = 1000
    t = np.arange(n) / 1000.0
    df = pd.DataFrame(
        {
            "time": t,
            "emg0": np.random.randn(n),
            "emg1": np.random.randn(n),
            "emg2": np.random.randn(n),
            "emg3": np.random.randn(n),
            "ax": np.random.randn(n),
            "ay": np.random.randn(n),
            "az": np.random.randn(n),
            "gx": np.random.randn(n),
            "gy": np.random.randn(n),
            "gz": np.random.randn(n),
        }
    )
    infile = tmp_path / "sess.csv"
    outfile = tmp_path / "feats.csv"
    df.to_csv(infile, index=False)
    extract(str(infile), str(outfile), fs=1000, win_ms=200, overlap=0.5)
    assert os.path.exists(outfile)
    out = pd.read_csv(outfile)
    # Expect 24 columns
    assert out.shape[1] == 24
