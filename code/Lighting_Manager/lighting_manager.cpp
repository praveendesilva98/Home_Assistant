#include "lighting_manager.h"
#include <curl/curl.h>
#include <nlohmann/json.hpp>
#include <iostream>

using json = nlohmann::json;

static size_t writeCallback(void* contents, size_t size, size_t nmemb, std::string* out)
{
    size_t total = size * nmemb;
    out->append(static_cast<char*>(contents), total);
    return total;
}

LightingManager::LightingManager(const std::string& ip_address)
    : ip_address(ip_address), light_is_on(false)
{
}

bool LightingManager::sendHttpCommand(const std::string& path)
{
    CURL* curl = curl_easy_init();
    if (!curl)
    {
        return false;
    }

    std::string url = "http://" + ip_address + path;
    std::string response;

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5L);

    CURLcode res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK)
    {
        std::cerr << "Lighting request failed: " << curl_easy_strerror(res) << std::endl;
        return false;
    }

    try
    {
        json data = json::parse(response);
        if (data.contains("ison"))
        {
            light_is_on = data["ison"];
        }
    }
    catch (const json::exception&)
    {
        // Some Shelly responses aren't JSON for certain endpoints — not fatal
    }

    return true;
}

bool LightingManager::turnOn()
{
    bool success = sendHttpCommand("/relay/0?turn=on");
    if (success) light_is_on = true;
    return success;
}

bool LightingManager::turnOff()
{
    bool success = sendHttpCommand("/relay/0?turn=off");
    if (success) light_is_on = false;
    return success;
}

bool LightingManager::toggle()
{
    return light_is_on ? turnOff() : turnOn();
}

bool LightingManager::refreshState()
{
    return sendHttpCommand("/relay/0");
}

bool LightingManager::isOn() const
{
    return light_is_on;
}