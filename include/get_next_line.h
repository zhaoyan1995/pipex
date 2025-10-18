/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 18:52:30 by yanzhao           #+#    #+#             */
/*   Updated: 2025/07/26 06:11:31 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <stdlib.h>
# include <fcntl.h>
# include <unistd.h>

int		check_breakline(char *str);
size_t	ft_strlen(const char *str);
char	*ft_strjoin(const char *s1, const char *s2);

char	*trim_after_bkl(char *tmp);
char	*get_before_bkl(char *str);
char	*read_fd(int fd, char *line);
void	ft_free_res(char **res);
char	*get_next_line(int fd, int last_call);

#endif
