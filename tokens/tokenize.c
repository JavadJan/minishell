/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 18:39:54 by mkhavari          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:29 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static char	**print_error(char *token, t_env_s *env_s)
{
	printf("bash syntax error near unexpected token`%s'\n", token);
	env_s->exit_status = 1;
	free_func(NULL, NULL, &env_s->last_arg);
	env_s->last_arg = ft_strdup("2");
	return (NULL);
}

static char	**error_newline(t_env_s *env_s)
{
	printf("minishell: syntax error near unexpected token `newline'\n");
	env_s->exit_status = 2;
	free_func(NULL, NULL, &env_s->last_arg);
	env_s->last_arg = ft_strdup("0");
	return (NULL);
}

char	**validate_seq(char **tokens, t_env_s *env_s)
{
	int	i;

	i = 0;
	while (tokens[i])
	{
		if (control2(tokens[i]) && control2(tokens[i + 1]))
			return (print_error(tokens[i + 1], env_s));
		else if (tokens[i + 1] && (redir(tokens[i]) && control(tokens[i + 1])))
			return (print_error(tokens[i + 1], env_s));
		else if (tokens[i + 1] && (redir(tokens[i]) && redir(tokens[i + 1])))
			return (print_error(tokens[i + 1], env_s));
		else if (tokens[i] && all_s(tokens[i]) && tokens[i + 1] == NULL)
			return (print_error(tokens[i], env_s));
		else if (tokens[i + 1] && (redir(tokens[i])
				&& tokens[i + 1][0] == '\n'))
			return (error_newline(env_s));
		i++;
	}
	return (tokens);
}

char	**tokenize(char *input, t_env_s *env_s)
{
	char	**tokens;

	tokens = NULL;
	tokens = fill_tokens(input, env_s);
	if (tokens)
		tokens = remove_empty_token(tokens, env_s);
	if (tokens == NULL || *tokens == NULL)
		return (NULL);
	return (tokens);
}

/*
	cat < input.txt | grep hello >> result.txt | wc -l > count.txt


	cat input.txt | grep -i "error" | sort | uniq -c > output.txt; tail
		-n 10 output.txt >> output.log;
	echo "Processing complete!" | tee log.txt
		| while read line; do echo "Logged: $line"; done;
	find /home/user/docs -type f -name "*.txt" | xargs -I {} sh -c 'cat {} <
		/dev/null | head -n 5 >> final_output.txt';
	echo "Final Output:" && cat final_output.txt

	Breakdown:
		cat input.txt: Outputs the content of input.txt.

		| grep -i "error": Filters lines containing "error" (case-insensitive).

		| sort: Sorts the filtered lines.

		| uniq -c: Removes duplicates and counts occurrences.

		> output.txt: Redirects the final output to output.txt.

		;: Executes multiple commands sequentially.

		tail
			-n 10 output.txt >> output.log: Appends the last 10 lines of
				output.txt to output.log.

		echo "Processing complete!": Prints a message.

		| tee log.txt: Writes the message to log.txt and also passes it to the
			next command.

		| while read line; do echo "Logged: $line"; done: Reads each line from
			log.txt and outputs a formatted log message.

		find /home/user/docs -type f -name "*.txt": Finds .txt files in
			/home/user/docs.

		| xargs -I {} sh -c 'cat {} < /dev/null | head
			-n 5 >> final_output.txt': For each .txt file,
			reads the first 5 lines and appends them to final_output.txt.

		echo "Final Output:": Prints a header.

		&& cat final_output.txt: Shows the final content of final_output.txt
			after all operations are complete.

		Explanation of Redirection & Pipe Commands:
		>: Redirects output to a file, overwriting it.

		>>: Appends output to a file.
		<: Takes input from a file (in the case of cat {file} < /dev/null,
			it's a non-standard but valid use where you specify an empty
			input file).

		<<: Here Document (used for multi-line input).

		|: Pipe — connects the output of one command to the input of another.

		&: Runs a command in the background.

		&&: Ensures the next command runs only if the previous one succeeds.

*/
