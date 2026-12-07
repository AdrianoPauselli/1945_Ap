#ifndef GAME_H
#define GAME_H
int clamp_int(int value, int min, int max)
{
    if (value < min) return min;
    else {return max;};
}
#endif