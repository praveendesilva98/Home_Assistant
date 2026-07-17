#ifndef APP_CONTROLLER_H
#define APP_CONTROLLER_H

#include <string>
#include <atomic>
#include <mutex>

#include "claude_manager.h"
#include "voice_manager.h"
#include "datetime_manager.h"
#include "weather_manager.h"
#include "lighting_manager.h"

enum class AssistantState { IDLE, LISTENING, TRANSCRIBING, THINKING, SPEAKING };

class AppController
{
    private:
        ClaudeManager claude;
        VoiceManager voice;
        DateTime dt;
        WeatherManager weather;
        LightingManager lighting;

        std::atomic<AssistantState> current_state{AssistantState::IDLE};

        std::mutex response_mutex;
        std::string last_response;
        std::atomic<bool> response_ready{false};

        std::mutex weather_mutex;
        std::string weather_summary;

        int weather_refresh_counter;

        void runVoicePipeline();
        void refreshWeather();

    public:
        AppController(const std::string& claude_api_key,
                      const std::string& whisper_binary,
                      const std::string& whisper_model,
                      double latitude,
                      double longitude,
                      const std::string& light_ip);

        // Call once per GUI frame/loop
        void update();

        // GUI calls this when the "Talk" button is pressed
        void requestTalk();

        // GUI calls this when the light toggle button is pressed
        void toggleLight();

        // GUI reads these each frame to update the display
        bool isLightOn() const;
        AssistantState getState() const;
        std::string getTime();
        std::string getDate();
        std::string getWeather();
        bool hasNewResponse();
        std::string consumeResponse();
};

#endif