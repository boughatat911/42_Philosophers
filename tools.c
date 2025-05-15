#include "philosophers.h"

long	ft_atoi_pro(char *str)
{
	long	sign;
	long	num;

	sign = 1;
	num = 0;
	if (!str || *str == '\0')
		return (2147483648);
	if ((*str == '-' || *str == '+'))
		return (2147483648);
	else if (*str == '-' || *str == '+')
		return (2147483648);
	while (*str >= '0' && *str <= '9')
	{
		num = (num * 10) + (*str - '0');
		if ((num * sign) > 2147483647 || (num * sign) <= 0)
			return (2147483648);
		str++;
	}
	if (*str != '\0')
		return (2147483648);
	return (sign * num);
}

void	ft_lstadd_back(t_philo **lst, t_philo *new)
{
	t_philo	*final;

	if (!new || !lst)
		return ;
	if (*lst == NULL)
	{
		*lst = new;
		return ;
	}
	final = ft_lstlast(*lst);
	final->next = new;
	return ;
}

void	ft_lstclear(t_philo **lst)
{
	t_philo	*n;

	if (!lst)
		return ;
	while (*lst)
	{
		n = (*lst)->next;
		free(*lst);
		*lst = n;
	}
	*lst = NULL;
}

t_philo	*ft_lstlast(t_philo *lst)
{
	t_philo	*new;

	new = lst;
	if (!new)
		return (NULL);
	while (new->next != NULL)
	{
		new = new->next;
	}
	return (new);
}

t_philo	*ft_lstnew(int content)
{
	t_philo	*node;

	node = malloc(sizeof(t_philo));
	if (!node)
		return (NULL);
	node->content = content;
	node->next = NULL;
	return (node);
}

void	ft_lstadd_front(t_philo	**lst, t_philo	*new)
{
	if (lst == NULL || new == NULL)
		return ;
	new->next = *lst;
	*lst = new;
}
