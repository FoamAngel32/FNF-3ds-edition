#ifndef UTILS_H
#define UTILS_H
#include "general.h"

bool held_area(int x, int y, int width, int height);
bool touch_area(int x, int y, int width, int height);
bool release_area(int x, int y, int width, int height);
bool load_chart(char *restrict song_path);
bool load_events(char *restrict song_path);
// bool load_metadata(char *restrict song_path); // combined with load_song!
bool load_character(char *restrict path);
u8 load_song(char *restrict name, char *restrict difficulty);

#endif