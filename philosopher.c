/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aahadji <aahadji@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 13:45:46 by aahadji           #+#    #+#             */
/*   Updated: 2025/11/18 15:30:44 by aahadji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	should_stop(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->death_mutex);
	if (philo->data->someone_died)
	{
		pthread_mutex_unlock(&philo->data->death_mutex);
		return (1);
	}
	pthread_mutex_unlock(&philo->data->death_mutex);
	pthread_mutex_lock(&philo->data->eat_check_mutex);
	if (philo->data->must_eat != -1
		&& philo->meals_eaten >= philo->data->must_eat)
	{
		pthread_mutex_unlock(&philo->data->eat_check_mutex);
		return (1);
	}
	pthread_mutex_unlock(&philo->data->eat_check_mutex);
	return (0);
}

void	*philosopher_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->id % 2 == 0)
		usleep(1000);
	if (philo->data->nb_philos == 1)
	{
		pthread_mutex_lock(philo->right_fork);
		print_message(philo, "has taken a fork");
		return (NULL);
	}
	while (!should_stop(philo))
	{
		take_forks(philo);
		eat(philo);
		leave_forks(philo);
		if (!should_stop(philo))
		{
			sleep_philo(philo);
			think(philo);
		}
	}
	return (NULL);
}
