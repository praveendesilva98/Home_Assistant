#include "weather_manager.h"
#include <curl/curl.h>
#include <nlohmann/json.hpp>
#include <iostream>

using json = nlohmann::json;

WeatherManager::WeatherManager(double latitude, double longitude)
    : latitude(latitude), longitude(longitude),
      temperature(0), feels_like(0), humidity(0), windspeed(0)
{
}

size_t WeatherManager::writeCallback(void* contents, size_t size, size_t nmemb, std::string* out)
{
    size_t total = size * nmemb;
    out->append(static_cast<char*>(contents), total);
    return total;
}

bool WeatherManager::refresh()
{
    CURL* curl = curl_easy_init();
    if (!curl)
    {
        return false;
    }

    std::string url = "https://api.open-meteo.com/v1/forecast?latitude=" + std::to_string(latitude)
                     + "&longitude=" + std::to_string(longitude)
                     + "&current=temperature_2m,relative_humidity_2m,apparent_temperature,wind_speed_10m";

    std::string response;

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);

    CURLcode res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK)
    {
        std::cerr << "Weather API request failed: " << curl_easy_strerror(res) << std::endl;
        return false;
    }

    try
    {
        json data = json::parse(response);
        json current = data["current"];

        temperature = current["temperature_2m"];
        feels_like  = current["apparent_temperature"];
        humidity    = current["relative_humidity_2m"];
        windspeed   = current["wind_speed_10m"];
    }
    catch (const json::exception& e)
    {
        std::cerr << "Failed to parse weather JSON: " << e.what() << std::endl;
        return false;
    }

    return true;
}

double WeatherManager::getTemperature() const { return temperature; }
double WeatherManager::getFeelsLike() const { return feels_like; }
int WeatherManager::getHumidity() const { return humidity; }
double WeatherManager::getWindspeed() const { return windspeed; }