/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jreis-de <jreis-de@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 13:43:46 by jreis-de          #+#    #+#             */
/*   Updated: 2026/11/21 18:50:00 by jreis-de         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/codexion.h"

void    free_simulation(t_simulation *sim)
{
    if (sim)
    {
        if (sim->dongles)
            cleanup_dongles(sim->dongles, sim->args->number_of_coders);
        if (sim->coders)
            cleanup_coders(sim->coders);
        if (sim->mutex_log_initialized)
            pthread_mutex_destroy(&sim->mutex_log);
        free(sim);
    }
}

void    cleanup_dongles(t_dongle *dongles, int nbr_mutexes)
{
    int    i;

    if (dongles)
    {
        i = 0;
        while (i < nbr_mutexes)
        {
            pthread_mutex_destroy(&dongles[i].mutex_dongle);
            i++;
        }
        free(dongles);
    }
}

void    cleanup_coders(t_coder *coders)
{
    if (coders)
        free(coders);
}
