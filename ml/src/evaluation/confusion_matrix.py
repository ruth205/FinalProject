"""Compute and plot a confusion matrix from labels and predictions."""

from __future__ import annotations

import matplotlib.pyplot as plt
from sklearn.metrics import confusion_matrix


def plot_confusion(y_true, y_pred, labels=None):
    cm = confusion_matrix(y_true, y_pred, labels=labels)
    plt.figure(figsize=(6, 6))
    plt.imshow(cm, interpolation="nearest", cmap=plt.cm.Blues)
    plt.colorbar()
    plt.xlabel("Predicted")
    plt.ylabel("True")
    plt.title("Confusion Matrix")
    plt.show()


if __name__ == "__main__":
    y_true = [0, 1, 2, 1, 0, 2, 1]
    y_pred = [0, 2, 2, 1, 0, 2, 0]
    plot_confusion(y_true, y_pred)
