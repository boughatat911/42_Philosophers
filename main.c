#include "philosophers.h"

int	main(int ac, char **av)
{
	t_data	*data;

	if (ac != 5 && ac != 6)
		return (printf("Error: wrong number of arguments\n"), 1);
	data = malloc(sizeof(t_data));
	if (!data)
		return (printf("Error: memory allocation failed\n"), 1);
	if (parse(av, data))
	{
		free(data);
		return (printf("Error: invalid arguments\n"), 1);
	}
	if (create_mutex(data))
	{
		free(data);
		return (printf("Error: mutex creation failed\n"), 1);
	}
	start_threads(data);
	monitor_philos(data);
	cleanup(data);
	return (0);
} 