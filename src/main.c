#include "philo.h"

long int get_curr_time()
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void cleanup(t_data *data, t_philo *philos, pthread_t *threads)
{
    int i;

    // Destroy philosopher meal mutexes
    for (i = 0; i < data->num_philos; i++)
        pthread_mutex_destroy(&philos[i].m_meal);

    // Destroy fork mutexes
    for (i = 0; i < data->num_philos; i++)
        pthread_mutex_destroy(&data->forks[i]);

    // Destroy global running mutex
    pthread_mutex_destroy(&data->running);
    pthread_mutex_destroy(&data->action);

    // Free allocated memory
    free(data->forks);
    free(philos);
    free(threads);
    free(data);
}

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
	simulation(data, philos, threads);
	cleanup(data, philos, threads);
	return (0);
}

