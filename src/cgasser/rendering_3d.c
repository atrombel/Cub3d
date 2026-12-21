
#include "cgasser.h"
#include "atrombel.h"



void	draw_wall_column(t_data* data)
{
	ft_draw_line(&data->display.frame, data->render.column_x, data->render.start_y,
		data->render.column_x, data->render.end_y , YELLOW);
	if (data->render.start_y . 0)
		ft_draw_line(&data->display.frame, data->render.column_x, 0,
			data->render.column_x, data->render.start_y - 1 , data->id.ceiling_color);
	if ((data->render.end_y < WIN_HEIGHT - 1))
		ft_draw_line(&data->display.frame, data->render.column_x, data->render.end_y + 1,
			data->render.column_x, WIN_HEIGHT - 1, data->id.floor_color);

}

void	wall_height_calculation(t_data* data)
{
	data->render.k = (WIN_WIDTH / 2) / (tan(FOV / 2));
	data->render.ratio = 1 / data->render.corrected_dist ;
	data->render.wall_height = data->render.ratio * data->render.k;
	data->render.start_y = (WIN_HEIGHT / 2) - (data->render.wall_height / 2);
	data->render.end_y = (WIN_HEIGHT / 2) + (data->render.wall_height / 2);
	if (data->render.start_y < 0)
		data->render.start_y = 0;
	if (data->render.end_y >= WIN_HEIGHT)
		data->render.end_y = WIN_HEIGHT - 1;
}
void	fish_eye_correction(t_data* data)
{
	data->render.corrected_dist = cos(data->ray.angle_rel) * data->render.dist_wall;
}


// void	print_value(t_data* data)
// {
// 	printf("render.nbr_ray = %d\n", data->render.nbr_ray);
// 	printf("render.column_x = %d\n", data->render.column_x);
// 	printf("render.dist_wall = %f\n", data->render.dist_wall);
// 	printf("render.k = %f\n", data->render.k);
// 	printf("render.ratio = %f\n", data->render.ratio);
// 	printf("render.wall_height = %f\n", data->render.wall_height);
// 	printf("render.start_y = %d\n", data->render.start_y);
// 	printf("render.end_y = %d\n", data->render.end_y);
// }

void	rendering_3d(t_data* data)
{
	fish_eye_correction(data);
	wall_height_calculation(data);
	// print_value(data);
	draw_wall_column(data);
}
