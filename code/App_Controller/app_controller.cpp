#include "app_controller.h"
#include <thread>
#include <iostream>

AppController::AppController(const std::string& claude_api_key,
                              const std::string& whisper_binary,
                              const std::string& whisper_model,
                              double latitude,
                              double longitude,
                              const std::string& light_ip)
    : claude(claude_api_key),
      voice(whisper_binary, whisper_model),
      weather(latitude, longitude),
      lighting(light_ip),
      weather_refresh_counter(0)
{
    refreshWeather();   // fetch once immediately at startup
}

void AppController::update()
{
    dt.refresh();

    weather_refresh_counter++;
    if (weather_refresh_counter >= 6000)   // tune once real GUI loop rate is known
    {
        weather_refresh_counter = 0;
        std::thread(&AppController::refreshWeather, this).detach();
    }
}

void AppController::refreshWeather()
{
    if (weather.refresh())
    {
        std::lock_guard<std::mutex> lock(weather_mutex);
        weather_summary = std::to_string((int)weather.getTemperature()) + "C, "
                         + std::to_string(weather.getHumidity()) + "% humidity";
    }
    else
    {
        std::lock_guard<std::mutex> lock(weather_mutex);
        weather_summary = "Weather unavailable";
    }
}

std::string AppController::getTime()
{
    return dt.getTime();
}

std::string AppController::getDate()
{
    return dt.getDate();
}

std::string AppController::getWeather()
{
    std::lock_guard<std::mutex> lock(weather_mutex);
    return weather_summary;
}

void AppController::toggleLight()
{
    lighting.toggle();
}

bool AppController::isLightOn() const
{
    return lighting.isOn();
}

AssistantState AppController::getState() const
{
    return current_state;
}

bool AppController::hasNewResponse()
{
    return response_ready;
}

std::string AppController::consumeResponse()
{
    std::lock_guard<std::mutex> lock(response_mutex);
    response_ready = false;
    return last_response;
}

void AppController::requestTalk()
{
    if (current_state != AssistantState::IDLE)
    {
        return;
    }

    std::thread(&AppController::runVoicePipeline, this).detach();
}

void AppController::runVoicePipeline()
{
    current_state = AssistantState::LISTENING;
    voice.recordAudio(5);

    current_state = AssistantState::TRANSCRIBING;
    std::string text = voice.transcribe();

    if (text.empty())
    {
        std::lock_guard<std::mutex> lock(response_mutex);
        last_response = "Didn't catch that, try again.";
        response_ready = true;
        current_state = AssistantState::IDLE;
        return;
    }

    current_state = AssistantState::THINKING;
    std::string response = claude.sendMessage(text);

    {
        std::lock_guard<std::mutex> lock(response_mutex);
        last_response = response;
        response_ready = true;
    }

    current_state = AssistantState::SPEAKING;
    voice.speak(response);

    current_state = AssistantState::IDLE;
}