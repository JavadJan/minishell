/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exe_here_doc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:37:48 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:44 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

/*
	open here-doc: filename[0]	EOF
	content here-doc: filename[1] conetnt of here-doc
	close here-doc: filename[2] EOF
*/

int	run_here_doc(t_ast *node, t_env_s *env_s)
{
	int	fd[2];
	int	pid;
	int	status;

	(void)env_s;
	if (!node || !node->filename || !node->filename[1])
		return (1);
	if (pipe(fd) == -1)
		return (1);
	write(fd[1], node->filename[1], strlen(node->filename[1]));
	close(fd[1]);
	pid = fork();
	if (pid < 0)
		return (1);
	if (pid == 0)
	{
		dup2(fd[0], STDIN_FILENO);
		close(fd[0]);
		exit(exe_ast(&node->left, env_s));
	}
	close(fd[0]);
	waitpid(pid, &status, 0);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}

// int	exe_here_doc(t_ast *node, t_env_s *env_s)
//{
//	int		state;
//	char	*err;
//	int		i;

//	err = "bash: syntax error near unexpected token `newline'";
//	state = 0;
//	i = 0;
//	while (node->filename[i])
//		i++;
//	if (ft_strncmp(node->filename[0], err, ft_strlen(node->filename[0])) == 0)
//	{
//		printf("bash: syntax error near unexpected token `newline'\n");
//		env_s->exit_status = 2;
//		return (2);
//	}
//	else if (ft_strncmp(node->filename[0], err, ft_strlen(node->filename[0])))
//	{
//		if (node->filename[0] && !node->filename[2])
//			state = run_here_doc(node, env_s);
//		else if (node->filename[0] && node->filename[2])
//			state = run_here_doc(node, env_s);
//	}
//	return (state);
//}

// int	process_all_heredocs(t_ast **node, t_env_s *env_s)
//{
//	int status = 0;
//	int i;

//	if (!(*node))
//		return (0);

//	printf("CAME TO DOC\n");
//	if ((*node)->type == NODE_REDIRECT_HEREDOC)
//	{
//		while ((*node)->filename && (*node)->filename[i])
//		{
//			i++;
//		}
//		if (i <= 2)
//		{
//			printf("start heredoc: [%s]\n", (*node)->filename[0]);
//			(*node)->filename = open_new_promt(env_s, (*node)->filename);
//			if (!(*node)->filename)
//				return (130);  // Ctrl+C in heredoc
//		}
//	}
//	status = process_all_heredocs(&(*node)->left, env_s);
//	if (status == 130)
//		return (130);
//	status = process_all_heredocs(&(*node)->right, env_s);
//	return (status);
//}

int	exe_here_doc(t_ast *node, t_env_s *env_s)
{
	int	state;

	state = 0;
	state = run_here_doc(node, env_s);
	return (state);
}
