/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   DSA_exec.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Code <Code@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 17:56:10 by Code              #+#    #+#             */
/*   Updated: 2025/04/01 19:28:09 by Code             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Fonction pour exécuter une commande sans utiliser system()
int execute_command(char *command) {
    pid_t pid = fork();  // Créer un processus fils

    if (pid == -1) {
        // Si fork échoue
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        // Dans le processus fils
        char *argv[] = {command, NULL};  // Argument pour execvp (commande sans arguments)
        
        if (execvp(command, argv) == -1) {
            // Si execvp échoue
            perror("execvp");
            exit(1);
        }
    } else {
        // Dans le processus parent
        int status;
        waitpid(pid, &status, 0);  // Attendre que le processus fils termine
        return WEXITSTATUS(status);  // Retourner le code de sortie du processus fils
    }
}

// Fonction pour exécuter l'arbre binaire
int dsa_exec(t_token *node) {
    if (node == NULL) {
        return 0;
    }

    // Si c'est une commande, on l'exécute
    if (node->root_left == NULL && node->root_right == NULL) {
        return execute_command(node->content);
    }

    // Si c'est un opérateur, on l'applique entre les sous-arbres
    if (strcmp(node->content, "&&") == 0) {
        // Si le sous-arbre gauche réussit (code retour 0), on exécute le sous-arbre droit
        if (dsa_exec(node->root_left) == 0) {
            return dsa_exec(node->root_right);
        }
        return 1; // Si le sous-arbre gauche échoue
    }
    else if (strcmp(node->content, "||") == 0) {
        // Si le sous-arbre gauche échoue (code retour non-0), on exécute le sous-arbre droit
        if (dsa_exec(node->root_left) != 0) {
            return dsa_exec(node->root_right);
        }
        return 0; // Si le sous-arbre gauche réussit
    }
    else if (strcmp(node->content, "|") == 0) {
        // Rediriger la sortie du sous-arbre gauche vers le sous-arbre droit
        int pipefd[2];
        pid_t pid;

        if (pipe(pipefd) == -1) {
            perror("pipe");
            return 1;
        }

        if ((pid = fork()) == -1) {
            perror("fork");
            return 1;
        }

        if (pid == 0) {
            // Enfant : exécuter le sous-arbre gauche et rediriger vers pipe
            close(pipefd[0]);  // Fermer la lecture
            dup2(pipefd[1], STDOUT_FILENO); // Rediriger la sortie vers pipe
            close(pipefd[1]);
            dsa_exec(node->root_left);
            exit(0);
        } else {
            // Parent : exécuter le sous-arbre droit et lire depuis pipe
            close(pipefd[1]);  // Fermer l'écriture
            dup2(pipefd[0], STDIN_FILENO); // Lire depuis pipe
            close(pipefd[0]);
            dsa_exec(node->root_right);
            wait(NULL);  // Attendre la fin du processus fils
        }
        return 0;
    }
    else if (strcmp(node->content, ">>") == 0 || strcmp(node->content, "<<") == 0) {
        // Redirection de la sortie ou entrée (pas de mise en œuvre détaillée ici)
        return 0;
    }

    // Si l'opérateur n'est pas reconnu
    fprintf(stderr, "Opérateur non reconnu: %s\n", node->content);
    return 1;
}