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
    int				t_id;
	pthread_mutex_t	*forks;
	int				meal_count;
	long			last_meal;
} 	t_philo;


typedef struct s_data
{
	pthread_t		*threads;
	int		num_philos;
	int		time_to_die;
	int		time_to_eat;
	int		time_to_sleep;
	int		stop;
}	t_data;