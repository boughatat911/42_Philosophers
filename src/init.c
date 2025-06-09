#include "../philosophers.h"

int	create_mutex(t_data *data)
{
	int	i;

	data->forks = malloc(sizeof(pthread_mutex_t) * data->num_of_philo);
	if (!data->forks)
		return (1);
	data->philos = malloc(sizeof(t_philo) * data->num_of_philo);
	if (!data->philos)
	{
		free(data->forks);
		return (1);
	}
	pthread_mutex_init(&data->print_lock, NULL);
	i = 0;
	while (i < data->num_of_philo)
	{
		pthread_mutex_init(&data->forks[i], NULL);
		data->philos[i].id = i + 1;
		data->philos[i].meals_eaten = 0;
		data->philos[i].last_meal = data->start_time;
		data->philos[i].left_fork = &data->forks[i];
		data->philos[i].right_fork = &data->forks[(i + 1) % data->num_of_philo];
		data->philos[i].data = data;
		i++;
	}
	return (0);
}

int	parse(char **av, t_data *data)
{
	int	i;
	int	num;

	i = 1;
	while (av[i])
	{
		num = ft_atoi_pro(av[i]);
		if (num <= 0 || num > 2147483647)
			return (1);
		if (i == 1)
			data->num_of_philo = num;
		else if (i == 2)
			data->time_to_die = num;
		else if (i == 3)
			data->time_to_eat = num;
		else if (i == 4)
			data->time_to_sleep = num;
		else if (i == 5)
			data->max_meals = num;
		i++;
	}
	if (i == 5)
		data->max_meals = -1;
	data->is_dead = 0;
	data->start_time = get_time();
	return (0);
}
