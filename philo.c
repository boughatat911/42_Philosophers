/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbougrin <nbougrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 17:28:55 by nbougrin          #+#    #+#             */
/*   Updated: 2025/07/28 19:52:57 by nbougrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static	int	parsing(char **av, t_data *data)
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
	return (0);
}

static	int	ft_ini_philo(t_data *data)
{
	int	i;

	i = 0;
	if (pthread_mutex_init(&data->print_lock, NULL) != 0
		|| pthread_mutex_init(&data->time_lock, NULL) != 0
		|| pthread_mutex_init(&data->dead_lock, NULL) != 0)
		return (1);
	while (i < data->num_of_philo)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
			return (1);
		i++;
	}
	return (0);
}

int	ft_initialize_philos(t_data *data)
{
	int	i;

	data->forks = malloc(sizeof(pthread_mutex_t) * data->num_of_philo);
	if (!data->forks)
		return (1);
	data->philos = malloc(sizeof(t_philo) * data->num_of_philo);
	if (!data->philos)
		return (free(data->forks), 1);
	i = 0;
	if (ft_ini_philo(data))
		return (1);
	data->start_time = get_time();
	while (i < data->num_of_philo)
	{
		data->philos[i].id = i + 1;
		data->philos[i].meals_eaten = 0;
		data->philos[i].last_meal = get_time();
		data->philos[i].left_fork = &data->forks[i];
		data->philos[i].right_fork = &data->forks[(i + 1) % data->num_of_philo];
		data->philos[i].data = data;
		i++;
	}
	return (0);
}

int	main(int ac, char **av)
{
	t_data	*data;
	int		i;

	if (ac != 5 && ac != 6)
		return (write(2, "number of arguments not correct\n", 32), 1);
	data = malloc(sizeof(t_data));
	if (!data)
		return (write(2, "malloc failed\n", 14), 1);
	memset(data, 0, sizeof(t_data));
	if (parsing(av, data))
	{
		free(data);
		return (write(2, "invalid arguments\n", 18), 1);
	}
	if (start_threads(data))
	{
		cleanup(data);
		return (1);
	}
	i = 0;
	while (i < data->num_of_philo)
		pthread_join(data->philos[i++].thread, NULL);
	cleanup(data);
	return (0);
}
