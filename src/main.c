#include "src/philosophers.h"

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
