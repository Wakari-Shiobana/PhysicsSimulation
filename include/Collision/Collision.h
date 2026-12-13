#pragma once

class Ball;

void ResolveBallCollision(Ball& a, Ball& b, float restitution, float threshold, float percent, float slop);
void ResolveWallCollision(Ball& ball, float x_min, float x_max, float y_min, float y_max, float restitution);