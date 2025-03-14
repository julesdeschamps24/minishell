#include "minishell.h"
#include "tokenization.h"
#include <stdlib.h>
#include <unistd.h>

//exemple

static void free_state(t_token_type *ptr, int under_floor)
{
	if(under_floor > 0)
		free(ptr);
}

//floor correspond a la structure a free
//under_floor correspond au differentes variables a free a l'interieure d'un structure (d'un floor)
void exit_msg(char *msg, void *ptr, int floor, int under_floor)
{
	t_token_type *tok;

	write(2, msg, ft_strlen(msg));
	if(floor > 0 && under_floor > 0)
	{
		tok = ptr;
		free_state(tok, under_floor);
	}
	exit(1);
}
