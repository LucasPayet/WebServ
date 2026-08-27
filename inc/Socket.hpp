/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Socket.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lupayet <lupayet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 00:51:43 by lupayet           #+#    #+#             */
/*   Updated: 2026/08/27 09:11:59 by lupayet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "webserv.hpp"
#include "AAction.hpp"

class	Socket : public AAction
{
	public:
		Socket(int fd);
		Socket(const Socket &cpy);
		Socket	&operator=(const Socket &other);
		~Socket();
		void	action();
	private:
		Socket();
};
