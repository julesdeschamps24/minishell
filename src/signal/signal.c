#include "minishell.h"



static void signal_handler(int signal , siginfo_t *info, void *data)
{
    // (void)data;
    // (void)info;
    // if(signal == SIGINT)
    // {
    //     printf("salut mon gars\n");
    //     // exit(0);
    //     // free_exec(data);

    // }
    // else if(signal == SIGQUIT)
    // {

    // }

}

void signal_init(t_data *data)
{
    struct sigaction signal;

    signal.sa_sigaction = signal_handler;
	sigaction(SIGINT, &signal, data);
	// sigaction(SIGQUIT, &signal, data);

}