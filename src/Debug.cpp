#include "Debug.h"
#include "imgui.h"

void DebugUI::render(World& world) {
    if (!visible) {
        return;
    }

    ImGuiIO& io = ImGui::GetIO();

    ImGui::Begin("Debug Info", &visible);
    ImGui::Text("FPS: %.1f (%.2f ms/frame)", io.Framerate, 1000.0f / io.Framerate);
    ImGui::Text("Grid Size: %d x %d (%zu tiles)", world.width, world.height, world.tiles.size());
    ImGui::SliderFloat("Tile Size", &world.tileSize, 8.0f, 64.0f);

    // brush selector for painting different tile types
    ImGui::Separator();
    const char* tileTypes[] = {"Empty", "Wall", "Platform", "Locked Door"};
    ImGui::Combo("paint brush", reinterpret_cast<int*>(&selectedTileType), tileTypes, IM_ARRAYSIZE(tileTypes));

    // live mouse to tile inspector & pointer
    int hoverX = static_cast<int>(io.MousePos.x / world.tileSize);
    int hoverY = static_cast<int>(io.MousePos.y / world.tileSize);

    if (world.inBounds(hoverX, hoverY)) {
        Tile& hovered = world.getTile(hoverX, hoverY);
        ImGui::Separator();
        ImGui::Text("Hovered tile: (%d %d) | ID: %d", hoverX, hoverY, hovered.id);
        ImGui::Text("Solid: %s | Damage: %.1f", hovered.isSolid ? "Yes" : "No", hovered.damage);

        if (!io.WantCaptureMouse && ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
            switch(selectedTileType) {
                case TileType::Wall:
                    hovered = Tile(hovered.id, hovered.p, {100, 100, 100, 255}, TileType::Wall);
                    hovered.tileType = TileType::Wall;
                    hovered.isSolid = true;
                    break;
                case TileType::Platform:
                    hovered = Tile(hovered.id, hovered.p, {100, 140, 70, 255}, TileType::Platform);
                    hovered.tileType = TileType::Platform;
                    hovered.isSolid = false;
                    break;
                case TileType::LockedDoor:
                    hovered = Tile(hovered.id, hovered.p, {200, 60, 60, 255}, TileType::LockedDoor);
                    hovered.tileType = TileType::LockedDoor;
                    hovered.isSolid = true;
                case TileType::Empty:
                default:
                    hovered = Tile(hovered.id, hovered.p, {0,0,0,0}, TileType::Empty);
                    hovered.tileType = TileType::Empty;
                    hovered.isSolid = false;
                    break;
            }
        }

        if (!io.WantCaptureMouse && ImGui::IsMouseDown(ImGuiMouseButton_Right)) {
            hovered = Tile::MakeEmpty(hovered.id, hovered.p);
        }
    }

    ImGui::End();
}