# Philosophers

The dining philosophers problem in C: each philosopher is a thread, each fork is a mutex, and a monitor stops the simulation when one starves.

![C](https://img.shields.io/badge/C-00599C?logo=c&logoColor=white) ![POSIX threads](https://img.shields.io/badge/POSIX%20threads-333333?logo=linux&logoColor=white) ![1337](https://img.shields.io/badge/1337-42%20Network-000000?logo=42&logoColor=white)

## What it does

- Starts one thread per philosopher, who takes two forks, eats, sleeps and thinks in a loop
- Protects each fork, the output and the shared state with mutexes
- Delays even-numbered philosophers at the start to reduce contention
- Watches from the main thread for a death, or for the meal target when one is given
- Handles the single-philosopher case, where only one fork exists

```mermaid
flowchart LR
    M[Main thread: monitor] -.checks.-> P1[Philosopher 1]
    M -.checks.-> P2[Philosopher 2]
    P1 --- F1((fork mutex)) --- P2
    P2 --- F2((fork mutex)) --- P1
```

## Build and run

```bash
git clone https://github.com/boughatat911/42_Philosophers.git
cd 42_Philosophers
make
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [meals]
```

Times are in milliseconds.

```bash
./philo 5 800 200 200      # runs until a philosopher dies or you stop it
./philo 5 800 200 200 7    # stops once everyone has eaten 7 times
./philo 1 800 200 200      # one fork: the philosopher dies
```

## Project structure

```
philo.c          arguments and setup
tools1.c         routines and thread creation
tools2.c         timing and output
tools3.c         monitor
philosophers.h   data structures
```

## Author

[Naoufal Bougrine](https://github.com/boughatat911) ([nbougrin](https://profile.intra.42.fr/users/nbougrin))
