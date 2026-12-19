#ifndef __PLAYER_H__
#define __PLAYER_H__

#include "gfc_vector.h"
#include "gfc_list.h"
#include "gfc_text.h"
#include "gfc_matrix.h"
#include "gfc_primitives.h"
#include "gfc_input.h"

#include "gf2d_mouse.h"
#include "gf3d_pipeline.h"

#include "gf3d_model.h"
#include "gf3d_mesh.h"
#include "entity.h"
#include "gfc_audio.h"
#include "visitors.h"

typedef struct
{
	int     taskID;
	Bool    completed;
} Task;

typedef struct {
	float			cameraDistance;
	GFC_Vector2D	cameraRotation;
	int				taskCount;
	int				curTaskNum;
	int				satisfaction;
	int				updradeLevel;
	Task			tasks[100];
	Bool			rev;
	Bool			speed;
	Model			*altLeftBack;
	Model			*altRightBack;
	Model			*altLeftBent;
	Model			*altRightBent;
	Model			*curModel;
	Bool			coop;
	int				walkCount;
	int				whichPlayer;
} PlayerEntityData;

Entity *player_spawn(GFC_Vector3D position, int whichPlayer);

//player think
int player_think(Entity *ent);

//player update
int player_update(Entity *ent);

int player_free(Entity *ent);

int player_draw(Entity* self);

void addTask(Task* task, Entity* thisPlayer);

void completeTask(Entity* self, Entity* player);

void player_reset(Entity* self);

#endif