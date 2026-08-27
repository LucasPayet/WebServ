/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Request.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lupayet <lupayet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 01:05:24 by lupayet           #+#    #+#             */
/*   Updated: 2026/08/27 14:43:39 by lupayet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "webserv.hpp"
#include "AAction.hpp"

enum rStatus
{
	READING,
	WRITING,
	SENDING,
	TERMINATED
};

class Request : public AAction
{
	public:
		Request(int fd);
		Request(const Request &cpy);
		Request	&operator=(const Request &other);
		~Request();
		void	action();
	private:
		void	getHeader();
		void	getBody();
		void	getRequest();
		void	handleRequest();
		void	sendResponce();
		rStatus		_status;
		std::string _request;
		std::string	_res;
		ssize_t		_sBytes;
		ssize_t		_bodyReceived;
		ssize_t		_bodyLength;
		Request();
};