/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aliissa <aliissa@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 01:51:34 by aliissa           #+#    #+#             */
/*   Updated: 2026/12/19 00:09:58 by aliissa          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

int	ft_strlen(char *str)
{
	int	i;

	if (!str)
		return (0);	
	i = 0;
	while (str[i])
		i++;
	return (i);
}

int	ft_containnewline(char *str)
{
	int	i;

	if (!str)
		return (-1);	
	i = 0;
	while (str[i])
	{
		if (str[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}

char	*ft_strcat(char *dest, char *src, int start, int rd)
{
	int	j;

	j = 0;
	while (j < rd)
	{
		dest[start] = src[j];
		start++;
		j++;
	}
	dest[start] = '\0';
	return (dest);
}

int	ft_strlenn(char *str)
{
	int	i;

	if (!str)
		return (0);	
	i = 0;
	while (str[i] && str[i] != '\n')
		i++;
	if (str[i] == '\n')
		i++;	
	return (i);
}

char	*ft_helpgrow(char *stash, int *cap, int *length, int rea)
{
	char *temp;

	if (*cap == 0)
		*cap = 1;	
	if (*cap < *length + rea + 1 || !stash)
	{
		while (*cap < *length + rea + 1)
			*cap = *cap * 2;
		temp = malloc(*cap * sizeof(char));
		if (!temp)
		{
			free(stash);
			return (NULL);
		}
		temp = ft_strcat(temp, stash, 0, *length);
		free(stash);
		stash = temp;
	}
	return (stash);
}
