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
   ```c
   typedef struct s_philo
   {
       int             id;
       pthread_t       thread;
       pthread_mutex_t *left_fork;
       pthread_mutex_t *right_fork;
       long            last_meal_time;
       int             meals_eaten;
       int             state;
       struct s_data   *data;
   } t_philo;
   ```

2. **Program Structure**
   - Main thread for monitoring
   - Individual threads for each philosopher
   - Mutexes for forks and shared data
   - Global data structure for shared information

3. **Data Structure**
   ```c
   typedef struct s_data
   {
       int             num_philos;
       int             time_to_die;
       int             time_to_eat;
       int             time_to_sleep;
       int             num_meals;
       long            start_time;
       pthread_mutex_t *forks;
       pthread_mutex_t print_mutex;
       pthread_mutex_t meal_mutex;
       int             is_dead;
   } t_data;
   ```

### Rules
1. Each philosopher must eat, sleep, and think
2. Philosophers must pick up two forks to eat
3. Philosophers must put down both forks when done eating
4. A philosopher dies if they don't eat within the time_to_die period
5. The program must handle errors and invalid inputs

### Thread Management
1. **Thread Creation**
   - Create one thread per philosopher
   - Main thread acts as monitor
   - Use pthread_create() for thread creation
   - Implement proper thread joining

2. **Mutex Management**
   - One mutex per fork
   - Additional mutexes for:
     - Print operations
     - Meal counting
     - Death checking
   - Proper mutex initialization and destruction

3. **Time Management**
   - Use gettimeofday() for precise timing
   - Convert time to milliseconds
   - Implement usleep() for delays
   - Calculate time differences accurately

## Development Steps
1. **Project Setup**
   - Create directory structure
   - Set up Makefile with proper flags
   - Include necessary headers
   - Define data structures

2. **Initialization**
   - Parse and validate arguments
   - Initialize mutexes
   - Create philosopher structures
   - Set up global data

3. **Thread Implementation**
   - Create philosopher threads
   - Implement philosopher routine
   - Set up monitoring system
   - Handle thread synchronization

4. **Core Functions**
   ```c
   void    *philosopher_routine(void *arg);
   int     take_forks(t_philo *philo);
   int     eat(t_philo *philo);
   int     sleep_think(t_philo *philo);
   void    monitor_philosophers(t_data *data);
   ```

5. **Error Handling**
   - Input validation
   - Memory allocation checks
   - Thread creation errors
   - Mutex operation errors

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

# Stress tests
./philo 100 800 200 200
./philo 5 60 60 60
```

### Testing Strategy
1. **Basic Functionality**
   - Verify philosophers eat, sleep, and think
   - Check fork picking order
   - Validate timing

2. **Edge Cases**
   - Single philosopher
   - Maximum philosophers
   - Minimum times
   - Maximum times

3. **Error Cases**
   - Invalid arguments
   - Memory leaks
   - Thread synchronization
   - Deadlock prevention

## Common Issues and Solutions
1. **Deadlocks**
   - Implement proper fork picking order
   - Use trylock for fork acquisition
   - Implement timeout mechanism

2. **Race Conditions**
   - Use mutexes for shared data
   - Protect print operations
   - Synchronize meal counting

3. **Timing Issues**
   - Use precise time measurements
   - Account for system call overhead
   - Implement proper sleep functions

4. **Resource Management**
   - Properly initialize and clean up resources
   - Handle memory allocation
   - Clean up threads and mutexes

## Performance Optimization
1. **Thread Management**
   - Minimize thread creation overhead
   - Optimize thread scheduling
   - Reduce context switching

2. **Memory Usage**
   - Efficient data structures
   - Minimize memory allocations
   - Proper cleanup

3. **Timing Precision**
   - Optimize time calculations
   - Reduce system call overhead
   - Implement efficient sleep

## Resources
- [Threads, Mutexes and Concurrent Programming in C](https://www.codequoi.com/en/threads-mutexes-and-concurrent-programming-in-c/#what-is-a-thread)
- [Dining Philosophers Problem](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [Pthread Documentation](https://man7.org/linux/man-pages/man7/pthreads.7.html)
- [Time Management in C](https://man7.org/linux/man-pages/man2/gettimeofday.2.html)
- [Mutex Documentation](https://man7.org/linux/man-pages/man3/pthread_mutex_init.3.html)
- [Thread Management](https://man7.org/linux/man-pages/man3/pthread_create.3.html)

## Contributing
Feel free to submit issues and enhancement requests!

## License
This project is part of the 42 school curriculum. 