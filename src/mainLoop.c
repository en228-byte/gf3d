#include "simple_logger.h"
#include "mainLoop.h"

static Entity* playerOne;
static Entity* playerTwo;

void start_loop(currentLoop* loop){
    
}

void end_loop(currentLoop* loop){

}

currentLoop* loop_new() {
    currentLoop* loop;
    loop = gfc_allocate_array(sizeof(currentLoop), 1);

    if (!loop) {
        slog("couldn't allocate level array");
        return NULL;
    }
    return loop;
}

Entity* get_player_one() {
	return playerOne;
}

Entity* get_player_two(){
	return playerTwo;
}

void set_player_one(Entity* one) {
    playerOne = one;
}

void set_player_two(Entity* two) {
    playerTwo = two;
}

char* get_next_level(SJson* json) {

}
