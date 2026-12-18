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
    SJson* json, *objectType, *data;
    const char* str;
    Level* level;
    int i, row, col, counter, floorLength, temp, size;
    GFC_Vector3D objectPosition;
    int boosts, totems, arms, mints, glasses;
    int water, slime, cart, sleep, read;
    Entity* speedBoost;

    size = 0;
    counter = 0;
    floorLength = 0;
    temp = 0;
    row = 0;
    col = 0;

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
    int max = sizeof(level->levelObjects) / sizeof(level->levelObjects[0]);
    sj_object_get_int(data,"size",&size);

    if (!size) {
        slog("size error");
    }
    else {
        slog("size: %i", size);
    }
    for (i = 0; i < size; i++) {
    Entity* floor, *desk, *shelf;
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
        slog("got ur floor");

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
            desk->rotation.z = -1.57;
            desk->position = gfc_vector3d(floor->position.x + floorLength * 0.2, floor->position.y + floorLength * 0.66, 0);
            level->levelObjects[counter] = desk;
            counter++;
            slog("got your desk");
        }
        else {
            for (int j = 1; j <= 4; j++) {
                for (int k = 1; k <= 2; k++) {
                    slog("new shelf");

                    shelf = entity_new();
                    shelf->model = gf3d_model_load("models/shelf.model");
                    shelf->colorMod = GFC_COLOR_WHITE;
                    
                    slog("made it here");

                    shelf->scaltion = gfc_vector3d(4, 4, 4);
                    shelf->rotation.z = 1.57;
                    shelf->position.x = (floor->position.x + (floorLength * (0.2 * j)) - (floorLength * 0.5));
                    shelf->position.y = floor->position.y + (floorLength * (0.33 * k) - (floorLength * 0.5));
                    shelf->position.z = 0;

                    slog("made it farther");

                    level->levelObjects[counter] = shelf;

                    slog("made it super far");
                    counter++;
                    slog("made it to the end");
                }
            }
        }

    }
    //create objects
    //powerups
    boosts = totems = arms = mints = glasses = 0;
    water = slime = cart = sleep = read = 0;
    
        //if (!boosts || !totems || !arms || !mints || !glasses || !water || !slime || !cart || !sleep || !read) return;
        //speedBoost
        objectType = sj_object_get_value(data, "powerups");
        if (!objectType) return;

        sj_object_get_int(objectType,"speedBoost",&boosts);
        sj_object_get_int(objectType,"bionicArms",&arms);
        sj_object_get_int(objectType,"totemOfUndying",&totems);
        sj_object_get_int(objectType,"pocketMint",&mints);
        sj_object_get_int(objectType,"xrayGlasses",&glasses);

            //set object position math
        int totalObjects = (8 * (size - 1)) + size + boosts + arms + totems + mints + glasses;
        int whichShelf;
        objectPosition = gfc_vector3d(0, 0, 7);

        for (int l = 0; l < boosts; l++) {
            whichShelf = ((counter * 3) + (boosts * 7) + (totalObjects * 8)) % (8 * (size - 1));
            for (int n = 0; n < max; n++) {
                if (level->levelObjects[whichShelf]) {
                    objectPosition.x = level->levelObjects[whichShelf]->position.x + 2;
                    objectPosition.y = level->levelObjects[whichShelf]->position.y;
                }
            }

            speedBoost = entity_new();
            speedBoost->model = gf3d_model_load("models/speedBoost.model");
            speedBoost->colorMod = GFC_COLOR_WHITE;
            speedBoost->scaltion = gfc_vector3d(1, 1, 1);
            speedBoost->rotation = gfc_vector3d(0, 0, 0);
            speedBoost->position = objectPosition;

            counter++;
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