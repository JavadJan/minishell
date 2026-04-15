/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   evals_3.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 15:31:03 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:31 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_symbol_token(const char *token)
{
	return (ft_strncmp(token, "|", ft_strlen(token)) == 0 || ft_strncmp(token,
			"||", ft_strlen(token)) == 0 || ft_strncmp(token, "&&",
			ft_strlen(token)) == 0 || ft_strncmp(token, "(",
			ft_strlen(token)) == 0 || ft_strncmp(token, "<<",
			ft_strlen(token)) == 0 || ft_strncmp(token, "<",
			ft_strlen(token)) == 0 || ft_strncmp(token, ">>",
			ft_strlen(token)) == 0 || ft_strncmp(token, ">",
			ft_strlen(token)) == 0 || ft_strncmp(token, ";",
			ft_strlen(token)) == 0 || ft_strncmp(token, ")",
			ft_strlen(token)) == 0);
}

int	is_symbol_sub(const char *token)
{
	return (ft_strncmp(token, "|", ft_strlen(token)) == 0 || ft_strncmp(token,
			"||", ft_strlen(token)) == 0 || ft_strncmp(token, "&&",
			ft_strlen(token)) == 0 || ft_strncmp(token, "<<",
			ft_strlen(token)) == 0 || ft_strncmp(token, "<",
			ft_strlen(token)) == 0 || ft_strncmp(token, ">>",
			ft_strlen(token)) == 0 || ft_strncmp(token, ">",
			ft_strlen(token)) == 0 || ft_strncmp(token, ";",
			ft_strlen(token)) == 0);
}

int	is_not_sym_char(char c)
{
	if (c && (is_space(c) || c == '|' || c == ';' || c == '&' || c == '<'
			|| c == '>' || c == '(' || c == ')' || c == '\n'))
		return (0);
	return (1);
}

int	is_tail_char(char c)
{
	if (c == '|' || c == '&' || c == '<' || c == '>')
		return (0);
	return (1);
}
