/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_flags.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 10:18:30 by castro            #+#    #+#             */
/*   Updated: 2026/12/05 14:55:50 by castro           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_flag(char *str)
{
	int	i;

	i = 0;
	while (i < 2 && str[i])
	{
		if (str[i] != '-')
			return (0);
		i++;
	}
	return (1);
}

static int	ft_strcmp(const char *s1, const char *s2)
{
	int	i;

	i = 0;
	if (!s1 || !s2)
		return (1);
	while (s1[i] && s1[i] == s2[i])
		i++;
	return (s1[i] - s2[i]);
}

static int	set_strategy(char *flag, t_state *state)
{
	if (ft_strcmp(flag, "--simple") == 0)
		state->requested = SIMPLE;
	else if (ft_strcmp(flag, "--medium") == 0)
		state->requested = MEDIUM;
	else if (ft_strcmp(flag, "--complex") == 0)
		state->requested = COMPLEX;
	else if (ft_strcmp(flag, "--adaptive") == 0)
		state->requested = ADAPTIVE;
	else
		return (-1);
	return (0);
}

int	parse_flags(char **argv, t_state *state)
{
	int	i;
	int	flag_found;

	state->requested = ADAPTIVE;
	state->is_bench_sel = 0;
	flag_found = 0;
	i = 1;
	while (argv[i] && is_flag(argv[i]))
	{
		if (ft_strcmp(argv[i], "--bench") == 0)
			state->is_bench_sel = 1;
		else
		{
			if (flag_found == 1)
				return (-1);
			if (set_strategy(argv[i], state) == -1)
				return (-1);
			flag_found = 1;
		}
		i++;
	}
	return (i);
}
