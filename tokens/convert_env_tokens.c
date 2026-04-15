/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   convert_env_tokens.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 16:10:39 by mkhavari          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:22 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	set_envvalue(const char *input, t_qh *qvar, t_env_s *env_s)
{
	qvar->k = 0;
	qvar->i++;
	if (input[qvar->i] == '?' || input[qvar->i] == '$')
	{
		free_func(NULL, NULL, &qvar->value);
		if (input[qvar->i] == '?')
			qvar->value = get_exit_val(qvar->value, env_s);
		else
			qvar->value = ft_itoa(getpid());
		qvar->i++;
	}
	else
	{
		while (input[qvar->i] && (ft_isalnum(input[qvar->i])
				|| input[qvar->i] == '_'))
		{
			if (qvar->k >= 255)
				break ;
			qvar->var_name[qvar->k] = input[qvar->i];
			qvar->i++;
			qvar->k++;
		}
		qvar->var_name[qvar->k] = '\0';
		qvar->value = get_env(env_s->env, qvar->var_name);
	}
}

int	set_opening_quotes(const char input, t_qh *qvar)
{
	if (input == '\'' || input == '"')
	{
		if (input == '\'' && !(qvar->in_double))
		{
			qvar->in_single = !(qvar->in_single);
			qvar->result[qvar->j] = input;
			qvar->j++;
			qvar->i++;
			return (1);
		}
		if (input == '"' && !(qvar->in_single))
		{
			qvar->in_double = !(qvar->in_double);
			qvar->result[qvar->j] = input;
			qvar->j++;
			qvar->i++;
			return (1);
		}
	}
	return (0);
}

static int	init_quotes_vars(t_qh *qvar, const char *input)
{
	if (!qvar)
		return (1);
	qvar->var_name = malloc(256);
	if (qvar->var_name == NULL)
	{
		free(qvar);
		return (1);
	}
	qvar->result = malloc(strlen(input) + 1024);
	if (qvar->result == NULL)
	{
		free(qvar->var_name);
		free(qvar);
		return (1);
	}
	qvar->in_single = false;
	qvar->in_double = false;
	qvar->value = NULL;
	qvar->x = 0;
	qvar->i = 0;
	qvar->j = 0;
	qvar->k = 0;
	return (0);
}

static char	*set_result(t_qh *qvar)
{
	char	*result;

	result = NULL;
	result = ft_strdup(qvar->result);
	if (!result)
	{
		free(qvar->var_name);
		free(qvar->result);
		free(qvar);
		return (NULL);
	}
	free(qvar->var_name);
	free(qvar->result);
	free(qvar->value);
	free(qvar);
	return (result);
}

char	*convert_to_env_dsquotes(const char *input, t_env_s *env_s)
{
	t_qh	*qvar;
	char	*result;

	qvar = malloc(sizeof(t_qh));
	if (!qvar || init_quotes_vars(qvar, input))
		return (NULL);
	while (input[qvar->i])
	{
		if (set_opening_quotes(input[qvar->i], qvar) == 1)
			continue ;
		if (input[qvar->i] == '$' && (ft_isalpha(input[qvar->i + 1])
				|| (input[qvar->i + 1] == '?' || input[qvar->i + 1] == '$'))
			&& !qvar->in_single)
		{
			set_envvalue(input, qvar, env_s);
			write_to_result(qvar);
		}
		else
			qvar->result[qvar->j++] = input[qvar->i++];
	}
	qvar->result[qvar->j] = '\0';
	result = set_result(qvar);
	return (result);
}
