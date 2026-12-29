*This project has been created as part of the 42 curriculum by jreis-de.*

# Codexion

> **Status: work in progress.** The project builds, and argument parsing and simulation setup work. The coder and monitor threads are only skeletons, so a run does not finish yet: stop it with `Ctrl+C`. The scheduler and the dongle logic are not implemented. Sections marked *planned* describe what the subject requires, not what the code does today.

## Description

Codexion is a concurrency simulation written in C with POSIX threads.

Coders sit in a circle around a shared quantum compiler, with one USB dongle between each pair of neighbours. To compile, a coder needs both the left and the right dongle at the same time. After compiling, the coder puts both dongles back, debugs, refactors, and then tries to compile again.

A coder who does not start compiling within `time_to_burnout` milliseconds burns out. The goal is to share the dongles so that this never happens when the parameters are feasible. The simulation stops when a coder burns out, or when every coder has compiled the required number of times.

Two rules make this more than a classic dining philosophers problem:

- **Cooldown:** a released dongle cannot be taken again until `dongle_cooldown` milliseconds have passed.
- **Scheduling policy:** when several coders want the same dongle, a priority queue decides who gets it, using FIFO or EDF.

## Instructions

### Requirements

- A C compiler available as `cc`
- `make`
- POSIX threads

### Compilation

| Command | Effect |
|---|---|
| `make` | Builds the `codexion` executable |
| `make clean` | Removes the object files |
| `make fclean` | Removes the object files and the executable |
| `make re` | Rebuilds everything |

### Usage

```
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug \
           time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

All eight arguments are mandatory, and all times are in milliseconds.

| Argument | Meaning |
|---|---|
| `number_of_coders` | Number of coders, and also the number of dongles |
| `time_to_burnout` | Maximum time between the start of two compiles, or between the start of the simulation and the first compile |
| `time_to_compile` | Time spent compiling, while holding two dongles |
| `time_to_debug` | Time spent debugging |
| `time_to_refactor` | Time spent refactoring |
| `number_of_compiles_required` | The simulation stops once every coder has compiled this many times |
| `dongle_cooldown` | Time a dongle stays unavailable after being released |
| `scheduler` | `fifo` or `edf` |

Example:

```
./codexion 5 800 200 200 200 3 10 fifo
```

The program rejects a wrong number of arguments, non-digit characters, zero, values above `INT_MAX`, and any scheduler other than `fifo` or `edf`.

### Output (planned)

Each state change is printed on its own line as `timestamp_in_ms coder_number message`:

```
0 1 has taken a dongle
1 1 has taken a dongle
1 1 is compiling
201 1 is debugging
401 1 is refactoring
```

If a coder burns out, `burned out` is printed within 10 ms of the actual burnout.

## Scheduling policies (planned)

| Policy | Who gets the dongle |
|---|---|
| `fifo` | The coder whose request arrived first |
| `edf` | The coder with the earliest deadline, where `deadline = last_compile_start + time_to_burnout` |

Requests are ordered by a heap written for this project. Equal deadlines need a tie-breaker so that EDF stays deterministic.

<!-- TODO: state the tie-breaker rule once it is chosen. -->

## Blocking cases handled (planned)

<!-- TODO: for each case, describe the solution once it is implemented and tested. -->

| Case | What must be guaranteed | Status |
|---|---|---|
| Deadlock | At least one of Coffman's four conditions can never hold | Not implemented |
| Starvation | Under EDF, no coder burns out if the parameters are feasible | Not implemented |
| Dongle cooldown | A dongle is never taken before its cooldown ends | Not implemented |
| Burnout detection | The burnout log appears within 10 ms | Not implemented |
| Log serialization | Two messages never mix on one line | Mutex created, not used yet |
| Single coder | There is only one dongle, so the coder can never compile | Not implemented |

## Thread synchronization mechanisms

<!-- TODO: add condition variables if used, and an example of a race condition that is prevented. -->

| Primitive | Where | Protects | Status |
|---|---|---|---|
| `pthread_mutex_t mutex_dongle` | One per `t_dongle` | The state of that dongle | Initialized and destroyed, not locked yet |
| `pthread_mutex_t mutex_log` | One per `t_simulation` | Standard output | Initialized and destroyed, not locked yet |

By design, each coder runs in its own thread, and a separate monitor thread watches for burnout. Thread creation is still being completed. How the coders and the monitor share state safely will be documented here once it is implemented.

## Project structure

```
include/codexion.h          Types and prototypes
srcs/main.c                 Entry point
srcs/errors.c               Error messages
srcs/parse/                 Argument validation and conversion
srcs/simulation/init.c      Creation of dongles, coders and mutexes
srcs/simulation/manager.c   Simulation life cycle
srcs/simulation/threads.c   Coder and monitor routines (skeletons)
srcs/simulation/free.c      Cleanup
```

## Resources

- [Cornell CS 3410: Threads](https://www.cs.cornell.edu/courses/cs3410/2025fa/notes/threads.html): course notes on threads in C

### Use of AI

Claude was used to:

- draft this README from the subject and the current code;
- review the code, pointing out build errors and logic bugs;
- fix Norm formatting (indentation, alignment, line length), without changing the logic;
- write a personal study guide with an ordered list of steps and learning resources.
