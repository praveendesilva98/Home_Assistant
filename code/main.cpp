#include "app_controller.h"

#include <cstdlib>
#include <iostream>
#include <thread>
#include <chrono>

int main()
{
    const char* claude_key = std::getenv("CLAUDE_API_KEY");
    if (!claude_key)
    {
        std::cerr << "CLAUDE_API_KEY not set" << std::endl;
        return 1;
    }

    AppController controller(
        claude_key,
        "/home/praveen/Documents/Projects/Home_Assistant/code/whisper.cpp/build/bin/whisper-cli",
        "/home/praveen/Documents/Projects/Home_Assistant/code/whisper.cpp/models/ggml-base.en.bin",
        48.8236, 2.2707,
        "0.0.0.0"   // placeholder — swap for real smart plug IP once you have one
    );

    // ============================================================
    // GUI GOES HERE. Each frame/iteration should:
    //
    //   controller.update();
    //
    //   - "Talk" button click  -> controller.requestTalk();
    //   - "Light" button click -> controller.toggleLight();
    //
    //   - controller.getTime() / getDate() / getWeather() -> display
    //   - controller.isLightOn()                          -> update button visual
    //   - controller.getState()                           -> optional status text
    //   - if controller.hasNewResponse()
    //         -> display controller.consumeResponse()
    // ============================================================

    std::cout << "=== Placeholder loop — replace with your GUI ===" << std::endl;
    std::cout << "Enter = talk, 'light' = toggle, 'q' = quit" << std::endl;

    while (true)
    {
        controller.update();

        std::cout << "\n[" << controller.getDate() << "  " << controller.getTime() << "]  "
                   << controller.getWeather() << "  "
                   << "Light: " << (controller.isLightOn() ? "ON" : "OFF") << std::endl;

        if (controller.hasNewResponse())
        {
            std::cout << "Claude: " << controller.consumeResponse() << std::endl;
        }

        std::cout << "> ";
        std::string input;
        std::getline(std::cin, input);

        if (input == "q") break;
        else if (input == "light") controller.toggleLight();
        else
        {
            controller.requestTalk();
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
        }
    }

    return 0;
}