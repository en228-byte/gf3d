#include "simple_logger.h"
#include "visitors.h"
#include "string.h"


Entity* visitor_spawn(GFC_Vector3D position)
{
    const float maxX = 1;
    const float minX = 1;

    const float maxY = 1;
    const float minY = 1.5;

    const float maxZ = 4;
    const float minZ = 7;

    Visitor* data;
    Entity* self;
    self = entity_new();
    data = gfc_allocate_array(sizeof(Visitor), 1);
    if (!self) return NULL;

    self->model = gf3d_model_load("models/player/standing.model");
    self->colorMod = GFC_COLOR_RED;
    self->update = visitor_update;
    self->think = visitor_think;
    self->free = visitor_free;
    //self->draw = visitor_draw;
    self->position = position;
    self->scaltion = gfc_vector3d(0.8,0.8,0.8);
    self->bounds = gfc_box(self->position.x, self->position.y , self->position.z, maxX, maxY, maxZ);
    self->bounds = gfc_box(self->position.x - maxX, self->position.y -maxY, self->position.z - maxZ, self->position.x + maxX, self->position.y + maxY, self->position.z + maxZ);
    //self->box = gf3d_model_load("models/boundingBox.model");
    data->state = "IDLE";
    self->data = data;


    return self;
}

//
// 
// the ones that roll over the entity functions

//visitor think
int visitor_think(Entity* ent)
{
    Visitor* data;

    if (!ent) {
        slog("no entity visitor to think");
        return 0;
    }
    
    data = (Visitor*)ent->data;
    if (!data) {
        data = gfc_allocate_array(sizeof(Visitor), 1);
        if (!data) return 0;

        data->state = "IDLE";
        ent->data = data;
    }
    if (strcmp(data->state, "ASKING") == 0) {
        finishedTask(ent);
        /*
        if (gfc_input_command_down("pandown")) {
            slog("DID IT");
            //completeTask(data->reqNum,);
        }
        */
    }
    if (strcmp(data->state, "IDLE") == 0 || strcmp(data->state, "ANGRY") == 0) {

    if (entity_collision(ent, get_player_one())) {
        data->state = "ANGRY";
        slog("im not touching you");
        if (gfc_input_command_down("yes")) {
            slog("need some help");
            slog_sync();
            data->state = "ASKING";
            //visitor_request(ent, get_player_one());
        }
    } else if (entity_collision(ent, get_player_two())) {
        data->state = "ANGRY";
        slog("im not touching you");
        if (gfc_input_command_down("yes")) {
            slog("need some help");
            slog_sync();
            data->state = "ASKING";
            //visitor_request(ent, get_player_two());
        }
    }
    else {
        data->state = "IDLE";
    }
    
    slog_sync();
    }
    return 0;
}

//visitor update
int visitor_update(Entity* ent)
{
    Visitor* visData;
    PlayerEntityData* playerData;
    char* curState;

    if (!ent || !ent->data || !ent->model) return 0;

    visData = (Visitor*)ent->data;
    if (!visData->state) return 0;

    curState = visData->state;

    if (strcmp(curState, "ASKING") == 0) {
        //ent->model->texture = gf3d_texture_load("models/npc/teal.png");
        //slog("asking...");
        ent->colorMod = GFC_COLOR_CYAN;
    }
    else if (strcmp(curState, "IDLE") == 0 || strcmp(curState, "LEAVING") == 0) {
        //ent->model->texture = gf3d_texture_load("models/npc/grey.png");
        //slog("nah...");
        ent->colorMod = GFC_COLOR_GREY;
    }
    else if (strcmp(curState, "ANGRY") == 0) {
        //ent->model->texture = gf3d_texture_load("models/npc/red.jpg");
        //slog("grrr...");
        ent->colorMod = GFC_COLOR_RED;
    }
    else if (strcmp(curState, "UPSET") == 0) {
        //ent->model->texture = gf3d_texture_load("models/npc/orange.png");
        //slog("ugh...");
        ent->colorMod = GFC_COLOR_ORANGE;
    }
    else if (strcmp(curState, "NEUTRAL") == 0) {
        //ent->model->texture = gf3d_texture_load("models/npc/yellow.jpg");
        //slog("ok...");
        ent->colorMod = GFC_COLOR_YELLOW;
    }
    else if (strcmp(curState, "HAPPY") == 0) {
       // ent->model->texture = gf3d_texture_load("models/npc/green.jpg");
        //slog("nice...!");
        ent->colorMod = GFC_COLOR_GREEN;
    }
    else if (strcmp(curState, "ELATED") == 0) {
        //ent->model->texture = gf3d_texture_load("models/npc/pink.jpg");
        //slog("great...!");
        ent->colorMod = GFC_COLOR_MAGENTA;
    }
    else {
        slog("colors dont exist ig");
    }
    return 1;
}

