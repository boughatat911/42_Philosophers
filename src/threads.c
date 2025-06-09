#include "../philosophers.h"

void	print_action(t_philo *philo, char *msg)
{
	long long	timestamp;

	pthread_mutex_lock(&philo->data->print_lock);
	timestamp = get_time() - philo->data->start_time;
	if (!philo->data->is_dead)
		printf("%lld %d %s\n", timestamp, philo->id, msg);
	pthread_mutex_unlock(&philo->data->print_lock);
}

void	eat(t_philo *philo)
{
	if (philo->data->num_of_philo == 1)
	{
		pthread_mutex_lock(philo->left_fork);
		print_action(philo, "has taken a fork");
		ft_usleep(philo->data->time_to_die);
		pthread_mutex_unlock(philo->left_fork);
		return ;
	}

	pthread_mutex_lock(philo->left_fork);
	print_action(philo, "has taken a fork");

	pthread_mutex_lock(philo->right_fork);
	print_action(philo, "has taken a fork");

	print_action(philo, "is eating");

	pthread_mutex_lock(&philo->data->print_lock);
	philo->last_meal = get_time();
	pthread_mutex_unlock(&philo->data->print_lock);

	ft_usleep(philo->data->time_to_eat);
	philo->meals_eaten++;

	pthread_mutex_unlock(philo->right_fork);
	pthread_mutex_unlock(philo->left_fork);
}

void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->id % 2 == 0)
		ft_usleep(philo->data->time_to_eat / 2);
	while (!philo->data->is_dead)
	{
		eat(philo);
		if (philo->data->max_meals != -1 && 
			philo->meals_eaten >= philo->data->max_meals)
			break ;
		print_action(philo, "is sleeping");
		ft_usleep(philo->data->time_to_sleep);
		print_action(philo, "is thinking");
		if (philo->data->num_of_philo % 2 == 1)
			ft_usleep(philo->data->time_to_eat / 2);
	}
	return (NULL);
}

void	start_threads(t_data *data)
{
	int	i;

	data->start_time = get_time();
	i = 0;
	while (i < data->num_of_philo)
	{
		pthread_create(&data->philos[i].thread, NULL, 
			&philo_routine, &data->philos[i]);
		usleep(100);
		i++;
	}
}
