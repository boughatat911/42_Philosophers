/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbougrin <nbougrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 16:25:53 by nbougrin          #+#    #+#             */
/*   Updated: 2025/07/23 23:42:23 by nbougrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static	int	ft_mo_philo(t_data *data, int *all_ate, int i)
{
	pthread_mutex_lock(&data->time_lock);
	if (get_time() - data->philos[i].last_meal > data->time_to_die)
	{
		pthread_mutex_unlock(&data->time_lock);
		pthread_mutex_lock(&data->print_lock);
		printf("%lld %d died\n",
			get_time() - data->start_time, data->philos[i].id);
		pthread_mutex_unlock(&data->print_lock);
		pthread_mutex_lock(&data->dead_lock);
		data->is_dead = 1;
		pthread_mutex_unlock(&data->dead_lock);
		return (1);
	}
	if (data->max_meals != -1
		&& data->philos[i].meals_eaten < data->max_meals)
		*all_ate = 0;
	pthread_mutex_unlock(&data->time_lock);
	return (0);
}

static	void	ft_while(int *all_ate, t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_of_philo)
	{
		if (ft_mo_philo(data, all_ate, i))
			return ;
		i++;
	}
}

void	philo_monitor(t_data *data)
{
	int	all_ate;

	while (1)
	{
		pthread_mutex_lock(&data->dead_lock);
		if (data->is_dead)
		{
			pthread_mutex_unlock(&data->dead_lock);
			break ;
		}
		pthread_mutex_unlock(&data->dead_lock);
		all_ate = 1;
		ft_while(&all_ate, data);
		if (data->max_meals != -1 && all_ate)
		{
			pthread_mutex_lock(&data->dead_lock);
			data->is_dead = 1;
			pthread_mutex_unlock(&data->dead_lock);
			return ;
		}
	}
}
