#pragma once

#include <chrono>
#include <map>
#include <nlohmann/json.hpp>
#include <string>

namespace post_analytics {
class Client {
 public:
  Client(std::string api_key, std::string host, std::chrono::milliseconds timeout = std::chrono::seconds(10));
  void capture(const std::string& event, const std::string& distinct_id, nlohmann::json properties = nlohmann::json::object()) const;
  nlohmann::json identify(const std::string& user_id, const std::string& anonymous_id, nlohmann::json properties = nlohmann::json::object()) const;
  nlohmann::json load_feature_flags(const std::string& distinct_id) const;
 private:
  nlohmann::json post(const std::string& path, const nlohmann::json& payload) const;
  std::string api_key_, host_;
  std::chrono::milliseconds timeout_;
};
}
