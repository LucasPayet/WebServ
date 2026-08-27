/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Socket.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lupayet <lupayet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 01:12:14 by lupayet           #+#    #+#             */
/*   Updated: 2026/08/27 09:13:01 by lupayet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Socket.hpp"
#include "Server.hpp"
#include "Request.hpp"

Socket::Socket(int fd)
{
	_fd = fd;
	#if DEBUG
	std::cout << "Socket constructor called" << std::endl;
	#endif
}

Socket::Socket(const Socket &cpy)
{
	_fd = cpy._fd;
	#if DEBUG
	std::cout << "Socket copy constructor called" << std::endl;
	#endif
}

Socket	&Socket::operator=(const Socket &other)
{
	if (this != &other)
		_fd = other._fd;
	#if DEBUG
	std::cout << "Socket copy assignement operator called" << std::endl;
	#endif
	return (*this);
}

Socket::~Socket()
{
	#if DEBUG
	std::cout << "Socket destructor called" << std::endl;
	#endif
}

void	Socket::action()
{
	int	cfd;
	Request	*r;

	cfd = accept(_fd, NULL, NULL);
	fcntl(cfd, F_SETFL, O_NONBLOCK);
	if (!cfd)
		std::cerr << "Error Accept" << std::endl;
	r = new Request(cfd);
	if (!r)
		std::cerr << "Error creating new Request" << std::endl;
	Server::addToPoll(cfd);
	Server::addToAction(r);
}