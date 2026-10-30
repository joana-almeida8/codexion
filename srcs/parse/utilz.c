/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utilz.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jreis-de <jreis-de@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 18:25:30 by jreis-de          #+#    #+#             */
/*   Updated: 2026/10/30 18:47:30 by jreis-de         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/codexion.h"

void	free_input(t_input *input)
{
	if (!input)
		return ;
	if (input->scheduler)
		free(input->scheduler);
	free(input);
}

void	ft_error(char *message)
{
	fprintf(stderr, "\n%s\n\n", message);
}

int	ft_isdigit(int c)
{
	return (c >= '0' && c <= '9');
}

int	validate_digits(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (1);
		i++;
	}
	return (0);
}
