/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleaner.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yel-arib <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 08:53:09 by yel-arib          #+#    #+#             */
/*   Updated: 2025/08/30 08:53:14 by yel-arib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	check_all_started(t_data *data)
{
	int	started;

	pthread_mutex_lock(&data->start_mutex);
	started = data->all_started;
	pthread_mutex_unlock(&data->start_mutex);
	return (started);
}

void	set_all_start(t_data *data)
{
	pthread_mutex_lock(&data->start_mutex);
	data->all_started = 1;
	pthread_mutex_unlock(&data->start_mutex);
}

static void	mutex_destroy(t_data *data)
{
	int	i;

	if (data->forks)
	{
		i = 0;
		while (i < data->philo_count)
			pthread_mutex_destroy(&data->forks[i++]);
	}
	if (data->philos)
	{
		i = 0;
		while (i < data->philo_count)
			pthread_mutex_destroy(&data->philos[i++].meals_mutex);
	}
	pthread_mutex_destroy(&data->death_mutex);
	pthread_mutex_destroy(&data->print_mutex);
	pthread_mutex_destroy(&data->start_mutex);
}

void	cleaner(t_data *data)
{
	mutex_destroy(data);
	if (data->forks)
		free(data->forks);
	if (data->philos)
		free(data->philos);
}
