/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_child_bonus_utils.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 15:27:06 by yanzhao           #+#    #+#             */
/*   Updated: 2025/07/29 20:58:14 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	init_pipe_fd(t_exe_list *elist)
{
	elist->pipe_fd[0][0] = -1;
	elist->pipe_fd[0][1] = -1;
	elist->pipe_fd[1][0] = -1;
	elist->pipe_fd[1][1] = -1;
}

int	open_pipe_fd_bonus(t_exe_list *elist)
{
	if (elist->i != elist->cmd_count - 1)
	{
		if (pipe(elist->pipe_fd[elist->i % 2]) == -1)
		{
			perror("pipe");
			return (1);
		}
	}
	return (0);
}

void	close_pipe_parent_process(t_exe_list *elist)
{
	if (elist->i > 0)
	{
		if (elist->pipe_fd[(elist->i - 1) % 2][0] >= 0)
		{
			close(elist->pipe_fd[(elist->i - 1) % 2][0]);
			elist->pipe_fd[(elist->i - 1) % 2][0] = -1;
		}
		if (elist->pipe_fd[(elist->i - 1) % 2][1] >= 0)
		{
			close(elist->pipe_fd[(elist->i - 1) % 2][1]);
			elist->pipe_fd[(elist->i - 1) % 2][1] = -1;
		}
	}
}

int	fork_child_process(t_exe_list *elist)
{
	elist->pid = fork();
	if (elist->pid == -1)
	{
		handle_pipe_error();
		return (1);
	}
	return (0);
}
