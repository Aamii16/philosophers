#include "philo.h"

int		done_eating(t_philo *philos)
{
	t_data	*data;
	int		i;
	int		last_meal;

	data = philos->data;
	while (i < data->num_philos)
	{
		pthread_mutex_lock(&data->runing);
		if (philos->meals_eaten < data->num_meals)
		{
			data->is_end = 1;
			pthread_mutex_unlock(&data->runing);
			return (1);
		}
		pthread_mutex_unlock(&data->runing);
		i++;
	}
	return (0);
}

int	runing(t_philo *philos)
{
	t_data	*data;
	int		i;
	int		last_meal;

	data = philos->data;
	while (i < data->num_philos)
	{
		last_meal = get_curr_time() - philos->last_meal;
		pthread_mutex_lock(&data->runing);
		if (data->time_to_die >= philos->last_meal)
		{
			data->is_end = 1;
			pthread_mutex_unlock(&data->runing);
			action(data, (philos + i)->id, DIED);
			return (0);
		}
		pthread_mutex_unlock(&data->runing);
	}
	if (data->num_meals != -1)
		return (done_eating(philos));
	return (1);
}

void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)(arg);
	philo->last_meal = get_curr_time();
	while (1)
	{
		if (!runing(philo))
			break;
		eating(philo);
		if (!runing(philo))
			break;
		sleeping(philo);
		if (!runing(philo))
			break;
		action(philo->data, philo->id, THINK);
	}
	return (NULL);
}

void	*monitoring(void *arg)
{
	t_philo	*philos;
	t_data *data;

	philos = (t_philo *)(arg);
	data = philos->data;
	while (1)
	{
		usleep(100);
		if (!runing(philos))
			break ;
	}
	return (NULL);
}

void	simulation(t_data *data, t_philo *philos, pthread_t *threads)
{
	pthread_t	monitor;
	int			i;

	i = -1;
	data->start_time = get_curr_time();
	while (++i < philos->data->num_philos)
		pthread_create(threads + i, NULL, &routine, philos + i);
	pthread_create(&monitor, NULL, &monitoring, philos);
	i = -1;	
	while (++i < philos->data->num_philos)
		pthread_join(threads[i], NULL);
	pthread_join(monitor, NULL);
}

