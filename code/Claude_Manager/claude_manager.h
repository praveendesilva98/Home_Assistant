#ifndef CLAUDE_MANAGER_H
#define CLAUDE_MANAGER_H

#include <string>
#include <nlohmann/json.hpp>

class ClaudeManager
{
    private:
        std::string api_key;
        std::string model;
        nlohmann::json conversation_history;

        static size_t writeCallback(void* contents, size_t size, size_t nmemb, std::string* out);

    public:
        explicit ClaudeManager(const std::string& api_key, const std::string& model = "claude-sonnet-5");

        std::string sendMessage(const std::string& user_message);
        void resetConversation();
};

#endif