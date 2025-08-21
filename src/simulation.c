#include "philo.h"

int		done_eating(t_philo *philos)
{
	t_data	*data;
	int		i;

	i = 0;
	data = philos->data;
	while (i < data->num_philos)
	{
		pthread_mutex_lock(&philos[i].m_meal);
		if (philos[i].meals_eaten < data->num_meals)
		{
			pthread_mutex_unlock(&philos[i].m_meal);
			return (0);
		}
		pthread_mutex_unlock(&philos[i].m_meal);
		i++;
	}
	pthread_mutex_lock(&data->running);			
	data->is_end = 1;
	pthread_mutex_unlock(&data->running);
	return (1);
}

int	running(t_philo *philos)
{
	t_data	*data;
	int		i;
	long	since_last_meal;

	i = 0;
	data = philos->data;
	while (i < data->num_philos)
	{
		pthread_mutex_lock(&philos[i].m_meal);
		since_last_meal = get_curr_time() - philos[i].last_meal;
		pthread_mutex_unlock(&philos[i].m_meal);
		if (since_last_meal > data->time_to_die)
		{
			pthread_mutex_lock(&data->running);
			data->is_end = 1;
			pthread_mutex_unlock(&data->running);
			action(data, (philos + i)->id, DIED);
			return (0);
		}
		i++;
	}
	if (data->num_meals != -1)
		return (done_eating(philos));
	return (1);
}

int	is_end(t_data *data)
{
	int	end;
	
	pthread_mutex_lock(&data->running);
	end = data->is_end;
	pthread_mutex_unlock(&data->running);
	return (end);
}


void	*routine(void *arg)
{
	t_philo	*philo;
	t_data	*data;

	philo = (t_philo *)(arg);
	data = philo->data;
	pthread_mutex_lock(&philo->m_meal);
	philo->last_meal = get_curr_time();
	pthread_mutex_unlock(&philo->m_meal);
	if (data->num_philos % 2 && philo->id == data->num_philos - 1)
		usleep(700);
	if (philo->id % 2)
		usleep(500);
	while (1)
	{
		if (is_end(data))
			break;
		eating(philo);
		if (is_end(data))
			break;
		sleeping(philo);
		if (is_end(data))
			break;
		action(philo->data, philo->id, THINK);
		//if (data->num_philos % 2 && philo->id != data->num_philos - 1)
		//	usleep(500);
		//if (data->num_philos % 2 && philo->id % 2)
		//	usleep(500);
	}
	return (NULL);
}

void	*monitoring(void *arg)
{
	t_philo	*philos;

	philos = (t_philo *)(arg);
	//usleep(philos->data->time_to_eat);
	while (1)
	{
		usleep(100);
		if (!running(philos))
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
	pthread_join(monitor, NULL);
	i = -1;	
	while (++i < philos->data->num_philos)
		pthread_join(threads[i], NULL);
}
