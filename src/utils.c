/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/22 04:08:24 by amzahir           #+#    #+#             */
/*   Updated: 2025/08/22 04:22:17 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	max(long a, long b)
{
	if (a > b)
		return (a);
	return (b);
}

long	get_curr_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	_usleep(int time)
{
	long	start;
	long	now;
	long	diff;

	start = get_curr_time();
	now = start;
	diff = 0;
	while (diff < time)
	{
		usleep(100);
		now = get_curr_time();
		diff = now - start;
	}
}

int	is_end(t_data *data)
{
	int	end;

	pthread_mutex_lock(&data->running);
	end = data->is_end;
	pthread_mutex_unlock(&data->running);
	return (end);
}
