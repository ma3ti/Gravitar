#include <iostream>
#include <filesystem>
#include <SFML/Graphics.hpp>
#include "TextureManager.h"
#include "Engine.h"

int main() {
#ifdef GRAVITAR_ASSET_DIR
    if (!std::filesystem::exists("arial.ttf")) {
        std::error_code ec;
        std::filesystem::current_path(GRAVITAR_ASSET_DIR, ec);
    }
#endif

    if (!TextureManager::instance().loadAllTextures()) {
        std::cerr << "Failed to load textures" << std::endl;
        return 1;
    }

    Engine engine;
    engine.start();

    return 0;
}
