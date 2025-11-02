/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbougrin <nbougrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 12:04:52 by nbougrin          #+#    #+#             */
/*   Updated: 2025/07/24 02:46:37 by nbougrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

long	ft_atoi_pro(char *str)
{
	long	sign;
	long	num;

	sign = 1;
	num = 0;
	if (!str || *str == '\0')
		return (2147483648);
	if ((*str == '-' || *str == '+') && *(str + 1))
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	else if (*str == '-' || *str == '+')
		return (2147483648);
	while (*str >= '0' && *str <= '9')
	{
		num = (num * 10) + (*str - '0');
		if ((num * sign) > 2147483647 || (num * sign) < -2147483648)
			return (2147483648);
		str++;
	}
	if (*str != '\0')
		return (2147483648);
	return (sign * num);
}

long long	get_time(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL) == -1)
		return (write(2, "gettimeofday() error\n", 22), 1);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

void	ft_usleep(long long time, t_data *data)
{
	long long	start;

	start = get_time();
	while (get_time() - start < time)
	{
		pthread_mutex_lock(&data->dead_lock);
		if (data->is_dead)
		{
			pthread_mutex_unlock(&data->dead_lock);
			return ;
		}
		pthread_mutex_unlock(&data->dead_lock);
		usleep(100);
	}
}

void	print_action(t_philo *philo, char *msg)
{
	long long	timestamp;

	pthread_mutex_lock(&philo->data->print_lock);
	timestamp = get_time() - philo->data->start_time;
	pthread_mutex_lock(&philo->data->dead_lock);
	if (!philo->data->is_dead)
		printf("%lld %d %s\n", timestamp, philo->id, msg);
	pthread_mutex_unlock(&philo->data->print_lock);
	pthread_mutex_unlock(&philo->data->dead_lock);
}
