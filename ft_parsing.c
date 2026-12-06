/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parsing.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:34:09 by castro            #+#    #+#             */
/*   Updated: 2026/12/05 14:56:07 by castro           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_overflow(long num, long limit, int digit)
{
	if (num > (limit - digit) / 10)
		return (1);
	return (0);
}

static int	ft_atol(char *str, int *result)
{
	int		i;
	int		sign;
	int		digit;
	long	num;
	long	limit;

	i = 0;
	sign = 1;
	num = 0;
	limit = INT_MAX;
	if (str[i] == '-' || str[i] == '+')
		if (str[i++] == '-')
			sign = -1;
	if (sign == -1)
		limit = (long)INT_MAX + 1L;
	while (str[i])
	{
		digit = str[i++] - '0';
		if (is_overflow(num, limit, digit))
			return (1);
		num = num * 10 + digit;
	}
	*result = (int)(num * sign);
	return (0);
}

static int	is_valid_number(char *arg)
{
	int	i;

	if (!arg || arg[0] == '\0')
		return (1);
	i = 0;
	if (arg[i] == '+' || arg[i] == '-')
		i++;
	if (arg[i] == '\0')
		return (1);
	while (arg[i])
	{
		if (!ft_isdigit(arg[i]))
			return (1);
		i++;
	}
	return (0);
}

int	ft_parsing(int argc, char **argv, int start_index)
{
	int		i;
	int		result;

	i = 0;
	while (start_index + i < argc)
	{
		if (is_valid_number(argv[start_index + i]))
			return (1);
		if (ft_atol(argv[start_index + i], &result) == 1)
			return (1);
		printf("%d\n", result);
		i++;
	}
	return (0);
}
