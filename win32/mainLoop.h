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
#include "level.h"

typedef struct
{
	Bool	inGame;
	Bool	coop;
	Level*	currentLevel;

} currentLoop;

#endif