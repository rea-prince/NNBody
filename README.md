
## N-body

An n-body simulator based on Newtonian gravitation implemented in C using Raylib.

<p align="center">
	<img width="1875" height="1055" alt="image" src="https://github.com/user-attachments/assets/c63efa84-7eed-4739-bbf1-cd3180182dc3" />
</p>

Build and run:

```bash
cmake -S . -B build
cmake --build build
./build/n_body
```

## Modules

- **sim**: The inner workings of the simulation and the world
- **view**: Everything used for displaying the simulation

<!--
## TO DO

- [x] Improve grid visibility
- [x] Improve camera view
	- [x] Speed
	- [x] Sensitivity
	- [x] Movemenet
- [x] Add velocity and acceleration arrow
- [ ] Implement body GUI view
	- [X] List of bodies
	- [ ] Controls for each body
	- [ ] Selectable body
- [ ] Use more accurate default data

-->
