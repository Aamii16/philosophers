#include "philo.h"

void	*routine()
{

}

void	simulation(t_philo *philos, pthread_t *threads)
{
	int	i;

	i = -1;
	while (++i < philos->data->num_philos)
		pthread_create(threads + i, routine, NULL);
	i = -1;
	while (++i < philos->data->num_philos)
		pthread_join(threads + i, NULL)

}

