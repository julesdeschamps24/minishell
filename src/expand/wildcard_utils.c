#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>


// path a peu-etre gerer
//
// if()
//
bool	pattern_matching(char *str, char *file, t_wildcards *token)
{
	int	start;

	if (token->is_start == true)
	{
		start = ft_strlen(file) - ft_strlen(str);
		if (start < 0)
			return (false);
		if (ft_strncmp(str, &file[start], ft_strlen(str)) == 0)
			return (true);
	}
	if (token->is_middle == true)
	{
		if (ft_strnstr(file, str, ft_strlen(file)) != NULL)
			return (true);
	}
	if (token->is_end == true)
	{
		if (ft_strncmp(str, file, ft_strlen(str)) == 0)
			return (true);
	}
	return (false);
}

int	token_counter(char *str)
{
	int	i;
	int	size;

	i = 0;
	size = 0;
	while (str[i])
	{
		if (str[i] != '*' && str[i] != '\0')
		{
			while (str[i] != '*' && str[i] != '\0')
				i++;
			size++;
		}
		else
		{
			while (str[i] == '*')
				i++;
		}
	}
	return (size);
}

