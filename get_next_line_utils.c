/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ajamlily <ajamlily@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 11:01:34 by ajamlily          #+#    #+#             */
/*   Updated: 2026/12/15 14:05:08 by ajamlily         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	length;

	length = 0;
	while (s[length] != '\0')
	{
		length++;
	}
	return (length);
}

char	*ft_strchr(const char *s, int c)
{
	int	iterator;

	iterator = 0;
	while (s[iterator] != '\0')
	{
		if (s[iterator] == (char)c)
			return ((char *)(s + iterator));
		iterator++;
	}
	if (s[iterator] == (char)c)
	{
		return ((char *)(s + iterator));
	}
	return (NULL);
}

size_t	ft_strcpy(char *dst, const char *src, size_t size)
{
	size_t	iter;

	iter = 0;
	while (src[iter] != '\0' && size != 0 && iter < size - 1)
	{
		dst[iter] = src[iter];
		iter++;
	}
	dst[iter] = '\0';
	return (iter);
}

char	*ft_strjoin(char const *s1, char const *s2, size_t blen)
{
	size_t	len;
	char	*str;
	size_t	dlen;

	if (!s1 || !s2)
		return (NULL);
	len = blen + ft_strlen(s1) + 1;
	str = malloc(len * sizeof(char));
	if (str == NULL)
		return (NULL);
	dlen = ft_strcpy(str, s1, len);
	ft_strcpy(str + dlen, s2, len);
	if (*str == '\0')
	{
		free(str);
		str = NULL;
	}
	return (str);
}

char	*ft_free(char **remain)
{
	if (*remain)
		free(*remain);
	*remain = NULL;
	return (NULL);
}
