#include "philo.h"

int ft_atoi(char *str)
{
	int     i;
	long    result;

	result = 0;
	i = 0;
	while (str[i] >= '0' && str[i] <= '9')
	{
		result = result * 10 + (str[i] - '0');
		i++;
	}
	if (str[i] != '\0' || result > INT32_MAX)
	{
		write(2, "Error: Invalid input string.\n", 30);
		return (-1);
	}
	return ((int)result);
}

void init_philos(t_philo *philos, t_data *data)
{
	int i;

	i = 0;
	while (i < data->num_philos)
	{
		philos[i].id = i + 1;
		philos[i].meals_eaten = 0;
		philos[i].last_meal = get_curr_time();
		philos[i].data = data;
		pthread_mutex_init(&philos[i].m_meal, NULL);
		i++;
	}
}

int	init_data(t_data *data, int ac, char **av)
{
	int i;

	data->num_philos = ft_atoi(av[0]);
	data->time_to_die = ft_atoi(av[1]) * 1000;
	data->time_to_eat = ft_atoi(av[2]) * 1000;
	data->time_to_sleep = ft_atoi(av[3]) * 1000;
	if (data->num_philos <= 0 || data->time_to_die <= 0
		|| data->time_to_eat <= 0 || data->time_to_sleep <= 0)
		return (0);
	if (ac == 6)
		data->num_meals = ft_atoi(av[4]);
	else
	data->num_meals = -1;
	data->forks = malloc(sizeof(pthread_mutex_t) * data->num_philos);
	i = 0;
	while (i < data->num_philos)
	{
		pthread_mutex_init((data->forks + i), NULL);
		i++;
	}
	data->is_end = 0;
	data->start_time = get_curr_time();
	// debug
	printf("Philosophers: %d, Time to die: %d, Time to eat: %d, Time to sleep: %d, Meals per philosopher: %d\n",
		data->num_philos, data->time_to_die, data->time_to_eat, data->time_to_sleep, data->num_meals);
	return (1);
}
