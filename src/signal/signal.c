#include "minishell.h"



static void signal_handler(int signal , siginfo_t *info, void *data)
{
    (void)data;
    (void)info;
    if(signal == SIGINT) //Ctrl+C
    {
        status_signal = 1;
        printf("\n");
    }
    else if(signal == SIGQUIT)
        status_signal = 2;
}

void signal_init()
{
    struct sigaction signal;
    signal.sa_sigaction = signal_handler;
	sigaction(SIGINT, &signal, NULL);
	sigaction(SIGQUIT, &signal, NULL);

}