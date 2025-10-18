/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_heredoc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 15:27:06 by yanzhao           #+#    #+#             */
/*   Updated: 2025/07/29 18:36:04 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include "get_next_line.h"

void	read_here_doc_helper(char *limiter, int *here_doc_fd)
{
	char	*line;

	while (1)
	{
		write(1, "> ", 2);
		line = get_next_line(0, 0);
		if (!line)
			break ;
		if (ft_strcmp(line, limiter) == 0)
		{
			free(line);
			get_next_line(0, 1);
			break ;
		}
		write(here_doc_fd[1], line, ft_strlen(line));
		free(line);
	}
	free(limiter);
	close(here_doc_fd[1]);
	here_doc_fd[1] = -1;
}

void	read_here_doc(int *here_doc_fd, char **argv)
{
	char	*limiter;

	limiter = ft_strjoin(argv[2], "\n");
	if (!limiter)
		return ;
	if (pipe(here_doc_fd) == -1)
	{
		free(limiter);
		return ;
	}
	read_here_doc_helper(limiter, here_doc_fd);
}

void	close_heredoc_fd(int *here_doc_fd)
{
	if (here_doc_fd[0] >= 0)
		close (here_doc_fd[0]);
	if (here_doc_fd[1] >= 0)
		close (here_doc_fd[1]);
}
