#include "simple_logger.h"
#include "player.h"


const float maxX = 1;
const float minX = 1;

const float maxY = 1.5;
const float minY = 1.5;

const float maxZ = 0.1;
const float minZ = 7;


Entity* player_spawn(GFC_Vector3D position, int whichPlayer)
{
    PlayerEntityData* data;
    Entity* self;
    self = entity_new();
    data = gfc_allocate_array(sizeof(PlayerEntityData),1);
    if (!self) return NULL;

    self->model = gf3d_model_load("models/player/standing.model");
    self->update = player_update;
    self->think = player_think;
    self->draw = player_draw;
    self->scaltion = gfc_vector3d(1,1,1);
    self->colorMod = GFC_COLOR_BLUE;
    self->free = player_free;
    self->position = position;
    self->bounds = gfc_box(self->position.x - minX, self->position.y - minY, self->position.z - minZ, maxX, maxY, maxZ);
    self->box = gf3d_model_load("models/boundingBox.model");
    self->rotation = gfc_vector3d(0, 0, 1.5);
    data->updradeLevel = 0;
    data->altLeftBack = gf3d_model_load("models/player/leftBack.model");
    data->altLeftBent = gf3d_model_load("models/player/leftBent.model");
    data->altRightBack = gf3d_model_load("models/player/rightBack.model");
    data->altRightBent = gf3d_model_load("models/player/rightBent.model");
    data->walkCount = 0;
    data->curModel = self->model;
    data->whichPlayer = whichPlayer;
    self->data = data;

    return self;
}

int player_think(Entity *self)
{
    Entity* player = self;
    PlayerEntityData* data = (PlayerEntityData*)player->data;
    float max;
    char *whichLeft,*whichRight,*whichForward,*whichBack;

    if (!player || !data) return 0;
    if (!self || !self->_inuse) return 0;

    //
    //
    // 
    //cheats
    if (gfc_input_command_released("nextelement")) {
        Entity* testNPC;
        testNPC = visitor_spawn(gfc_vector3d(self->position.x + 10, self->position.y + 10, 10));

        slog("we doin this");
    }

    if (gfc_input_command_released("yes")) {
        data->rev = !data->rev;
    }
    if (gfc_input_command_released("no")) {
        data->speed = !data->speed;
    }

    //
    // 
    // 
    //movement
    if (data->speed) {
        max = 0.01;
    }
    else {
        max = 0.001;
    }
    if (!data->whichPlayer) return;
    if (data->whichPlayer == 1) {
        whichLeft = "item_left";
        whichRight = "item_right";
        whichForward = "item_up";
        whichBack = "item_down";
    }
    else {
        whichLeft = "panleft";
        whichRight = "panright";
        whichForward = "panup";
        whichBack = "pandown";
    }
    if (!whichRight || !whichLeft || !whichForward || !whichBack) return;
        if (!data->rev) {

            // for player 1, wasd
            //movement side to side

            if (gfc_input_command_down(whichLeft)) {
                if (self->velocity.x > -0.5) {
                    self->velocity.x -= max;
                }
            }
            else if (gfc_input_command_down(whichRight)) {
                if (self->velocity.x < 0.5) {
                    self->velocity.x += max;
                }
            }
            else {
                self->velocity.x = 0;
            }
            //movement forward and back
            if (gfc_input_command_down(whichBack)) {
                if (self->velocity.y > -0.5) {
                    self->velocity.y -= max;
                }
            }
            else if (gfc_input_command_down(whichForward)) {
                if (self->velocity.y < 0.5) {
                    self->velocity.y += max;
                }
            }
            else {
                self->velocity.y = 0;
            }
            }
            else {
                if (gfc_input_command_down(whichRight)) {
                    if (self->velocity.x > -0.5) {
                        self->velocity.x -= max;
                    }
                }
                else if (gfc_input_command_down(whichLeft)) {
                    if (self->velocity.x < 0.5) {
                        self->velocity.x += max;
                    }
                }
                else {
                    self->velocity.x = 0;
                }
                //movement forward and back
                if (gfc_input_command_down(whichForward)) {
                    if (self->velocity.y > -0.5) {
                        self->velocity.y -= max;
                    }
                }
                else if (gfc_input_command_down(whichBack)) {
                    if (self->velocity.y < 0.5) {
                        self->velocity.y += max;
                    }
                }
                else {
                    self->velocity.y = 0;
                }
            }
    if (self->velocity.y != 0 || self->velocity.x != 0) {
        const char *str;
        GFC_Sound *step;
        str = "sounds/effects/footstep.wav";
        if (str) {
            step = gfc_sound_load(str, 1.0, data->whichPlayer);
        }
        if (data->walkCount < 60) {
            data->walkCount += 1;
        }
        else {
            data->walkCount = 0;
        }

        if (data->walkCount < 15) {
            data->curModel = data->altLeftBent;
        }
        else if (data->walkCount < 30) {
            data->curModel = data->altLeftBack;
            gfc_sound_play(step, 1, 100, data->whichPlayer);
        }
        else if (data->walkCount < 45) {
            data->curModel = data->altRightBent;
        }
        else if (data->walkCount < 60) {
            data->curModel = data->altRightBack;
        }

        slog("walk count %i", data->walkCount);
    }
    else {
        data->curModel = player->model;
        data->walkCount = 0;
    }
    //mouse to turn head
    if (gf2d_mouse_moved()) {
        player->rotation.z += gf2d_mouse_get_movement().x * 0.001 ;
    }

    slog_sync();
    return 1;
}

