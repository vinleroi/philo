/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_suite.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aahadji <aahadji@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 21:03:42 by aahadji           #+#    #+#             */
/*   Updated: 2025/11/18 12:31:47 by aahadji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_message(t_philo *philo, char *message)
{
	long	current_time;

	pthread_mutex_lock(&philo->data->print_mutex);
	pthread_mutex_lock(&philo->data->death_mutex);
	if (!philo->data->someone_died)
	{
		current_time = get_time() - philo->data->start_time;
		printf("%ld %d %s\n", current_time, philo->id, message);
	}
	pthread_mutex_unlock(&philo->data->death_mutex);
	pthread_mutex_unlock(&philo->data->print_mutex);
}

void	safe_sleep(long time_ms)
{
	long	start_time;
	long	current_time;

	start_time = get_time();
	current_time = start_time;
	while (current_time - start_time < time_ms)
	{
		usleep(100);
		current_time = get_time();
	}
}

static void	destroy_mutexes(t_data *data)
{
	int	i;

	if (data->forks)
	{
		i = 0;
		while (i < data->nb_philos)
		{
			pthread_mutex_destroy(&data->forks[i]);
			i++;
		}
		free(data->forks);
	}
	pthread_mutex_destroy(&data->print_mutex);
	pthread_mutex_destroy(&data->death_mutex);
	pthread_mutex_destroy(&data->eat_check_mutex);
}

void	cleanup(t_data *data, t_philo *philos)
{
	destroy_mutexes(data);
	free(philos);
}
