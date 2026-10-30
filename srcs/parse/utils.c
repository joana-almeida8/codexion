/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jreis-de <jreis-de@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/29 18:26:52 by jreis-de          #+#    #+#             */
/*   Updated: 2026/10/30 18:47:25 by jreis-de         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/codexion.h"

t_input	*init_input_stack(void)
{
	t_input	*input;

	input = malloc(sizeof(t_input));
	if (!input)
		return (free_input(input), NULL);
	input->number_of_coders = 0;
	input->time_to_burnout = 0;
	input->time_to_compile = 0;
	input->time_to_debug = 0;
	input->time_to_refactor = 0;
	input->compiles_required = 0;
	input->dongle_cooldown = 0;
	input->scheduler = NULL;
	return (input);
}

char	*ft_strdup(char *src)
{
	char	*str;
	int		i;

	i = 0;
	while (src[i] != '\0')
		i++;
	str = malloc((i + 1) * sizeof(char));
	if (!str)
		return (NULL);
	i = 0;
	while (src[i] != '\0')
	{
		str[i] = src[i];
		i++;
	}
	str[i] = '\0';
	return (str);
}

long	ft_atol(char *str)
{
	long	res;
	int		sign;
	int		i;

	i = 0;
	sign = 1;
	if ((str[i] == '-' || str[i] == '+') && ft_isdigit(str[i +1]) == 1)
	{
		if (str[i] == '-')
			sign *= -1;
		i++;
	}
	res = 0;
	while (str[i] && ft_isdigit(str[i]) == 1)
	{
		res = (res * 10) + str[i] - '0';
		i++;
	}
	if ((res * sign) < INT_MIN || (res * sign) > INT_MAX)
		return (1);
	return (res * sign);
}
