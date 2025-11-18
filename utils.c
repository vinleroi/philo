/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aahadji <aahadji@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 17:12:31 by aahadji           #+#    #+#             */
/*   Updated: 2025/11/11 21:03:51 by aahadji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_error(const char *msg)
{
	if (msg)
	{
		ft_putstr_fd(msg, STDERR_FILENO);
		ft_putstr_fd("\n", STDERR_FILENO);
	}
	else
	{
		ft_putstr_fd("An error occurred\n", STDERR_FILENO);
	}
	exit(EXIT_FAILURE);
}

void	ft_putstr_fd(const char *s, int fd)
{
	if (!s)
		return ;
	while (*s)
	{
		if (write(fd, s, 1) == -1)
			return ;
		s++;
	}
}

static int	ft_is_overflow(long result, int next_digit, int sign)
{
	if (sign == 1 && result > (LONG_MAX - next_digit) / 10)
		return (-1);
	if (sign == -1 && result > (LONG_MAX - next_digit) / 10)
		return (0);
	return (1);
}

int	ft_atoi(const char *str)
{
	long long	result;
	int			i;
	int			sign;

	i = 0;
	result = 0;
	sign = 1;
	while (str[i] && ((str[i] >= 9 && str[i] <= 13) || str[i] == 32))
	{
		i++;
	}
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i] && (str[i] >= '0' && str[i] <= '9'))
	{
		if (ft_is_overflow(result, str[i], sign) != 1)
			return (ft_is_overflow(result, str[i], sign));
		result = result * 10 + (str[i] - 48);
		i++;
	}
	return (result * sign);
}

long	get_time(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL) == -1)
		return (-1);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}
