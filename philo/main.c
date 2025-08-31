/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yel-arib <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 08:53:27 by yel-arib          #+#    #+#             */
/*   Updated: 2025/08/30 08:53:29 by yel-arib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	start_simulation(t_data *data)
{
	int			i;
	pthread_t	monitor_thr;

	i = 0;
	while (i < data->philo_count)
	{
		if (pthread_create(&data->philos[i].thread, NULL, routine,
				&data->philos[i]))
			return (1);
		i++;
	}
	data->t_start = get_time();
	set_all_start(data);
	if (pthread_create(&monitor_thr, NULL, monitor, data))
		return (1);
	i = 0;
	while (i < data->philo_count)
		pthread_join(data->philos[i++].thread, NULL);
	pthread_join(monitor_thr, NULL);
	return (0);
}

int	main(int ac, char **av)
{
	t_data	data;

	if (ac != 5 && ac != 6)
		return (1);
	if (data_init(&data, ac, av))
		return (1);
	if (mutexes_init(&data))
	{
		cleaner(&data);
		return (1);
	}
	if (philo_init(&data))
	{
		cleaner(&data);
		return (1);
	}
	start_simulation(&data);
	cleaner(&data);
	return (0);
}
