/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exe_redirections.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:37:58 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:49 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

/*
 * create a reverse link-list of root->left
 * open all children and in the last one apply the command
 */

int	exe_redirections(t_ast *node, t_env_s *env_s)
{
	int	state;

	state = 0;
	if (!node)
		return (1);
	if (node->type == NODE_REDIRECT_OUT
		|| node->type == NODE_REDIRECT_OUT_APPEND)
	{
		state = (exe_redirect_state(node, env_s));
	}
	else if (node->type == NODE_REDIRECT_IN)
	{
		state = exe_redir_in(&node, env_s);
	}
	else if (node->type == NODE_REDIRECT_HEREDOC)
	{
		state = (exe_here_doc(node, env_s));
	}
	if (node->left)
		add_last_arg(node->left->args, env_s);
	return (state);
}

static int	check_readable_redirections(t_ast *check)
{
	char	*infile;
	int		tmp_fd;

	while (check)
	{
		if (check->type == NODE_REDIRECT_IN)
		{
			infile = trim_open_quotes(check->filename[0]);
			tmp_fd = open(infile, O_RDONLY);
			if (tmp_fd < 0)
			{
				perror(infile);
				free(infile);
				return (1);
			}
			free(infile);
			close(tmp_fd);
		}
		check = check->left;
	}
	return (0);
}

static int	return_value(int *pid_write, t_ast **l)
{
	int	status;

	waitpid(*pid_write, &status, 0);
	free_list(*l);
	if (WIFEXITED(status))
		status = WEXITSTATUS(status);
	else
		status = 1;
	return (status);
}

int	exe_redirect_state(t_ast *root, t_env_s *env_s)
{
	int		pid_write;
	t_ast	*list;
	t_ast	*cur;
	int		exitc;

	cur = root;
	list = list_redirects(root, env_s);
	pid_write = fork();
	if (pid_write < 0)
		return (1);
	if (pid_write == 0)
	{
		if (check_readable_redirections(root))
			exit(1);
		exitc = redir_out_child(list, &cur);
		if (exitc > 0)
			exit(exitc);
		exit(exe_ast(&cur, env_s));
	}
	return (return_value(&pid_write, &list));
}
