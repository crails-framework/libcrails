#ifndef  CRAILS_REQUEST_HPP
# define CRAILS_REQUEST_HPP

# include "server.hpp"
# include "params.hpp"
# include "server/connection.hpp"
# include "http_response.hpp"
# include "exception_catcher.hpp"
# include "utils/timer.hpp"
# include <crails/shared_vars.hpp>
# include <mutex>
# include <future>
# include <optional>

namespace Crails
{
  class ExceptionCatcher;
  namespace Tests { class Request; }

  class Context : public std::enable_shared_from_this<Context>
  {
    friend class ExceptionCatcher;
    friend class Connection;
    friend class Tests::Request;
    bool                               handled = false;
    std::atomic_flag                   finished = ATOMIC_FLAG_INIT;
    const Server&                      server;
    std::promise<unsigned short>       end_promise;
    std::shared_future<unsigned short> end_future;
    std::optional<HttpVerb>            method_override;
  public:
    Context(const Server& server, Connection& connection);
    ~Context();

    std::shared_ptr<Connection>  connection;
    BuildingResponse             response;
    Params                       params;
    SharedVars                   vars;
    Utils::Timer                 timer;
    mutable std::recursive_mutex mutex;

    void protect(std::function<void()>);
    std::shared_future<unsigned short> get_future() { return end_future; }
    bool is_finished() const { return finished.test(); }

    HttpVerb method() const;
    void override_method(HttpVerb verb) { method_override = verb; }

  protected:
    void run();
  private:
    void run_parser(Server::RequestParsers::const_iterator, std::function<void(bool)>);
    void run_handler(Server::RequestHandlers::const_iterator, std::function<void(bool)>);

    void on_parsed(bool parsed);
    void on_handled(bool handled);
    void on_finished();
    std::string responding_to_string();
  };
}

#endif
