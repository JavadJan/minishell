/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exe_here_doc_2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 16:03:55 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:43 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	set_value(const char *input, t_env_s *env_s, t_hdh *hdhs)
{
	if (input[hdhs->i] == '?')
	{
		free(hdhs->value);
		hdhs->value = get_exit_val(hdhs->value, env_s);
		hdhs->i++;
	}
	else
	{
		while (input[hdhs->i] && (ft_isalnum(input[hdhs->i])
				|| input[hdhs->i] == '_'))
			hdhs->var_name[hdhs->k++] = input[hdhs->i++];
		hdhs->var_name[hdhs->k] = '\0';
		free(hdhs->value);
		hdhs->value = get_env(env_s->env, hdhs->var_name);
	}
}

static void	add_to_result(char *result, t_hdh *hdhs)
{
	int	i;

	i = 0;
	if (hdhs->value)
	{
		while (hdhs->value[i])
			result[hdhs->j++] = hdhs->value[i++];
	}
	else
	{
		result[hdhs->j++] = '$';
		while (hdhs->x < hdhs->k)
		{
			result[hdhs->j++] = hdhs->var_name[hdhs->x++];
		}
	}
}

static int	init_heredoc_values(const char *input, t_hdh **hdhs, char **result)
{
	if (!(*hdhs))
		return (1);
	(*hdhs)->var_name = malloc(256);
	if (!(*hdhs)->var_name)
		return (1);
	(*hdhs)->value = malloc(1);
	if (!(*hdhs)->value)
		return (1);
	*result = malloc(strlen(input) + 512);
	if (!(*result))
		return (1);
	(*hdhs)->i = 0;
	(*hdhs)->j = 0;
	(*hdhs)->x = 0;
	return (0);
}

char	*convert_all_env_heredoc(const char *input, t_env_s *env_s)
{
	char	*result;
	t_hdh	*hdhs;

	hdhs = malloc(sizeof(t_hdh));
	if (init_heredoc_values(input, &hdhs, &result))
		return (NULL);
	while (input[hdhs->i])
	{
		if (input[hdhs->i] == '$')
		{
			hdhs->k = 0;
			hdhs->i++;
			set_value(input, env_s, hdhs);
			add_to_result(result, hdhs);
		}
		else
			result[hdhs->j++] = input[hdhs->i++];
	}
	free(hdhs->var_name);
	free(hdhs->value);
	result[hdhs->j] = '\0';
	free(hdhs);
	return (result);
}
