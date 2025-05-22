#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>

typedef struct s_config {
	int				num_of_philo;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				max_meals;
	long			start_time;
	int				stop_simulation;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_mutex;
}	t_config;

typedef struct s_philo {
	int				id;
	int				meals_eaten;
	long			last_meal;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	t_config		*config;
}	t_philo;

// main
int		parse_args(int ac, char **av, t_config *config);
int		init_simulation(t_config *config, t_philo **philos);
void	start_threads(t_config *config, t_philo *philos);
void	cleanup(t_config *config, t_philo *philos);

// utils
long	get_time(void);
void	ft_usleep(long time);
int		ft_atoi(char *str);
// int		error_exit(char *msg);

#endif
