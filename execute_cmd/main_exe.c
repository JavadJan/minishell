/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_exe.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 16:44:28 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:00 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	disable_echoctl(void)
{
	struct termios	term;

	tcgetattr(STDIN_FILENO, &term);
	term.c_lflag |= ECHOCTL;
	tcsetattr(STDIN_FILENO, TCSANOW, &term);
}

int	tokenize_parsing_execute(t_ast **root, t_env_s *env_s, char ***tokens,
		char **input)
{
	*tokens = tokenize(*input, env_s);
	if (*tokens == NULL || **tokens == NULL)
		return (1);
	*root = parse(*tokens, env_s);
	if (!*root)
		return (1);
	exe_ast(&(*root), env_s);
	free_array(*tokens);
	free_ast(*root);
	*tokens = NULL;
	*root = NULL;
	return (0);
}

int	init_main_values_null(int ac, char **av, char **input)
{
	if (ac != 1)
		return (127);
	(void)av;
	*input = NULL;
	return (0);
}
