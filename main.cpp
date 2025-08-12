#include <string>
#include <random>

#include <raylib.h>
#include "Classes/GameManagement/Config.h"

#include "Structs/WindowSettings.h"
#include "Classes/LevelStuff/Map.h"
#include "Classes/Characters/ChildCharacters/Enemy.h"
#include "Classes/Characters/ChildCharacters/Player.h"
#include "Classes/Components/HealthComponent.h"
#include "Classes/GameManagement/Game.h"
#include "Classes/LevelStuff/Item.h"
#include "Classes/Utilities/AudioPlayer.h"


// If creating objects or enemies, do [new] (pointers)
int main()
{
    //AudioPlayer::mute = true;

    WindowSettings window(800, 800, "Adar");
    InitWindow(window.width, window.height, window.name);

    Map* map = Config::Magenta();

    // Player character
    constexpr float character_scale = 3;
    Player adar(LoadTexture("Resources/characters/Adar.png"), character_scale, 8, 16);
    adar.SetScreenPos(window);
    adar.SetWorldPos(Vector2(200, 2540));

    // Game instance
    Game game(window, *map, adar);
    game.enable_enemy_tick = false;
    game.hit_sound_path = "Resources/audio/Tobey Maguire Scream.wav";

    adar.health_comp_->on_death = [&game]
    {
        game.game_state = Lost;
    };

    game.uploader_.on_upload_failed = []
    {
        AudioPlayer::PlayAudio("Resources/audio/Credit-card-failed.wav");
    };

    // --------------OBJECTS--------------

    // Haman
    Object* haman = new Object("Haman the evil", LoadTexture("Resources/characters/Haman.png"), Vector2(2400, 2400), character_scale);
    haman->visible = false;
    map->AddObject(haman);

    // --------------TRIGGERS--------------

    // Enemy tick enable
    Object* enemy_tick_enable = new Object("Enemy tick enable", LoadTexture("Resources/Empty.png"), Vector2(2750, 3700));
    enemy_tick_enable->visible = false;
    enemy_tick_enable->bTrigger = true;
    enemy_tick_enable->on_trigger_function = [&game]
    {
        game.enable_enemy_tick = true;
    };
    map->AddObject(enemy_tick_enable);

    // Haman cutscene
    Object* haman_cutscene = new Object("Haman Cutscene", LoadTexture("Resources/Empty.png"), Vector2(2390, 2500));
    haman_cutscene->visible = false;
    haman_cutscene->bTrigger = true;
    haman_cutscene->on_trigger_function = [&game, &enemy_tick_enable]
    {
        AudioPlayer::PlayAudio("Resources/audio/Haman-cutscene.wav");
        game.game_state = CreditCardInput;
        enemy_tick_enable->visible = true;
    };
    map->AddObject(haman_cutscene);

    // Tzipel cutscene
    Object* tzipel_cutsene = new Object("Empty", LoadTexture("Resources/Empty.png"), Vector2(1900, 1000));
    tzipel_cutsene->bTrigger = true;
    tzipel_cutsene->on_trigger_function = [&haman, haman_cutscene]
    {
        AudioPlayer::PlayAudio("Resources/audio/Tziple_cutscene.wav");
        haman_cutscene->visible = true;
        haman->visible = true;
    };
    map->AddObject(tzipel_cutsene);

    // Opening cutscene
    Object* opening_cutsene = new Object("Empty", LoadTexture("Resources/Empty.png"), Vector2(900, 2940));
    opening_cutsene->bTrigger = true;
    opening_cutsene->on_trigger_function = []
    {
        AudioPlayer::PlayAudio("Resources/audio/Opening-cutscene.wav");
    };
    map->AddObject(opening_cutsene);

    // --------------ENEMIES--------------

    for (int i = 0; i < 20; ++i)
    {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> randX(0, 3000);
        std::uniform_int_distribution<> randY(4000, 7000);
        std::uniform_int_distribution<> randSpeed(2, 5);

        Enemy* enemy = new Enemy(LoadTexture("Resources/characters/Enemy.png"), character_scale);
        enemy->SetTarget(&adar);
        enemy->SetWorldPos(Vector2(randX(gen), randY(gen)));
        enemy->SetDeathTexture(LoadTexture("Resources/characters/Dead.png"));
        enemy->walk_speed_ = randSpeed(gen);
        game.AddEnemy(enemy);
    }

    // --------------Inventory--------------

    Item* cauliflower = new Item(adar, "Cauliflower", LoadTexture("Resources/items/Cauliflower.png"), 17.47f, Vector2(1400, 5840), character_scale);
    map->AddObject(cauliflower);

    Item* eggplant = new Item(adar, "Eggplant", LoadTexture("Resources/items/Eggplant.png"), 12.43f, Vector2(1600, 2180), character_scale);
    map->AddObject(eggplant);

    Item* cucumber = new Item(adar, "Cucumber", LoadTexture("Resources/items/Cucumber.png"), 32.03f, Vector2(1300, 3900), character_scale);
    map->AddObject(cucumber);

    Item* cheese = new Item(adar, "Cheese", LoadTexture("Resources/items/Cheese.png"), 27.87f, Vector2(1300, 4500), character_scale);
    map->AddObject(cheese);

    Item* melon = new Item(adar, "Melon", LoadTexture("Resources/items/Melon.png"), 13.68f, Vector2(2700, 6000), character_scale);
    map->AddObject(melon);

    Item* tomato = new Item(adar, "Tomato", LoadTexture("Resources/items/Tomato.png"), 49.12f, Vector2(2400, 5200), character_scale);
    map->AddObject(tomato);

    // --------------GAME--------------

    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(WHITE);

        if (game.game_state == Menu) game.HandleMenu();
        if (game.game_state == Gaming) game.HandleGame(GetFrameTime());
        else if (game.game_state == CreditCardInput) game.HandleFileUpload();
        else if (game.game_state == Won) DrawText("Holy shit you won", 50 , (window.height / 2), 72, GREEN);
        else if (game.game_state == Lost) DrawText("You ded lol", 50 , (window.height / 2), 72, RED);

        EndDrawing();
    }

    game.Clean();

    CloseWindow();
}
