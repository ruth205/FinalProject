"""`ml.src` namespace package for tests and imports.

This package exposes subpackages placed under `ml/src/` so tests can import
`ml.src.preprocessing` etc.
"""

__all__ = ["preprocessing", "classical", "snn", "evaluation"]
