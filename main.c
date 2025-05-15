#include "philosophers.h"

int main(int ac, char **av)
{
    int i;
    int  num;
	t_philo *philo = NULL;
	i = 1;
    if (ac >= 5 && ac <= 6)
	{
		while(av[i])
		{
			num = ft_atoi_pro(av[i]);
			if (num > 0 && num <= 2147483647)
				ft_lstadd_back(&philo, ft_lstnew(num));
			else
				printf("Error\n"), exit(0);
			i++;
		}
		while (philo)
		{
			printf("[%d]\n", philo->content);
			philo = philo->next;
		}
		
	}
	else
	printf("ayay\n");
}
