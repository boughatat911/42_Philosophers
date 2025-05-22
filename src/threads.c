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