int visitor_draw(Entity* self)
{
    GFC_Vector3D boxPosition;
    GFC_Vector3D boxScale;
    GFC_Vector3D boxRotation;
    GFC_Matrix4 mat;

    gfc_matrix4_from_vectors(self->mat, self->position, self->rotation, self->scaltion);
    gf3d_model_queue_render(self->model, self->mat, self->colorMod);

    boxPosition = gfc_vector3d((self->bounds.x + self->bounds.w) / 2.0f, (self->bounds.y + self->bounds.h) / 2.0f, (self->bounds.z + self->bounds.d) / 2.0f);
    boxScale = gfc_vector3d(self->bounds.w - self->bounds.x, self->bounds.h - self->bounds.y, self->bounds.d - self->bounds.z);
    boxRotation = gfc_vector3d(self->rotation.x, self->rotation.y, self->rotation.z);

    //gfc_matrix4_from_vectors(mat, boxPosition, boxRotation, boxScale);
    //gf3d_model_queue_render(self->box, mat, gfc_color8(128, 128, 128, 128));
    return 1;
}

//visitor free
//free visitor specific data
int visitor_free(Entity* self)
{
    if (!self || !self->data) return 0;
    Visitor* data = (Visitor*)self->data;
    free(data);
    self->data = NULL;

    return 1;
}

//
// 
//visitor specific actions

//visitor request from librarian
void visitor_request(Entity* self)
{
    /*
    Visitor* data;
    PlayerEntityData* pd;
    Entity* player;
    Task* thisTask;

    thisTask = gfc_allocate_array(sizeof(Task), 1);

    if (!self || !self->data) return;

    data = (Visitor*)self->data;
    player = thisPlayer;
    if (!data || !player || !player->data) return;

    pd = (PlayerEntityData*)player->data;

    data->reqNum = pd->curTaskNum;

    thisTask->completed = false;
    thisTask->taskID = data->reqNum;

    addTask(thisTask);
    slog_sync();
    */
}

//visitor rate librarian
char* visitor_rate(Entity* self)
{
    /*
    int grade;
    Visitor* data;
    PlayerEntityData* pd;
    Entity* player;

    if (!self || !self->data) return;

    data = (Visitor*)self->data;
    player = thisPlayer;
    if (!data || !player || !player->data) return;

    pd = (PlayerEntityData*)player->data;

    grade = 100 - ( (pd->curTaskNum - data->reqNum) * 10 );

    if (grade >= 90) {
        return "ELATED";
    }
    else if (grade >= 80) {
        return "HAPPY";
    }
    else if (grade >= 70) {
        return "NEUTRAL";
    }
    else if (grade >= 60) {
        return "UPSET";
    }
    else {
        return "ANGRY";
    }
    data->reqNum = -1;
    if (pd->satisfaction) {
        pd->satisfaction += grade;
    }
    else {
        pd->satisfaction = grade;
    }
    */
    return NULL;
}

const char setState(const char state)
{
    return state;
}

int isTask(Entity* ent) {
    Visitor* data;

    data = (Visitor*)ent->data;
    
    if (!ent || !data) return 0;

    if (data->reqNum > 0) {
        return 1;
    }

    return 0;
}

int finishedTask(Entity* self) {
   /*
    Visitor* data;
    PlayerEntityData* pd;
    Entity* player;

    if (!self || !self->data) return;

    data = (Visitor*)self->data;
    player = thisPlayer;
    if (!data || !player || !player->data) return 0;

    pd = (PlayerEntityData*)player->data;

    if (!pd->tasks[data->reqNum].completed) return 0;

    data->reqNum = -1;
    data->state = "IDLE";

    data->state = visitor_rate(self);
    slog("%s", data->state);
   */
    return 0;
}