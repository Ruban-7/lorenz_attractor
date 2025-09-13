# Lorenz Attractor Visualization

This Lorenz Attractor was done by Ruban Chakaravarthi Vairava Sundaram for the course CSCI4229/5229 Fall 2025

### Compilation

```bash
make
```

### Running the Program

```bash
./hw2.exe
```
### Default Parameters

The program starts with classic Lorenz parameters:
- σ = 10.0
- ρ = 28.0  
- β = 8/3 ≈ 2.667

These values produce the famous "butterfly" attractor pattern.

### Controls

#### Camera Controls
- **Left Mouse Drag**: Rotate camera around the attractor
- **Right Mouse Drag**: Zoom in/out

#### Animation Controls
- **A**: Toggle animation on/off
- **R**: Reset trajectory (clear current path and restart)
- **T**: Toggle trail visibility

#### Parameter Controls
- **1/2**: Increase/Decrease σ (sigma) - affects convergence rate
- **3/4**: Increase/Decrease ρ (rho) - critical parameter for chaos
- **5/6**: Increase/Decrease β (beta) - affects vertical scaling

#### General
- **Q** or **ESC**: Quit the program

## Interesting Parameter Values that I get

From my observation, I identified the Butterfly, Spiral, and Chaotic patterns, and I have tabulated the values for each shape.

1. **Classic Butterfly**: sigma=10, rho=28, beta=8/3
2. **Different Butterfly**: sigma=10, rho=40, beta=8/3
3. **Spiral**: sigma=10, rho=14, beta=8/3
4. **Chaotic**: sigma=10, rho=99.96, beta=8/3

## Development Time

**Total development time**: Approximately 8 hours
