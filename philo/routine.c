/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yel-arib <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 08:53:50 by yel-arib          #+#    #+#             */
/*   Updated: 2025/08/30 08:53:54 by yel-arib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	wait_for_start(t_data *data)
{
	while (!check_all_started(data))
		ft_sleep(1);
}

static void	t_philo_init(t_philo *philo)
{
	pthread_mutex_lock(&philo->meals_mutex);
	philo->t_last_meal = philo->data->t_start;
	pthread_mutex_unlock(&philo->meals_mutex);
}

static void	force_start(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	if (data->philo_count > 1)
	{
		if (philo->id % 2)
			ft_sleep(1);
		else if (data->t_to_eat > 10)
			ft_sleep(data->t_to_eat / 10);
	}
}

static int	check_all_finished(t_philo *philo)
{
	int	finished;

	if (philo->data->meals_required <= 0)
		return (0);
	pthread_mutex_lock(&philo->meals_mutex);
	finished = (philo->meals_eaten >= philo->data->meals_required);
	pthread_mutex_unlock(&philo->meals_mutex);
	return (finished);
}

void	*routine(void *a)
{
	t_philo	*philo;

	philo = (t_philo *)a;
	wait_for_start(philo->data);
	t_philo_init(philo);
	force_start(philo);
	while (!check_death(philo->data))
	{
		if (!eat(philo))
			break ;
		if (check_all_finished(philo))
			break ;
		if (!check_death(philo->data))
			sleep_and_think(philo);
	}
	return (NULL);
}
