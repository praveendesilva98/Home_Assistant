#ifndef GUI_MANAGER_H
#define GUI_MANAGER_H

#include <string>
#include <functional>

enum class AssistantState { IDLE, LISTENING, TRANSCRIBING, THINKING, SPEAKING };

class GuiManager
{
    private:
        void* label_time;
        void* label_date;
        void* label_weather;
        void* label_claude_response;
        void* label_status;
        void* btn_light_toggle;
        void* btn_light_label;
        void* btn_talk;
        void* btn_talk_label;

        bool light_state;
        std::function<void(bool)> on_light_toggle;
        std::function<void()> on_talk_pressed;

        static void lightButtonCallback(void* event);
        static void talkButtonCallback(void* event);

    public:
        GuiManager();
        ~GuiManager();

        bool init();
        void tick();

        void setTime(const std::string& time_str);
        void setDate(const std::string& date_str);
        void setWeather(const std::string& weather_str);
        void setClaudeResponse(const std::string& text);
        void setStatus(AssistantState state);
        void setLightState(bool on);

        void setLightToggleCallback(std::function<void(bool)> callback);
        void setTalkCallback(std::function<void()> callback);
};

#endif