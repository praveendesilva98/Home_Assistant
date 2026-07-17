#ifndef WEATHER_MANAGER_H
#define WEATHER_MANAGER_H

#include <string>

class WeatherManager
{
    private:
        double latitude;
        double longitude;

        double temperature;
        double feels_like;
        int humidity;
        double windspeed;

        static size_t writeCallback(void* contents, size_t size, size_t nmemb, std::string* out);

    public:
        WeatherManager(double latitude, double longitude);

        bool refresh();

        double getTemperature() const;
        double getFeelsLike() const;
        int getHumidity() const;
        double getWindspeed() const;
};

#endif