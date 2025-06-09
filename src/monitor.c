#include "../philosophers.h"

void	monitor_philos(t_data *data)
{
	int	i;
	int	all_ate;

	while (!data->is_dead)
	{
		i = 0;
		all_ate = 1;
		while (i < data->num_of_philo)
		{
			pthread_mutex_lock(&data->print_lock);
			if (get_time() - data->philos[i].last_meal > data->time_to_die)
			{
				printf("%lld %d died\n", 
					get_time() - data->start_time, data->philos[i].id);
				data->is_dead = 1;
				pthread_mutex_unlock(&data->print_lock);
				return ;
			}
			if (data->max_meals != -1 && 
				data->philos[i].meals_eaten < data->max_meals)
				all_ate = 0;
			pthread_mutex_unlock(&data->print_lock);
			i++;
		}
		if (data->max_meals != -1 && all_ate)
		{
			pthread_mutex_lock(&data->print_lock);
			data->is_dead = 1;
			pthread_mutex_unlock(&data->print_lock);
			return ;
		}
		usleep(100);
	}
} 