#include <curl/curl.h>
#include <iostream>
#include <sstream>
#include <string>
#include <iomanip>
#include <cstdlib>
#include "json.hpp"
using namespace std;
using nlohmann::json;

static size_t WriteCallback(void* contents, size_t size, size_t nmemb, string* s) {
    size_t newLength = size * nmemb;
    s->append((char*)contents, newLength);
    return newLength;
}

string ask(const string& prompt)
{
    const char* apiKey_env = getenv("API_KEY");

    if (apiKey_env == nullptr) {
        cerr << "CRITICAL ERROR: GEMINI_API_KEY environment variable is not set!" << endl;
        return "1"; // Stop execution
    }
    string apiKey = apiKey_env;
    string readBuffer;

    CURL* curl = curl_easy_init();
    if (!curl) {
        cerr << "Failed to initialize CURL" << endl;
        return "";
    }

    json body = {
        {"model", "gemini-3.1-flash-lite"},
        {"messages", json::array({ json{{"role","user"}, {"content", prompt}} })},
        {"max_tokens", 500},
        {"temperature", 1}
    };
    string jsonData = body.dump();

    struct curl_slist* headers = nullptr;
    string auth = "Authorization: Bearer " + apiKey;
    headers = curl_slist_append(headers, auth.c_str());
    headers = curl_slist_append(headers, "Content-Type: application/json");

    curl_easy_setopt(curl, CURLOPT_URL, "https://generativelanguage.googleapis.com/v1beta/openai/chat/completions");
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, jsonData.c_str());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, (long)jsonData.size());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);

    // CA bundle (adjust path if needed)
    curl_easy_setopt(curl, CURLOPT_CAINFO, "ca-bundle.crt");

   //url_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);
   //url_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 10L);
    curl_easy_setopt(curl, CURLOPT_VERBOSE, 0L);

    CURLcode res = curl_easy_perform(curl);

    if (res != CURLE_OK) {
        cerr << "curl_easy_perform() failed: " << curl_easy_strerror(res) << endl;
    }
    else
    {
        long http_code = 0;
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
        cerr<<http_code<<endl;
        if (http_code != 200) {
             cerr << "HTTP error: " << http_code << "\nResponse: " << readBuffer << endl;
            }
        else {

                if (readBuffer.empty()) {
                    cerr << "Empty response body; nothing to parse.\n";
                } 
                else 
                {
                        
                    try 
                    {
                        auto j = json::parse(readBuffer);
                        if (j.contains("choices") && j["choices"].is_array() && !j["choices"].empty())
                        {
                            const auto& first = j["choices"][0];
                            if (first.is_object() && first.contains("message") && first["message"].is_object() &&
                                first["message"].contains("content") && first["message"]["content"].is_string())
                            {
                                string content = first["message"]["content"].get<string>();
                                return content;
                            } else if (first.contains("text") && first["text"].is_string()) {
                                // fallback for older style responses
                                return first["text"].get<string>();
                            } 
                        } 
                        else {
                            return j.dump(2);
                        }
                    }
                    catch (const std::exception& e) {
                        cerr << "Failed to parse JSON: " << e.what();
                        return readBuffer;
                    }
            }
        }
    }

    if (headers) curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    
}

