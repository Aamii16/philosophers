/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/22 04:08:36 by amzahir           #+#    #+#             */
/*   Updated: 2025/08/22 20:47:21 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_atoi(char *str)
{
	int		i;
	long	result;

	result = 0;
	i = 0;
	while (str[i] >= '0' && str[i] <= '9')
	{
		result = result * 10 + (str[i] - '0');
		i++;
	}
	if (str[i] != '\0' || result > INT32_MAX)
		return (-1);
	return ((int)result);
}

int	init_philos(t_philo *philos, t_data *data, pthread_t **threads)
{
	int	i;

	i = 0;
	while (i < data->num_philos)
	{
		philos[i].id = i;
		philos[i].meals_eaten = 0;
		philos[i].last_meal = get_curr_time();
		philos[i].data = data;
		pthread_mutex_init(&philos[i].m_meal, NULL);
		i++;
	}
	*threads = malloc(data->num_philos * sizeof(pthread_t));
	if (!*threads)
		return (0);
	return (1);
}

int	init_data(t_data *data, int ac, char **av)
{
	int	i;

	i = 0;
	data->num_philos = ft_atoi(av[0]);
	data->time_to_die = ft_atoi(av[1]);
	data->time_to_eat = ft_atoi(av[2]);
	data->time_to_sleep = ft_atoi(av[3]);
	if (data->num_philos <= 0 || data->time_to_die <= 0 || \
		data->time_to_eat <= 0 || data->time_to_sleep <= 0)
		return (write(2, "Error: Invalid input string.\n", 30), 0);
	if (ac == 5)
		data->num_meals = ft_atoi(av[4]);
	else
		data->num_meals = -1;
	data->forks = malloc(sizeof(pthread_mutex_t) * data->num_philos);
	while (i < data->num_philos)
	{
		pthread_mutex_init((data->forks + i), NULL);
		i++;
	}
	pthread_mutex_init(&data->running, NULL);
	pthread_mutex_init(&data->action, NULL);
	data->is_end = 0;
	data->start_time = get_curr_time();
	return (1);
}
