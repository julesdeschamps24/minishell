#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <stdio.h>
#include <unistd.h>

int	check_first_tok(t_token *tok)
{
	if (tok->type == OPERATOR)
	{
		write(2, "syntax error near'", 19);
		write(2, tok->content, ft_strlen(tok->content));
		write(2, "'\n", 2);
		write(2, "FIRST OPERATOR\n", 15);
		return (1);
	}
	return (0);
}

int	check_unclosed(t_token *tok)
{
	if (tok->close == false && tok->state != NORMAL)
	{
		if (tok->type == PAR)
			write(2, UNCLOSED_PAR, sizeof(UNCLOSED_PAR));
		if (tok->type == SIMPLE_QUOTES || tok->type == DOUBLE_QUOTES)
			write(2, UNCLOSED_QUOTE, sizeof(UNCLOSED_QUOTE));
		return (1);
	}
	return (0);
}

int	check_redirection_tok(t_token *tok)
{
	if (tok->type == REDIRECTION && (tok->next->type == REDIRECTION
			|| tok->next->type == OPERATOR))
	{
		write(2, "syntax error near '", 19);
		write(2, tok->next->content, ft_strlen(tok->next->content));
		write(2, "'\n", 2);
		write(2, "REDIRECTION TOK\n", 17);
		return (1);
	}
	return (0);
}

int	check_operator_tok(t_token *tok)
{
	if (tok->type == OPERATOR && tok->next->type == OPERATOR)
	{
		write(2, "syntax error near '", 19);
		write(2, tok->content, ft_strlen(tok->content));
		write(2, "'\n", 2);
		write(2, "OPERATOR TOK\n", 13);
		return (1);
	}
	return (0);
}

int ope_redir_last_tok(t_token *tok)
{
	if (tok->type == REDIRECTION || tok->type == OPERATOR)
	{
		if(tok->type == REDIRECTION)
			write(2, "syntax error near unexpected token 'newline'\n", 45);
		if(tok->type == OPERATOR)
		{
			write(2, "syntax error near '", 19);
			write(2, tok->content, ft_strlen(tok->content));
			write(2, "'\n", 2);
			write(2, "OPERATOR TOK\n", 13);
		}
		write(2, "LAST TOK", 8);
		return (1);
	}
	return (0);
}

int	error_msg(t_token *tok)
{
	int	valid;

	valid = check_first_tok(tok);
	if (valid == 1)
		return (1);;
	while (tok != NULL)
	{
		valid = check_unclosed(tok);
		if (valid == 1)
			break ;
		if (tok->next != NULL)
		{
			valid = check_redirection_tok(tok);
			if (valid == 1)
				break ;
			valid = check_operator_tok(tok);
			if (valid == 1)
				break ;
		}
		if (tok->next == NULL)
		{
			valid = ope_redir_last_tok(tok);
				if(valid == 1)
					break;
		}
		if (tok->type == REDIRECTION)
		{
			if (strncmp(tok->content, ">>", 2) == 0)
				tok->subtype = APPEND;
			else if (strncmp(tok->content, "<<", 2) == 0)
				tok->subtype = HEREDOC;
			else if (tok->content[0] == '<' && tok->content[1] == '\0')
				tok->subtype = R_IN;
			else if (tok->content[0] == '>' && tok->content[1] == '\0')
				tok->subtype = R_OUT;
			else
				printf("error\n");
		}
		if (tok->type == OPERATOR)
		{
			if (strncmp(tok->content, "&&", 2) == 0)
				tok->subtype = AND;
			else if (strncmp(tok->content, "||", 2) == 0)
				tok->subtype = ELSE;
			else if (tok->content[0] == '|' && tok->content[1] == '\0')
				tok->subtype = PIPE;
			else
				printf("error\n");
		}
		tok = tok->next;
	}
}
