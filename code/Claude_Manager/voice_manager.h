#ifndef VOICE_MANAGER_H
#define VOICE_MANAGER_H

#include <string>

class VoiceManager
{
    private:
        std::string whisper_binary_path;
        std::string whisper_model_path;
        std::string recording_path;

    public:
        VoiceManager(const std::string& whisper_binary_path,
                     const std::string& whisper_model_path,
                     const std::string& recording_path = "/tmp/voice_input.wav");

        void recordAudio(int seconds = 5);
        std::string transcribe();
        void speak(const std::string& text);
};

#endif