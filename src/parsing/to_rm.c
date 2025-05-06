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
