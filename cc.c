#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/time.h>

// long get_time(void)
// {
// 	struct timeval	tv;
// 	gettimeofday(&tv, NULL);
// 	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
// }
long get_time(void)
{
	struct timeval	tv;
	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}


int main()
{
    long now = get_time();

    printf("1 =>[%ld]", now);
    // printf("2 =>[%d]",);
}