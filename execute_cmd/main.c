/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 20:59:49 by mkhavari          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:01 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

volatile sig_atomic_t	g_received_signal = 0;

void	sigint_handler(int sig)
{
	(void)sig;
	if (g_received_signal == SIGINT)
	{
		write(STDOUT_FILENO, "\n", 1);
		rl_on_new_line();
		rl_replace_line("", 0);
		rl_redisplay();
	}
	else
		write(STDOUT_FILENO, "\n", 1);
}

int	ft_readline_setup(t_ast **root, t_env_s *env_s, char ***tokens,
		char **input)
{
	*input = readline("minishell> ");
	g_received_signal = 0;
	if (*input && is_only_whitespace(*input))
		return (1);
	if (!*input)
	{
		free_minishell(root, env_s, tokens, input);
		write(1, "exit\n", 5);
		exit(0);
	}
	if (**input)
		add_history(*input);
	return (0);
}

static void	init_main_values(t_ast **root, char ***tokens, t_env_s *env_s,
		char **env)
{
	*root = NULL;
	*tokens = NULL;
	signal(SIGQUIT, SIG_IGN);
	signal(SIGINT, sigint_handler);
	(*env_s).last_arg = NULL;
	(*env_s).append_doc = NULL;
	(*env_s).env = init_env(env);
	(*env_s).exit_status = 0;
	(*env_s).exit_run = 0;
	update_shlvl(&(*env_s));
	disable_echoctl();
}

static void	reset_main_values(t_ast **root, char ***tokens, char **input,
		t_env_s *env_s)
{
	if (*tokens)
		free_array(*tokens);
	if (*root)
		free_ast(*root);
	if (*input != NULL)
		free(*input);
	if (env_s->append_doc != NULL)
		free_array(env_s->append_doc);
	env_s->append_doc = NULL;
	*input = NULL;
	*tokens = NULL;
	*root = NULL;
	g_received_signal = SIGINT;
}

int	main(int ac, char **av, char **env)
{
	char	*input;
	char	**tokens;
	t_ast	*root;
	t_env_s	env_s;

	if (init_main_values_null(ac, av, &input))
		return (127);
	init_main_values(&root, &tokens, &env_s, env);
	while (1)
	{
		reset_main_values(&root, &tokens, &input, &env_s);
		if (ft_readline_setup(&root, &env_s, &tokens, &input) != 0)
			continue ;
		if (tokenize_parsing_execute(&root, &env_s, &tokens, &input) != 0)
			continue ;
		if (env_s.exit_run == -130 || env_s.exit_run == -131)
		{
			free_minishell(&root, &env_s, &tokens, &input);
			write(1, "exit\n", 5);
			if (env_s.exit_run == -130)
				return (env_s.exit_status);
			return (0);
		}
	}
	return (0);
}

// ls -l | cat -n  | SDF > echo

//	cat input.txt && grep file.txt || echo "no data"
//	echo a && echo b | (cat file.txt && echo ok) ; cat input.txt
//&& grep "data" file.txt || echo "no data"
// echo "Done" && ls -l > list.txt || echo "Failed"
//	cat input.txt | grep -i "error" | sort | uniq -c > output.txt
//	cat input.txt || echo "file not found" && echo "done"
//	cat input.txt | grep "error" && echo "errors found"
//

//	(echo "a" && echo "b") || echo "fail"

/*

	full_command_line 	::=	simple_cmd()
						| subshell
						| pipeline
						| or_command("||")
						| and_command("&&")
						| pipeline ">"/">>"/"<<"/"<" redirection
						| command ";" command
	command				::= simple_cmd | pipeline | or_command | and_command
						| redirection | simeple_command | subshell
	semicolne			::=
	riderction 			::= pipeline ">"/">>"/"<<"/"<" filename
							| subshell ">"/">>"/"<<"/"<" filename
	or_command			::=	pipeline "||" pipeline | redirection "||" pipeline
							| and_command "||" and_command
						pipeline "||" redirection
	and_command			::=	pipeline {"&&" pipeline}* | pipeline

	pipeline			::= simple_command "|" simple_cmd | simple_cmd

	subshell			::= "(" full_command_line ")"



function full_command_line (token)
{
	if (token == "("):
		subsell = subshell(token)
		{
			// do here
			advance_token(token);
		}
	if (token == "|"):
		node = pipeline()
		{
			// do here
			advance_token(token);
		}
	if (token == "||"):
		node = or_command(token)
		{
			// do parse here
			advance_token(token);
		}
	if (token == "&&"):
	node = and_command(token)
	{
		// do parse here
		advance_token(token);
	}
	if (token = ";")
		node = semicolone();
	if (token == NULL)
	// finished
}
*/
