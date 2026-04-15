/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_subshell.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 17:58:36 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:15 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static t_ast	*after_closing_parenthesis(char ***tokens)
{
	t_ast	*node;
	char	**args;

	args = NULL;
	args = malloc(2 * sizeof(char *));
	if (!args)
		return (NULL);
	args[0] = ft_strdup("()");
	args[1] = NULL;
	(*tokens)++;
	node = creat_ast_node(args, NULL, NODE_SUBSHELL);
	if (!node)
		return (NULL);
	return (node);
}

static int	check_token_and_increment(char ***tokens)
{
	if (!(*tokens) || !*(*tokens) || ft_strncmp(**tokens, ")", 1) != 0)
	{
		printf("Invalid_command\n");
		return (1);
	}
	(*tokens)++;
	return (0);
}

static int	check_opening_parenthesis(char ***tokens, int *count)
{
	if (!(*tokens) || !*(*tokens) || ft_strncmp(**tokens, "(", 1) != 0)
		return (1);
	if (!(*tokens) || !*(*tokens) || ft_strncmp(**tokens, "(", 1) == 0)
		(*count)++;
	return (0);
}

t_ast	*subshell(char ***tokens, t_env_s *env_s)
{
	t_ast	*node;
	int		count;

	node = NULL;
	count = 0;
	if (check_opening_parenthesis(tokens, &count) != 0)
		return (NULL);
	(*tokens)++;
	if (*tokens && **tokens && ft_strncmp(**tokens, ")", 1) == 0)
	{
		node = after_closing_parenthesis(tokens);
		if (!node)
			return (NULL);
		return (node);
	}
	node = creat_ast_node(NULL, NULL, NODE_SUBSHELL);
	if (!node)
		return (NULL);
	node->right = parse_cmd_line(tokens, env_s);
	if (check_token_and_increment(tokens))
		return (NULL);
	return (node);
}

/*

// free_ast(node);
		//get_close_subshel(tokens, env_s, count);
		//if (!(*tokens) || !(*tokens)[0] || !(*tokens)[1]
			|| ft_strncmp((*tokens)[1], ")", 1) == 0)
		//{
		//	if (!(*tokens) || !(*tokens)[1])
		//		printf("bash: syntax error near unexpected token `newline'\n");
		//	else
		//	{
		//		printf("bash: syntax error near unexpected token `%s'\n",
					(*tokens)[1]);
		//		if (env_s->last_arg)
		//			free(env_s->last_arg);
		//		env_s->last_arg = ft_strdup(",");
		//	}
		//	return (NULL);
		//}
		// create new tokens,
		// call the parser from beggining one more time




int	get_input(int count, int fd[])
{
	char	*input;
	char	*content;
	char	*temp;
	int		n;

	content = NULL;
	signal(SIGINT, SIG_DFL);
	close(fd[0]);
	while (1)
	{
		input = readline(">");
		if (!input)
		{
			free(content);
			close(fd[1]);
			exit(1);
		}
		if (content)
			temp = ft_strjoin(content, "\n");
		else
			temp = ft_strjoin("", "\n");
		if (content)
			free(content);
		content = ft_strjoin(temp, input);
		if (*input)
			add_history(content);
		free(temp);
		if (is_symbol_sub(input))
		{
			printf("bash: syntax error near unexpected token `%s'", input);
			free(input);
			free(content);
			exit(2);
		}
		if (!is_symbol_sub(input))
		{
			printf("IS NOT SYMBLOE SUB:%s and len: %d\n", input,
				ft_strlen(input));
			if (ft_strnstr(input, "(", 1))
				count++;
			if (ft_strnstr(input, ")", 1))
			{
				printf("closed the paranthesis\n");
				count--;
			}
			if (count == 0)
			{
				// content = ft_strjoin(content, "\n");
				printf("get out from child: %s\n", content);
				n = ft_strlen(content);
				write(fd[1], &n, sizeof(int));
				write(fd[1], content, strlen(content));
				exit(0);
			}
		}
		free(input);
	}
}

int	get_and_join_tokens(char ***tokens, int fd[], int status, t_env_s *env_s)
{
	int		len;
	char	*content;
	int		i;

	len = 0;
	close(fd[1]);
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		env_s->exit_status = 130;
		if (env_s->last_arg)
			free(env_s->last_arg);
		env_s->last_arg = ft_strdup("0");
		close(fd[0]);
		return (130);
	}
	if (read(fd[0], &len, sizeof(int)) < 0)
	{
		close(fd[0]);
		return (5);
	}
	content = malloc(len + 1);
	if (!content)
		return (1);
	if (read(fd[0], content, len) < 0)
	{
		close(fd[0]);
		return (6);
	}
	content[len] = '\0';
	char **tokens1 = tokenize(content, env_s); // create new tokens
	i = 0;
	while (tokens1[i])
	{
		(*tokens)[i] = tokens1[i]; // concat new tokesn
		i++;
	}
	(*tokens)[i] = NULL;
	return (0);
}

int	get_close_subshel(char ***tokens, t_env_s *env_s, int count)
{
	int	pid_sub;
	int	status;
	int	fd[2];

	if (pipe(fd) == -1)
	{
		perror("pipe");
		return (1);
	}
	pid_sub = fork();
	if (pid_sub < 0)
		return (2);
	if (pid_sub == 0)
	{
		exit(get_input(count, fd));
	}
	waitpid(pid_sub, &status, 0);
	status = get_and_join_tokens(tokens, fd, status, env_s);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (status);
}

*/
