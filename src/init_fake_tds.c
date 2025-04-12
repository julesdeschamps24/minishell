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
    // Commandes valides
    t_tds *node_cat = create_node("cat", "input.txt", IS_CMD);            // fichier source
    t_tds *node_tr = create_node("tr", "'a-z' 'A-Z'", IS_CMD);            // transformation
    t_tds *node_grep = create_node("grep", "HELLO", IS_CMD);             // filtre
    t_tds *node_echo = create_node("echo", "\"done processing\"", IS_CMD); // message final

    // outfile > grep
    t_tds *outfile = create_node(NULL, NULL, IS_OUTFILE);
    outfile->left_root = node_grep;

    // infile < cat
    t_tds *infile = create_node(NULL, NULL, IS_INFILE);
    infile->left_root = node_cat;

    // pipe: (cat < infile) | tr
    t_tds *pipe1 = create_node(NULL, NULL, IS_PIPE);
    pipe1->left_root = infile;
    pipe1->right_root = node_tr;

    // pipe: ((cat < infile | tr) | grep > outfile)
    t_tds *pipe2 = create_node(NULL, NULL, IS_PIPE);
    pipe2->left_root = pipe1;
    pipe2->right_root = outfile;

    // AND: ((...) && echo "done")
    t_tds *and_node = create_node(NULL, NULL, IS_AND);
    and_node->left_root = pipe2;
    and_node->right_root = node_echo;

    // assigner l’arbre à la donnée principale
    data->tds = and_node;
}
