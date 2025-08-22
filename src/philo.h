/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/22 04:08:34 by amzahir           #+#    #+#             */
/*   Updated: 2025/08/22 04:23:06 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdbool.h>
# include <stddef.h>
# include <stdint.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <sys/time.h>

typedef struct s_data	t_data;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long			last_meal;
	pthread_mutex_t	m_meal;
	t_data			*data;
}	t_philo;

struct s_data
{
	int					num_philos;
	int					time_to_die;
	int					time_to_eat;
	int					time_to_sleep;
	int					num_meals;
	long				start_time;
	int					is_end;
	pthread_mutex_t		*forks;
	pthread_mutex_t		action;
	pthread_mutex_t		running;
};

typedef enum e_action
{
	FORK,
	EAT,
	SLEEP,
	THINK,
	DIED
}	t_action;

//*******INIT data********/

int		ft_atoi(char *str);
int		init_philos(t_philo *philos, t_data *data, pthread_t **threads);
int		init_data(t_data *data, int ac, char **av);

long	get_curr_time(void);
long	max(long a, long b);

void	eating(t_philo *philo);
void	sleeping(t_philo *philo);
void	take_forks(t_philo *philo, t_data *data, int left, int right);
void	action(t_data *data, int id, t_action action);

int		done_eating(t_philo *philos);
int		running(t_philo *philos);
int		is_end(t_data *data);
void	*routine(void *arg);
void	*monitoring(void *arg);
void	simulation(t_data *data, t_philo *philos, pthread_t *threads);
void	_usleep(int time);

#endif
