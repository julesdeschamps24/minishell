#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void	append_env_quotes(char **tmp, char *content, int env_size, int size)
{
	while (content[env_size] != '\0')
	{
		(*tmp)[size] = content[env_size];
		env_size++;
		size++;
	}
	(*tmp)[size] = '\0';
}

static int	catch_env(t_data *data, char ***content, int env_size, int size)
{
	int		f_size;
	int		i;
	char	*tmp;

	i = 0;
	while (data->env[i] != NULL)
	{
		if (ft_strncmp((&(**content)[1]), data->env[i], env_size - 1) == 0
			&& data->env[i][env_size - 1] == '=')
		{
			f_size = (ft_strlen(data->env[i]) - env_size);
			tmp = malloc(sizeof(char) * (f_size + size + 1));
			if (!tmp)
				return (1);
			ft_strlcpy(tmp, &data->env[i][env_size], f_size + 1);
			append_env_quotes(&tmp, **content, env_size, f_size);
			free(**content);
			**content = tmp;
			return (0);
		}
		i++;
	}
	return (2);
}

static int	expand_var(char **content, t_data *data)
{
	char	*tmp;
	int		size;
	int		env_size;
	int		status;

	env_size = 0;
	while (ft_isspace((*content)[env_size]) == 0
		&& (*content)[env_size] != '\0')
		env_size++;
	size = ft_strlen(&(*content)[1]) - env_size + 1;
	if (data->is_env == true)
	{
		status = catch_env(data, &content, env_size, size);
		if (status == 0 || status == 1)
			return (status);
	}
	tmp = malloc(sizeof(char) * size + 1);
	if (!tmp)
		return (1);
	append_env_quotes(&tmp, *content, env_size, 0);
	free(*content);
	*content = tmp;
	return (0);
}

static int	priority(t_token *args, t_data *data)
{
	if (args->priority == -1)
	{
		if (args->type == OPERATOR)
		{
			if (args->subtype == ELSE)
				args->priority = 0;
			if (args->subtype == AND)
				args->priority = 1;
			if (args->subtype == PIPE)
				args->priority = 2;
		}
		else if (args->type == REDIRECTION)
		{
			args->priority = 3;
			args->next->priority = 3;
			args->next->subtype = args->subtype;
		}
		else
			args->priority = 4;
		// if (args->state == DOUBLE_QUOTE && args->content[0] == '$'
			// && ft_isspace(args->content[1]) == 0 && args->content[1] != '\0'
			// && args->content[1] != '?')
			// return (expand_var(&args->content, data) == 1);
	}
	return(0);
}

void print_cat(t_cat cat)
{
	if(cat == IS_OR)
		printf("cat: is_or");
	if(cat == IS_AND)
		printf("cat: is_and");
	if(cat == IS_CMD)
		printf("cat: is_cmd");
	if(cat == IS_PIPE)
		printf("cat: is_pipe");
	if(cat == IS_APPEND)
		printf("cat: is_append");
	if(cat == IS_HEREDOC)
		printf("cat: is_heredoc");
	if(cat == IS_OUTFILE)
		printf("cat: is_outfile");
	if(cat == IS_INFILE)
		printf("cat: is_infile");

}

void	print_tds(t_tds *tds)
{
	int	i;

	i = 0;
	if (tds->cat == IS_CMD)
	{
		while (tds->arg[i])
		{
			print_cat(tds->cat);
			printf("   | cmd: %s\n", tds->arg[i]);
			i++;
		}
	}
	else
	{
			print_cat(tds->cat);
			printf("   | cmd: %s\n", tds->cmd);
	}
	if (tds->left_root != NULL)
	{
		printf("  //");
		print_tds(tds->left_root);
	}
	if (tds->right_root != NULL)
	{
		printf("   \\\\");
		print_tds(tds->right_root);
	}
}

int	tree_setup(t_token *args, t_data *data)
{
	t_tds	*head;

	while (args != NULL)
	{
		if (priority(args, data) == 1)
			return (err_msg(MEM_ALLOC_MSG, args, 3, 0));
		if (args->next == NULL)
			break ;
		args = args->next;
	}
	head = new_tds();
	if(!head)
		return (err_msg(MEM_ALLOC_MSG, data, 3, 0));
	create_tds(head, args, NULL);
	// if(create_tds(head, args, NULL) == 1)
	// {
		// free_token(args);
		// return (err_msg(MEM_ALLOC_MSG, head, 4, 0));
	// }
	data->tds = head;
	// print_tds(head);
	return (0);
}
