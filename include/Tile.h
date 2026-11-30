#ifndef TILE_H
#define TILE_H

#include <cstdint>
#include <string>

enum class TileType {
    Empty = 0,
    Wall, 
    Platform,
    LockedDoor
};

enum class TileMaterial {
    None = 0,
    Stone,
    Wood,
    Metal
};

class Tile {
public:
    struct Pos {
        int x = 0, y = 0;
    }; // Position of the Tile

    struct Color {
        uint8_t r = 255, g = 255, b = 255, a = 255;
    }; // Color of the Tile

private:

    int id;
    Pos p{};
    Color c{};

    TileType tileType; // Tile type
    TileMaterial tileMaterial; // Tile material

    float modifySpeed = 0.0f;
    float damage = 0.0f;

    bool isSolid = false;
    bool isSlippery = false;
    bool takeDamage = false;

public:

    Tile(int id, Pos p, Color c, TileType type, TileMaterial material)
        : id(id), p(p), c(c), tileType(type), tileMaterial(material)
    {
        updateProperties();
    }

    ~Tile() = default;

    static Tile MakeWall(int id, Pos p, TileMaterial material = TileMaterial::Stone) {
        return Tile(id, p, Color{100, 100, 100, 255}, TileType::Wall, material);
    }

    static Tile MakeEmpty(int id, Pos p) {
        return Tile(id, p, Color{0, 0, 0, 0}, TileType::Empty, TileMaterial::None);
    }

    static std::string tileTypeToString(TileType tileType) {
        switch(tileType) {
            case TileType::Empty:       return "Empty";
            case TileType::Wall:        return "Wall";
            case TileType::Platform:    return "Platform";
            case TileType::LockedDoor:  return "Locked Door";
            default:                    return "Unknown";
        }
    }

    static std::string tileMaterialToString(TileMaterial tileMaterial) {
        switch(tileMaterial) {
            case TileMaterial::None:    return "None";
            case TileMaterial::Stone:   return "Stone";
            case TileMaterial::Wood:    return "Wood";
            case TileMaterial::Metal:   return "Metal";
            default:                    return "Unknown";
        }
    }

    // getters
    int getId() const { return id; }
    inline int getID() const {return getId(); }

    Pos getPos() const { return p; }
    Color getColor() const { return c; }
    TileType getTileType() const { return tileType; }
    TileMaterial getTileMaterial() const { return tileMaterial; }
    float getDamage() const { return damage; }
    float getSpeed() const { return modifySpeed; }
    bool getIsSolid() const { return isSolid; }

    // setters
    void setId(int id) { this->id = id; }
    inline void setID(int id) {setId(id);}
    
    void setDamage(float damage) {this->damage = damage;}
    void setSpeed(float modifySpeed) {this->modifySpeed = modifySpeed;}

    void setMaterial(TileMaterial tileMaterial) {
        this->tileMaterial = tileMaterial;
        applyMaterialColors(); // automatically update color when material changes
    }

private:
    void updateProperties() {
        switch(tileType) {
            case TileType::Wall:
            case TileType::LockedDoor:
                isSolid = true;
                break;
            case TileType::Platform:
            case TileType::Empty:
            default:
                isSolid = false;
                break;
        }
    }

    void applyMaterialColors() {
        switch(tileMaterial) {
            case TileMaterial::Stone:
                c = Color{120, 120, 120, 255}; // gray
                break;
            case TileMaterial::Wood:
                c = Color{139, 69, 19, 255};   // Brown
                break;
            case TileMaterial::Metal:
                c = Color{192, 192, 192, 255}; // Silver
                break;
            case TileMaterial::None:
            default:
                // empty color
                break; 
        }
    }
};

#endif // Tile_h