/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yel-arib <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 08:54:17 by yel-arib          #+#    #+#             */
/*   Updated: 2025/08/30 08:54:22 by yel-arib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	fork_lock(t_philo *philo, pthread_mutex_t *first,
	pthread_mutex_t *second)
{
	pthread_mutex_lock(first);
	if (check_death(philo->data))
	{
		pthread_mutex_unlock(first);
		return (0);
	}
	ft_print(philo, "has taken a fork", 0);
	if (philo->data->philo_count == 1)
	{
		pthread_mutex_unlock(first);
		return (0);
	}
	pthread_mutex_lock(second);
	if (check_death(philo->data))
	{
		pthread_mutex_unlock(second);
		pthread_mutex_unlock(first);
		return (0);
	}
	ft_print(philo, "has taken a fork", 0);
	return (1);
}

static int	fork_supply(t_philo *philo)
{
	pthread_mutex_t	*first;
	pthread_mutex_t	*second;

	if (check_death(philo->data))
		return (0);
	if (philo->l_fork < philo->r_fork)
	{
		first = philo->l_fork;
		second = philo->r_fork;
	}
	else
	{
		first = philo->r_fork;
		second = philo->l_fork;
	}
	return (fork_lock(philo, first, second));
}

static void	forks_tracking(t_philo *philo)
{
	if (philo->l_fork < philo->r_fork)
	{
		pthread_mutex_unlock(philo->r_fork);
		pthread_mutex_unlock(philo->l_fork);
	}
	else
	{
		pthread_mutex_unlock(philo->l_fork);
		pthread_mutex_unlock(philo->r_fork);
	}
}

int	eat(t_philo *philo)
{
	long	start_time;

	if (!fork_supply(philo))
		return (0);
	start_time = get_time();
	pthread_mutex_lock(&philo->meals_mutex);
	philo->t_last_meal = start_time;
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->meals_mutex);
	ft_print(philo, "is eating", 0);
	ft_sleep(philo->data->t_to_eat);
	forks_tracking(philo);
	return (1);
}

void	sleep_and_think(t_philo *philo)
{
	ft_print(philo, "is sleeping", 0);
	ft_sleep(philo->data->t_to_sleep);
	ft_print(philo, "is thinking", 0);
	if (philo->data->philo_count % 2 && philo->data->t_to_eat > 10)
		ft_sleep(philo->data->t_to_eat / 10);
}
