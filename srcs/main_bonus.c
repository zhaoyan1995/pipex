/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 15:27:06 by yanzhao           #+#    #+#             */
/*   Updated: 2025/07/30 15:47:33 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_print_error_here_doc_msg(void)
{
	ft_putstr_fd("Error: here_doc mode accepts at least 2 commands\n", 2);
	ft_putstr_fd("Usage: ./pipex here_doc LIMITER cmd1 ... cmdn outfile\n", 2);
}

void	ft_print_error_normal_mode_msg(void)
{
	ft_putstr_fd("Usage: ./pipex infile cmd1 cmd2 ... cmdn outfile\n", 2);
}

int	check_argv_here_doc(int argc, char **argv)
{
	if (ft_strcmp("here_doc", argv[1]) == 0)
	{
		if (argc >= 6)
			return (0);
		if (argc == 5)
		{
			ft_print_error_here_doc_msg();
			return (1);
		}
	}
	return (0);
}

void	init_elist(int argc, char **argv, t_exe_list *elist)
{
	if (ft_strcmp(argv[1], "here_doc") == 0)
		elist->here_doc_mode = 1;
	else
		elist->here_doc_mode = 0;
	elist->cmd_count = argc - 3 - elist->here_doc_mode;
}

int	main(int argc, char **argv, char **envp)
{
	t_exe_list	elist;
	int			last_exit_code;

	if (argc >= 5)
	{
		if (check_argv_here_doc(argc, argv))
			return (1);
		init_elist(argc, argv, &elist);
		if (elist.here_doc_mode)
			execute_process_loop_heredoc(&elist, argv, envp);
		else
			execute_process_loop(&elist, argv, envp);
		last_exit_code = handle_plural_waitpid(elist.pid, elist.cmd_count);
		return (last_exit_code);
	}
	else
	{
		if (argv[1] && ft_strcmp(argv[1], "here_doc") == 0)
			ft_print_error_here_doc_msg();
		else
			ft_print_error_normal_mode_msg();
	}	
	return (1);
}
