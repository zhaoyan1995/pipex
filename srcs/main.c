/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 15:27:06 by yanzhao           #+#    #+#             */
/*   Updated: 2025/07/27 20:42:12 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	main(int argc, char **argv, char **envp)
{
	int		pipe_fd[2];
	pid_t	pid_1;
	pid_t	pid_2;

	if (argc == 5)
	{
		if (pipe(pipe_fd) == -1)
			return (handle_pipe_error());
		pid_1 = fork();
		if (pid_1 == -1)
			return (handle_fork_error());
		if (!pid_1)
			execute_child1(pipe_fd, argv, envp);
		pid_2 = fork();
		if (pid_2 == -1)
			return (handle_fork_error());
		if (!pid_2)
			execute_child2(pipe_fd, argv, envp);
		close(pipe_fd[0]);
		close(pipe_fd[1]);
		return (handle_waitpid(pid_2));
	}
	else
		ft_putstr_fd("Usage: ./pipex infile cmd1 cmd2 outfile\n", 2);
	return (1);
}
