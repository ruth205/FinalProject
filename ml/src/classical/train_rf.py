"""Train a Random Forest on extracted features and save a .pkl model."""

from __future__ import annotations

import argparse
import os

import joblib
import pandas as pd
from sklearn.ensemble import RandomForestClassifier


def train(infile: str, label_col: str = "label", out: str | None = None):
    df = pd.read_csv(infile)
    if label_col not in df.columns:
        raise ValueError("Label column not found in feature file")
    X = df.drop(columns=[label_col])
    y = df[label_col]
    clf = RandomForestClassifier(n_estimators=100)
    clf.fit(X, y)
    out = out or os.path.join("ml", "data", "models", "rf.pkl")
    os.makedirs(os.path.dirname(out), exist_ok=True)
    joblib.dump(clf, out)
    print(f"Saved RF to {out}")


def cli():
    p = argparse.ArgumentParser()
    p.add_argument("infile")
    p.add_argument("--out", default=None)
    args = p.parse_args()
    train(args.infile, out=args.out)


if __name__ == "__main__":
    cli()
