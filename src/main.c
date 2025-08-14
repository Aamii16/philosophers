#include "philo.h"



int ft_atoi(char *str)
{
	int     i;
	long    result;

	i = 0;
	if (!str || !*str)
	{
		write(2, "Error: Invalid input string.\n", 30);
		return (-1);
	}
	result = 0;
	while (str[i] >= '0' && str[i] <= '9')
	{
		result = result * 10 + (str[i] - '0');
		i++;
	}
	if (str[i] != '\0' || result > INT_MAX)
	{
		write(2, "Error: Invalid input string.\n", 30);
		return (-1);
	}
	return ((int)result);
}

void init_philos(t_philo **philos, int count)
{
	int i;

	i = 0;
	while (i < count)
	{
		(*philos)[i].t_id = i + 1;
		(*philos)[i].meal_count = 0;
		(*philos)[i].last_meal = 0;
		pthread_mutex_init(&(*philos)[i].forks[i], NULL);
	}
}

int	init_data(t_data *data, int ac, char **av)
{
	data->num_philos = ft_atoi(av[0]);
	data->time_to_die = ft_atoi(av[1]);
	data->time_to_eat = ft_atoi(av[2]);
	data->time_to_sleep = ft_atoi(av[3]);
	if (data->num_philos == -1 || data->time_to_die == -1 ||
	    data->time_to_eat == -1 || data->time_to_sleep == -1)
		return (-1);
	if (ac == 5)
		data->num_meals = ft_atoi(av[4]);
	else
		data->num_meals = -1; // No limit on meals
	data->start_time = 0; // Initialize start time
	data->threads = malloc(data->num_philos * sizeof(pthread_t));
	if (!data->threads)
	{
		write(2, "Error: Memory allocation failed.\n", 34);
		return (-1);
	}
	return (0);
}

int main(int ac, char **av)
{
	t_philo	**philos;

	if (ac < 5 || ac > 6)
	{
		write(2, "Error: Invalid number of arguments.\n", 36);
		return 1;
	}
	ac--;
	philos = malloc(ac * sizeof(t_philo));
	init_philos(&philos, ac, av + 1);

	printf("Philosopher ID: %d\n", philo.t_id);
	return 0;
}