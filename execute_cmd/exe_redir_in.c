/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exe_redir_in.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:37:55 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:46 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_file(const char *arg)
{
	struct stat	sb;

	if (stat(arg, &sb) == 0 && S_ISREG(sb.st_mode))
		return (1);
	return (0);
}

static void	while_root_in_redir_in(t_ast **redir, int *fd, int *last_fd)
{
	if (!(*redir)->filename || !*(*redir)->filename[0])
	{
		write(2, " syntax error near unexpected token newline\n", 44);
		exit(1);
	}
	*fd = open((*redir)->filename[0], O_RDONLY);
	if (*fd < 0)
	{
		perror((*redir)->filename[0]);
		exit(1);
	}
	if (*last_fd != -1)
		close(*last_fd);
	*last_fd = *fd;
	while (*redir)
		*redir = (*redir)->left;
}

static int	check_exit(int *last_fd)
{
	if (*last_fd == -1)
		return (1);
	if (dup2(*last_fd, STDIN_FILENO) == -1)
	{
		perror("dup2");
		close(*last_fd);
		return (1);
	}
	return (0);
}

static void	redir_in_child(t_ast ***root, t_env_s *env_s)
{
	int		fd;
	int		last_fd;
	t_ast	*redir;

	last_fd = -1;
	if (!(**root)->filename)
	{
		write(2, " syntax error near unexpected token newline\n", 44);
		exit(1);
	}
	convert_env_sdquotes_free((**root)->filename, env_s);
	redir = (**root);
	while (redir && redir->type == NODE_REDIRECT_IN)
		while_root_in_redir_in(&redir, &fd, &last_fd);
	while ((**root)->left && (**root)->left->type == NODE_REDIRECT_IN)
	{
		if (is_file((**root)->left->filename[0]))
			*root = &(**root)->left;
		else
			break ;
	}
	if (check_exit(&last_fd))
		exit(1);
	else
		close(last_fd);
}

int	exe_redir_in(t_ast **root, t_env_s *env_s)
{
	int	status;
	int	pid;

	pid = fork();
	if (pid < 0)
		return (1);
	if (pid == 0)
	{
		redir_in_child(&root, env_s);
		exit(exe_ast(&(*root)->left, env_s));
	}
	waitpid(pid, &status, 0);
	if (WIFEXITED(status))
	{
		env_s->exit_status = WEXITSTATUS(status);
		return (env_s->exit_status);
	}
	env_s->exit_status = 1;
	return (env_s->exit_status);
}

// int exe_redir_in(t_ast **root, t_env_s *env_s)
// {
//     int     status;
//     int     pid;
//     int     fd;
//     int     last_fd;
//     t_ast   *redir;

// 	last_fd = -1;
//     pid = fork();
//     if (pid < 0)
//         return (1);
//     if (pid == 0)
//     {
//         if (!(*root)->filename)
//         {
// 			write(2, " syntax error near unexpected token newline\n", 44);
//             exit(1);
//         }
//         convert_env_sdquotes_free((*root)->filename, env_s);
//         redir = (*root);
//         while (redir && redir->type == NODE_REDIRECT_IN)
//         {
//             if (!redir->filename || !redir->filename[0])
//             {
// 				write(2, " syntax error near unexpected token newline\n", 44);
//                 exit(1);
//             }
//             fd = open(redir->filename[0], O_RDONLY);
//             if (fd < 0)
// 			{
//                 perror(redir->filename[0]);
// 				exit(1);
// 			}
// 			if (last_fd != -1)
// 				close(last_fd);
// 			last_fd = fd;
// 			while(redir)
//             	redir = redir->left;
//         }
// 		while ((*root)->left && (*root)->left->type == NODE_REDIRECT_IN)
// 		{
// 			if(is_file((*root)->left->filename[0]))
// 				root = &(*root)->left;
// 			else
// 				break ;
// 		}
//         if (last_fd == -1)
//             exit(1);
//         if (dup2(last_fd, STDIN_FILENO) == -1)
//         {
//             perror("dup2");
//             close(last_fd);
//             exit(1);
//         }
//         close(last_fd);
//         exit(exe_ast(&(*root)->left, env_s));
//     }
//     waitpid(pid, &status, 0);
//     if (WIFEXITED(status))
//     {
//         env_s->exit_status = WEXITSTATUS(status);
//         return (env_s->exit_status);
//     }
//     env_s->exit_status = 1;
//     return (env_s->exit_status);
// }
