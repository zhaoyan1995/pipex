/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_child_heredoc_bonus.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 15:27:06 by yanzhao           #+#    #+#             */
/*   Updated: 2025/07/29 20:55:56 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include "get_next_line.h"

void	execute_child_process_heredoc(int *here_doc_fd, t_exe_list *elist,
				char **argv, char **envp)
{
	if (elist->i == 0)
		execute_first_child_heredoc(here_doc_fd, elist, argv, envp);
	else if (elist->i == elist->cmd_count - 1)
		execute_last_child_heredoc(here_doc_fd, elist, argv, envp);
	else
		execute_middle_child_heredoc(here_doc_fd, elist, argv, envp);
}

void	execute_process_loop_heredoc(t_exe_list *elist,
				char **argv, char **envp)
{
	int		i;
	int		here_doc_fd[2];

	read_here_doc(here_doc_fd, argv);
	init_pipe_fd(elist);
	i = 0;
	while (i < elist->cmd_count)
	{
		elist->i = i;
		if (open_pipe_fd_bonus(elist) == 1)
			return ;
		if (fork_child_process(elist) == 1)
			return ;
		if (!elist->pid)
			execute_child_process_heredoc(here_doc_fd, elist, argv, envp);
		close_pipe_parent_process(elist);
		i++;
	}
	close(here_doc_fd[0]);
}

void	execute_first_child_heredoc(int *here_doc_fd, t_exe_list *elist,
			char **argv, char **envp)
{
	t_cmd		*cmd1;
	t_status	cmd1_status;

	cmd1 = init_cmd(argv[3], envp, &cmd1_status);
	if (cmd1_status != 0)
	{
		close_heredoc_fd(here_doc_fd);
		handle_invalid_cmd_bonus(elist, -1, cmd1, cmd1_status);
	}
	if (dup2(here_doc_fd[0], 0) == -1)
	{
		close_heredoc_fd(here_doc_fd);
		handle_dup2_error_bonus(elist, -1, cmd1);
	}
	if (dup2(elist->pipe_fd[0][1], 1) == -1)
	{
		close_heredoc_fd(here_doc_fd);
		handle_dup2_error_bonus(elist, -1, cmd1);
	}
	close_pipes_child_process(elist);
	close_heredoc_fd(here_doc_fd);
	execve(cmd1->cmd_path, cmd1->argv, envp);
	perror(cmd1->argv[0]);
	ft_free_cmd(cmd1);
	exit(1);
}

void	execute_last_child_heredoc(int *here_doc_fd, t_exe_list *elist,
					char **argv, char **envp)
{
	t_cmd		*cmd2;
	int			outfile_fd;
	t_status	cmd2_status;

	close_heredoc_fd(here_doc_fd);
	outfile_fd = open(argv[elist->i + 4], O_CREAT | O_WRONLY | O_APPEND, 0644);
	if (outfile_fd < 0)
		handle_invalid_fd_bonus(elist, argv[elist->i + 4]);
	cmd2 = init_cmd(argv[elist->i + 3], envp, &cmd2_status);
	if (cmd2_status != 0)
		handle_invalid_cmd_bonus(elist, outfile_fd, cmd2, cmd2_status);
	if (dup2(elist->pipe_fd[(elist->i - 1) % 2][0], 0) == -1)
		handle_dup2_error_bonus(elist, outfile_fd, cmd2);
	if (dup2(outfile_fd, 1) == -1)
		handle_dup2_error_bonus(elist, outfile_fd, cmd2);
	close_pipes_child_process(elist);
	close(outfile_fd);
	execve(cmd2->cmd_path, cmd2->argv, envp);
	perror(cmd2->argv[0]);
	ft_free_cmd(cmd2);
	exit(1);
}

void	execute_middle_child_heredoc(int *here_doc_fd, t_exe_list *elist,
					char **argv, char **envp)
{
	t_cmd		*cmd;
	t_status	cmd_status;

	close_heredoc_fd(here_doc_fd);
	cmd = init_cmd(argv[elist->i + 3], envp, &cmd_status);
	if (cmd_status != 0)
		handle_invalid_cmd_bonus(elist, -1, cmd, cmd_status);
	if (dup2(elist->pipe_fd[(elist->i - 1) % 2][0], 0) == -1)
		handle_dup2_error_bonus(elist, -1, cmd);
	if (dup2(elist->pipe_fd[(elist->i) % 2][1], 1) == -1)
		handle_dup2_error_bonus(elist, -1, cmd);
	close_pipes_child_process(elist);
	execve(cmd->cmd_path, cmd->argv, envp);
	perror(cmd->argv[0]);
	ft_free_cmd(cmd);
	exit(1);
}
