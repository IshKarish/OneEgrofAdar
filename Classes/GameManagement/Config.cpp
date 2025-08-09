#include "../GameManagement/Config.h"

Map* Config::Magenta()
{
    constexpr float map_scale = 4;
    Map* map = new Map(LoadTexture("Resources/maps/Tiltan.png"), LoadTexture("Resources/maps/Tiltan-top.png"), map_scale);

    // Teacher table
    Object* teacher_table = new Object("Teacher table", LoadTexture("Resources/props/Teacher-table.png"), Vector2(145, 2474), map_scale);
    map->AddObject(teacher_table);

    // Laptop tables
    Texture2D laptops_table_texture = LoadTexture("Resources/props/Table-with-laptops.png");

    Vector2 table_pos(167, 415);
    const float table_x_left = table_pos.x;
    constexpr Vector2 increment_vector(1823, 800);

    for (int i = 0; i < 6; i++)
    {
        std::string table_name = "Laptop table ";
        table_name.append(std::to_string(i));
        map->AddObject(new Object(table_name, laptops_table_texture, table_pos, map_scale));

        if (table_pos.x == table_x_left) table_pos.x += increment_vector.x;
        else table_pos.x -= increment_vector.x;

        if (i % 2 != 0) table_pos.y += increment_vector.y;
    }

    // Wall
    Object* wall = new Object("Wall", LoadTexture("Resources/props/Wall.png"), Vector2(0, 3200), map_scale);
    map->AddObject(wall);

    return map;
}

