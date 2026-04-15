/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_redirection.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhavari <mkhavari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 17:58:27 by asemykin          #+#    #+#             */
/*   Updated: 2026/04/15 21:51:13 by mkhavari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_ast	*make_node_out(char ***tokens, t_node_type type)
{
	t_ast	*node;
	char	**filename;

	if (!(*tokens)[0] || is_symbol_token((*tokens)[0]))
		return (NULL);
	filename = malloc(sizeof(char *) * 2);
	if (!filename)
		return (NULL);
	filename[0] = ft_strdup((*tokens)[0]);
	filename[1] = NULL;
	*tokens += 1;
	node = creat_ast_node(NULL, filename, type);
	if (!node)
		return (NULL);
	return (node);
}

t_ast	*make_node_redir(char ***tokens, t_node_type type, t_env_s *env_s)
{
	t_ast	*node;

	node = NULL;
	if (type == NODE_REDIRECT_OUT || type == NODE_REDIRECT_OUT_APPEND
		|| type == NODE_REDIRECT_IN)
	{
		(*tokens)++;
		(void)env_s;
		node = make_node_out(tokens, type);
	}
	else if (type == NODE_REDIRECT_HEREDOC)
	{
		(*tokens)++;
		node = make_node_doc(tokens, type, env_s);
		return (node);
	}
	return (node);
}

t_ast	*parse_redirection(char ***tokens, t_env_s *env_s)
{
	t_ast	*node;

	node = NULL;
	if (*tokens && *(*tokens) && ft_strncmp(**tokens, "<",
			ft_strlen(**tokens)) == 0)
	{
		node = make_node_redir(tokens, NODE_REDIRECT_IN, env_s);
	}
	else if (*tokens && *(*tokens) && ft_strncmp(**tokens, ">",
			ft_strlen(**tokens)) == 0)
		node = make_node_redir(tokens, NODE_REDIRECT_OUT, env_s);
	else if (*tokens && *(*tokens) && ft_strncmp(**tokens, "<<",
			ft_strlen(**tokens)) == 0)
	{
		node = make_node_redir(tokens, NODE_REDIRECT_HEREDOC, env_s);
	}
	else if (*tokens && *(*tokens) && ft_strncmp(**tokens, ">>",
			ft_strlen(**tokens)) == 0)
		node = make_node_redir(tokens, NODE_REDIRECT_OUT_APPEND, env_s);
	return (node);
}

/*

if (**tokens && ft_strncmp(**tokens,
				"bash: syntax error near unexpected token `newline'",
				ft_strlen(**tokens)) == 0)
		{
			filename[0] = ft_strdup("bash: syntax error near
				unexpected token `newline'");
			filename[1] = NULL;
			(*tokens)++;
			node = creat_ast_node(NULL, filename, type);
			if (!node)
				return (NULL);
		}
		else


cat > file1.txt << EOF
echo $NAME,	hell text   file1.txt
EOF
< file2.txt >> file3.txt > file5.txt | (cmd1 | cmd2 ) | cmd
	&& echo "previus exceuted" || echo "previus not executed"


	cat > file1.txt > file2.txt > file3.txt << EOF
	echo $NAME,	hell text   file1.txt
EOF
	> file2.txt >> file3.txt > file5.txt | (cmd1 | cmd2 ) | cmd
		&& echo "previus exceuted" || echo "previus not executed"

	echo hello >  file.txt file1.txt file2.txt

	cat
> file1.txt > file2.txt > file3 > file4  << EOF
	echo $NAME,
			hell text   file1.txt
EOF
< file5.txt >> file6.txt > file7.txt
		&& echo "previus exceuted" || echo "previus not executed"

<<<<<<< HEAD
cat << eof (ls | grep .txt)
>>>>>>> 5a5e8a8 (error in <<| |EOF, just after EOF there is random char)
=======
cat << eof
>>>>>>> 037fd1c (one step sfter git rebase- -continue)
this is for test
eof


		cat <<EOF
echo "This is a shell script inside a here-doc"
ls | grep ".txt"
EOF
echo fsdfsdf
cat << EOF
	hello
EOF


cat << EOF fiele
EOF



ls
*/

// for every redirection store the file and step forward to the last of file

// static t_ast	*make_node(char ***tokens, NodeType type)
// {
// 	t_ast	*node;

// 	node = malloc(sizeof(t_ast));
// 	if (!node)
// 		return (NULL);
// 	node->type = type;
// 	(*tokens)++;
// 	node->filename = ft_strdup(**tokens);
// 	return (node);
// }