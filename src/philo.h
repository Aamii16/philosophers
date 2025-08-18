#include <pthread.h>
#include <semaphore.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct s_philo
{
    int				id;
	int				meals_eaten;
	long			last_meal;
	t_data			*data;
} 	t_philo;


typedef struct s_data
{
	pthread_mutex_t		*forks;
	int		num_philos;
	int		time_to_die;
	int		time_to_eat;
	int		time_to_sleep;
	int		num_meals;
	int		is_end;
}	t_data;

typedef enum e_action
{
	FORK,
	EAT,
	SLEEP,
	THINK,
	DIED
}	t_action;


//*******INIT data********/

int ft_atoi(char *str);
void init_philos(t_philo *philos, t_data *data);
int	init_data(t_data *data, int ac, char **av);
