#include "philo.h"

void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)(arg);
	philo->last_meal = get_time();
	while(1)
	{
		eating(philo);
		sleeping(philo);
		thinking(philo);
		if(!runing(philo))
			break ;
	}
	return (NULL);
}

void	*monitoring(void *arg)
{
	t_philo	*philos;
	t_data *data;

	philos = (t_philo *)(arg);
	while (1)
	{
		usleep(100);
		if (is_over(philos))
			break ;
	}
	return (NULL);
}

void	simulation(t_data *data, t_philo *philos, pthread_t *threads)
{
	pthread_t	monitor;
	int			i;

	i = -1;
	while (++i < philos->data->num_philos)
		pthread_create(threads + i, NULL, &routine, philos + i);
	pthread_create(&monitor, NULL, &monitoring, philos);
	i = -1;
	while (++i < philos->data->num_philos)
		pthread_join(threads[i], NULL);
	pthread_join(monitor, NULL);

}

