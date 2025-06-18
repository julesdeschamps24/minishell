/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenization.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:38:03 by adrouin           #+#    #+#             */
/*   Updated: 2025/06/18 04:06:39 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TOKENIZATION_H
# define TOKENIZATION_H

# include <stdbool.h>

typedef enum s_type
{
	WORD,
	OPERATOR,
	REDIRECTION,
	PAR,
	S_QUOTE,
	D_QUOTE
}					t_type;

typedef enum s_state
{
	NORMAL,
	PARENTHESES,
	S_QUOTE_STATE,
	D_QUOTE_STATE
}					t_state;

typedef enum s_subtype
{
	SB_NULL,
	R_IN,
	R_OUT,
	HEREDOC,
	APPEND,
	PIPE,
	ELSE,
	AND
}					t_subtype;

typedef struct s_tok_data
{
	int				start;
	int				len;
	bool			close;
	t_type			type;
	t_state			state;
}					t_tok_data;

typedef struct s_token
{
	char			*content;
	int				priority;
	bool			close;
	bool			transformed;
	t_state			state;
	t_type			type;
	t_subtype		subtype;
	struct s_token	*next;
	struct s_token	*prev;
	struct s_token	*head;
}					t_token;

#endif
