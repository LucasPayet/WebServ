/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Request.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lupayet <lupayet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 01:52:12 by lupayet           #+#    #+#             */
/*   Updated: 2026/08/27 14:55:54 by lupayet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Request.hpp"
#include "Server.hpp"
#include <cstdlib>

Request::Request(int fd) : _status(READING)
{
	_fd = fd;
	#if DEBUG
	std::cout << "Request constructor called " << _fd << std::endl;
	#endif
}

Request::Request(const Request &cpy) : _status(cpy._status), _res(cpy._res) 
{
	_fd = cpy._fd;
	#if DEBUG
	std::cout << "Request copy constructor called" << std::endl;
	#endif
}

Request	&Request::operator=(const Request &other)
{
	if (this != &other)
	{
		_fd = other._fd;
		_res = other._res;
		_status = other._status;
	}
	#if DEBUG
	std::cout << "Request copy assignement operator called" << std::endl;
	#endif
	return (*this);
}

Request::~Request()
{
	#if DEBUG
	std::cout << "Request destructor called" << std::endl;
	#endif
}

void	Request::getHeader()
{
	char	buffer[4096];
	ssize_t	headerEnd;
	ssize_t bodyStart;
	ssize_t n = recv(_fd, buffer, sizeof(buffer), 0);
	if (n > 0)
	{
		_request.append(buffer, n);
		headerEnd = _request.find("\r\n\r\n");
		if (headerEnd != std::string::npos)
		{
			bodyStart = headerEnd + 4;
			size_t cpos = _request.find("Content-Length: ");
			size_t rpos = _request.find_first_of("\r\n", cpos);
			std::string contentLength = _request.substr(cpos + 16, rpos - (cpos + 16));
			_bodyLength = std::atol(contentLength.c_str());
			_bodyReceived = _request.size() - bodyStart;
		}
	}
	else if (n == 0)
	{
		close(_fd);
		Server::closeConnection() = _fd;
	}	
}

void	Request::getRequest()
{
	char	buffer[4096];
	ssize_t n = recv(_fd, buffer, sizeof(buffer), 0);
	if (n > 0)
	{
		_request.append(buffer, n);
		if (bodyLen < bbody)
		{
			_status = WRITING;
		}
		if (_request.find("\r\n\r\n") != std::string::npos)
		{
			size_t cpos = _request.find("Content-Length: ");
			size_t rpos = _request.find_first_of("\r\n", cpos);
			std::string contentLength = _request.substr(cpos + 16, rpos - (cpos + 16));
			std::cout << contentLength << std::endl;
			bodyLen = std::atoi(contentLength.c_str());
			bbody += n;
		}

	}
	else if (n == 0)
	{
		close(_fd);
		Server::closeConnection() = _fd;
	}
}

void	Request::handleRequest()
{
	_res = _request;
	std::cout << _request << std::endl;
	_status = SENDING;
}
void	Request::sendResponce()
{
	ssize_t n = send(_fd, _res.c_str() + _sBytes, _res.size() - _sBytes, 0);
	if (n > 0)
	{
		_sBytes += n;
		if (_sBytes == static_cast<ssize_t>(_res.size()))
			_status = TERMINATED;
	}
}

void	Request::action()
{
	if (_status == READING)
		getRequest();
	if (_status == WRITING)
		handleRequest();
	if (_status == SENDING)
		sendResponce();
	if (_status == TERMINATED)
	{
		close(_fd);
		Server::_closeConnection = _fd;
	}
}