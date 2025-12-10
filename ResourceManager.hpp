#ifndef RESOURCEMANAGER_HPP
#define RESOURCEMANAGER_HPP

#include <SFML/Graphics.hpp>
#include <map>
#include <string>
#include <iostream>

class ResourceManager {
private:
    static ResourceManager* instance;
    std::map<std::string, sf::Texture> textures;

    ResourceManager() {}

public:
    static ResourceManager* getInstance() {
        if (instance == nullptr) {
            instance = new ResourceManager();
        }
        return instance;
    }

    bool loadTexture(const std::string& name, const std::string& filename) {
        sf::Texture texture;
        if (!texture.loadFromFile(filename)) {
            std::cout << "ERROR: Failed to load texture: " << filename << std::endl;
            return false;
        }
        textures[name] = texture;
        std::cout << "Loaded texture: " << name << " from " << filename << std::endl;
        return true;
    }

    sf::Texture& getTexture(const std::string& name) {
        return textures[name];
    }

    bool hasTexture(const std::string& name) {
        return textures.find(name) != textures.end();
    }
};

#endif