/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   open_new_promt.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/08 13:36:34 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:04 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	write_in_pipe(t_env_s *env_s, char *co, int fd[], char *input)
{
	int	len;

	len = 0;
	co = convert_all_env_heredoc(co, env_s);
	len = ft_strlen(co);
	write(fd[1], &len, sizeof(int));
	write(fd[1], co, len);
	free(co);
	co = NULL;
	free(input);
	input = NULL;
	close(fd[1]);
	return (0);
}

void	ft_chl(int fd[], char **filename, t_env_s *env_s)
{
	char	*input;
	char	*content;
	char	*temp;
	char	*new_content;

	content = ft_strdup("");
	temp = NULL;
	while (1)
	{
		input = readline(">");
		if (!input)
			exit(error_input(content, fd, filename[0]));
		if (ft_strncmp(input, filename[0], ft_strlen(input)) == 0
			&& ft_strlen(input) == ft_strlen(filename[0]))
			exit(write_in_pipe(env_s, content, fd, input));
		temp = ft_strjoin(input, "\n");
		if (temp)
		{
			new_content = ft_strjoin(content, temp);
			free(content);
			free(temp);
			content = new_content;
		}
		free(input);
	}
}

static char	**ft_read_parent(int fd[], char **filename)
{
	int		len;
	char	*str;

	str = NULL;
	if (read(fd[0], &len, sizeof(int)) < 0)
	{
		close(fd[0]);
		return (NULL);
	}
	str = malloc(len + 1);
	if (!str)
		return (NULL);
	if (read(fd[0], str, len) < 0)
	{
		free(str);
		close(fd[0]);
		return (NULL);
	}
	str[len] = '\0';
	return (return_filename(str, filename, fd));
}

char	**open_new_promt(t_env_s *env_s, char **filename)
{
	int	fd[2];
	int	pid1;
	int	status;

	if (pipe(fd) == -1)
		return (NULL);
	pid1 = fork();
	if (pid1 == 0)
	{
		signal(SIGINT, SIG_DFL);
		close(fd[0]);
		ft_chl(fd, filename, env_s);
	}
	close(fd[1]);
	waitpid(pid1, &status, 0);
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		env_s->exit_status = 130;
		free_func(NULL, NULL, &env_s->last_arg);
		env_s->last_arg = ft_strdup("130");
		free_array(filename);
		close(fd[0]);
		return (NULL);
	}
	return (ft_read_parent(fd, filename));
}
