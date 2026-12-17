/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ajamlily <ajamlily@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 11:00:33 by ajamlily          #+#    #+#             */
/*   Updated: 2026/12/15 14:07:04 by ajamlily         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	ft_read_line(int fd, char *buff, char **remain)
{
	char	*tmp;
	int		res;

	buff[0] = '\0';
	while (ft_strchr(buff, '\n') == NULL)
	{
		res = read(fd, buff, BUFFER_SIZE);
		if (res == -1)
			return (-1);
		if (res == 0)
			return (0);
		buff[res] = '\0';
		tmp = *remain;
		*remain = ft_strjoin(*remain, buff, res);
		free(tmp);
		if (*remain == NULL)
			return (-1);
	}
	return (1);
}

static char	*ft_get_line(int fd, char *buff, char **remain)
{
	char	*nline;
	char	*line;
	char	*tmp;

	nline = ft_strchr(*remain, '\n');
	if (!nline)
	{
		if (ft_read_line(fd, buff, remain) == -1 || !*remain)
			return (ft_free(remain));
		nline = ft_strchr(*remain, '\n');
		if (!nline)
		{
			line = *remain;
			*remain = NULL;
			return (line);
		}
	}
	line = ft_strjoin("", *remain, (nline - *remain) + 1);
	tmp = *remain;
	*remain = ft_strjoin("", nline + 1, ft_strlen(nline + 1));
	free(tmp);
	if (*remain && **remain == '\0')
		ft_free(remain);
	return (line);
}

char	*get_next_line(int fd)
{
	char		*buff;
	char		*line;
	static char	*remain;

	if (BUFFER_SIZE < 0 || fd < 0 || fd > FD_SLIMIT)
		return (NULL);
	if (remain == NULL)
	{
		remain = malloc(1 * sizeof(char));
		if (remain == NULL)
			return (NULL);
		*remain = '\0';
	}
	buff = malloc(((size_t)BUFFER_SIZE + 1) * sizeof(char));
	if (!buff)
		return (ft_free(&remain));
	line = ft_get_line(fd, buff, &remain);
	free(buff);
	if (line != NULL && *line == '\0')
	{
		free(line);
		line = NULL;
	}
	return (line);
}
