long	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}
void	ft_usleep(long time)
{
	long	start = get_time();
	while (get_time() - start < time)
		usleep(100);
}
int	error_exit(char *msg)
{
	printf("Error: %s\n", msg);
	return (1);
}