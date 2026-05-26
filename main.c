/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: victor <victor.horel@learner.42.tech>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 19:15:24 by victor            #+#    #+#             */
/*   Updated: 2026/05/26 14:36:29 by victor           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_tester.h"

static void	ft_remove_logfiles(void);
static void	ft_test_all(void);

int	main(int argc, char **argv)
{
	char	*sep;
	
	sep = "--------------------------------------------------";
	ft_remove_logfiles();
	if (argc == 2)
	{
		if (!ft_strncmp(*(argv + 1), "c", 2))
		{
			write(1, "\n", 1);
			ft_putendl_fd(sep, 1);
			ft_putendl_fd("PRINTF TESTER FOR %c", 1);
			ft_putendl_fd(sep, 1);
			write(1, "\n", 1);
			ft_test_c();
		}
		if (!ft_strncmp(*(argv + 1), "s", 2))
		{
			write(1, "\n", 1);
			ft_putendl_fd(sep, 1);
			ft_putendl_fd("PRINTF TESTER FOR %s", 1);
			ft_putendl_fd(sep, 1);
			write(1, "\n", 1);
			ft_test_s();
		}
		if (!ft_strncmp(*(argv + 1), "p", 2))
		{
			write(1, "\n", 1);
			ft_putendl_fd(sep, 1);
			ft_putendl_fd("PRINTF TESTER FOR %p", 1);
			ft_putendl_fd(sep, 1);
			write(1, "\n", 1);
			ft_test_p();
		}
		if (!ft_strncmp(*(argv + 1), "d", 2))
		{
			write(1, "\n", 1);
			ft_putendl_fd(sep, 1);
			ft_putendl_fd("PRINTF TESTER FOR %d", 1);
			ft_putendl_fd(sep, 1);
			write(1, "\n", 1);
			ft_test_d();
		}
		if (!ft_strncmp(*(argv + 1), "i", 2))
		{
			write(1, "\n", 1);
			ft_putendl_fd(sep, 1);
			ft_putendl_fd("PRINTF TESTER FOR %i", 1);
			ft_putendl_fd(sep, 1);
			write(1, "\n", 1);
			ft_test_i();
		}
		if (!ft_strncmp(*(argv + 1), "u", 2))
		{
			write(1, "\n", 1);
			ft_putendl_fd(sep, 1);
			ft_putendl_fd("PRINTF TESTER FOR %u", 1);
			ft_putendl_fd(sep, 1);
			write(1, "\n", 1);
			ft_test_u();
		}
		if (!ft_strncmp(*(argv + 1), "x", 2))
		{
			write(1, "\n", 1);
			ft_putendl_fd(sep, 1);
			ft_putendl_fd("PRINTF TESTER FOR %x", 1);
			ft_putendl_fd(sep, 1);
			write(1, "\n", 1);
			ft_test_x();
		}
		if (!ft_strncmp(*(argv + 1), "X", 2))
		{
			write(1, "\n", 1);
			ft_putendl_fd(sep, 1);
			ft_putendl_fd("PRINTF TESTER FOR %X", 1);
			ft_putendl_fd(sep, 1);
			write(1, "\n", 1);
			ft_test_xx();
		}
		if (!ft_strncmp(*(argv + 1), "f", 2))
		{
			write(1, "\n", 1);
			ft_putendl_fd(sep, 1);
			ft_putendl_fd("PRINTF TESTER FOR %f", 1);
			ft_putendl_fd(sep, 1);
			write(1, "\n", 1);
			ft_test_f();
		}
		if (!ft_strncmp(*(argv + 1), "%", 2))
		{
			write(1, "\n", 1);
			ft_putendl_fd(sep, 1);
			ft_putendl_fd("PRINTF TESTER FOR %%", 1);
			ft_putendl_fd(sep, 1);
			write(1, "\n", 1);
			ft_test_percent();
		}
	}
	else
		ft_test_all();
	return (0);
}

static void	ft_remove_logfiles(void)
{
	remove("SUCCED_LOG.txt");
	remove("FAILED_LOG.txt");
}

static void	ft_test_all(void)
{
	ft_putendl_fd("\n--------------------------------------------------", 1);
	ft_putendl_fd("PRINTF TESTER FOR ALL", 1);
	ft_putendl_fd("--------------------------------------------------\n", 1);
	ft_test_c();
	ft_test_s();
	ft_test_p();
	ft_test_d();
	ft_test_i();
	ft_test_u();
	ft_test_x();
	ft_test_xx();
	ft_test_f();
	ft_test_percent();
}
