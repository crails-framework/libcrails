#ifndef  CRAILS_HTTP_ERROR_HPP
# define CRAILS_HTTP_ERROR_HPP

# include <exception>
# include "http.hpp"

namespace Crails
{
  struct HttpExceptionBase : public std::exception
  {
    const HttpStatus status;
  protected:
    explicit HttpExceptionBase(HttpStatus status) : status(status) {}
  };

  template<HttpStatus STATUS>
  struct HttpException : public HttpExceptionBase
  {
    HttpException() : HttpExceptionBase(STATUS) {}
  };
}

#endif
