/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 12:52:05 by castro            #+#    #+#             */
/*   Updated: 2026/11/13 11:57:09 by castro           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

// Copies part of a string starting at a given index.
char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	len_s;
	char	*arr;
	size_t	len_sub;

	len_sub = 0;
	len_s = ft_strlen(s);
	if (start >= len_s)
	{
		arr = malloc(sizeof(char));
		if (arr == NULL)
			return (NULL);
		arr[0] = '\0';
		return (arr);
	}
	if (len < (len_s - start))
		len_sub = len;
	else
	{
		len_sub = len_s - start;
	}
	arr = malloc(sizeof(char) * (len_sub + 1));
	if (arr == NULL)
		return (NULL);
	ft_strlcpy(arr, (s + start), len_sub + 1);
	return (arr);
}
