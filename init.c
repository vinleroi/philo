/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aahadji <aahadji@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 12:00:00 by aahadji           #+#    #+#             */
/*   Updated: 2025/11/11 21:13:22 by aahadji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	init_mutexes(t_data *data)
{
	int	i;

	data->forks = malloc(sizeof(pthread_mutex_t) * data->nb_philos);
	if (!data->forks)
		return (0);
	i = 0;
	while (i < data->nb_philos)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
			return (0);
		i++;
	}
	if (pthread_mutex_init(&data->print_mutex, NULL) != 0)
		return (0);
	if (pthread_mutex_init(&data->death_mutex, NULL) != 0)
		return (0);
	if (pthread_mutex_init(&data->eat_check_mutex, NULL) != 0)
		return (0);
	return (1);
}

static void	init_philo_data(t_philo *philo, int id, t_data *data)
{
	philo->id = id;
	philo->meals_eaten = 0;
	philo->last_meal = get_time();
	philo->data = data;
	philo->left_fork = &data->forks[id - 1];
	if (id == data->nb_philos)
		philo->right_fork = &data->forks[0];
	else
		philo->right_fork = &data->forks[id];
}

t_philo	*init_philosophers(t_data *data)
{
	t_philo	*philos;
	int		i;

	data->finished_eating = 0;
	data->someone_died = 0;
	data->start_time = get_time();
	if (!init_mutexes(data))
	{
		ft_error("Failed to initialize mutexes");
		return (NULL);
	}
	philos = malloc(sizeof(t_philo) * data->nb_philos);
	if (!philos)
	{
		ft_error("Failed to allocate memory for philosophers");
		return (NULL);
	}
	i = 0;
	while (i < data->nb_philos)
	{
		init_philo_data(&philos[i], i + 1, data);
		i++;
	}
	return (philos);
}

static int	start_threads(t_data *data, t_philo *philos,
	pthread_t *monitor_thread)
{
	int	i;

	i = 0;
	while (i < data->nb_philos)
	{
		if (pthread_create(&philos[i].thread, NULL,
				philosopher_routine, &philos[i]) != 0)
		{
			ft_error("Failed to create philosopher thread");
			return (0);
		}
		i++;
	}
	if (pthread_create(monitor_thread, NULL, monitor_routine, philos) != 0)
	{
		ft_error("Failed to create monitor thread");
		return (0);
	}
	return (1);
}

void	runtime(t_data *data, t_philo *philos)
{
	pthread_t	monitor_thread;
	int			i;

	if (!start_threads(data, philos, &monitor_thread))
		return ;
	i = 0;
	while (i < data->nb_philos)
	{
		pthread_join(philos[i].thread, NULL);
		i++;
	}
	pthread_join(monitor_thread, NULL);
}
