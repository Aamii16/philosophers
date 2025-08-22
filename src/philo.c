/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/22 04:08:22 by amzahir           #+#    #+#             */
/*   Updated: 2025/08/22 04:24:23 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	cleanup(t_data *data, t_philo *philos, pthread_t *threads)
{
	int	i;

	i = 0;
	while (i < data->num_philos)
	{
		pthread_mutex_destroy(&philos[i].m_meal);
		i++;
	}
	i = 0;
	while (i < data->num_philos)
	{
		pthread_mutex_destroy(&data->forks[i]);
		i++;
	}
	pthread_mutex_destroy(&data->running);
	pthread_mutex_destroy(&data->action);
	free(data->forks);
	free(philos);
	if (threads)
		free(threads);
	free(data);
}

int	main(int ac, char **av)
{
	t_philo		*philos;
	t_data		*data;
	pthread_t	*threads;

	data = malloc(sizeof(t_data));
	if (!data || ac < 4 || ac > 5)
		return (printf("Error: Invalid arguments.\n"), 1);
	if (!init_data(data, ac - 1, av + 1))
		return (1);
	philos = malloc(data->num_philos * sizeof(t_philo));
	if (!philos)
	{
		free(data);
		return (1);
	}
	if (init_philos(philos, data, &threads))
		simulation(data, philos, threads);
	cleanup(data, philos, threads);
	return (0);
}
