/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aliissa <aliissa@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 17:53:43 by aliissa           #+#    #+#             */
/*   Updated: 2026/12/18 23:44:30 by aliissa          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

char	*get_next_line(int fd);
char	*ft_strjoin(char *stash, char *temp);
int		ft_containnewline(char *str);
int		ft_strlen(char *str);
char	*ft_strcat(char *dest, char *src, int start, int rd);
char	*ft_helpgrow(char *stash, int *cap, int *length, int rea);
int		ft_strlenn(char *str);

#endif