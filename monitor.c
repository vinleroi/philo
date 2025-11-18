/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aahadji <aahadji@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 00:00:00 by aahadji           #+#    #+#             */
/*   Updated: 2025/11/18 12:28:01 by aahadji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	check_death(t_data *data, t_philo *philos)
{
	int		i;
	long	current_time;

	i = 0;
	while (i < data->nb_philos)
	{
		pthread_mutex_lock(&data->eat_check_mutex);
		current_time = get_time();
		if (current_time - philos[i].last_meal > data->time_to_die)
		{
			pthread_mutex_unlock(&data->eat_check_mutex);
			pthread_mutex_lock(&data->death_mutex);
			data->someone_died = 1;
			pthread_mutex_unlock(&data->death_mutex);
			pthread_mutex_lock(&data->print_mutex);
			current_time = get_time() - data->start_time;
			printf("%ld %d died\n", current_time, philos[i].id);
			pthread_mutex_unlock(&data->print_mutex);
			return (1);
		}
		pthread_mutex_unlock(&data->eat_check_mutex);
		i++;
	}
	return (0);
}

int	check_all_eaten(t_data *data, t_philo *philos)
{
	int	i;
	int	finished_count;

	if (data->must_eat == -1)
		return (0);
	finished_count = 0;
	i = 0;
	while (i < data->nb_philos)
	{
		pthread_mutex_lock(&data->eat_check_mutex);
		if (philos[i].meals_eaten >= data->must_eat)
			finished_count++;
		pthread_mutex_unlock(&data->eat_check_mutex);
		i++;
	}
	if (finished_count == data->nb_philos)
	{
		pthread_mutex_lock(&data->death_mutex);
		data->someone_died = 1;
		pthread_mutex_unlock(&data->death_mutex);
		return (1);
	}
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_philo	*philos;
	t_data	*data;
	int		should_stop;

	philos = (t_philo *)arg;
	data = philos[0].data;
	should_stop = 0;
	while (!should_stop)
	{
		should_stop = check_death(data, philos)
			|| check_all_eaten(data, philos);
		if (!should_stop)
			usleep(1000);
	}
	return (NULL);
}
