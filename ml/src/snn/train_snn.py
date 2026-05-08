"""Train SNN (placeholder)"""
import numpy as np
from .model import SimpleSNN

def main():
    model = SimpleSNN()
    x = np.zeros((1, model.input_dim))
    out = model.forward(x)
    print('SNN forward output shape', out.shape)

if __name__ == '__main__':
    main()
