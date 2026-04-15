/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exe_redirections_2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:55:02 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:47 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	check_and_open(t_ast **list, int *fd)
{
	if (!(*list)->filename || !(*list)->filename[0])
	{
		write(2, "bash: syntax error near unexpected token newline\n", 49);
		return (2);
	}
	if ((*list)->type == NODE_REDIRECT_OUT)
		*fd = open((*list)->filename[0], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	else
		*fd = open((*list)->filename[0], O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (*fd < 0)
	{
		write(2, "bash: ", 6);
		perror((*list)->filename[0]);
		return (1);
	}
	return (0);
}

static int	redir_out_while_loop(t_ast **list, t_ast **cur)
{
	int	fd;
	int	check_value;

	check_value = check_and_open(list, &fd);
	if (check_value > 0)
		return (check_value);
	if (!(*list)->left || ((*list)->left->type != NODE_REDIRECT_OUT
			&& (*list)->left->type != NODE_REDIRECT_OUT_APPEND))
	{
		if (dup2(fd, STDOUT_FILENO) == -1)
		{
			perror("dup2");
			close(fd);
			return (1);
		}
	}
	close(fd);
	*list = (*list)->left;
	*cur = (*cur)->left;
	return (0);
}

int	redir_out_child(t_ast *list, t_ast **cur)
{
	int	return_value;

	while (list && (list->type == NODE_REDIRECT_OUT
			|| list->type == NODE_REDIRECT_OUT_APPEND))
	{
		return_value = redir_out_while_loop(&list, cur);
		if (return_value > 0)
			return (return_value);
	}
	if (!*cur)
	{
		write(2, "minishell: internal error: null command after redir\n", 52);
		return (1);
	}
	return (0);
}
