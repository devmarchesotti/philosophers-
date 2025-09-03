/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dalara-s <dalara-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 15:33:48 by dalara-s          #+#    #+#             */
/*   Updated: 2025/04/09 14:58:55 by dalara-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	all_num(char *arg)
{
	int	i;

	i = 0;
	while (arg[i] != '\0')
	{
		if (arg[i] < '0' || arg[i] > '9')
			return (1);
		i++;
	}
	return (0);
}

int	check_valid_args(char **argv)
{
	if (ft_atoi(argv[1]) > 200 || ft_atoi(argv[1]) <= 0
		|| all_num(argv[1]) == 1)
		return (write(1, "number of philos wrong\n", 24), 1);
	if (ft_atoi(argv[2]) <= 0 || all_num(argv[2]) == 1)
		return (write(1, "argv 2 wrong(die)\n", 19), 1);
	if (ft_atoi(argv[3]) <= 0 || all_num(argv[3]) == 1)
		return (write(1, "argv 3 wrong(eat)\n", 19), 1);
	if (ft_atoi(argv[4]) <= 0 || all_num(argv[4]) == 1)
		return (write(1, "argv 4 wrong(sleep)\n", 21), 1);
	if (argv[5] && (ft_atoi(argv[5]) < 0 || all_num(argv[5]) == 1))
		return (write(1, "argv 5 wrong(n each philo must eat)\n",
				37), 1);
	return (0);
}

int	main(int argc, char **argv)
{
	t_program		program;
	t_philo			*philos;
	pthread_mutex_t	*forks;

	philos = malloc(sizeof(t_philo) * ft_atoi(argv[1]));
	forks = malloc(sizeof(pthread_mutex_t) * ft_atoi(argv[1]));
	if (argc != 5 && argc != 6)
		return (write(2, "Wrong argument count\n", 22), 1);
	if (check_valid_args(argv) == 1)
		return (1);
	init_program(&program, philos);
	init_forks(forks, ft_atoi(argv[1]));
	init_philos(philos, &program, forks, argv);
	thread_create(&program, forks);
	free_all(NULL, &program, forks);
	return (0);
}
