#include "simple_logger.h"
#include "level.h"

static Level* theLevel;

Level* level_get_the(){
    return theLevel;
}

Level* level_new(){
    Level* level;
    level = gfc_allocate_array(sizeof(Level), 1);

    if (!level) {
        slog("couldn't allocate level array");
        return NULL;
    }
    return level;
}

Level* level_load(const char* filename) {
    
    SJson* json;
    SJson* data;
    const char* str;
    Level* level;
    Uint8 i, row, col, counter, floorLength, temp;
    Uint8* size;
    Entity* floor;
    Entity* desk;
    Entity* shelf;

    size = 0;
    if (!filename) {
        slog("cannot get level filename");
        return NULL;
    }
    json = sj_load(filename);
    if (!json) {
        slog("failed to load file");
        return NULL;
    }

    data = sj_object_get_value(json, "level");
    if (!data) {
        slog("failed to load data from file");
        return NULL;
    }

    level = level_new();
    if (!level) {
        slog("level does not exist");
        return NULL;
    }

    ////// start creating objects from JSON
    //create floor based on size
    sj_object_get_uint8(data,"size",&size);

    if (!size) {
        slog("size error");
    }
    else {
        slog("size: %i", size);
    }
    for (i = 0; i < size; i++) {
        slog("size is %i", size);
        row = i * 0.333;
        col = i % 3;

        floor = entity_new();
        if (!floor) {
            slog("something wrong here");
            return NULL;
        }
        floor->model = gf3d_model_load("models/floor.model");
        floor->colorMod = GFC_COLOR_WHITE;
        if (!floor->model) slog("the floor model is a lie");
        floor->scaltion = gfc_vector3d(3, 3, 3);
        floor->rotation = gfc_vector3d(0, 0, 0);
        floor->position.x = col * 60;
        floor->position.y = row * 60;
        floor->position.z = 0;

        if (i == 0) {
            temp = floor->position.x;
        }
        else if (i == 1) {
            floorLength = floor->position.x - temp;
        }

        //create the furniture
        if (i == 0) {
            desk = entity_new();
            if (!desk) {
                slog("could not create desk");
                return NULL;
            }
            desk->model = gf3d_model_load("models/desk.model");
            if (!desk->model) slog("the desk model is a lie");
            desk->colorMod = GFC_COLOR_WHITE;
            desk->scaltion = gfc_vector3d(3,3,3);
            desk->rotation.z = -1.5;
            desk->position = gfc_vector3d(floor->position.x + floorLength * 0.2, floor->position.y + floorLength * 0.66, 0);
            level->levelObjects[counter] = desk;
        }
        else {
            for (int j = 1; j <= 4; j++) {
                for (int k = 1; k <= 2; k++) {
                    slog("new shelf");

                    shelf = entity_new();
                    shelf->model = gf3d_model_load("models/shelf.model");
                    shelf->colorMod = GFC_COLOR_WHITE;

                    shelf->scaltion = gfc_vector3d(4, 4, 4);
                    //shelf->rotation.z = 1.5;
                    shelf->position.x = (floor->position.x + (floorLength * (0.2 * j)) - (floorLength * 0.5));
                    shelf->position.y = floor->position.y + (floorLength * (0.33 * k) - (floorLength * 0.5));
                    shelf->position.z = 0;

                    level->levelObjects[counter] = shelf;

                    counter++;
                }
            }
        }

    }


    str = sj_object_get_string(data, "music");
    slog("testing music");
    if (str) {
        level->backgroundMusic = gfc_sound_load_music(str);
        if (level->backgroundMusic) {
            gfc_line_cpy(level->musicFile, str);
            slog("working music");
            Mix_PlayMusic(level->backgroundMusic, -1);
        }

    }
    level->json = json;
    theLevel = level;
    return theLevel;
}

void level_free(Level* level) {
    int i,max;

    max = sizeof(level->levelObjects) / sizeof(level->levelObjects[0]);

    entity_free(level->world);
    Mix_HaltMusic();
    Mix_FreeMusic(level->backgroundMusic);
    player_reset(player_get_the());
    for (i = 0; i < max; i++)
    {
        if (level->levelObjects[i])
        {
    /*
    */
            entity_free(level->levelObjects[i]);
        }
    }

    sj_free(level->json);
    free(level);
}

void level_draw(Level* level) {
    GFC_Matrix4 id;

    if (!level)return;

}

Uint8 level_bounds_check(Level* level, GFC_Box aabb) {
    if (!level) return 0;

    if (aabb.x < level->bounds.x) {
        slog("aabbX < levelX");
        return 1;
    }
    if (aabb.y < level->bounds.y) {
        slog("aabbY < levelY");
        return 1;
    }
    if (aabb.z < level->bounds.z) {
        slog("aabbZ < levelZ");
        return 1;
    }

    if (aabb.x + aabb.w > level->bounds.x + level->bounds.w) {
        slog("aabbXMax > levelXMax");
        return 1;
    }
    if (aabb.y + aabb.h > level->bounds.y + level->bounds.h) {
        slog("aabbYMax > levelYMax");
        return 1;
    }
    if (aabb.z + aabb.d > level->bounds.z + level->bounds.d) {
        slog("aabbZMax > levelZMax");
        return 1;
    }


    slog_sync();

    return 0;
}

GFC_Box level_calculate_bounds(SJson* size) {
    int thisSize = size;
    int x, y;

    if (thisSize >= 3) {
        //x = floorPanelSize times 3
    }
}