int player_update(Entity *self)
{
    if (!self || !self->_inuse) return 0;

    //if (entity_move_check(self, self->velocity) != 0) {
        gfc_vector3d_add(self->position, self->position, self->velocity);
        self->bounds = gfc_box(
            self->position.x - minX,
            self->position.y - minY,
            self->position.z - minZ,
            self->position.x + maxX,
            self->position.y + maxY,
            self->position.z + maxZ
        );
   // }
    return 1;
}

int player_draw(Entity *self)
{
    PlayerEntityData* data = (PlayerEntityData*)self->data;
    GFC_Vector3D boxPosition;
    GFC_Vector3D boxScale;
    GFC_Vector3D boxRotation;
    GFC_Matrix4 mat;

        if (!data->curModel) {
            slog("model issue entity");
            data->curModel = self->model;
        }
        if (!self->mat) {
            slog("matrix issue entity");
            return;
        }
        gfc_matrix4_from_vectors(self->mat, self->position, self->rotation, self->scaltion);
        gf3d_model_queue_render(data->curModel, self->mat, self->colorMod);

        boxPosition = gfc_vector3d((self->bounds.x + self->bounds.w) / 2.0f, (self->bounds.y + self->bounds.h) / 2.0f, (self->bounds.z + self->bounds.d) / 2.0f);
        boxScale = gfc_vector3d(self->bounds.w - self->bounds.x, self->bounds.h - self->bounds.y, self->bounds.d - self->bounds.z);
        boxRotation = gfc_vector3d(self->rotation.x, self->rotation.y, self->rotation.z);

        //gfc_matrix4_from_vectors(mat, boxPosition, boxRotation, boxScale);
        //gf3d_model_queue_render(self->box, mat, gfc_color8(128, 128, 128, 128));
        return 1;
}

int player_free(Entity* self)
{
    if (!self || !self->data) return 0;
    PlayerEntityData *data = (PlayerEntityData*)self->data;
    set_player_two(NULL);
    free(data);
    self->data = NULL;

    return 1;
}
/*
void upgradeLibrary(Entity* self) {
    PlayerEntityData* data = (PlayerEntityData*)self->data;
    if (!data) {
        slog("wrong");
        return;
    }

    GFC_Vector3D position;
    position.x = (data->updradeLevel - 1) * 10;
    position.y = ((data->updradeLevel / 3) * 10) + 20;
    position.z = 0;
        Entity* shelf;
        shelf = entity_new();
        if (!shelf) return;

        shelf->model = gf3d_model_load("models/shelf.model");
        shelf->colorMod = GFC_COLOR_WHITE;
        shelf->position = position;
        shelf->scaltion = gfc_vector3d(10,2,10);
        shelf->bounds = gfc_box(shelf->position.x, shelf->position.y, shelf->position.z, 1,1,1);

        data->updradeLevel += 1;
}
*/

void addTask(Task* task, Entity *thisPlayer) {
    Entity* player = thisPlayer;
    PlayerEntityData* data = (PlayerEntityData*)player->data;

    if (!player || !data) return;

    if (data->taskCount >= 100)return;

    data->tasks[data->taskCount].taskID = task->taskID;
    data->tasks[data->taskCount].completed = task->completed;
    slog("%i", data->tasks[data->taskCount].taskID);
    slog_sync();
    data->taskCount++;
}

void completeTask(int id, Entity* player) {
    PlayerEntityData* data = (PlayerEntityData*)player->data;
    int counter;
    counter = 0;

    if (!data) return;

    if (!data->tasks[id].completed) {
            data->tasks[id].completed = true;
            data->taskCount--;
    }
}

void player_reset(Entity* player)
{
    if (!player) return;
    PlayerEntityData* data = (PlayerEntityData*)player->data;
    if (data->whichPlayer == 1) {
        player->position = gfc_vector3d(0, -5, 10);
    }
    else {
        player->position = gfc_vector3d(-10, -5, 10);
    }
}