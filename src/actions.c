/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/22 04:09:47 by amzahir           #+#    #+#             */
/*   Updated: 2025/08/22 20:12:43 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	action(t_data *data, int id, t_action action)
{
	long	curr_time;
	int		end;

	pthread_mutex_lock(&data->action);
	curr_time = get_curr_time() - data->start_time;
	pthread_mutex_lock(&data->running);
	end = data->is_end;
	pthread_mutex_unlock(&data->running);
	if (!end && action == FORK)
		printf("%ld %d has taken a fork\n", curr_time, id + 1);
	if (!end && action == EAT)
		printf("%ld %d is eating\n", curr_time, id + 1);
	if (!end && action == SLEEP)
		printf("%ld %d is sleeping\n", curr_time, id + 1);
	if (!end && action == THINK)
		printf("%ld %d is thinking\n", curr_time, id + 1);
	if (action == DIED)
		printf("%ld %d died\n", curr_time, id + 1);
	pthread_mutex_unlock(&data->action);
}

void	take_forks(t_philo *philo, t_data *data, int left, int right)
{
	if (philo->id % 2)
	{
		pthread_mutex_lock(data->forks + left);
		action(data, philo->id, FORK);
		pthread_mutex_lock(data->forks + right);
		action(data, philo->id, FORK);
	}
	else
	{
		pthread_mutex_lock(data->forks + right);
		action(data, philo->id, FORK);
		pthread_mutex_lock(data->forks + left);
		action(data, philo->id, FORK);
	}
}

void	eating(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	if (philo->id != data->num_philos - 1)
		take_forks(philo, data, philo->id, philo->id + 1);
	else
		take_forks(philo, data, philo->id, 0);
	pthread_mutex_lock(&philo->m_meal);
	philo->last_meal = get_curr_time();
	pthread_mutex_unlock(&philo->m_meal);
	action(data, philo->id, EAT);
	_usleep(data->time_to_eat);
	pthread_mutex_unlock(data->forks + philo->id);
	if (philo->id != data->num_philos - 1)
		pthread_mutex_unlock(data->forks + philo->id + 1);
	else
		pthread_mutex_unlock(data->forks);
	if (data->num_meals != -1)
	{
		pthread_mutex_lock(&philo->m_meal);
		philo->meals_eaten++;
		pthread_mutex_unlock(&philo->m_meal);
	}
	else
		philo->meals_eaten++;
}

void	sleeping(t_philo *philo)
{
	t_data	*data;
	long	time;

	data = philo->data;
	if (data->num_philos % 2)
	{
		pthread_mutex_lock(&philo->m_meal);
		time = max((philo->data->time_to_die - (get_curr_time() \
			- philo->last_meal)), philo->data->time_to_sleep);
		pthread_mutex_unlock(&philo->m_meal);
		_usleep(time);
	}
	else
		_usleep(data->time_to_sleep);
}
