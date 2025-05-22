#include "../include/philosophers.h"

int	parse_args(int ac, char **av, t_config *config)
{
	if (ac < 5 || ac > 6)
		return (0);
	config->num_of_philo = ft_atoi(av[1]);
	config->time_to_die = ft_atoi(av[2]);
	config->time_to_eat = ft_atoi(av[3]);
	config->time_to_sleep = ft_atoi(av[4]);
	config->max_meals = (ac == 6) ? ft_atoi(av[5]) : -1;
	config->stop_simulation = 0;
	return (config->num_of_philo > 0 && config->time_to_die > 0
		&& config->time_to_eat > 0 && config->time_to_sleep > 0);
}

int	init_simulation(t_config *config, t_philo **philos)
{
	int	i;

	config->forks = malloc(sizeof(pthread_mutex_t) * config->num_of_philo);
	*philos = malloc(sizeof(t_philo) * config->num_of_philo);
	if (!config->forks || !*philos)
		return (0);
	pthread_mutex_init(&config->print_mutex, NULL);
	i = 0;
	while (i < config->num_of_philo)
		pthread_mutex_init(&config->forks[i++], NULL);
	i = 0;
	while (i < config->num_of_philo)
	{
		(*philos)[i].id = i + 1;
		(*philos)[i].meals_eaten = 0;
		(*philos)[i].last_meal = 0;
		(*philos)[i].left_fork = &config->forks[i];
		(*philos)[i].right_fork = &config->forks[(i + 1) % config->num_of_philo];
		(*philos)[i].config = config;
		i++;
	}
	config->start_time = get_time();
	return (1);
}
// ---------------------------
#include "../include/philosophers.h"

void	*routine(void *arg)
{
	t_philo	*philo = (t_philo *)arg;

	while (!philo->config->stop_simulation)
	{
		// take forks, eat, sleep, think
		pthread_mutex_lock(philo->left_fork);
		pthread_mutex_lock(philo->right_fork);
		// eat
		pthread_mutex_unlock(philo->right_fork);
		pthread_mutex_unlock(philo->left_fork);
		// sleep and think
	}
	return (NULL);
}

void	start_threads(t_config *config, t_philo *philos)
{
	int	i;

	i = 0;
	while (i < config->num_of_philo)
	{
		philos[i].last_meal = get_time();
		pthread_create(&philos[i].thread, NULL, &routine, &philos[i]);
		i++;
	}
	i = 0;
	while (i < config->num_of_philo)
		pthread_join(philos[i++].thread, NULL);
}

// ----------------
#include "../include/philosophers.h"

long	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	ft_usleep(long time)
{
	long	start = get_time();
	while (get_time() - start < time)
		usleep(100);
}




#include "../include/philosophers.h"

void	cleanup(t_config *config, t_philo *philos)
{
	int	i = 0;

	while (i < config->num_of_philo)
		pthread_mutex_destroy(&config->forks[i++]);
	free(config->forks);
	free(philos);
}
