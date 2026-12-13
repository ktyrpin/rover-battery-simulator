# Rover Battery Simulator

A C++ terminal game where you drive a rover along a 50 m route and manage its battery. Choose a driving mode, account for the extra cost of mud, and stop at charging stations before you run out of energy.

## Build and run

In the folder containing `main.cpp`, run:

```bash
g++ -std=c++17 -Wall -Wextra main.cpp -o rover-battery-simulator
./rover-battery-simulator
```

## Commands

| Command | Distance | Battery cost on normal terrain |
| --- | ---: | ---: |
| `eco` | 1 m | 5 percentage points |
| `drive` | 2 m | 10 percentage points |
| `turbo` | 4 m | 25 percentage points |

- `charge` adds up to 20 percentage points of battery when stopped at a charging station.
- `quit` ends the current run.

## Mission rules

- The rover starts with 100% battery. Charging stations are at **15 m, 28 m, and 39 m**. Stop exactly at a station to recharge.
- Starting a move from **20 m up to 35 m, excluding 35 m**, adds 5 percentage points to its battery cost. The terminal previews current costs and shows the distance to the next station.
- A successful move takes 1 simulated second. A successful recharge takes 3.
- Reaching **50 m** completes the mission. The mission fails if the rover is away from a station and lacks enough energy for even an `eco` move.

The final summary shows mission time, successful moves, and recharges.

## Example

Enter `turbo`, `turbo`, `turbo`, `drive`, and `eco` to reach the first station at **15 m** with **10% battery**. Enter `charge` to bring it up to **30%**.
