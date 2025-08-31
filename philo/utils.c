/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yel-arib <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 08:54:29 by yel-arib          #+#    #+#             */
/*   Updated: 2025/08/30 08:54:32 by yel-arib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	args_read(const char *s, int *res)
{
	long	n;
	int		i;

	n = 0;
	i = 0;
	while (s[i] == 32 || (s[i] >= 9 && s[i] <= 13))
		i++;
	if (s[i] == '+')
		i++;
	if (!s[i])
		return (1);
	while (s[i])
	{
		if (s[i] < 48 || s[i] > 57)
			return (1);
		n = n * 10 + (s[i++] - 48);
		if (n > 2147483647)
			return (1);
	}
	*res = (int)n;
	return (0);
}

long	get_time(void)
{
	struct timeval	t_val;

	gettimeofday(&t_val, NULL);
	return ((t_val.tv_sec * 1000) + (t_val.tv_usec / 1000));
}

void	ft_sleep(long ms)
{
	long	start_time;
	long	elapsed;
	long	remaining;

	start_time = get_time();
	while (1)
	{
		elapsed = get_time() - start_time;
		remaining = ms - elapsed;
		if (remaining <= 0)
			break ;
		if (remaining > 10)
			usleep(1000);
		else
			usleep(remaining * 1000);
	}
}

void	ft_print(t_philo *philo, const char *status, int died)
{
	long	timestamp;

	pthread_mutex_lock(&philo->data->print_mutex);
	if (!check_death(philo->data) || died)
	{
		timestamp = get_time() - philo->data->t_start;
		printf("%ld %d %s\n", timestamp, philo->id, status);
	}
	pthread_mutex_unlock(&philo->data->print_mutex);
}

int	error_exit(const char *msg)
{
	printf("%s\n", msg);
	return (1);
}
