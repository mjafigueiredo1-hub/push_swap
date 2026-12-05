/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:34:07 by castro            #+#    #+#             */
/*   Updated: 2026/12/05 11:28:15 by castro           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int argc, char **argv)
{
	if (argc < 2)
		return (0);

	t_state	state;
	int		result;
	result = 0;

	result = parse_flags(argv, &state);
	if (result == -1)
	{
		write(2, "Error\n", 6);
		return (1);
	}
	printf("%i\n", result);
	return (0);
}
