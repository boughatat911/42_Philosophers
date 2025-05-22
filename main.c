#include "philosophers.h"

long get_time(void)
{
	struct timeval	tv;
	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}
static int parse(char **av, t_data *data)
{
	int i;
    data->start_time = get_time;

	i = 1;
	while(av[i])
	{
		num = ft_atoi_pro(av[i]);
		if (num <= 0 || num > 2147483647)
			return (1);
		else if (i == 1)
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

	return (0);
}

int main(int ac, char **av)
{
    int  num;
	t_data data;
	t_philo *philo;
	
	i = 1;
	philo = ft_lstnew(0);
   	if((ac <= 5 && ac >= 6) || !(parse(av, &data)))
		return(printf("Error\n"), 1);
	
	// if (!(ac >= 5 && ac <= 6))
	// 	// return(printf("Error\n"), 1);
	
	// while (philo)
	// {
	// 	printf("num_of_philo  =>[%d]\n", philo->num_of_philo);
	// 	printf("time_to_die   =>[%d]\n", philo->time_to_die);
	// 	printf("time_to_eat   =>[%d]\n", philo->time_to_eat);
	// 	printf("time_to_sleep =>[%d]\n", philo->time_to_sleep);
	// 	printf("max_meals     =>[%d]\n", philo->max_meals);
	// 	philo = philo->next;
	// }
		

}


int	main(int ac, char **av)
{
	t_config	config;
	t_philo		*philos;

	if (!parse_args(ac, av, &config))
		return (error_exit("Invalid args"));
	if (!init_simulation(&config, &philos))
		return (error_exit("Init failed"));
	start_threads(&config, philos);
	cleanup(&config, philos);
	return (0);
}