# Ensure repo root is on sys.path so pytest CLI imports package modules
import sys
from pathlib import Path

root = Path(__file__).resolve().parent
if str(root) not in sys.path:
    sys.path.insert(0, str(root))
