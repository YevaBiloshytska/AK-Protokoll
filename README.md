# Interactive Wheel-Speed Sensor Simulator

Console-based simulator of an automotive wheel speed sensor and a virtual ECU.

The project demonstrates wheel speed generation, sensor diagnostics,
frame transmission and ECU interpretation in a simplified software model.

This simulator is intended for learning, experimentation and software testing.
Important: the 8-byte frame format in this project is an educational model.
It is not claimed to be the official proprietary AK Protocol 4.0 layout.

## Features

- Wheel speed simulation
- Acceleration and braking
- Smooth vehicle stop
- Cruise mode
- Sensor diagnostics
- Fault injection
- Virtual ECU
- Console visualization

## Build

```bash
make
```

## Run

```bash
./ak_simulator
```

## Tests

```bash
make test
```

## Controls

- `A` Accelerate
- `B` Brake
- `S` Smooth stop
- `C` Cruise mode
- `P` Pause
- `F` Fault menu
- `Q` Quit
