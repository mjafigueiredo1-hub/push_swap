/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/03 15:15:21 by castro            #+#    #+#             */
/*   Updated: 2026/11/13 11:53:03 by castro           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

// Allocates memory for an array of elements and initializes all bytes to zero.
void	*ft_calloc(size_t n, size_t size)
{
	void	*arr;

	arr = malloc(n * size);
	if (arr == NULL)
		return (NULL);
	ft_bzero(arr, (n * size));
	return (arr);
}
