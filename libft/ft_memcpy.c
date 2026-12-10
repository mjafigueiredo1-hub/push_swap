/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/03 11:23:54 by damuniz           #+#    #+#             */
/*   Updated: 2026/11/13 11:21:59 by castro           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

// Copies n bytes from the source memory to the destination memory.
void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t				i;
	const unsigned char	*source;
	unsigned char		*destine;

	if (!n)
		return (dest);
	if (!dest && !src)
		return (NULL);
	source = (const unsigned char *)src;
	destine = (unsigned char *)dest;
	i = 0;
	while (i < n)
	{
		destine[i] = source[i];
		i++;
	}
	return (dest);
}
