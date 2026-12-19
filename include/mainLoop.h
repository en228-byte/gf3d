#ifndef __MAIN_LOOP_H__
#define __MAIN_LOOP_H__

#include "gfc_vector.h"
#include "gfc_list.h"
#include "gfc_text.h"
#include "gfc_matrix.h"
#include "gfc_primitives.h"
#include "gfc_input.h"

#include "gf3d_pipeline.h"

#include "gf3d_model.h"
#include "gf3d_mesh.h"
#include "entity.h"
#include "visitors.h"

typedef struct
{
	Bool	inGame;
	Bool	coop;
	char	currentLevelName;
	SJson* json;
} currentLoop;

void start_loop(currentLoop* loop);

void end_loop(currentLoop* loop);

currentLoop* loop_new();

Entity* get_player_one();

Entity* get_player_two();

void set_player_one(Entity* one);

void set_player_two(Entity* two);

char* get_next_level(SJson* json);

#endif