/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaabdoul <yaabdoul@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 16:11:00 by yaabdoul          #+#    #+#             */
/*   Updated: 2025/11/09 16:11:00 by yaabdoul         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	ft_free(char *rbuffer)
{
	if (!rbuffer)
		return ;
	free(rbuffer);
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

char	*ft_readf(int fd, char *res)
{
	char	*buffer;
	int		r;

	r = 1;
	buffer = ft_calloc(BUFFER_SIZE + 1, 1);
	if (!buffer)
		return (NULL);
	while (1)
	{
		r = read(fd, buffer, BUFFER_SIZE);
		if (r < 0)
			return (ft_free(buffer), ft_free(res), NULL);
		if (!r)
			break ;
		buffer[r] = 0;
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
	static char	*buffer;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || BUFFER_SIZE >= SIZE_MAX)
		return (NULL);
	buffer = ft_readf(fd, buffer);
	if (!buffer)
		return (NULL);
	line = get_line(buffer);
	buffer = next_line(buffer);
	return (line);
}
