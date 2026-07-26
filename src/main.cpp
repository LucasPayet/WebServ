/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lupayet <lupayet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/26 00:36:24 by lupayet           #+#    #+#             */
/*   Updated: 2026/07/26 03:13:21 by lupayet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "webserv.hpp"

int	main()
{
	int	sfd;
	struct sockaddr_in	addr = {};

	addr.sin_family = AF_INET;
	addr.sin_port = htons(80);
	addr.sin_addr.s_addr =  htonl(INADDR_ANY);
	sfd = socket(AF_INET, SOCK_STREAM, 0);
	if (bind(sfd, (struct sockaddr *)&addr, sizeof(addr)))
		return (std::cerr << "bind ERR" << std::endl, 1);
	if (listen(sfd, SOMAXCONN))
		return (std::cerr << "listen ERR" << std::endl, 1);
	int csfd = accept(sfd, NULL, NULL);
	std::cout << "OK" << std::endl;
	std::string res = "<h1>Hello World</h1>";
	send(csfd, res.c_str(), res.size(), 0);
	close(sfd);
	close(csfd);
}