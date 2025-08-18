#include "philo.h"

void	action(t_data *data, int id, t_action action)
{

}

int	is_over(t_philo *philos)
{
	int	i;

	i = 0;
	while (i < philos->data->num_philos)
	{
		if(is_dead(philos + i ))
		{
			//sh7aja
			return (1);
		}

	}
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
	if (philo->id != data->num_philos)
		take_forks(philo, data, philo->id, philo->id + 1);		
	else
		take_forks(philo, data, philo->id, philo->data->num_philos);		
}