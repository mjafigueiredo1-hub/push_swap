/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 20:48:14 by castro            #+#    #+#             */
/*   Updated: 2026/12/08 21:47:26 by castro           ###   ########.fr       */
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

static void	free_split(char **split)
{
	int	i;

	i = 0;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}

int	parse_input(char *arg, t_stack_specs *stack)
{
	char			**split;
	t_stack_node	*node;
	int				i;
	int				n;

	split = ft_split(arg, ' ');
	if (!split)
		return (1);
	if (!split[0])
		return (free_split(split), 1);
	i = 0;
	while (split[i])
	{
		if (is_valid_number(split[i]) || ft_atol(split[i], &n))
			return (free_split(split), 1);
		node = stack_new_node(n);
		if (!node)
			return (free_split(split), 1);
		stack_add_back(stack, node);
		i++;
	}
	free_split(split);
	return (0);
}
