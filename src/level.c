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
    int boostInt, totemInt, armInt, mintInt, glassesInt;
    int water, slime, cart, sleep, read;
    Entity* speedBoost;
    Entity* totemOfUndying;
    Entity* xrayGlasses;
    Entity* bionicArms;
    Entity* pocketMints;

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
    PlayerEntityData *playerData = (PlayerEntityData*)player_get_the()->data;
    if (playerData->updradeLevel) {
        size += playerData->updradeLevel;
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
        floor->type = "world";
        floor->colorMod = GFC_COLOR_WHITE;
        if (!floor->model) slog("the floor model is a lie");
        floor->scaltion = gfc_vector3d(3, 3, 3);
        floor->rotation = gfc_vector3d(0, 0, 0);
        floor->position.x = col * 60;
        floor->position.y = row * 60;
        floor->position.z = 0;
        floor->bounds = gfc_box(floor->position.x - 15, floor->position.y -15, floor->position.z- 0.15, floor->position.x + 15, floor->position.y + 15, floor->position.z + 0.2);
        //floor->box = gf3d_model_load("models/boundingBox.model");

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
            desk->type = "furniture";
            if (!desk->model) slog("the desk model is a lie");
            desk->colorMod = GFC_COLOR_WHITE;
            desk->scaltion = gfc_vector3d(3,3,3);
            desk->rotation.z = -1.57;
            desk->position = gfc_vector3d(floor->position.x + floorLength * 0.2, floor->position.y + floorLength * 0.66, 0);
            desk->bounds = gfc_box(desk->position.x - 1.5, desk->position.y - 3, desk->position.z, desk->position.x + 1.5, desk->position.y + 3, desk->position.z + 6);
            //desk->box = gf3d_model_load("models/boundingBox.model");
            level->levelObjects[counter] = desk;
            counter++;
        }
        else {
            for (int j = 1; j <= 4; j++) {
                for (int k = 1; k <= 2; k++) {
                    slog("new shelf");

                    shelf = entity_new();
                    shelf->model = gf3d_model_load("models/shelf.model");
                    shelf->type = "furniture";
                    shelf->colorMod = GFC_COLOR_WHITE;
                    
                    shelf->scaltion = gfc_vector3d(4, 4, 4);
                    shelf->rotation.z = 1.57;
                    shelf->position.x = (floor->position.x + (floorLength * (0.2 * j)) - (floorLength * 0.5));
                    shelf->position.y = floor->position.y + (floorLength * (0.33 * k) - (floorLength * 0.5));
                    shelf->position.z = 0;
                    shelf->bounds = gfc_box(shelf->position.x - 0.8, shelf->position.y - 2, shelf->position.z, shelf->position.x + 0.8, shelf->position.y + 2, shelf->position.z + 12);
                    //shelf->box = gf3d_model_load("models/boundingBox.model");

                    level->levelObjects[counter] = shelf;

                    counter++;
                }
            }
        }

    }
    //create objects
    //powerups
    boostInt = totemInt = armInt = mintInt = glassesInt = 0;
    water = slime = cart = sleep = read = 0;
    
        //if (!boosts || !totems || !arms || !mints || !glasses || !water || !slime || !cart || !sleep || !read) return;
        objectType = sj_object_get_value(data, "powerups");
        if (!objectType) return;

        sj_object_get_int(objectType,"speedBoost",&boostInt);
        sj_object_get_int(objectType,"bionicArms",&armInt);
        sj_object_get_int(objectType,"totemOfUndying",&totemInt);
        sj_object_get_int(objectType,"pocketMint",&mintInt);
        sj_object_get_int(objectType,"xrayGlasses",&glassesInt);

            //set object position math
        int totalObjects = (8 * (size - 1)) + size + boostInt + armInt + totemInt + mintInt + glassesInt;
        int whichShelf;
        objectPosition = gfc_vector3d(0, 0, 7);

        //speedBoost
        for (int l = 0; l < boostInt; l++) {
            whichShelf = ((counter * 3) + (boostInt * 7) + (totalObjects * 8)) % (8 * (size - 1));
            for (int n = 0; n < max; n++) {
                if (level->levelObjects[whichShelf]) {
                    objectPosition.x = level->levelObjects[whichShelf]->position.x + 2;
                    objectPosition.y = level->levelObjects[whichShelf]->position.y;
                }
            }

            speedBoost = entity_new();
            speedBoost->type = "boost";
            speedBoost->model = gf3d_model_load("models/speedBoost.model");
            speedBoost->colorMod = GFC_COLOR_WHITE;
            speedBoost->scaltion = gfc_vector3d(1,1,1);
            speedBoost->rotation = gfc_vector3d(0, 0, 0);
            speedBoost->position = objectPosition;
            speedBoost->bounds = gfc_box(speedBoost->position.x - 0.5, speedBoost->position.y - 2, speedBoost->position.z - 0.5, speedBoost->position.x + 0.5, speedBoost->position.y + 0.5, speedBoost->position.z + 0.5);
            //speedBoost->box = gf3d_model_load("models/boundingBox.model");

            counter++;
        }
        //bionicArms
        for (int l = 0; l < armInt; l++) {
            whichShelf = ((counter * 3) + (armInt * 7) + (totalObjects * 8)) % (8 * (size - 1));
            for (int n = 0; n < max; n++) {
                if (level->levelObjects[whichShelf]) {
                    objectPosition.x = level->levelObjects[whichShelf]->position.x + 2;
                    objectPosition.y = level->levelObjects[whichShelf]->position.y;
                }
            }

            bionicArms = entity_new();
            bionicArms->type = "arms";
            bionicArms->model = gf3d_model_load("models/bionicArms.model");
            bionicArms->colorMod = GFC_COLOR_WHITE;
            bionicArms->scaltion = gfc_vector3d(1,1,1);
            bionicArms->rotation = gfc_vector3d(0, 0, 0);
            bionicArms->position = objectPosition;
            bionicArms->bounds = gfc_box(bionicArms->position.x - 0.5, bionicArms->position.y - 2, bionicArms->position.z - 0.5, bionicArms->position.x + 0.5, bionicArms->position.y + 0.5, bionicArms->position.z + 0.5);
            //bionicArms->box = gf3d_model_load("models/boundingBox.model");

            counter++;
        }
        //totemOfUndying
        for (int l = 0; l < totemInt; l++) {
            whichShelf = ((counter * 3) + (totemInt * 7) + (totalObjects * 8)) % (8 * (size - 1));
            for (int n = 0; n < max; n++) {
                if (level->levelObjects[whichShelf]) {
                    objectPosition.x = level->levelObjects[whichShelf]->position.x + 2;
                    objectPosition.y = level->levelObjects[whichShelf]->position.y;
                }
            }

            totemOfUndying = entity_new();
            totemOfUndying->type = "totem";
            totemOfUndying->model = gf3d_model_load("models/totemOfUndying.model");
            totemOfUndying->colorMod = GFC_COLOR_WHITE;
            totemOfUndying->scaltion = gfc_vector3d(1,1,1);
            totemOfUndying->rotation = gfc_vector3d(0, 0, 0);
            totemOfUndying->position = objectPosition;
            totemOfUndying->bounds = gfc_box(totemOfUndying->position.x - 0.5, totemOfUndying->position.y - 2, totemOfUndying->position.z - 0.5, totemOfUndying->position.x + 0.5, totemOfUndying->position.y + 0.5, totemOfUndying->position.z + 0.5);
            //totemOfUndying->box = gf3d_model_load("models/boundingBox.model");

            counter++;
        }
        //pocketMints
        for (int l = 0; l < mintInt; l++) {
            whichShelf = ((counter * 3) + (mintInt * 7) + (totalObjects * 8)) % (8 * (size - 1));
            for (int n = 0; n < max; n++) {
                if (level->levelObjects[whichShelf]) {
                    objectPosition.x = level->levelObjects[whichShelf]->position.x + 2;
                    objectPosition.y = level->levelObjects[whichShelf]->position.y;
                }
            }

            pocketMints = entity_new();
            pocketMints->type = "mints";
            pocketMints->model = gf3d_model_load("models/pocketMints.model");
            pocketMints->colorMod = GFC_COLOR_WHITE;
            pocketMints->scaltion = gfc_vector3d(1,1,1);
            pocketMints->rotation = gfc_vector3d(0, 0, 0);
            pocketMints->position = objectPosition;
            pocketMints->bounds = gfc_box(pocketMints->position.x - 0.5, pocketMints->position.y - 2, pocketMints->position.z - 0.5, pocketMints->position.x + 0.5, pocketMints->position.y + 0.5, pocketMints->position.z + 0.5);
            //pocketMints->box = gf3d_model_load("models/boundingBox.model");

            counter++;
        }
        //xrayGlasses
        for (int l = 0; l < glassesInt; l++) {
            whichShelf = ((counter * 3) + (glassesInt * 7) + (totalObjects * 8)) % (8 * (size - 1));
            for (int n = 0; n < max; n++) {
                if (level->levelObjects[whichShelf]) {
                    objectPosition.x = level->levelObjects[whichShelf]->position.x + 2;
                    objectPosition.y = level->levelObjects[whichShelf]->position.y;
                }
            }

            xrayGlasses = entity_new();
            xrayGlasses->type = "glasses";
            xrayGlasses->model = gf3d_model_load("models/xrayGlasses.model");
            xrayGlasses->colorMod = GFC_COLOR_WHITE;
            xrayGlasses->scaltion = gfc_vector3d(1,1,1);
            xrayGlasses->rotation = gfc_vector3d(0, 0, 0);
            xrayGlasses->position = objectPosition;
            xrayGlasses->bounds = gfc_box(xrayGlasses->position.x - 0.5, xrayGlasses->position.y - 2, xrayGlasses->position.z - 0.5, xrayGlasses->position.x + 0.5, xrayGlasses->position.y + 0.5, xrayGlasses->position.z + 0.5);
            //xrayGlasses->box = gf3d_model_load("models/boundingBox.model");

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