/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 09:49:48 by damuniz           #+#    #+#             */
/*   Updated: 2026/11/13 11:21:36 by castro           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	len_dest;
	size_t	len_src;
	size_t	i;
	size_t	original_len_dest;

	len_src = ft_strlen(src);
	i = 0;
	len_dest = 0;
	while (len_dest < size && dst[len_dest] != '\0')
		len_dest++;
	if (len_dest == size)
		return (size + len_src);
	original_len_dest = len_dest;
	while (src[i] && len_dest + i < size - 1)
	{
		dst[len_dest + i] = src[i];
		i++;
	}
	dst[len_dest + i] = '\0';
	return (original_len_dest + len_src);
}
