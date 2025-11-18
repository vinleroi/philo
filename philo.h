/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aahadji <aahadji@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 17:56:56 by aahadji           #+#    #+#             */
/*   Updated: 2025/07/24 19:32:40 by aahadji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <sys/time.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <string.h>
# include <limits.h>

typedef struct s_data
{
	int				nb_philos;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				must_eat;
	int				finished_eating;
	int				someone_died;
	long			start_time;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	death_mutex;
	pthread_mutex_t	eat_check_mutex;
}	t_data;

typedef struct s_philo
{
	int				id;
	long			last_meal;
	int				meals_eaten;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	t_data			*data;
}	t_philo;

void	take_forks(t_philo *philo);
void	eat(t_philo *philo);
void	sleep_philo(t_philo *philo);
void	think(t_philo *philo);
void	leave_forks(t_philo *philo);
void	*philosopher_routine(void *arg);
int		parse_arguments(int argc, char **argv, t_data *data);
t_philo	*init_philosophers(t_data *data);
void	runtime(t_data *data, t_philo *philos);
void	cleanup(t_data *data, t_philo *philos);
void	*monitor_routine(void *arg);
int		check_death(t_data *data, t_philo *philos);
int		check_all_eaten(t_data *data, t_philo *philos);
void	ft_error(const char *msg);
void	ft_putstr_fd(const char *s, int fd);
long	get_time(void);
void	print_message(t_philo *philo, char *message);
void	safe_sleep(long time_ms);
int		ft_atoi(const char *str);

#endif