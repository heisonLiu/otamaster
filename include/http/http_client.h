#ifndef HTTP_CLIENT_H
#define HTTP_CLIENT_H

#include <string>
#include <map>

namespace ota {

struct HttpResponse {
    int code;                           // HTTP status code
    std::string body;                   // Response body
    std::map<std::string, std::string> headers;  // Response headers
};

class HttpClient {
public:
    HttpClient();
    ~HttpClient();

    /**
     * Initialize HTTP client
     * @param base_url: Base URL (e.g., "https://api.example.com")
     * @return true if successful
     */
    bool initialize(const std::string& base_url);

    /**
     * Send POST request
     * @param endpoint: API endpoint (e.g., "/vehicle-api/v2/auth/init")
     * @param request_body: JSON request body
     * @param response: Output response object
     * @return true if request succeeded
     */
    bool post(
        const std::string& endpoint,
        const std::string& request_body,
        HttpResponse& response
    );

    /**
     * Close connection
     */
    void close();

private:
    std::string base_url_;
    bool initialized_;
};

}  // namespace ota

#endif  // HTTP_CLIENT_H
