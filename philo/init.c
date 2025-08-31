/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yel-arib <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 08:53:20 by yel-arib          #+#    #+#             */
/*   Updated: 2025/08/30 08:53:21 by yel-arib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	input(int ac, char **av, t_data *data)
{
	if (args_read(av[1], &data->philo_count) || data->philo_count < 1)
		return (printf("Invalid Input"), 1);
	if (args_read(av[2], &data->t_to_die) || data->t_to_die < 0)
		return (printf("Invalid Input"), 1);
	if (args_read(av[3], &data->t_to_eat) || data->t_to_eat < 0)
		return (printf("Invalid Input"), 1);
	if (args_read(av[4], &data->t_to_sleep) || data->t_to_sleep < 0)
		return (printf("Invalid Input"), 1);
	if (ac == 6)
	{
		if (args_read(av[5], &data->meals_required)
			|| data->meals_required <= 0)
			return (printf("Invalid Input"), 1);
	}
	else
		data->meals_required = -1;
	return (0);
}

int	data_init(t_data *data, int ac, char **av)
{
	memset(data, 0, sizeof(t_data));
	if (input(ac, av, data))
		return (1);
	data->someone_died = 0;
	data->all_started = 0;
	data->t_start = 0;
	return (0);
}

int	mutexes_init(t_data *data)
{
	int	i;

	data->forks = malloc(sizeof(pthread_mutex_t) * data->philo_count);
	if (!data->forks)
		return (1);
	if (pthread_mutex_init(&data->death_mutex, NULL))
		return (1);
	if (pthread_mutex_init(&data->print_mutex, NULL))
		return (1);
	if (pthread_mutex_init(&data->start_mutex, NULL))
		return (1);
	i = 0;
	while (i < data->philo_count)
	{
		if (pthread_mutex_init(&data->forks[i], NULL))
			return (1);
		i++;
	}
	return (0);
}

int	philo_init(t_data *data)
{
	int	i;

	data->philos = malloc(sizeof(t_philo) * data->philo_count);
	if (!data->philos)
		return (1);
	i = 0;
	while (i < data->philo_count)
	{
		data->philos[i].id = i + 1;
		data->philos[i].meals_eaten = 0;
		data->philos[i].t_last_meal = 0;
		data->philos[i].data = data;
		if (pthread_mutex_init(&data->philos[i].meals_mutex, NULL))
			return (1);
		data->philos[i].l_fork = &data->forks[i];
		data->philos[i].r_fork = &data->forks[(i + 1) % data->philo_count];
		i++;
	}
	return (0);
}
