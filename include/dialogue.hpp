#pragma once

#include <SDL3_ttf/SDL_ttf.h>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <nlohmann/json.hpp>

#include <iostream>

class Dialogue {
public:
    Dialogue(std::string npcId, nlohmann::json_abi_v3_12_0::json data) : id(npcId) {
        numNodes = data["numNodes"];
        for (auto& [node, lines] : data["nodes"].items()) {
            std::vector<std::string> arr;
            for (auto& line : lines) {
                arr.push_back(line.get<std::string>());
            }
            nodes.push_back(arr);
        }
    }

    bool isActive() { return active; }

    void play() {
        active = true;
        currLine = 0;
    }

    std::string getLine() { return nodes[currNode][currLine]; }
    int getCurrNode() { return currNode; }

    // Go to next line in current branch
    bool next() {
        if (currLine >= nodes[currNode].size() - 1) {
            active = false;
            return false;
        }
        currLine++;
        return true;
    }

    // Go to next scene
    void advance() {
        if (currNode == numNodes - 1) return;
        currNode++;
    }
private:
    std::string id;
    int currNode = 0;
    int currLine = 0;
    int numNodes = 0;
    bool active = false;
    std::vector<std::vector<std::string>> nodes;
};