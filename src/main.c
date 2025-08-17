#include "philo.h"


int main(int ac, char **av)
{
	t_philo	*philos;
	t_data	*data;
	pthread_t	*threads;

	data = malloc(sizeof(t_data));
	if (!data)
		return (1);
	if(!init_data(data, ac - 1, av + 1))
		return(1);
	philos = malloc(data->num_philos * sizeof(t_philo));
	if (!philos)
	{
		free(data);
		return (1);
	}
	init_philos(philos, data);

	threads = malloc(data->num_philos * sizeof(pthread_t));
	if (!threads)
	{
		free(philos);
		free(data);
		return (1);
	}
	return (0);
}

