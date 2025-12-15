/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaabdoul <yaabdoul@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 16:10:37 by yaabdoul          #+#    #+#             */
/*   Updated: 2025/11/09 16:37:55 by yaabdoul         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

void	ft_free(char *fr)
{
	if (!fr)
		return ;
	free(fr);
}

char	*next_line(char *res)
{
	char	*next;
	int		j;
	int		i;

	i = 0;
	j = 0;
	while (res[i] && res[i] != '\n')
		i++;
	if (!res[i])
		return (free(res), NULL);
	i++;
	next = ft_calloc(ft_strlen(res) - i + 1, 1);
	if (!next)
		return (free(res), NULL);
	while (res[i])
		next[j++] = res[i++];
	next[j] = '\0';
	free(res);
	return (next);
}

char	*get_line(char *res)
{
	char	*line;
	int		i;

	i = 0;
	if (!res[i])
		return (NULL);
	while (res[i] && res[i] != '\n')
		i++;
	if (res[i] == '\n')
		line = ft_calloc(i + 2, 1);
	else
		line = ft_calloc(i + 1, 1);
	if (!line)
		return (NULL);
	i = 0;
	while (res[i] && res[i] != '\n')
	{
		line[i] = res[i];
		i++;
	}
	if (res[i] == '\n')
		line[i++] = '\n';
	line[i] = '\0';
	return (line);
}

char	*read_file(int fd, char *res)
{
	char	*buffer;
	int		rd;

	rd = 1;
	buffer = ft_calloc(BUFFER_SIZE + 1, 1);
	if (!buffer)
		return (NULL);
	while (1)
	{
		rd = read(fd, buffer, BUFFER_SIZE);
		if (rd < 0)
			return (ft_free(buffer), ft_free(res), NULL);
		if (!rd)
			break ;
		buffer[rd] = 0;
		res = ft_strjoin(res, buffer);
		if (!res)
			return (ft_free(buffer), NULL);
		if (ft_strchr(res, '\n'))
			break ;
	}
	ft_free(buffer);
	return (res);
}

char	*get_next_line(int fd)
{
	static char	*buffer[MAX_FD];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd > MAX_FD || BUFFER_SIZE >= SIZE_MAX)
		return (NULL);
	buffer[fd] = read_file(fd, buffer[fd]);
	if (!buffer[fd])
		return (NULL);
	line = get_line(buffer[fd]);
	buffer[fd] = next_line(buffer[fd]);
	return (line);
}
