#include "../GameManagement/Config.h"

#include <iostream>

void Test()
{
    std::cout << "Yaba ye!" << std::endl;
}

Map* Config::Magenta()
{
    constexpr float map_scale = 4;
    Map* map = new Map(LoadTexture("Resources/maps/Tiltan.png"), LoadTexture("Resources/maps/Tiltan-top.png"), map_scale);

    Object teacher_table("Teacher table", LoadTexture("Resources/props/Teacher-table.png"), Vector2(145, 2474), map_scale);
    map->AddObject(teacher_table);

    Texture2D laptops_table_texture = LoadTexture("Resources/props/Table-with-laptops.png");

    Vector2 table_pos(167, 415);
    const float table_x_left = table_pos.x;
    constexpr Vector2 increment_vector(1823, 800);

    for (int i = 0; i < 6; i++)
    {
        std::string table_name = "Laptop table ";
        table_name.append(std::to_string(i));
        map->AddObject(Object(table_name, laptops_table_texture, table_pos, map_scale));

        if (table_pos.x == table_x_left) table_pos.x += increment_vector.x;
        else table_pos.x -= increment_vector.x;

        if (i % 2 != 0) table_pos.y += increment_vector.y;

        std::cout << "Adding " << table_name << " in position " << table_pos.x << ", " << table_pos.y << std::endl;
    }

    Object wall("Wall", LoadTexture("Resources/props/Wall.png"), Vector2(0, 3200), map_scale);
    map->AddObject(wall);

    Object empty("Empty", LoadTexture("Resources/Empty.png"), Vector2(1300, 1000));
    empty.bTrigger = true;
    empty.on_trigger_function = Test;

    map->AddObject(empty);

    return map;
}

