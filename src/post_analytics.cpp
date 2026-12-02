#include "post_analytics/client.hpp"
#include <curl/curl.h>
#include <stdexcept>
#include <utility>

namespace {
size_t append_response(char* data, size_t size, size_t count, void* output) {
  static_cast<std::string*>(output)->append(data, size * count);
  return size * count;
}
}

namespace post_analytics {
Client::Client(std::string api_key, std::string host, std::chrono::milliseconds timeout)
    : api_key_(std::move(api_key)), host_(std::move(host)), timeout_(timeout) {
  while (!host_.empty() && host_.back() == '/') host_.pop_back();
  if (api_key_.empty()) throw std::invalid_argument("project API key is required");
  if (host_.rfind("https://", 0) != 0 && host_.rfind("http://", 0) != 0) throw std::invalid_argument("host must be an absolute HTTP(S) URL");
  if (timeout_.count() <= 0) throw std::invalid_argument("timeout must be positive");
}

void Client::capture(const std::string& event, const std::string& distinct_id, nlohmann::json properties) const {
  if (event.empty() || distinct_id.empty()) throw std::invalid_argument("event and distinct ID are required");
  properties["$lib"] = "post-analytics-cpp";
  properties["$lib_version"] = "0.1.0";
  post("/i/v0/e/", {{"api_key", api_key_}, {"event", event}, {"distinct_id", distinct_id}, {"properties", properties}});
}

nlohmann::json Client::identify(const std::string& user_id, const std::string& anonymous_id, nlohmann::json properties) const {
  nlohmann::json fields = {{"$set", properties}};
  if (!anonymous_id.empty()) fields["$anon_distinct_id"] = anonymous_id;
  return post("/i/v0/e/", {{"api_key", api_key_}, {"event", "$identify"}, {"distinct_id", user_id}, {"properties", fields}});
}

nlohmann::json Client::load_feature_flags(const std::string& distinct_id) const {
  return post("/flags/?v=2", {{"api_key", api_key_}, {"distinct_id", distinct_id}});
}

nlohmann::json Client::post(const std::string& path, const nlohmann::json& payload) const {
  CURL* handle = curl_easy_init();
  if (!handle) throw std::runtime_error("could not initialize libcurl");
  std::string response;
  const std::string url = host_ + path;
  const std::string body = payload.dump();
  struct curl_slist* headers = nullptr;
  headers = curl_slist_append(headers, "Content-Type: application/json");
  curl_easy_setopt(handle, CURLOPT_URL, url.c_str());
  curl_easy_setopt(handle, CURLOPT_HTTPHEADER, headers);
  curl_easy_setopt(handle, CURLOPT_POSTFIELDS, body.c_str());
  curl_easy_setopt(handle, CURLOPT_TIMEOUT_MS, static_cast<long>(timeout_.count()));
  curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, append_response);
  curl_easy_setopt(handle, CURLOPT_WRITEDATA, &response);
  const CURLcode result = curl_easy_perform(handle);
  long status = 0;
  curl_easy_getinfo(handle, CURLINFO_RESPONSE_CODE, &status);
  curl_slist_free_all(headers);
  curl_easy_cleanup(handle);
  if (result != CURLE_OK) throw std::runtime_error(curl_easy_strerror(result));
  if (status < 200 || status >= 300) throw std::runtime_error("Post Analytics returned HTTP " + std::to_string(status) + ": " + response);
  return response.empty() ? nlohmann::json::object() : nlohmann::json::parse(response);
}
}
