/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amaazouz <amaazouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 16:41:22 by amaazouz          #+#    #+#             */
/*   Updated: 2026/07/18 10:39:02 by amaazouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>
# include <limits.h>

typedef struct s_heap_node
{
	long	priority;
	void	*data;
}	t_heap_node;

typedef struct s_heap
{
	t_heap_node	*nodes;
	int			size;
	int			capacity;
}	t_heap;

typedef struct s_config
{
	int		num_coders;
	long	time_to_burnout;
	long	time_to_compile;
	long	time_to_debug;
	long	time_to_refactor;
	int		min_compiles;
	long	dongle_cooldown;
	int		scheduler;
}	t_config;

typedef struct s_dongle
{
	long	last_release_ms;
	int		in_use;
}	t_dongle;

typedef struct s_data
{
	t_config		config;
	t_dongle		*dongles;
	long			simulation_start_ms;
	pthread_mutex_t	log_mutex;
	pthread_mutex_t	monitor_mutex;
	pthread_cond_t	monitor_cond;
	pthread_mutex_t	event_mutex;
	pthread_cond_t	event_cond;
	t_heap			*waiters;
	t_heap			*pending;
	int				*claimed;
	int				simulation_active;
}	t_data;

typedef struct s_coder
{
	int				id;
	long			last_compile_ms;
	int				compiles_done;
	pthread_t		tid;
	t_data			*data;
	t_dongle		*left_dongle;
	t_dongle		*right_dongle;
	pthread_mutex_t	sleep_mutex;
	pthread_cond_t	sleep_cond;
	int				granted;
}	t_coder;

typedef struct s_monitor
{
	t_data	*data;
	t_coder	*coders;
}	t_monitor;

/*
** parsing.c
*/
int					is_number(char *c);
int					parse_args(int ac, char **av, t_config *config);

/*
** init.c
*/
int					init_data(t_data *data, t_config *config);
int					init_coder(t_coder **coders, t_data *data);

/*
** coders.c
*/
void				*coder_routine(void *arg);
void				coder_sleep(t_coder *me, long duration_ms);

/*
** coders_utils.c
*/
void				take_dongles(t_coder *me);
void				release_dongles(t_coder *me);
void				do_compile(t_coder *me, t_data *shared);
void				do_debug_refactor(t_coder *me, t_data *shared);

/*
** utils.c
*/
long				current_time_ms(void);
void				safe_print(t_coder *me, char *state);
void				safe_print_pair(t_coder *me);

/*
** dongle.c
*/
int					init_dongles(t_data *data);
void				destroy_dongles(t_data *data);

/*
** dongle_utils.c
*/
long				dongle_priority(t_coder *me);
int					dongle_free(t_dongle *d, long now, long cooldown);
int					pair_ready(t_coder *c, long now, int *claimed);
void				grant_pair(t_coder *c);
void				claim_unready(t_coder *c, long now, int *claimed);

/*
** dongle_scheduler.c
*/
void				serve_ready_waiters(t_data *shared);
long				dongle_wait_deadline(t_data *shared);

/*
** monitor.c
*/
void				*monitor_routine(void *arg);
int					is_simulation_active(t_data *data);
void				broadcast_all_dongles(t_data *data, t_coder *coders);

/*
** monitor_utils.c
*/
struct timespec		next_deadline(t_coder *coders, t_data *data);
int					coder_burned_out(t_data *data, t_coder *coders, int *idx);
int					all_coders_done(t_data *data, t_coder *coders);
void				handle_burnout(t_data *data, t_coder *coders, int idx);
void				end_simulation(t_data *data, t_coder *coders);

/*
** heap.c
*/
t_heap				*new_heap(int capacity);
void				heap_insert(t_heap *h, long priority, void *data);
t_heap_node			heap_extract_min(t_heap *h);
int					heap_is_empty(t_heap *h);
void				heap_destroy(t_heap *h);

/*
** heap_utils.c
*/
void				heap_swap(t_heap *h, int a, int b);
void				heap_shift_up(t_heap *h, int i);
void				heap_shift_down(t_heap *h, int i);

#endif