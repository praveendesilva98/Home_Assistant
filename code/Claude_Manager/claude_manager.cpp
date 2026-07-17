#include "claude_manager.h"
#include <curl/curl.h>
#include <iostream>

using json = nlohmann::json;

ClaudeManager::ClaudeManager(const std::string& api_key, const std::string& model)
    : api_key(api_key), model(model)
{
    conversation_history = json::array();
}

size_t ClaudeManager::writeCallback(void* contents, size_t size, size_t nmemb, std::string* out)
{
    size_t total = size * nmemb;
    out->append(static_cast<char*>(contents), total);
    return total;
}

void ClaudeManager::resetConversation()
{
    conversation_history = json::array();
}

std::string ClaudeManager::sendMessage(const std::string& user_message)
{
    conversation_history.push_back({{"role", "user"}, {"content", user_message}});

    CURL* curl = curl_easy_init();
    if (!curl)
    {
        return "Error: could not initialize curl";
    }

    json payload = {
        {"model", model},
        {"max_tokens", 1024},
        {"messages", conversation_history}
    };

    std::string payload_str = payload.dump();
    std::string response;

    struct curl_slist* headers = nullptr;
    headers = curl_slist_append(headers, ("x-api-key: " + api_key).c_str());
    headers = curl_slist_append(headers, "anthropic-version: 2023-06-01");
    headers = curl_slist_append(headers, "content-type: application/json");

    curl_easy_setopt(curl, CURLOPT_URL, "https://api.anthropic.com/v1/messages");
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, payload_str.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);

    CURLcode res = curl_easy_perform(curl);
    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK)
    {
        return std::string("Error: request failed - ") + curl_easy_strerror(res);
    }

    try
    {
        json data = json::parse(response);

        if (data.contains("error"))
        {
            return "Claude API error: " + data["error"].value("message", "unknown error");
        }

        std::string reply_text;
        for (const auto& block : data["content"])
        {
            if (block.contains("type") && block["type"] == "text")
            {
                reply_text = block["text"];
                break;
            }
        }

        if (reply_text.empty())
        {
            return "Error: no text content in response";
        }

        conversation_history.push_back({{"role", "assistant"}, {"content", reply_text}});

        return reply_text;
    }
    catch (const json::exception& e)
    {
        std::cerr << "Failed to parse Claude response: " << e.what() << std::endl;
        return "Error: could not parse response";
    }
}