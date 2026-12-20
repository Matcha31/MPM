# MPM

Implementation of the **Material Point Method** (MLS-MPM + APIC), built to showcase
what MPM can simulate: jelly, sand, snow, metal, fluids...

## Build & run

Requirements: CMake ≥ 3.24, a C++20 compiler. Optional: OpenMP, GoogleTest
(downloaded automatically if not installed).

```bash
cmake --preset release && cmake --build --preset release -j
./build/release/src/mpm_app --list
./build/release/src/mpm_app --scene jelly_drop --frames 180 --out frames
ffmpeg -framerate 60 -i frames/%04d.ppm -pix_fmt yuv420p jelly.mp4

# Debug build with AddressSanitizer + UBSan, and the tests
cmake --preset debug && cmake --build --preset debug -j && ctest --preset debug
```

## Architecture

```
src/
├── core/          # the solver, independent of any material or scene
│   ├── math.hpp         Vec2 / Mat2, polar decomposition, 2x2 SVD
│   ├── particle.hpp     Particle: x, v, F, C, mass, volume, Jp, material id
│   ├── grid.hpp/.cpp    uniform background grid on [0,1]^2
│   ├── kernel.hpp       quadratic B-spline weights
│   └── simulation.*     Simulation: P2G -> grid update -> G2P
├── materials/     # constitutive models, one class per material
│   ├── material.hpp     Material interface: kirchhoffStress() + projectPlasticity()
│   └── fixed_corotated.*  elastic (jelly)
├── scene/         # setting up simulations
│   ├── shapes.*         particle emitters (Box, Disk, ...)
│   └── scenes.*         registry of named demo scenes
└── app/           # front-ends
    ├── main.cpp         CLI: run a scene, dump frames
    └── image_writer.*   PPM particle renderer (placeholder for a real-time viewer)
tests/             # GoogleTest: math, transfers (mass/momentum conservation), materials
```

**One time step** (`Simulation::step`):

1. **P2G**: scatter mass, APIC momentum and the MLS stress term to the grid.
2. **Grid update**: momentum → velocity, gravity, boundary conditions.
3. **G2P**: gather velocity and the affine matrix `C`, advect, update
   `F ← (I + dt·C)·F`, then call the material's `projectPlasticity`.

**Adding a material** = subclass `Material`, implement `kirchhoffStress` (and
`projectPlasticity` for plastic materials), then use it in a scene in `scenes.cpp`.

## Roadmap

- [x] Core MLS-MPM solver (2D), APIC transfers, slip/sticky walls
- [x] Jelly: fixed-corotated elasticity
- [ ] Snow: fixed-corotated + singular-value clamping + hardening (Stomakhin 2013)
- [ ] Fluid / water: equation of state on `J`
- [ ] Sand: Drucker-Prager plasticity (Klár 2016)
- [ ] Metal: von Mises plasticity
- [ ] Colliders (SDF-based, moving), particle emitters over time
- [ ] Real-time viewer (OpenGL / raylib) with scene switching
- [ ] Parallel P2G, 3D (dimension-generic core)

## References

- Hu et al., *A Moving Least Squares Material Point Method*, SIGGRAPH 2018
- Jiang et al., *The Material Point Method for Simulating Continuum Materials*, SIGGRAPH 2016 course
- Stomakhin et al., *A Material Point Method for Snow Simulation*, SIGGRAPH 2013
- Klár et al., *Drucker-Prager Elastoplasticity for Sand Animation*, SIGGRAPH 2016
