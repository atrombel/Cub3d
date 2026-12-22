/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgasser <cgasser@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 14:17:46 by cgasser           #+#    #+#             */
/*   Updated: 2026/12/21 14:22:08 by cgasser          ###   ####lausanne.ch   */
/*                                                                            */
/* ************************************************************************** */

#include "cgasser.h"

int	ft_destroynotify(t_data *data)
{
	data->keys.esc = 1;
	return (0);
}

int	ft_mouse_move(int x, int y, t_data *data)
{
	(void)y;
	if (!data->focused)
		return (0);
	data->mouse.delta_x = x - WIN_WIDTH / 2;
	return (0);
}

int	ft_focus_out(t_data *data)
{
	data->focused = false;
	ft_bzero(&data->keys, sizeof(t_keys));
	data->mouse.delta_x = 0;
	mlx_mouse_show(data->display.mlx_ptr, data->display.win_ptr);
	printf("FOCUS OUT\n");
	return (0);
}

int	ft_focus_in(t_data *data)
{
	data->focused = true;
	data->mouse.delta_x = 0;
//	mlx_mouse_hide(data->display.mlx_ptr, data->display.win_ptr); //à décomenter sur les ordis de l'école: bug sur wsl: après un focus back in la souris ne marchait plus aveccette ligne
	mlx_mouse_move(data->display.mlx_ptr, data->display.win_ptr,
		WIN_WIDTH / 2, WIN_HEIGHT / 2);
	printf("FOCUS IN\n");
	return (0);
}
