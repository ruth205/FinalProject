"""Train SVM baseline (placeholder).
"""
import argparse
from pathlib import Path

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--data', default='ml/data/processed/features_example.csv')
    args = parser.parse_args()
    print('Pretend training SVM on', args.data)

if __name__ == '__main__':
    main()
