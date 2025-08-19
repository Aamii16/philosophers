#include "philo.h"

long int get_curr_time()
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	action(t_data *data, int id, t_action action)
{
	long	curr_time;
	pthread_mutex_lock(&data->action);
	curr_time = get_curr_time() - data->start_time;
	if (action == FORK)
		printf("%lld %d has taken a fork\n", curr_time, id + 1);
	if (action == EAT)
		printf("%lld %d is eating\n", curr_time, id + 1);
	if (action == SLEEP)
		printf("%lld %d is sleeping\n", curr_time, id + 1);
	if (action == THINK)
		printf("%lld %d is thinking\n", curr_time , id + 1);
	if (action == DIED)
		printf("%lld %d died\n", curr_time, id + 1);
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
	pthread_mutex_lock(&data->runing);
	philo->last_meal = get_curr_time();
	pthread_mutex_unlock(&data->runing);
	action(data, philo->id, EAT);
	sleep(data->time_to_eat);
	pthread_mutex_unlock(data->forks + philo->id);
	if (philo->id != data->num_philos - 1)
		pthread_mutex_unlock(data->forks + philo->id + 1);
	else
		pthread_mutex_unlock(data->forks);
	if (data->num_meals != -1)
	{
		pthread_mutex_lock(&data->runing);
		philo->meals_eaten++;
		pthread_mutex_unlock(&data->runing);
	}
	else
		philo->meals_eaten++;
}

void	sleeping(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	action(data, philo->id, SLEEP);
	sleep(data->time_to_sleep);
}
