#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <sys/time.h>
# include <pthread.h>

typedef struct s_data {
	int				num_of_philo;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				max_meals;
	int				is_dead;
	long long		start_time;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_lock;
	struct s_philo	*philos;
}	t_data;

typedef struct s_philo {
	int				id;
	int				meals_eaten;
	long long		last_meal;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	t_data			*data;
}	t_philo;

// Time functions
long long	get_time(void);
void		ft_usleep(long long time);

// Philosopher actions
void		*philo_routine(void *arg);
void		eat(t_philo *philo);
void		print_action(t_philo *philo, char *msg);

// Initialization
int			create_mutex(t_data *data);
void		start_threads(t_data *data);
int			parse(char **av, t_data *data);

// Monitor
void		monitor_philos(t_data *data);

// Utils
long		ft_atoi_pro(char *str);
void		cleanup(t_data *data);

#endif
