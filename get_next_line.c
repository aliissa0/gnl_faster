/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aliissa <aliissa@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 18:13:40 by aliissa           #+#    #+#             */
/*   Updated: 2026/11/23 17:19:34 by aliissa          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_free(char *stash, char *buf)
{
	free(stash);
	free(buf);
	return (NULL);
}

char	*ft_helpgrow(char *stash, char *app, int *length, int rea)
{
	char *temp;
	int	size;

	size = ft_strlen(stash) + 1;
	if (size < *length + rea + 1)
	{
		while (size < *length + rea + 1)
			size = size * 2;
		temp = malloc(size * sizeof(char));
		if (!temp)
		{
			free(stash);
			return (NULL);
		}
		temp = ft_strcat(temp, stash, 0, *length);
		free(stash);
		stash = temp;
	}
	stash = ft_strcat(stash, app, *length, rea);
	*length = *length + rea;
	return (stash);
}

char	*ft_readline(char *stash, int fd)
{
	char	*temp;
	int		rr;
	int		l;

	l = ft_strlen(stash);
	temp = malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!temp)
		return (ft_free(stash, temp));
	rr = 1;
	while (rr > 0)
	{
		rr = read(fd, temp, BUFFER_SIZE);
		if (rr < 0)
			return (ft_free(stash, temp));
		temp[rr] = '\0';
		stash = ft_helpgrow(stash, temp, &l, rr);
		if (ft_containnewline(temp) != -1)
			break ;
	}
	free(temp);
	return (stash);
}

char	*ft_line(char *stash)
{
	char	*line;
	int		len;
	int		i;

	len = ft_strlen(stash);
	line = malloc((len + 1) * sizeof(char));
	if (!line)
		return (NULL);
	i = 0;
	while (stash[i] != '\0' && stash[i] != '\n')
	{
		line[i] = stash[i];
		i++;
	}
	if (stash[i] == '\n')
	{
		line[i] = '\n';
		i++;
	}
	line[i] = '\0';
	return (line);
}

char	*ft_get_new_line(char *stash)
{
	int		i;
	int		j;
	char	*new;

	i = 0;
	while (stash[i] != '\n' && stash[i])
		i++;
	if (stash[i] == '\n')
		i = i + 1;
	new = malloc((ft_strlen(stash + i) + 1) * sizeof(char));
	if (!new)
	{
		free(stash);
		return (NULL);
	}
	j = 0;
	while (stash[i + j])
	{
		new[j] = stash[i + j];
		j++;
	}
	new[j] = '\0';
	free(stash);
	return (new);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (ft_containnewline(stash) == -1)
		stash = ft_readline(stash, fd);
	if (!stash)
		return (NULL);
	if (stash[0] == '\0')
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	line = ft_line(stash);
	if (!line)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	stash = ft_get_new_line(stash);
	return (line);
}
