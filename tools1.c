/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools1.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbougrin <nbougrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 17:13:25 by nbougrin          #+#    #+#             */
/*   Updated: 2025/07/24 02:43:40 by nbougrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static	void	one_philo(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	print_action(philo, "has taken a fork");
	ft_usleep(philo->data->time_to_die, philo->data);
	pthread_mutex_unlock(philo->left_fork);
}

static	void	philo_routine_2(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	print_action(philo, "has taken a fork");
	pthread_mutex_lock(philo->right_fork);
	print_action(philo, "has taken a fork");
	pthread_mutex_lock(&philo->data->time_lock);
	philo->last_meal = get_time();
	pthread_mutex_unlock(&philo->data->time_lock);
	print_action(philo, "is eating");
	ft_usleep(philo->data->time_to_eat, philo->data);
	pthread_mutex_lock(&philo->data->time_lock);
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->data->time_lock);
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
	print_action(philo, "is sleeping");
	ft_usleep(philo->data->time_to_sleep, philo->data);
	print_action(philo, "is thinking");
}

void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->data->num_of_philo == 1)
		return (one_philo(philo), NULL);
	if (philo->id % 2 == 0)
		ft_usleep(philo->data->time_to_eat, philo->data);
	while (1)
	{
		pthread_mutex_lock(&philo->data->dead_lock);
		if (philo->data->is_dead)
		{
			pthread_mutex_unlock(&philo->data->dead_lock);
			break ;
		}
		pthread_mutex_unlock(&philo->data->dead_lock);
		philo_routine_2(philo);
	}
	return (NULL);
}

int	start_threads(t_data *data)
{
	int	i;

	i = 0;
	if (ft_initialize_philos(data))
		return (printf("Error: mutex creation failed\n"), 1);
	pthread_mutex_lock(&data->time_lock);
	data->start_time = get_time();
	pthread_mutex_unlock(&data->time_lock);
	while (i < data->num_of_philo)
	{
		if (pthread_create(&data->philos[i].thread,
				NULL, &philo_routine, &data->philos[i]) != 0)
			return (printf("Error: thread creation failed\n"), 1);
		usleep(500);
		i++;
	}
	usleep(1000);
	philo_monitor(data);
	return (0);
}

void	cleanup(t_data *data)
{
	int	i;

	if (data->forks)
	{
		i = 0;
		while (i < data->num_of_philo)
		{
			pthread_mutex_destroy(&data->forks[i]);
			i++;
		}
		free(data->forks);
	}
	free(data->philos);
	pthread_mutex_destroy(&data->print_lock);
	pthread_mutex_destroy(&data->time_lock);
	pthread_mutex_destroy(&data->dead_lock);
	free(data);
}
