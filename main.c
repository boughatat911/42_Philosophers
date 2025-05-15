#include "philosophers.h"

int main(int ac, char **av)
{
    int i;
    int  num;
	t_philo *philo = NULL;
	i = 1;
	philo = ft_lstnew(0);
    if (ac >= 5 && ac <= 6)
	{
		while(av[i])
		{
			num = ft_atoi_pro(av[i]);
			if (num <= 0 && num > 2147483647)
				printf("Error\n"), exit(0);
			else if (i == 1)
				philo->num_of_philo = num;
			else if (i == 2)
			philo->time_to_die = num;
			else if (i == 3)
			philo->time_to_eat = num;
			else if (i == 4)
			philo->time_to_sleep = num;
			else if (i == 5)
			philo->max_meals = num;
			i++;
		}
		while (philo)
		{
			printf("num_of_philo  =>[%d]\n", philo->num_of_philo);
			printf("time_to_die   =>[%d]\n", philo->time_to_die);
			printf("time_to_eat   =>[%d]\n", philo->time_to_eat);
			printf("time_to_sleep =>[%d]\n", philo->time_to_sleep);
			printf("max_meals     =>[%d]\n", philo->max_meals);
			philo = philo->next;
		}
		
	}
	else
	printf("ayay\n");
}
