/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manager.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jreis-de <jreis-de@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 20:41:59 by jreis-de          #+#    #+#             */
/*   Updated: 2026/10/31 22:07:14 by jreis-de         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/codexion.h"

int    run_simulation(t_simulation *sim)
{
    
}

int    simulation_manager(t_input *args)
{
    t_simulation    *simulation;

    simulation = init_simulation(args);
    if (!simulation)
        return(free_input(args), ft_error(2, "could not init simulation"), 1);
    if (!run_simulation(simulation))
    {
        free_simulation(simulation);
        free_input(args);
        return(ft_error(2, "simulation unsucessfull"), 1);
    }
    free_simulation(simulation);
    free_input(args);
    return (0);
}
