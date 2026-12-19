#include <SDL.h>            

#include "simple_json.h"
#include "simple_logger.h"

#include "gfc_input.h"
#include "gfc_config_def.h"
#include "gfc_vector.h"
#include "gfc_matrix.h"
#include "gfc_audio.h"
#include "gfc_string.h"
#include "gfc_actions.h"

#include "gf2d_sprite.h"
#include "gf2d_font.h"
#include "gf2d_actor.h"
#include "gf2d_mouse.h"
#include "gf3d_model.h"
#include "gf3d_mesh.h"
#include "entity.h"
#include "player.h"
#include "level.h"
#include "mainLoop.h"
#include "visitors.h"

#include "gf3d_vgraphics.h"
#include "gf3d_pipeline.h"
#include "gf3d_swapchain.h"

extern int __DEBUG;

static int _done = 0;
static Uint32 frame_delay = 33;
static float fps = 0;

void parse_arguments(int argc,char *argv[]);
void game_frame_delay();

void exitGame()
{
    _done = 1;
}


int main(int argc,char *argv[])
{
    //local variables
    //Sprite *bg;
    Bool inGame = false;
    Bool coop = false;
    currentLoop* game;
    game = loop_new();
    game->coop = coop;
    game->currentLevelName = "levels/testLevel.level";
    Level* curLevel;
    Entity  *playerOne;
    Entity* playerTwo;
    GFC_Matrix4 mat;
    GFC_Matrix4* view;
    GFC_Vector3D offset = { 0,-25,20 };
    slog_sync();
    //initializtion    
    parse_arguments(argc,argv);
    init_logger("gf3d.log",0);
    slog("gf3d begin");
    //gfc init
    gfc_input_init("config/input.cfg");
    gfc_config_def_init();
    gfc_action_init(1024);
    //gf3d init
    gf2d_font_init("config/font.cfg");
    gf2d_actor_init(1000);
    gf3d_vgraphics_init("config/setup.cfg");
    entity_init(10000);
    gfc_audio_init(10000, 1, 0);
    gfc_sound_init_config("config/audio.cfg");
    //game init
    srand(SDL_GetTicks());
    slog_sync();
    //bg = gf2d_sprite_load_image("images/bg_flat.png");
    gfc_matrix4_identity(mat);
    
    slog("test1");
    gf2d_mouse_load("actors/mouse.actor");
    playerOne = player_spawn(gfc_vector3d(0, -5, 10), 1);
    set_player_one(playerOne);

    view = gf3d_vgraphics_get_view_matrix();
    slog_sync();
    // main game loop    
    while(!_done)
    {
        gf3d_vgraphics_render_start();
        gfc_input_update();
        gf2d_mouse_update();
        gf2d_font_update();



        if (!inGame) {
            gf2d_font_draw_line_tag("press A to start", FT_H1, GFC_COLOR_WHITE, gfc_vector2d(500, 500));
            if (gfc_input_command_down("item_left")) {
                inGame = true; // start condition
                curLevel = level_load("levels/testLevel.level", game);
            }
            
            gf2d_font_draw_line_tag("Press the UP arrow key to add a second player", FT_H1, GFC_COLOR_WHITE, gfc_vector2d(300, 100));
            if (gfc_input_command_released("panup")) {
                coop = !coop;
                if (coop) {
                    if (!playerTwo) {
                        playerTwo = player_spawn(gfc_vector3d(-10, -5, 10), 2);
                        set_player_two(playerTwo);
                    }
                }
                else {
                    entity_free(playerTwo);
                    playerTwo = NULL;
                    set_player_two(NULL);
                }
                game->coop = coop;
            }
        }


        if (inGame){
            entity_system_think();
            entity_system_update();
           // gfc_vector3d_rotate_about_z(&offset, 0.05);
            //camera updaes
            float targetX;
            float targetY;
            float distX;
            if (coop) {
                targetX = (playerOne->position.x + playerTwo->position.x) / 2;
                targetY = (playerOne->position.y + playerTwo->position.y) / 2;
                distX = playerOne->position.x - playerTwo->position.x;
            }
            else {
                targetX = playerOne->position.x;
                targetY = playerOne->position.y;
                distX = 0;
            }
            gfc_matrix4_view(*view, gfc_vector3d_added(gfc_vector3d(targetX, targetY,0),gfc_vector3d(offset.x + distX,offset.y,offset.z)), gfc_vector3d(targetX,targetY, 3), gfc_vector3d(0, 0, 3));
        
            //3d draws
            slog_sync();
            entity_system_draw();
        }
                //2D draws
        //gf2d_sprite_draw_image(bg,gfc_vector2d(0,0));
        gf2d_font_draw_line_tag("ALT+F4 to exit",FT_H1,GFC_COLOR_WHITE, gfc_vector2d(10,10));
        if (coop) {
        gf2d_font_draw_line_tag("co-op: true", FT_H1, GFC_COLOR_WHITE, gfc_vector2d(300, 10));
        }
        else {
        gf2d_font_draw_line_tag("co-op: false", FT_H1, GFC_COLOR_WHITE, gfc_vector2d(300, 10));
        }


        if (inGame) {
            if (gfc_input_command_down("build")) {
                inGame = false; // back to main menu condition
                level_free(curLevel);
            }
        }
        gf2d_mouse_draw();
        gf3d_vgraphics_render_end();
        //to start level
        if (gfc_input_command_down("exit"))_done = 1; // exit condition
        game_frame_delay();
    }    
    vkDeviceWaitIdle(gf3d_vgraphics_get_default_logical_device());    
    //cleanup
    slog("gf3d program end");
    exit(0);
    slog_sync();
    return 0;
}

void parse_arguments(int argc,char *argv[])
{
    int a;

    for (a = 1; a < argc;a++)
    {
        if (strcmp(argv[a],"--debug") == 0)
        {
            __DEBUG = 1;
        }
    }    
}

void game_frame_delay()
{
    Uint32 diff;
    static Uint32 now;
    static Uint32 then;
    then = now;
    slog_sync();// make sure logs get written when we have time to write it
    now = SDL_GetTicks();
    diff = (now - then);
    if (diff < frame_delay)
    {
        SDL_Delay(frame_delay - diff);
    }
    fps = 1000.0/MAX(SDL_GetTicks() - then,0.001);
//     slog("fps: %f",fps);
}
/*eol@eof*/
