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
    ImGui::Combo("Paint Brush (tile types)", reinterpret_cast<int*>(&selectedTileType), tileTypes, IM_ARRAYSIZE(tileTypes));

    // added brush selector for tile materials
    const char* tileMaterials[] = {"None", "Stone", "Wood", "Metal"};
    ImGui::Combo("Paint Brush (tile materials)", reinterpret_cast<int*>(&selectedTileMaterial), tileMaterials, IM_ARRAYSIZE(tileTypes));



    // live mouse to tile inspector & pointer
    int hoverX = static_cast<int>(io.MousePos.x / world.tileSize);
    int hoverY = static_cast<int>(io.MousePos.y / world.tileSize);

    if (world.inBounds(hoverX, hoverY)) {
        Tile& hoveredTile = world.getTile(hoverX, hoverY);
        ImGui::Separator();
        
        ImGui::Text("Type: %s | Material: %s", 
            Tile::tileTypeToString(hoveredTile.getTileType()).c_str(), 
            Tile::tileMaterialToString(hoveredTile.getTileMaterial()).c_str()
        );
        ImGui::Text(" Pos: (%d %d) | ID: %d", hoverX, hoverY, hoveredTile.getId());
        ImGui::Text("Solid: %s | Damage: %.1f", hoveredTile.getIsSolid() ? "Yes" : "No", hoveredTile.getDamage());

        if (!io.WantCaptureMouse && ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
            switch(selectedTileType) {
                case TileType::Wall:
                    hoveredTile = Tile(hoveredTile.getId(), hoveredTile.getPos(), {100, 100, 100, 255}, TileType::Wall, selectedTileMaterial);
                    break;
                case TileType::Platform:
                    hoveredTile = Tile(hoveredTile.getId(), hoveredTile.getPos(), {100, 140, 70, 255}, TileType::Platform, selectedTileMaterial);
                    break;
                case TileType::LockedDoor:
                    hoveredTile = Tile(hoveredTile.getId(), hoveredTile.getPos(), {200, 60, 60, 255}, TileType::LockedDoor, selectedTileMaterial);
                    break;
                    case TileType::Empty:
                default:
                    hoveredTile = Tile(hoveredTile.getId(), hoveredTile.getPos(), {0,0,0,0}, TileType::Empty, selectedTileMaterial);
                    break;
            }
        }

        if (!io.WantCaptureMouse && ImGui::IsMouseDown(ImGuiMouseButton_Right)) {
            hoveredTile = Tile::MakeEmpty(hoveredTile.getId(), hoveredTile.getPos());
        }
    }

    ImGui::End();
}