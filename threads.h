#ifndef THREADS_H
#define THREADS_H

#include "game.h"

void movementThread(Game& game);
void battleThread(Game& game);
void mapThread(Game& game);

#endif
