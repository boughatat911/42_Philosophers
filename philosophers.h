#ifndef PHILOSOPHERS_H
#define PHILOSOPHERS_H

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/time.h>

// typedef struct s_philo
// {
// 	int 			content;
// 	int				num_of_philo;
// 	int				time_to_die;
// 	int				time_to_eat;
// 	int				time_to_sleep;
// 	int 			max_meals;
// 	// int 			index;
// 	struct s_philo	*next;
// }	t_philo;

typedef struct s_data {
	int				num_of_philo;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				max_meals;
	long			start_time;
	pthread_mutex_t	*forks;
	pthread_mutex_t print_mutex;
	int				stop_simulation;
}	t_data;

typedef struct s_philo {
	int				id;
	int				meals_eaten;
	long			last_meal;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	t_data		*data;
}	t_philo;

long		ft_atoi_pro(char *str);
void		ft_lstadd_back(t_philo **lst, t_philo *new);
void		ft_lstclear(t_philo **lst);
t_philo		*ft_lstlast(t_philo *lst);
t_philo		*ft_lstnew(int content);
void		ft_lstadd_front(t_philo	**lst, t_philo	*new);

#endif