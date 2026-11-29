#include "World.h"
#include "Tile.h"
#include "WorldRenderer.h"

#include <SDL3/SDL.h>

void WorldRenderer::render(SDL_Renderer* renderer, const World& world) const{
    // SDL_Log("render() called. Total tiles: %zu", world.tiles.size());

    for (const Tile& tile : world.tiles) {
        if (tile.tileType == TileType::Empty) {
            continue;
        }

        SDL_SetRenderDrawColor(renderer, tile.c.r, tile.c.g, tile.c.b, tile.c.a);

        SDL_FRect rect {
            tile.p.x * world.tileSize,
            tile.p.y * world.tileSize,
            world.tileSize,
            world.tileSize
        };

        /*SDL_Log("Drawing tile at (%.1f, %.1f) size %.1f rgba(%d, %d, %d, %d)", 
            rect.x, rect.y, rect.w, rect.h);*/

        SDL_RenderFillRect(renderer, &rect);
    }
}