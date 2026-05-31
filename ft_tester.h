/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tester.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: victor <victor.horel@learner.42.tech>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 19:03:11 by victor            #+#    #+#             */
/*   Updated: 2026/05/31 20:07:51 by victor           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_TESTER_H
# define FT_TESTER_H

# include <stdio.h>
# include <unistd.h>
# include <stdarg.h>
# include <fcntl.h>
# include <stdint.h>
# include <limits.h>

typedef struct s_tester_format
{
	int		width_is_star;
	int		star_width;
	int		precision_is_star;
	int		star_precision;
	char	specifier;
}	t_tester_format;

int			ft_tester(char type_test, const char *format, ...);

const char	*ft_parse_tester_format(const char *format,
				t_tester_format *frm, va_list *arg);

int			ft_vprintf(const char *format, va_list *arg);

/*    utils    */
void		ft_putbuffer_fd(char *buffer, int size, int fd);
int			ft_isflag(char chr);
int			ft_isspecifier(char chr);
void		ft_putptr_fd(uintptr_t ptr, int fd);
void		ft_putu64_fd(uint64_t u64, int fd);
void		ft_putbase_u64_fd(uint64_t u64, int base, char *set, int fd);

/*    libft    */
int			ft_isdigit(int c);
void		ft_putstr_fd(char *s, int fd);
void		ft_putendl_fd(char *s, int fd);
void		ft_putnbr_fd(int n, int fd);
size_t		ft_strlen(const char *s);
int			ft_strncmp(const char *s1, const char *s2, size_t n);
int			ft_memcmp(const void *pointer1, const void *pointer2, size_t size);

/*    tests    */
void		ft_test_c(void);
void		ft_test_s(void);
void		ft_test_p(void);
void		ft_test_d(void);
void		ft_test_i(void);
void		ft_test_u(void);
void		ft_test_x(void);
void		ft_test_xx(void);
void		ft_test_f(void);
void		ft_test_percent(void);

#endif
