/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_errors_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 15:27:06 by yanzhao           #+#    #+#             */
/*   Updated: 2025/07/29 18:19:01 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	close_pipes_child_process(t_exe_list *elist)
{
	if (elist->pipe_fd[0][0] >= 0)
		close(elist->pipe_fd[0][0]);
	if (elist->pipe_fd[0][1] >= 0)
		close(elist->pipe_fd[0][1]);
	if (elist->pipe_fd[1][0] >= 0)
		close(elist->pipe_fd[1][0]);
	if (elist->pipe_fd[1][1] >= 0)
		close(elist->pipe_fd[1][1]);
}

void	handle_invalid_fd_bonus(t_exe_list *elist, char *argv)
{
	close_pipes_child_process(elist);
	perror(argv);
	exit(1);
}

void	handle_invalid_cmd_bonus(t_exe_list *elist, int fd, t_cmd *cmd,
		t_status status)
{
	close_pipes_child_process(elist);
	if (fd >= 0)
		close(fd);
	if (cmd)
		ft_print_error(cmd, status);
	ft_free_cmd(cmd);
	if (status == CMD_NOT_FOUND)
		exit(CMD_NOT_FOUND);
	else if (status == CMD_PE_DENIED)
		exit(CMD_PE_DENIED);
	else if (status == CMD_MALLOC_ERROR)
		exit(CMD_MALLOC_ERROR);
}

void	handle_dup2_error_bonus(t_exe_list *elist, int fd, t_cmd *cmd)
{
	close_pipes_child_process(elist);
	if (fd >= 0)
		close(fd);
	perror("dup2");
	ft_free_cmd(cmd);
	exit(1);
}
