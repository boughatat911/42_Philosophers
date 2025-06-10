# Philosophers 42

## Overview
The Philosophers project is a classic synchronization problem that demonstrates the challenges of resource sharing and deadlock prevention in concurrent programming. This project implements the dining philosophers problem using threads and mutexes in C.

## Requirements
- C compiler (gcc)
- Make
- pthread library
- Basic understanding of:
  - Threads and mutexes
  - Process synchronization
  - Time management
  - Error handling

## Project Structure
```
Philosophers_42/
├── includes/
│   └── philosophers.h
├── src/
│   ├── main.c
│   ├── init.c
│   ├── utils.c
│   └── philosophers.c
├── Makefile
└── README.md
```

## Installation
1. Clone the repository:
```bash
git clone [your-repository-url]
cd Philosophers_42
```

2. Compile the project:
```bash
make
```

## Usage
```bash
./philo [number_of_philosophers] [time_to_die] [time_to_eat] [time_to_sleep] [number_of_times_each_philosopher_must_eat]
```

### Parameters
- `number_of_philosophers`: The number of philosophers and forks
- `time_to_die`: Time in milliseconds a philosopher can live without eating
- `time_to_eat`: Time in milliseconds it takes for a philosopher to eat
- `time_to_sleep`: Time in milliseconds a philosopher will spend sleeping
- `number_of_times_each_philosopher_must_eat`: (Optional) If specified, the simulation stops when all philosophers have eaten at least this many times

## Implementation Details

### Key Components
1. **Philosopher Structure**
   - ID
   - Last meal time
   - Number of meals eaten
   - State (thinking, eating, sleeping)

2. **Program Structure**
   - Main thread for monitoring
   - Individual threads for each philosopher
   - Mutexes for forks and shared data

### Rules
1. Each philosopher must eat, sleep, and think
2. Philosophers must pick up two forks to eat
3. Philosophers must put down both forks when done eating
4. A philosopher dies if they don't eat within the time_to_die period
5. The program must handle errors and invalid inputs

## Development Steps
1. Set up project structure and Makefile
2. Implement basic data structures and initialization
3. Create thread management system
4. Implement philosopher actions (eat, sleep, think)
5. Add mutex protection for shared resources
6. Implement monitoring system
7. Add error handling and input validation
8. Test with various scenarios
9. Optimize and clean up code

## Testing
Test your implementation with various scenarios:
```bash
# Basic test
./philo 5 800 200 200

# Test with meal limit
./philo 5 800 200 200 7

# Edge cases
./philo 1 800 200 200
./philo 200 800 200 200
```

## Common Issues and Solutions
1. **Deadlocks**: Implement proper fork picking order
2. **Race Conditions**: Use mutexes for shared data
3. **Timing Issues**: Use precise time measurements
4. **Resource Management**: Properly initialize and clean up resources

## Resources
- [Dining Philosophers Problem](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [Pthread Documentation](https://man7.org/linux/man-pages/man7/pthreads.7.html)
- [Time Management in C](https://man7.org/linux/man-pages/man2/gettimeofday.2.html)

## Contributing
Feel free to submit issues and enhancement requests!

## License
This project is part of the 42 school curriculum. 