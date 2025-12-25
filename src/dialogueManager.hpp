#pragma once

#include <nlohmann/json.hpp>
#include "dialogue.hpp"

class DialogueManager {
public:
    using EventCallback = std::function<void()>;

    DialogueManager() {
        std::ifstream f("../assets/dialogues.json");
        auto data = nlohmann::json::parse(f);
        for (auto& [npcId, jsonData] : data.items()) {
            dialogues.emplace(npcId, Dialogue(npcId, jsonData));
        }
    }

    bool isActive() { return currDialogue ? currDialogue->isActive() : false; }
    std::string getLine() { return currDialogue ? currDialogue->getLine() : ""; }
    int getCurrNode(){ return currDialogue ? currDialogue->getCurrNode() : 0; }

    void play(std::string id) {
        auto it = dialogues.find(id);
        if (it != dialogues.end()) {
            currDialogue = &it->second;
            currDialogue->play();
        }
    }

    // Will fire callback function at the end of the dialogue specified by the node.
    void setEvent(int node, EventCallback callback) {
        eventNode = node;
        event = callback;
    }

    void next() {
        if (currDialogue && !currDialogue->next()) {
            if (!isActive() && getCurrNode() == eventNode && event) {
                event();
            }
            currDialogue->advance();
        }
    }
private:
    int eventNode = 0;
    EventCallback event;
    std::unordered_map<std::string, Dialogue> dialogues;
    Dialogue *currDialogue = nullptr;
};