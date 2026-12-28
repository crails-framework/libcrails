#include "parse_cookie_values.hpp"
#include "../url.hpp"
#include <crails/utils/cookies.hpp>

using namespace std;

namespace Crails
{
  void parse_cookie_values(const string& str, std::function<bool (const std::string&, const std::string&)> callback)
  {
    split_cookies(str, [&callback](string_view name, string_view value)
    {
      return callback(Url::decode(name), Url::decode(value));
    });
  }
}
