#include "World.h"
#include <stdexcept>

World::World(int width, int height, float tileSize) : width(width), height(height), tileSize(tileSize) {
    generate(); // pre-generate world
}

void World::generate() {
    tiles.clear(); // clear tiles before generating new ones
    tiles.reserve(width * height);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int id = y * width + x;
            
            bool isBorder = (x == 0 | x == width - 1 || y == 0 || y == height - 1);
            if (isBorder) {
                tiles.push_back(Tile::MakeWall(id, Tile::Pos{x,y}));
            } else {
                tiles.push_back(Tile::MakeEmpty(id, Tile::Pos{x,y}));
            }
        }
    }
}

bool World::inBounds(int x, int y) const {
    return x >= 0 && x < width && y >= 0 && y < height;
}

Tile& World::getTile(int x, int y) {
    if (!inBounds(x, y)) {
        throw std::out_of_range("Tile coordinates are out of bounds");
    }

    return tiles[y * width + x];
}

const Tile& World::getTile(int x, int y) const {
    if (!inBounds(x, y)) {
        throw std::out_of_range("Tile coordinates are out of bounds");
    }

    return tiles[y * width + x];
}