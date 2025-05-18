#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void	print_type(t_type type)
{
	if (type == WORD)
		printf("WORD\n");
	if (type == OPERATOR)
		printf("OPERATOR\n");
	if (type == REDIRECTION)
		printf("REDIRECTION\n");
	if (type == PAR)
		printf("PAR\n");
	if (type == S_QUOTE)
		printf("S_QUOTE\n");
	if (type == D_QUOTE)
		printf("D_QUOTE\n");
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
	if(cat == IS_PARENTHESIS)
		printf("cat: is_parenthesis");
}

void	print_array(char **array)
{
	int i;

	i = 0;
	if(array != NULL)
	{
		while (array[i])
		{
			printf("%s\n", array[i]);
			i++;
		}
	}
	else
		printf("empty array\n");
}

void	print_tds(t_tds *tds)
{
	int	i;

	i = 0;
	// printf("is_ambigous: %d   ", tds->is_ambigous);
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
