/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 12:38:13 by damuniz           #+#    #+#             */
/*   Updated: 2026/11/13 12:00:44 by castro           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_count_digits(int n)
{
	long int	num;
	int			count;

	num = n;
	count = 0;
	if (num == 0)
		return (1);
	if (num < 0)
	{
		count++;
		num *= -1;
	}
	while (num > 0)
	{
		num = num / 10;
		count++;
	}
	return (count);
}

static char	*ft_malloc_mem(int len)
{
	char	*arr;

	arr = malloc(sizeof(char) * (len + 1));
	if (arr == NULL)
		return (NULL);
	arr[len] = '\0';
	return (arr);
}

char	*ft_itoa(int n)
{
	int long	number;
	char		*arr;
	int			indice;
	int			signal;
	int			len;

	number = n;
	signal = 0;
	len = ft_count_digits(number);
	indice = len - 1;
	arr = ft_malloc_mem(len);
	if (!arr)
		return (NULL);
	if (number < 0)
	{
		arr[0] = '-';
		number *= -1;
		signal = 1;
	}
	while (indice >= signal)
	{
		arr[indice--] = (number % 10) + '0';
		number = number / 10;
	}
	return (arr);
}
