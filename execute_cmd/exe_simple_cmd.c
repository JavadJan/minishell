/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exe_simple_cmd.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/22 10:34:00 by mkhavari          #+#    #+#             */
/*   Updated: 2026/04/15 21:50:51 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	add_last_arg(char **args, t_env_s *env_s)
{
	int	i;

	if (!args || !args[0])
		return ;
	i = 0;
	while (args[i])
		i++;
	if (i > 0 && ft_strncmp(args[i - 1], "$_", ft_strlen(args[0])) != 0)
	{
		free_func(NULL, NULL, &env_s->last_arg);
		env_s->last_arg = ft_strdup(args[i - 1]);
	}
}

void	convert_env_sdquotes_free(char **args, t_env_s *env_s)
{
	int		i;
	char	*tmp_q;
	char	*tmp_env;

	i = 0;
	while (args[i])
	{
		tmp_env = args[i];
		args[i] = convert_to_env_dsquotes(args[i], env_s);
		tmp_q = args[i];
		args[i] = trim_open_quotes(args[i]);
		free(tmp_env);
		free(tmp_q);
		tmp_env = NULL;
		tmp_q = NULL;
		i++;
	}
}

int	is_directory(const char *arg)
{
	struct stat	sb;

	if (stat(arg, &sb) == 0 && S_ISDIR(sb.st_mode))
		return (1);
	return (0);
}

int	check_directorys(t_ast *node)
{
	if (node->args[0] && (ft_strncmp(node->args[0], ".", 1) == 0
			|| ft_strncmp(node->args[0], "/", 1) == 0))
	{
		if (access(node->args[0], X_OK) != 0)
		{
			if (errno == EACCES)
			{
				write(2, " Permission denied\n", 19);
				return (126);
			}
		}
		else if (is_directory(node->args[0]))
		{
			write(2, " Is a directory\n", 16);
			return (126);
		}
	}
	return (0);
}

/*

echo ''
echo 'Hello World'
echo '$USER is cool'
echo '   lots    of   spaces   '
echo 'command | grep something > out.txt'
echo '$HOME > $PATH | ls -la'

echo "Hello    there   from  minishell"
echo "cat lol.c | cat > lol.c"
echo "filename*.c > out.txt | sort"
/bin/ls
echo $?

/bin/doesnotexist
echo $?

touch file
minishell> chmod -x file
/bin/ls
expr $? + $?

*/