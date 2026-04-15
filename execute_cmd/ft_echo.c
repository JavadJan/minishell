/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_echo.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 22:01:35 by mkhavari          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:59 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	check_quotes(const char *input, int *i, t_qh *qhs)
{
	if (input[*i] == '\'' && !qhs->in_double)
	{
		qhs->in_single = !qhs->in_single;
		(*i)++;
		return (1);
	}
	if (input[*i] == '"' && !qhs->in_single)
	{
		qhs->in_double = !qhs->in_double;
		(*i)++;
		return (1);
	}
	return (0);
}

char	*trim_open_quotes(const char *input)
{
	int		i;
	int		j;
	char	*result;
	t_qh	*qhs;

	qhs = malloc(sizeof(t_qh));
	if (!qhs)
		return (NULL);
	result = malloc(strlen(input) * 2 + 1024);
	if (!result)
		return (NULL);
	i = 0;
	j = 0;
	qhs->in_single = false;
	qhs->in_double = false;
	while (input[i])
	{
		if (check_quotes(input, &i, qhs))
			continue ;
		result[j++] = input[i++];
	}
	result[j] = '\0';
	free(qhs);
	return (result);
}

int	ft_echo(char **args, t_env_s *env_s)
{
	int	i;
	int	n_flag;

	n_flag = 1;
	i = 1;
	while (args[i] && strcmp(args[i], "-n") == 0)
	{
		i++;
		n_flag = 0;
	}
	while (args[i])
	{
		if (ft_strncmp(args[i], "$_", 2) == 0)
			printf("%s", env_s->last_arg);
		else
			printf("%s", args[i]);
		if (args[i + 1])
			printf(" ");
		i++;
	}
	if (n_flag)
		printf("\n");
	return (0);
}

/*
	ERROR:
		1. echo "\$?"
		2. echo hello sdf$?sdf
		3. echo "hello sdf\$?"
		4. echo hello $?             => hello0  // it did skip the space

cat <<EOF | ls | grep .txt
this is for test
EOF
*/