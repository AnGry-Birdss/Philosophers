/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yel-arib <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 08:53:40 by yel-arib          #+#    #+#             */
/*   Updated: 2025/08/30 08:53:43 by yel-arib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_philo
{
	int				id;
	pthread_t		thread;
	pthread_mutex_t	*l_fork;
	pthread_mutex_t	*r_fork;
	long			t_last_meal;
	int				meals_eaten;
	pthread_mutex_t	meals_mutex;
	struct s_data	*data;
}					t_philo;

typedef struct s_data
{
	int				philo_count;
	int				t_to_die;
	int				t_to_eat;
	int				t_to_sleep;
	int				meals_required;
	int				someone_died;
	int				all_started;
	long			t_start;
	pthread_mutex_t	*forks;
	pthread_mutex_t	death_mutex;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	start_mutex;
	t_philo			*philos;
}					t_data;

void				*routine(void *a);
void				*monitor(void *a);
void				sleep_and_think(t_philo *philo);
void				ft_sleep(long ms);
void				ft_print(t_philo *philo, const char *status, int died);
void				set_all_start(t_data *data);
void				set_death(t_data *data);
void				cleaner(t_data *data);
int					eat(t_philo *philo);
int					check_death(t_data *data);
int					error_exit(const char *msg);
int					data_init(t_data *data, int ac, char **av);
int					mutexes_init(t_data *data);
int					philo_init(t_data *data);
int					args_read(const char *s, int *res);
int					check_all_started(t_data *data);
long				get_time(void);

#endif
