#include <3ds.h>
#include <stdio.h>
#include <malloc.h>
#include <math.h>
#include "general.h"
#include "vorbis.h"
const char chart_header[] = "EMBEDDEDFNFCHART";
const char events_header[] = "EMBEDDEDFNFEVENT";
const char metadata_header[] = "EMBEDDEDFNFMDATA";
const char character_header[] = "EMBEDDEDFNFCHARA";
const char stage_header[] = "EMBEDDEDFNFSTAGE";

bool held_area(int x, int y, int width, int height)
{
    if (keyHeld & KEY_TOUCH)
    {
        if (((touch.px > x) && (touch.px < (x + width))) && ((touch.py > y) && (touch.py < (y + height))))
            return true;
    }
    return false;
}
bool touch_area(int x, int y, int width, int height)
{
    if (keyDown & KEY_TOUCH)
    {
        if (((touch.px > x) && (touch.px < (x + width))) && ((touch.py > y) && (touch.py < (y + height))))
            return true;
    }
    return false;
}
bool release_area(int x, int y, int width, int height)
{
    if (keyUp & KEY_TOUCH)
    {
        if (((touch.px > x) && (touch.px < (x + width))) && ((touch.py > y) && (touch.py < (y + height))))
            return true;
    }
    return false;
}
bool load_chart(char *restrict song_path)
{
    if (notes != NULL)
    {
        free(notes);
        notes = NULL;
    }
    u8 buffer[9];
    int temp0;
    char magic[16];
    FILE *fh = fopen(song_path, "rb");
    if (!fh)
        return false;
        
    fread(magic, 1, 16, fh);
    if (memcmp(magic, chart_header, 16) != 0)
    {
        fclose(fh);
        return false;
    }
    fread(&scrollSpeed, 1, 4, fh);
    scrollSpeed /= 5;
    fread(&note_count, 1, 4, fh);
    // note_count = buffer[0] | (buffer[1] << 8) | (buffer[2] << 16) | (buffer[3] << 24);
    notes = (Note *)malloc(note_count * sizeof(Note));
    // printf("%d\n", sizeof(Note));
    if (notes == NULL)
    {
        fclose(fh);
        return false;
    }
    for (temp0 = 0; temp0 < note_count; ++temp0)
    {
        fread(buffer, 1, 9, fh);
        memcpy(&notes[temp0].start, &buffer[0], sizeof(float));
        memcpy(&notes[temp0].length, &buffer[4], sizeof(float));
        notes[temp0].type = buffer[8];
        notes[temp0].flag = 0;
        // printf("Loading... %d\n", temp0);
    }
    fclose(fh);
    return true;
}

bool load_events(char *restrict song_path)
{
    if (events != NULL)
    {
        free(events);
        events = NULL;
    }
    char magic[16];
    int temp0;
    FILE *fh = fopen(song_path, "rb");
    if (!fh)
        return false;
        
    fread(magic, 1, 16, fh);
    if (memcmp(magic, events_header, 16) != 0)
    {
        fclose(fh);
        return false;
    }
    fread(&event_count, 1, 4, fh);
    events = (Event *)malloc(event_count * sizeof(Event));
    if (events == NULL)
    {
        fclose(fh);
        return false;
    }
    u16 event_type;
    float time;
    for (temp0 = 0; temp0 < event_count; ++temp0)
    {
        events[temp0].triggered = false;
        events[temp0].args[3] = events[temp0].args[2] = events[temp0].args[1] = events[temp0].args[0] = 0;
        fread(&time, 1, 4, fh);
        events[temp0].time = time;
        fread(&event_type, 1, 2, fh);
        events[temp0].id = event_type;
        if(event_type == 0)
            events[temp0].args[0] = fgetc(fh);
        // printf("Loading... %d\n", temp0);
    }
    fclose(fh);
    return true;
}

bool load_character(char *restrict path, u8 chara)
{
    u16 temp0;
    char magic[16];
    FILE *fh = fopen(path, "rb");
    if (!fh)
        return false;
        
    fread(magic, 1, 16, fh);
    if (memcmp(magic, character_header, 16) != 0)
    {
        fclose(fh);
        return false;
    }
    characters[chara].flags = fgetc(fh);
    if(sprite_sheets[3])
        C2D_SpriteSheetFree(sprite_sheets[3]);
    fread(&temp0, 1, 2, fh);
    char icon_name[128];
    fread(&icon_name, 1, temp0, fh);
    icon_name[temp0] = '\0';
    char temp_path[512];
    snprintf(temp_path, sizeof(temp_path), "romfs:/gfx/icon-%s.t3x", icon_name);
    sprite_sheets[3+chara] = C2D_SpriteSheetLoad(temp_path);
    chara_icons[chara][0] = C2D_SpriteSheetGetImage(sprite_sheets[3+chara], 0);
    chara_icons[chara][1] = C2D_SpriteSheetGetImage(sprite_sheets[3+chara], 1);
    fclose(fh);
    return true;
}
u8 load_song(char *restrict name, char *restrict difficulty)
{
    char temp_path[512];
    snprintf(temp_path, sizeof(temp_path), "romfs:/music/songs/%s.ogg", name);
    if(!load_vorbis(temp_path, 0))
        return 1;
    
    snprintf(temp_path, sizeof(temp_path), "romfs:/data/songs/%s/chart-%s.bin", name, difficulty);
    if(!load_chart(temp_path))
        return 2;

    snprintf(temp_path, sizeof(temp_path), "romfs:/data/songs/%s/events.bin", name);
    if(!load_events(temp_path))
        return 3;

    // snprintf(temp_path, sizeof(temp_path), "romfs:/data/songs/%s/metadata.bin", name);
    // char magic[16];
    // FILE *fh = fopen(path, "rb");
    printf("%d\n", load_character("romfs:/data/characters/pico-playable.bin", 0));
    return 0;
} 