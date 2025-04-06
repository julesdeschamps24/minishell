#include "minishell.h"

t_tds *create_node(const char *cmd, const char *arg, t_cat cat)
{
	t_tds *node = malloc(sizeof(t_tds));
	if (!node)
		return NULL;
	node->cmd = cmd ? strdup(cmd) : NULL;
	node->arg = arg ? strdup(arg) : NULL;
	node->cat = cat;
	node->left_root = NULL;
	node->right_root = NULL;
	return node;
}

void init_fake_tds(t_data *data)
{
    t_tds *node_ls = create_node("ls", "-la", IS_CMD);
	t_tds *node_grep = create_node("grep", ".c", IS_CMD);
	t_tds *node_cat = create_node("cat", "main.c", IS_CMD);
	t_tds *node_file = create_node("echo", "file.txt", IS_CMD);
	t_tds *node_echo = create_node("echo", "\"done\"", IS_CMD);

	t_tds *outfile = create_node(NULL, NULL, IS_OUTFILE);
	outfile->left_root = node_cat;
	outfile->right_root = node_file;

	t_tds *or_node = create_node(NULL, NULL, IS_OR);
	or_node->left_root = node_grep;
	or_node->right_root = outfile;

	t_tds *and_node = create_node(NULL, NULL, IS_AND);
	and_node->left_root = node_ls;
	and_node->right_root = or_node;

	t_tds *pipe_node = create_node(NULL, NULL, IS_PIPE);
	pipe_node->left_root = and_node;
	pipe_node->right_root = node_echo;

	data->tds = pipe_node;
}