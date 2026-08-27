/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lupayet <lupayet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/26 00:36:24 by lupayet           #+#    #+#             */
/*   Updated: 2026/08/27 09:33:10 by lupayet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "webserv.hpp"
#include "Server.hpp"

int	main()
{
	Server	srv;

	srv.init();
	while (srv._isRunning)
	{
		poll(srv._pollFds.data(), srv._pollFds.size(), -1);
		for (size_t i = 0; i < srv._pollFds.size(); i++)
		{
			if (srv._pollFds[i].revents & POLLIN)
			{
				for (size_t j = 0; j < srv._A.size(); j++)
				{
					if (srv._pollFds[i].fd == srv._A[j]->getFd())
					{
						srv._A[j]->action();
						if (srv.closeConnection() == srv._pollFds[i].fd)
						{
							delete srv._A[j];
							srv._pollFds.erase(srv._pollFds.begin() + i);
							srv._A.erase(srv._A.begin() + j);
							srv._closeConnection = -1;
						}
					}
				}
			}
		}
	}
}