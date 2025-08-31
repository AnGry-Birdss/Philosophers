/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yel-arib <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 08:53:33 by yel-arib          #+#    #+#             */
/*   Updated: 2025/08/30 08:53:35 by yel-arib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	philo_died(t_data *data, int i)
{
	long	current_time;
	long	last_meal;
	long	t_since_l_meal;

	current_time = get_time();
	pthread_mutex_lock(&data->philos[i].meals_mutex);
	last_meal = data->philos[i].t_last_meal;
	if (last_meal == 0)
		last_meal = data->t_start;
	t_since_l_meal = current_time - last_meal;
	pthread_mutex_unlock(&data->philos[i].meals_mutex);
	if (t_since_l_meal >= data->t_to_die)
	{
		set_death(data);
		ft_print(&data->philos[i], "died", 1);
		return (1);
	}
	return (0);
}

static int	all_ate(t_data *data)
{
	int	i;
	int	finished;

	if (data->meals_required <= 0)
		return (0);
	finished = 0;
	i = 0;
	while (i < data->philo_count)
	{
		pthread_mutex_lock(&data->philos[i].meals_mutex);
		if (data->philos[i].meals_eaten >= data->meals_required)
			finished++;
		pthread_mutex_unlock(&data->philos[i].meals_mutex);
		i++;
	}
	return (finished == data->philo_count);
}

int	check_death(t_data *data)
{
	int	is_dead;

	pthread_mutex_lock(&data->death_mutex);
	is_dead = data->someone_died;
	pthread_mutex_unlock(&data->death_mutex);
	return (is_dead);
}

void	set_death(t_data *data)
{
	pthread_mutex_lock(&data->death_mutex);
	data->someone_died = 1;
	pthread_mutex_unlock(&data->death_mutex);
}

void	*monitor(void *a)
{
	t_data	*data;
	int		i;

	data = (t_data *)a;
	while (!check_all_started(data))
		ft_sleep(1);
	while (!check_death(data))
	{
		i = 0;
		while (i < data->philo_count && !check_death(data))
		{
			if (philo_died(data, i))
				return (NULL);
			i++;
		}
		if (all_ate(data))
		{
			set_death(data);
			return (NULL);
		}
		ft_sleep(1);
	}
	return (NULL);
}
