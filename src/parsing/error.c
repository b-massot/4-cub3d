/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmassot <bmassot@student.42.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 00:00:00 by bmassot          #+#    #+#             */
/*   Updated: 2026/06/17 00:00:00 by bmassot         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

char	*get_error_text(int code)
{
	if (code == FAILED_MEMORY_ALLOCATION)
		return ("Memory allocation failed");
	if (code == MAP_EMPTY)
		return ("Map file is empty");
	if (code == COLOR_INVALID)
		return ("Invalid RGB color format");
	if (code == TEXTURE_INVALID)
		return ("Invalid or missing texture path");
	if (code == DOUBLE_IDENTIFIERS)
		return ("Textures or colors are not unique identifiers");
	if (code == INVALID_MAP)
		return ("Invalid map configuration");
	return ("Unknown error");
}

int	print_error(char *message, int error_code)
{
	if (message)
		ft_putstr_fd("Error\n", 2);
	ft_putstr_fd(message, 2);
	ft_putstr_fd("\n", 2);
	return (error_code);
}
