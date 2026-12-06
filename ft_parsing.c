/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parsing.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damuniz <damuniz@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:34:09 by castro            #+#    #+#             */
/*   Updated: 2026/12/06 13:52:25 by damuniz          ###   ########.fr       */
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

int	ft_parsing(int argc, char **argv, int start_index, t_stack_specs *stack)
{
	int				i;
	int				result;
	t_stack_node	*node;

	i = argc - start_index - 1;
	while (i >= 0)
	{
		if (is_valid_number(argv[start_index + i]))
			return (1);
		if (ft_atol(argv[start_index + i], &result) == 1)
			return (1);
		node = stack_new_node(result);
		if (!node)
			return (1);
		stack_add_front(stack, node);
		i--;
	}
	return (0);
}
