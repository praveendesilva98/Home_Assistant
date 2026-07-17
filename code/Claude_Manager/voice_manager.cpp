#include "voice_manager.h"
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <iostream>

VoiceManager::VoiceManager(const std::string& whisper_binary_path,
                            const std::string& whisper_model_path,
                            const std::string& recording_path)
    : whisper_binary_path(whisper_binary_path),
      whisper_model_path(whisper_model_path),
      recording_path(recording_path)
{
}

void VoiceManager::recordAudio(int seconds)
{
    // Remove any stale recording first, so a failed arecord run can't
    // leave an old file behind that gets mistaken for fresh audio.
    std::string rm_cmd = "rm -f " + recording_path;
    system(rm_cmd.c_str());

    std::string cmd = "arecord -f S16_LE -r 16000 -c 1 -d "
                     + std::to_string(seconds) + " " + recording_path;

    std::cout << "Running: " << cmd << std::endl;
    int result = system(cmd.c_str());
    std::cout << "arecord exit code: " << result << std::endl;

    if (result != 0)
    {
        std::cerr << "Warning: arecord may have failed (non-zero exit code)" << std::endl;
    }
}

std::string VoiceManager::transcribe()
{
    std::string output_path = "/tmp/voice_output";

    // Remove any stale transcription output too, for the same reason.
    std::string rm_cmd = "rm -f " + output_path + ".txt";
    system(rm_cmd.c_str());

    std::string cmd = whisper_binary_path + " -m " + whisper_model_path
                     + " -f " + recording_path
                     + " -otxt -of " + output_path
                     + " -nt";

    std::cout << "Running: " << cmd << std::endl;
    int result = system(cmd.c_str());
    std::cout << "whisper-cli exit code: " << result << std::endl;

    std::ifstream file(output_path + ".txt");
    if (!file.is_open())
    {
        std::cerr << "Warning: transcription output file not found" << std::endl;
        return "";
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string text = buffer.str();

    while (!text.empty() && (text.back() == '\n' || text.back() == ' '))
    {
        text.pop_back();
    }

    return text;
}

void VoiceManager::speak(const std::string& text)
{
    std::string escaped = text;
    size_t pos = 0;
    while ((pos = escaped.find('"', pos)) != std::string::npos)
    {
        escaped.insert(pos, "\\");
        pos += 2;
    }

    std::string cmd = "echo \"" + escaped + "\" | "
                     + "/home/praveen/piper/piper/piper "
                     + "--model /home/praveen/piper/en_US-lessac-medium.onnx "
                     + "--output_file /tmp/tts_output.wav && aplay /tmp/tts_output.wav";

    system(cmd.c_str());
}