/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aliissa <aliissa@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 18:13:40 by aliissa           #+#    #+#             */
/*   Updated: 2026/12/19 00:09:53 by aliissa          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*ft_free(char *stash, char *buf)
{
	free(stash);
	free(buf);
	return (NULL);
}

char	*ft_readline(char *stash, int fd)
{
	char	*temp;
	int		rr;
	int		l;
	int		cap;

	l = ft_strlen(stash);
	temp = malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!temp)
		return (ft_free(stash, temp));
	rr = 1;
	cap = 0;
	while (rr > 0)
	{
		rr = read(fd, temp, BUFFER_SIZE);
		if (rr < 0)
			return (ft_free(stash, temp));
		temp[rr] = '\0';
		stash = ft_helpgrow(stash, &cap, &l, rr);
		stash = ft_strcat(stash, temp, l, rr);
		l = l + rr;
		if (ft_containnewline(temp) != -1)
			break;		
	}
	free(temp);
	return (stash);
}

char	*ft_line(char *stash)
{
	char	*line;
	int		len;
	int		i;

	len = ft_strlenn(stash);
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
	static char	*stash[1024];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd > 1023)
		return (NULL);
	if (ft_containnewline(stash[fd]) == -1)
		stash[fd] = ft_readline(stash[fd], fd);
	if (!stash[fd])
		return (NULL);
	if (stash[fd][0] == '\0')
	{
		free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	line = ft_line(stash[fd]);
	if (!line)
	{
		free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	stash[fd] = ft_get_new_line(stash[fd]);
	return (line);
}
